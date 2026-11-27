/* ============================================================
   SPS30 UART driver implementation.
   Frame layout per Sensirion "SPS30 UART Interface Description"
   (same framing as SHDLC):
     start 0x7E | addr | cmd B0 B1 | len B0 B1 | data... | crc B0 B1 | stop 0x7E
     - addr always 0x00 (single slave on UART)
     - len = number of payload bytes, big-endian
     - crc = CRC-16/MCRF4XX over addr+cmd+len+data (AFTER the start
       flag, BEFORE the crc itself), transmitted LSB first
   ============================================================ */
#include "sensors_sps30.h"

/* ---------------- config constants ---------------- */
#define SPS_CMD_START_MEAS   0x0010  /* start measurement                  */
#define SPS_CMD_STOP_MEAS    0x0104  /* stop measurement     TODO-VERIFY   */
#define SPS_CMD_DATA_READY   0x0202  /* read data-ready flag TODO-VERIFY   */
#define SPS_CMD_READ_MEAS    0x0300  /* read measured values TODO-VERIFY   */
#define SPS_CMD_DEVICE_INFO  0xD0    /* read device info     TODO-VERIFY   */

#define SPS_FORMAT_16BIT     0x02    /* 16-bit BE unsigned output format.  */
                                     /* NOTE: task brief said "0x0003"; the */
                                     /* interface description lists        */
                                     /* 0x02 = BE uint16, 0x03 = BE float. */
                                     /* Using 0x02. TODO-VERIFY(datasheet) */
#define SPS_INFO_SERIAL      0x00    /* device-info pointer TODO-VERIFY    */

static const uint32_t SPS_BAUDRATE = 115200;
static const uint8_t  SPS_ADDR     = 0x00;
static const uint8_t  SPS_SOF      = 0x7E;
static const uint8_t  SPS_ESC      = 0x7D;

static HardwareSerial *spsSer = nullptr;

/* ---------------- CRC ----------------
 * CRC-16/MCRF4XX  (Sensirion UART CRC as documented in the SPS30
 * UART interface description): init 0xFFFF, reflected poly 0x8408
 * (reflection of 0x1021), no final XOR, transmitted LSB-first.
 * This is the same CRC family the SPS30 I2C interface documents
 * as "CRC-16/MCRF4XX".  TODO: verify byte order + init against the
 * printed datasheet when hardware arrives. */
static uint16_t sps_crc16(const uint8_t *data, size_t n) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < n; i++) {
    crc ^= (uint16_t)data[i];
    for (uint8_t b = 0; b < 8; b++) {
      if (crc & 0x0001) crc = (uint16_t)((crc >> 1) ^ 0x8408);
      else              crc = (uint16_t)(crc >> 1);
    }
  }
  return crc;
}

/* CRC continuation: extend a running CRC over more bytes */
static uint16_t sps_crc16_final(uint16_t crc, const uint8_t *data, size_t n);

/* ---------------- byte stuffing ---------------- */
static bool needsStuffing(uint8_t b) {
  return (b == 0x7E || b == 0x7D || b == 0x11 || b == 0x13 || b == 0xC2);
}

/* ---------------- TX frame ---------------- */
static bool sps_sendFrame(uint8_t cmdHi, uint8_t cmdLo,
                          const uint8_t *data, uint16_t len) {
  if (!spsSer) return false;
  uint8_t hdr[5] = { SPS_ADDR, cmdHi, cmdLo,
                     (uint8_t)(len >> 8), (uint8_t)(len & 0xFF) };
  uint16_t crc = sps_crc16(hdr, 5);
  if (data && len) crc = sps_crc16_final(crc, data, len);

  while (spsSer->available()) spsSer->read();   /* drain echo/stale RX */
  spsSer->write(SPS_SOF);
  for (int i = 0; i < 5; i++) {
    if (needsStuffing(hdr[i])) { spsSer->write(SPS_ESC); spsSer->write((uint8_t)(hdr[i] ^ 0x20)); }
    else                        spsSer->write(hdr[i]);
  }
  for (uint16_t i = 0; data && i < len; i++) {
    if (needsStuffing(data[i])) { spsSer->write(SPS_ESC); spsSer->write((uint8_t)(data[i] ^ 0x20)); }
    else                        spsSer->write(data[i]);
  }
  uint8_t crcB[2] = { (uint8_t)(crc & 0xFF), (uint8_t)(crc >> 8) };  /* LSB first */
  for (int i = 0; i < 2; i++) {
    if (needsStuffing(crcB[i])) { spsSer->write(SPS_ESC); spsSer->write((uint8_t)(crcB[i] ^ 0x20)); }
    else                        spsSer->write(crcB[i]);
  }
  spsSer->write(SPS_SOF);
  spsSer->flush();
  return true;
}

/* helper: continue CRC over payload with a running value */
static uint16_t sps_crc16_final(uint16_t crc, const uint8_t *data, size_t n) {
  for (size_t i = 0; i < n; i++) {
    crc ^= (uint16_t)data[i];
    for (uint8_t b = 0; b < 8; b++) {
      if (crc & 0x0001) crc = (uint16_t)((crc >> 1) ^ 0x8408);
      else              crc = (uint16_t)(crc >> 1);
    }
  }
  return crc;
}

/* ---------------- RX frame ----------------
 * Reads until closing 0x7E, unstuffs, checks CRC, fills out[].
 * Returns payload length or -1 on timeout/CRC error. */
static int sps_recvFrame(uint8_t *out, size_t outMax, uint32_t timeout_ms) {
  if (!spsSer) return -1;
  uint8_t buf[64];
  size_t  len = 0;
  bool    esc = false;
  uint32_t t0 = millis();
  while (millis() - t0 < timeout_ms) {
    while (spsSer->available()) {
      uint8_t b = (uint8_t)spsSer->read();
      t0 = millis();                       /* reset idle timeout on data */
      if (b == SPS_SOF) {
        if (len == 0) continue;            /* opening flag */
        if (len < 7 || len > sizeof(buf)) return -1;
        uint16_t crcGot = (uint16_t)((buf[len - 1] << 8) | buf[len - 2]);
        uint16_t crcCalc = sps_crc16(buf, len - 2);
        if (crcGot != crcCalc) return -1;  /* CRC fail */
        /* payload = addr(1) + cmd(2) + len(2) + data */
        int payload = (int)(len - 7);
        if (payload < 0 || (size_t)payload > outMax) return -1;
        memcpy(out, buf + 7, (size_t)payload);
        return payload;
      }
      if (b == SPS_ESC) { esc = true; continue; }
      if (esc) { b = (uint8_t)(b ^ 0x20); esc = false; }
      if (len < sizeof(buf)) buf[len++] = b; else return -1;
    }
    delay(1);
  }
  return -1;                               /* timeout */
}

/* convenience wrapper: send + receive + validate addr/cmd echo */
static int sps_transact(uint16_t cmd, const uint8_t *txData, uint16_t txLen,
                        uint8_t *rxData, size_t rxMax, uint32_t timeout_ms) {
  if (!sps_sendFrame((uint8_t)(cmd >> 8), (uint8_t)(cmd & 0xFF), txData, txLen)) return -1;
  return sps_recvFrame(rxData, rxMax, timeout_ms);
}

/* ---------------- public API ---------------- */
bool sps30_begin(HardwareSerial &ser, int rxPin, int txPin) {
  spsSer = &ser;
  ser.begin(SPS_BAUDRATE, SERIAL_8N1, rxPin, txPin);
  delay(50);
  while (ser.available()) ser.read();
  return true;
}

/* Start measurement, 16-bit output format.
 * Payload: [format] + 3 don't-care bytes (datasheet wording). */
bool sps30_startMeasurement16bit(void) {
  uint8_t data[4] = { SPS_FORMAT_16BIT, 0x00, 0x00, 0x00 };
  uint8_t rx[8];
  int n = sps_transact(SPS_CMD_START_MEAS, data, 4, rx, sizeof(rx), 200);
  return n >= 0;
}

/* Data-ready flag: payload byte 0 = device data-ready
 * (0x0001 = new measurement available). TODO-VERIFY(datasheet). */
bool sps30_dataReady(bool &ready) {
  uint8_t rx[4];
  ready = false;
  int n = sps_transact(SPS_CMD_DATA_READY, nullptr, 0, rx, sizeof(rx), 100);
  if (n < 1) return false;
  ready = (rx[0] == 0x01);
  return true;
}

/* Read measurement, 16-bit mode: 10 values x 2 bytes BE = 20 bytes payload.
 * Scale factors per interface description: PM x0.1 ug/m3, NC x0.1 #/cm3,
 * typical size x0.01 um. TODO-VERIFY(datasheet) exact scale of tsize. */
bool sps30_readMeasurement(Sps30Data &out) {
  out.ok = false;
  uint8_t rx[32];
  int n = sps_transact(SPS_CMD_READ_MEAS, nullptr, 0, rx, sizeof(rx), 300);
  if (n != 20) return false;
  for (int i = 0; i < 10; i++) {
    uint16_t raw = (uint16_t)((rx[2 * i] << 8) | rx[2 * i + 1]);
    float f = (float)raw;
    switch (i) {
      case 0: out.pm1   = f * 0.1f; break;
      case 1: out.pm25  = f * 0.1f; break;
      case 2: out.pm4   = f * 0.1f; break;
      case 3: out.pm10  = f * 0.1f; break;
      case 4: out.nc0_5 = f * 0.1f; break;
      case 5: out.nc1_0 = f * 0.1f; break;
      case 6: out.nc2_5 = f * 0.1f; break;
      case 7: out.nc4_0 = f * 0.1f; break;
      case 8: out.nc10  = f * 0.1f; break;
      case 9: out.tsize = f * 0.01f; break;   /* TODO-VERIFY(datasheet) */
    }
  }
  out.ok = true;
  return true;
}

void sps30_stopMeasurement(void) {
  uint8_t rx[4];
  sps_transact(SPS_CMD_STOP_MEAS, nullptr, 0, rx, sizeof(rx), 100);
}

/* Device info / serial number: cmd 0xD0 + info pointer as payload.
 * Exact pointer values differ between datasheet revisions.
 * TODO-VERIFY(datasheet) before relying on serial logging. */
bool sps30_readSerial(char *out, size_t n) {
  uint8_t req[1] = { SPS_INFO_SERIAL };
  uint8_t rx[32];
  int got = sps_transact((SPS_CMD_DEVICE_INFO << 8), req, 1, rx, sizeof(rx), 200);
  if (got <= 0) return false;
  size_t c = (size_t)got < (n - 1) ? (size_t)got : (n - 1);
  memcpy(out, rx, c);
  out[c] = '\0';
  return true;
}
