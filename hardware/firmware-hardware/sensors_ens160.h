/* ============================================================
   ENS160 driver — library choice: SparkFun_ENS160
   (SparkFun "Indoor Air Quality Sensor" Arduino library).
   I2C address 0x53 per schematic-and-wiring.md bus map.
   Exposes voc_index (TVOC), nox_index (AQI-NOx), eco2, validity flag.
   Validity flag semantics (ENS160 datasheet, DATA_STAT bits 2:3):
     0 = normal operation        -> USE
     1 = warm-up phase           -> DISCARD
     2 = initial start-up phase  -> DISCARD
     3 = invalid output          -> DISCARD
   Gating: records only usable when flag == 0.
   ============================================================ */
#ifndef SENSORS_ENS160_H
#define SENSORS_ENS160_H

#include <Arduino.h>

struct Ens160Data {
  float voc_idx  = 0;    /* TVOC index    */
  float nox_idx  = 0;    /* NOx index     */
  float eco2_idx = 0;    /* eCO2 ppm proxy — index only, never "measured CO2" */
  uint8_t validity_flag = 3;  /* 0..3, init invalid until first read */
  bool  ok       = false;
};

bool ens160_begin(uint8_t i2c_addr = 0x53);
bool ens160_read(Ens160Data &out);
inline bool ens160_flagValid(const Ens160Data &d) { return d.validity_flag == 0; }

#endif /* SENSORS_ENS160_H */
