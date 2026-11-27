/* ============================================================
   BME280 driver — Adafruit BME280 library, forced mode.
   I2C address 0x76 per schematic-and-wiring.md bus map.
   Forced (one-shot) sampling: sleep between reads, no self-heating.
   ============================================================ */
#ifndef SENSORS_BME280_H
#define SENSORS_BME280_H

#include <Arduino.h>

struct Bme280Data {
  float temp_c  = 0;    /* degC      */
  float rh_pct  = 0;    /* %RH       */
  float pres_hpa = 0;   /* hPa       */
  bool  ok      = false;
};

bool bme280_begin(int32_t i2c_addr = 0x76);
bool bme280_read(Bme280Data &out);

#endif /* SENSORS_BME280_H */
