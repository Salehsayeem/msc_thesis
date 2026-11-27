/* ============================================================
   SHT41 driver — Adafruit SHT4x library, high-precision mode.
   I2C address 0x44 per schematic-and-wiring.md bus map.
   Unit A only (higher-grade RH for the correction chapter).
   ============================================================ */
#ifndef SENSORS_SHT41_H
#define SENSORS_SHT41_H

#include <Arduino.h>

struct Sht41Data {
  float temp_c = 0;   /* degC */
  float rh_pct = 0;   /* %RH  */
  bool  ok     = false;
};

bool sht41_begin(uint8_t i2c_addr = 0x44);
bool sht41_read(Sht41Data &out);

#endif /* SENSORS_SHT41_H */
