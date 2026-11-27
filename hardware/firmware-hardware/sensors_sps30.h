/* ============================================================
   SPS30 UART driver — written from scratch (no Sensirion lib)
   115200 8N1, Sensirion UART frame:
     0x7E | addr(0x00) | cmd(2B BE) | len(2B BE) | data | crc(2B) | 0x7E
   Byte-stuffing (Sensirion UART interface description):
     0x7E -> 0x7D 0x5E, 0x7D -> 0x7D 0x5D,
     0x11 -> 0x7D 0x31, 0x13 -> 0x7D 0x33,
     0xC2 -> 0x7D 0xE2   (0xC2 entry: TODO-VERIFY(datasheet))
   CRC: CRC-16/MCRF4XX (see .cpp for the exact algorithm + citation).
   Device on UART1, pins RX=32 / TX=33 per schematic-and-wiring.md.
   ============================================================ */
#ifndef SENSORS_SPS30_H
#define SENSORS_SPS30_H

#include <Arduino.h>
#include <HardwareSerial.h>

struct Sps30Data {
  float pm1    = 0;   /* ug/m3        */
  float pm25   = 0;   /* ug/m3        */
  float pm4    = 0;   /* ug/m3        */
  float pm10   = 0;   /* ug/m3        */
  float nc0_5  = 0;   /* #/cm3        */
  float nc1_0  = 0;   /* #/cm3        */
  float nc2_5  = 0;   /* #/cm3        */
  float nc4_0  = 0;   /* #/cm3        */
  float nc10   = 0;   /* #/cm3        */
  float tsize  = 0;   /* um (typical) */
  bool  ok     = false;
};

bool sps30_begin(HardwareSerial &ser, int rxPin, int txPin);
bool sps30_startMeasurement16bit(void);   /* cmd 0x0010, format=16-bit */
bool sps30_dataReady(bool &ready);        /* cmd 0x0202 TODO-VERIFY    */
bool sps30_readMeasurement(Sps30Data &out); /* cmd 0x0300 TODO-VERIFY  */
void sps30_stopMeasurement(void);         /* cmd 0x0104 TODO-VERIFY    */
bool sps30_readSerial(char *out, size_t n); /* device info — TODO-VERIFY */

#endif /* SENSORS_SPS30_H */
