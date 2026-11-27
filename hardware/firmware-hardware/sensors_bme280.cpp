/* ============================================================
   BME280 implementation — Adafruit BME280 (uses Adafruit
   Unified Sensor underneath). Forced-mode sample per read.
   ============================================================ */
#include <Wire.h>
#include <Adafruit_BME280.h>
#include "sensors_bme280.h"

static Adafruit_BME280 bme;   /* I2C mode */

bool bme280_begin(int32_t i2c_addr) {
  if (!bme.begin(i2c_addr)) return false;
  /* forced mode: sensor sleeps until each takeForcedMeasurement() */
  bme.setSampling(Adafruit_BME280::MODE_FORCED,
                  Adafruit_BME280::SAMPLING_X1,   /* temperature */
                  Adafruit_BME280::SAMPLING_X1,   /* pressure    */
                  Adafruit_BME280::SAMPLING_X1,   /* humidity    */
                  Adafruit_BME280::FILTER_OFF,
                  Adafruit_BME280::STANDBY_MS_1000);
  return true;
}

bool bme280_read(Bme280Data &out) {
  out.ok = false;
  /* Trigger a one-shot conversion, then read.
   * takeForcedMeasurement() exists in every Adafruit lib release;
   * newer releases also expose takeNewMeasurements(). */
  if (!bme.takeForcedMeasurement()) return false;
  out.temp_c   = bme.readTemperature();
  out.rh_pct   = bme.readHumidity();
  out.pres_hpa = bme.readPressure() / 100.0f;   /* Pa -> hPa */
  /* NaN guard: lib returns NaN if conversion not ready */
  if (isnan(out.temp_c) || isnan(out.rh_pct) || isnan(out.pres_hpa)) return false;
  out.ok = true;
  return true;
}
