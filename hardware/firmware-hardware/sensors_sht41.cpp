/* ============================================================
   SHT41 implementation — Adafruit SHT4x library.
   High precision (SHT4X_HIGH_PRECISION), no heater.
   ============================================================ */
#include <Wire.h>
#include <Adafruit_SHT4x.h>
#include "sensors_sht41.h"

static Adafruit_SHT4x sht4 = Adafruit_SHT4x();

bool sht41_begin(uint8_t i2c_addr) {
  /* Adafruit SHT4x exposes begin(TwoWire*) and begin(addr, TwoWire*)
   * overloads — begin(&Wire) is the safe call for the fixed 0x44
   * module. If a variant sits at 0x45, switch to the 2-arg form. */
  (void)i2c_addr;
  if (!sht4.begin(&Wire)) return false;
  sht4.setPrecision(SHT4X_HIGH_PRECISION);
  sht4.setHeater(SHT4X_NO_HEATER);
  return true;
}

bool sht41_read(Sht41Data &out) {
  out.ok = false;
  sensors_event_t hum, temp;
  sht4.getEvent(&hum, &temp);
  out.temp_c = temp.temperature;
  out.rh_pct = hum.relative_humidity;
  if (isnan(out.temp_c) || isnan(out.rh_pct)) return false;
  out.ok = true;
  return true;
}
