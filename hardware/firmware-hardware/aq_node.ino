/* ============================================================
   AQ Node firmware — REAL HARDWARE build (ESP32 DevKit V1)
   Unit A per D:\research\hardware\schematic-and-wiring.md
   Schema follows D:\research\hardware\data-dictionary.md
   CSV header matches CSV_HEADER below exactly (server parser:
   same columns as the Wokwi sketch, extended with the data
   dictionary fields that had sim mocks — see README).

   Architecture mirrors wokwi-simulation/sketch.ino:
     PMS5003 UART2 9600 -> same frame parser/checksum
     SPS30   UART1 115200 -> sensors_sps30 (from-scratch driver)
     BME280 / ENS160 / SHT41 / DS3231 on I2C 21/22
     microSD VSPI CS5 (brownout-safe: flush+close per record)
     GPIO34 divider -> v5 telemetry + interlock
     store-and-forward: SD first, MQTT replay on reconnect
   ============================================================ */
#define SIM_MODE 0

#include <Wire.h>
#include <WiFi.h>
#include <SD.h>
#include <SPI.h>
#include <math.h>
#include <esp_system.h>          /* esp_reset_reason() */
#include "RTClib.h"
#include "sensors_bme280.h"
#include "sensors_ens160.h"
#include "sensors_sht41.h"
#include "sensors_sps30.h"
#include "time_sync.h"
#include "wifi_mqtt.h"

RTC_DS3231 rtc;

/* ---------------- config (pin map identical to sketch.ino) ---------------- */
#define FW_VERSION      "0.1.0-hw"
#define SCHEMA_VERSION  "1"

#define PMS_BAUD        9600      /* UART2 */
#define SPS_BAUD        115200    /* UART1 */
#define PIN_PMS_RX      16        /* ESP32 RX2 <- PMS TX */
#define PIN_PMS_TX      17        /* ESP32 TX2 -> PMS RX */
#define PIN_PMS_SET     27        /* HIGH=run LOW=sleep */
#define PIN_SPS_RX      32
#define PIN_SPS_TX      33
#define PIN_VDIV        34        /* ADC1 ONLY (ADC2 unusable under WiFi) */
#define PIN_I2C_SDA     21
#define PIN_I2C_SCL     22
#define PIN_SD_CS       5
#define VDIV_RATIO      4.0303f   /* (100k+33k)/33k */
#define V5_SKIP_MV      4500      /* below: brownout, skip record */
#define V5_MAINS_MV     4700      /* above: mains, else battery */
#define LOG_PERIOD_MS   60000     /* 60 s cadence (data contract) */
#define PMS_WAKE_LEAD_MS 30000    /* fan settle after SET HIGH (datasheet) */
#define TZ_SPEC         "UTC0"    /* all timestamps UTC */

#define LOG_PATH  "/aq_log.csv"
#define OUTBOX_PATH "/outbox.csv"  /* full-copy pending-upload queue */
#define DRIFT_CHECK_MS 3600000UL   /* hourly NTP-vs-RTC drift log */

static const char *CSV_HEADER =
  "ts_utc,node_id,fw_version,schema_version,sensor_fw,"
  "pm1,pm25,pm10,pm1_cf1,pm25_cf1,pm10_cf1,n03,n05,n10,n25,n50,n100,"
  "coarse_frac,pm1_pm25,"
  "sps_pm1_0,sps_pm25,sps_pm4,sps_pm10,sps_nc0_5,sps_nc1,sps_nc2_5,sps_nc4_0,sps_nc10,sps_tsize,"
  "pm_a_vs_sps_delta,"
  "voc_idx,nox_idx,eco2_idx,ens160_validity_flag,"
  "temp_c,rh_pct,pres_hpa,sht_temp_c,sht_rh_pct,"
  "v5_mv,power_state,wifi_rssi,net_state,buffer_depth,"
  "boot_count,reset_reason,uptime_s,frame_ok";

/* forward decls */
bool pmsPoll(uint32_t ms_budget);
static void buildRecord(char *out, size_t n, bool ok);
static bool sdAppendLine(const char *path, const char *line);
static uint32_t outbox_recount(void);
static void outbox_flush_to_mqtt(void);

/* ---------------- PMS5003 parser (identical to sketch.ino) ---------------- */
uint8_t pmsBuf[32];
uint8_t pmsIdx = 0;
struct PmsData {
  uint16_t pm1c, pm25c, pm10c, pm1a, pm25a, pm10a;
  uint16_t n03, n05, n10, n25, n50, n100;
  uint8_t fw, err;
  bool ok;
};
PmsData pms = {};

static uint16_t pmsWord(const uint8_t *b, int i) { return (uint16_t)((b[i] << 8) | b[i + 1]); }

bool pmsPoll(uint32_t ms_budget) {
  uint32_t t0 = millis();
  while (millis() - t0 < ms_budget) {
    while (Serial2.available()) {
      uint8_t b = Serial2.read();
      if (pmsIdx == 0 && b != 0x42) continue;
      if (pmsIdx == 1 && b != 0x4D) { pmsIdx = 0; continue; }
      pmsBuf[pmsIdx++] = b;
      if (pmsIdx < 32) continue;
      pmsIdx = 0;
      uint16_t sum = 0;
      for (int i = 0; i < 30; i++) sum += pmsBuf[i];
      if (sum != pmsWord(pmsBuf, 30)) return false;       /* checksum fail */
      pms.pm1c  = pmsWord(pmsBuf, 4);   pms.pm25c = pmsWord(pmsBuf, 6);
      pms.pm10c = pmsWord(pmsBuf, 8);   pms.pm1a  = pmsWord(pmsBuf, 10);
      pms.pm25a = pmsWord(pmsBuf, 12);  pms.pm10a = pmsWord(pmsBuf, 14);
      pms.n03 = pmsWord(pmsBuf, 16);    pms.n05  = pmsWord(pmsBuf, 18);
      pms.n10 = pmsWord(pmsBuf, 20);    pms.n25  = pmsWord(pmsBuf, 22);
      pms.n50 = pmsWord(pmsBuf, 24);    pms.n100 = pmsWord(pmsBuf, 26);
      pms.fw = pmsBuf[28]; pms.err = pmsBuf[29]; pms.ok = true;
      return true;
    }
    delay(2);
  }
  return false;
}

/* ---------------- module data + state ---------------- */
static Sps30Data  sps = {};
static Ens160Data ens = {};
static Sht41Data  sht = {};

static float   v5_mv = 0;
static uint32_t bootCount = 0;
static int      resetReason = 0;
static uint32_t pendingCount = 0;     /* store-and-forward queue depth */
static bool     sd_ok = false;
static char     sensorFw[12] = "?";
static char     clientId[40] = "";

/* ---------------- SD helpers (brownout-safe: flush+close every write) ---------------- */
static bool sdAppendLine(const char *path, const char *line) {
  File f = SD.open(path, FILE_APPEND);
  if (!f) return false;
  f.println(line);
  f.flush();          /* push to card before close — brownout-safe */
  f.close();
  return true;
}

static uint32_t outbox_recount(void) {
  File f = SD.open(OUTBOX_PATH, FILE_READ);
  if (!f) return 0;
  uint32_t n = 0;
  while (f.available()) { if (f.read() == '\n') n++; }
  f.close();
  return n;
}

/* Publish every pending line, then clear the queue file. */
static void outbox_flush_to_mqtt(void) {
  File f = SD.open(OUTBOX_PATH, FILE_READ);
  if (!f) return;
  char line[512];
  while (f.available() && pendingCount > 0) {
    int len = f.readBytesUntil('\n', line, sizeof(line) - 1);
    if (len <= 0) break;
    line[len] = '\0';
    if (line[0] == '\0') continue;
    if (wifi_mqtt_publish_record(line, pendingCount)) pendingCount--;
    else break;                       /* broker hiccup: keep the rest queued */
    wifi_mqtt_loop();                 /* service QoS1 acks between records */
  }
  f.close();
  if (pendingCount == 0) {
    SD.remove(OUTBOX_PATH);
    File nf = SD.open(OUTBOX_PATH, FILE_WRITE);
    if (nf) nf.close();
  }
  Serial.printf("[outbox] pending=%lu\n", (unsigned long)pendingCount);
}

/* ---------------- record builder (field order = CSV_HEADER) ---------------- */
static void buildRecord(char *out, size_t n, bool ok) {
  float temp_c = 0, rh = 0, pres = 0;             /* BME280 */
  float voc = -1, nox = -1, eco2 = -1;            /* -1 = gated by ENS160 flag */
  float sps1 = 0, sps25 = 0, sps4 = 0, sps10 = 0, nc1 = 0, tsize = 0;
  float delta = 0;
  float sht_t = 0, sht_rh = 0;

  /* ENS160 validity gating: flags 1/2 (warm-up / start-up) and 3 (invalid)
   * -> values discarded, -1 sentinel written, flag recorded for QC. */
  bool ensUsable = ens.ok && (ens.validity_flag == 0);
  if (ensUsable) { voc = ens.voc_idx; nox = ens.nox_idx; eco2 = ens.eco2_idx; }

  if (sps.ok) {
    sps1 = sps.pm1; sps25 = sps.pm25; sps4 = sps.pm4; sps10 = sps.pm10;
    nc1 = sps.nc1_0; tsize = sps.tsize;
    delta = (float)pms.pm25a - sps25;             /* pm_a_vs_sps_delta */
  }

  Bme280Data bme = {};
  if (bme280_read(bme)) { temp_c = bme.temp_c; rh = bme.rh_pct; pres = bme.pres_hpa; }
  if (sht.ok) { sht_t = sht.temp_c; sht_rh = sht.rh_pct; }

  const char *pstate =
    (v5_mv < V5_SKIP_MV)  ? "brownout" :
    (v5_mv < V5_MAINS_MV) ? "battery"  : "mains";
  const char *net = wifi_mqtt_connected() ? "up" : "down";
  bool wifiUp = (WiFi.status() == WL_CONNECTED);
  int  rssi = wifiUp ? WiFi.RSSI() : 0;

  char ts[32] = "EPOCH";
  rtc_iso_utc(rtc, ts, sizeof(ts));
  if (pms.fw) snprintf(sensorFw, sizeof(sensorFw), "pms%u", (unsigned)pms.fw);

  float coarse = (float)(pms.pm10a - pms.pm25a);
  float ratio  = (float)pms.pm1a / (float)(pms.pm25a ? pms.pm25a : 1);

  snprintf(out, n,
    "%s,%s,%s,%s,%s,"
    "%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,"
    "%.1f,%.3f,"
    "%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.3f,"
    "%.1f,"
    "%.1f,%.1f,%.1f,%u,"
    "%.1f,%.1f,%.1f,%.1f,%.1f,"
    "%u,%s,%d,%s,%lu,"
    "%lu,%d,%lu,%d",
    ts, "A", FW_VERSION, SCHEMA_VERSION, sensorFw,
    pms.pm1a, pms.pm25a, pms.pm10a, pms.pm1c, pms.pm25c, pms.pm10c,
    pms.n03, pms.n05, pms.n10, pms.n25, pms.n50, pms.n100,
    coarse, ratio,
    sps1, sps25, sps4, sps10,
    sps.nc0_5, nc1, sps.nc2_5, sps.nc4_0, sps.nc10, tsize,
    delta,
    voc, nox, eco2, (unsigned)ens.validity_flag,
    temp_c, rh, pres, sht_t, sht_rh,
    (unsigned)v5_mv, pstate, rssi, net,
    (unsigned long)pendingCount,
    (unsigned long)bootCount, resetReason,
    millis() / 1000, ok ? 1 : 0);
}

/* ---------------- reset-reason name (serial only; CSV keeps code) ---------------- */
static const char *resetName(int r) {
  switch (r) {
    case 1:  return "POWERON";   case 2:  return "SW";
    case 3:  return "PANIC";     case 4:  return "INT_WDT";
    case 5:  return "TASK_WDT";  case 6:  return "WDT";
    case 7:  return "DEEPSLEEP"; case 8:  return "BROWNOUT";
    case 9:  return "SDIO";      default: return "UNKNOWN";
  }
}

/* ---------------- setup / loop ---------------- */
void setup() {
  Serial.begin(115200);
  Serial2.begin(PMS_BAUD, SERIAL_8N1, PIN_PMS_RX, PIN_PMS_TX);
  Serial1.begin(SPS_BAUD, SERIAL_8N1, PIN_SPS_RX, PIN_SPS_TX);
  pinMode(PIN_PMS_SET, OUTPUT);
  digitalWrite(PIN_PMS_SET, HIGH);                  /* run mode */

  analogSetPinAttenuation(PIN_VDIV, ADC_11db);
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);

  resetReason = (int)esp_reset_reason();
  Serial.printf("[boot] reset_reason=%d (%s)\n", resetReason, resetName(resetReason));

  if (!rtc.begin()) Serial.println("RTC FAIL");
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); /* NTP corrects later */

  if (!bme280_begin())             Serial.println("BME280 FAIL");
  if (!ens160_begin())             Serial.println("ENS160 FAIL");
  if (!sht41_begin())              Serial.println("SHT41 FAIL");
  sps30_begin(Serial1, PIN_SPS_RX, PIN_SPS_TX);
  char ser[20] = "";
  if (sps30_readSerial(ser, sizeof(ser)))          /* TODO-VERIFY cmd first */
    Serial.printf("[sps30] serial=%s\n", ser);

  snprintf(clientId, sizeof(clientId), "A-%06llX", (unsigned long long)(ESP.getEfuseMac() & 0xFFFFFFFFULL));
  snprintf(sensorFw, sizeof(sensorFw), "pms%u", (unsigned)pms.fw);
  wifi_mqtt_begin(clientId);
  wifi_mqtt_set_boot_counter(0);

  if (!SD.begin(PIN_SD_CS)) {
    Serial.println("SD FAIL");
    sd_ok = false;
  } else {
    sd_ok = true;
    if (!SD.exists(LOG_PATH)) {
      File f = SD.open(LOG_PATH, FILE_WRITE);
      if (f) { f.println(CSV_HEADER); f.flush(); f.close(); }
    }
    if (!SD.exists(OUTBOX_PATH)) {
      File f = SD.open(OUTBOX_PATH, FILE_WRITE);
      if (f) f.close();
    }
    pendingCount = outbox_recount();
  }
  Serial.printf("[boot] pending=%lu fw=%s id=%s\n",
                (unsigned long)pendingCount, FW_VERSION, clientId);

  if (wifi_mqtt_connect_loop() && time_is_synced() == false)
    time_sync_start(rtc, TZ_SPEC);                 /* NTP -> RTC on first WiFi */
  time_sync_rtc_drift_check(rtc, sd_ok);
}

void loop() {
  static uint32_t lastCycle = 0;
  static uint32_t lastDrift = 0;
  static bool     awaitingWake = false;
  static uint32_t wakeAtMs = 0;
  static bool     wasConnected = false;

  bool connected = wifi_mqtt_connect_loop();
  wifi_mqtt_loop();

  /* reconnect edge: replay the pending queue */
  if (connected && !wasConnected) {
    Serial.println("[net] reconnected");
    outbox_flush_to_mqtt();
    time_sync_start(rtc, TZ_SPEC);
  }
  wasConnected = connected;

  if (connected && millis() - lastDrift >= DRIFT_CHECK_MS) {
    time_sync_rtc_drift_check(rtc, sd_ok);
    lastDrift = millis();
  }

  /* ---- 60 s cycle: PMS duty-cycled via SET pin ---- */
  if (!awaitingWake && millis() - lastCycle >= LOG_PERIOD_MS) {
    digitalWrite(PIN_PMS_SET, HIGH);               /* wake fan */
    sps30_startMeasurement16bit();                 /* SPS30 runs with the PMS */
    awaitingWake = true;
    wakeAtMs = millis() + PMS_WAKE_LEAD_MS;
  }

  if (awaitingWake && millis() >= wakeAtMs) {
    awaitingWake = false;
    lastCycle = millis();

    bool ok = pmsPoll(5000);                       /* checksum-valid frame? */
    bool ready = false;
    if (sps30_dataReady(ready) && ready) sps30_readMeasurement(sps);
    sps30_stopMeasurement();                       /* standby between reads */

    ens160_read(ens);
    sht41_read(sht);

    v5_mv = analogReadMilliVolts(PIN_VDIV) * VDIV_RATIO;   /* telemetry + interlock */
    bootCount++;
    wifi_mqtt_set_boot_counter(bootCount);

    /* brownout interlock: below 4.5 V, log nothing, queue nothing */
    if (ok && v5_mv >= V5_SKIP_MV) {
      char line[512];
      buildRecord(line, sizeof(line), ok);
      Serial.println(line);

      bool stored = sdAppendLine(LOG_PATH, line);  /* SD is always first */
      if (stored && wifi_mqtt_publish_record(line, pendingCount)) {
        /* published live, nothing to queue */
      } else if (stored) {
        sdAppendLine(OUTBOX_PATH, line);           /* full copy -> queue */
        pendingCount = outbox_recount();
      }
    } else if (!ok) {
      Serial.println("[pms] no checksum-valid frame this cycle");
    }

    digitalWrite(PIN_PMS_SET, LOW);                /* fan sleep ~55 min */
  }

  delay(200);
}
