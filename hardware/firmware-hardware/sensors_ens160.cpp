/* ============================================================
   ENS160 implementation.
   Library: SparkFun_ENS160 (SparkFun Indoor Air Quality Sensor).
   Readings come from the library API; the DATA_STAT register
   (validity flag) is read directly because library versions
   expose status inconsistently — see TODO-VERIFY below.
   ============================================================ */
#include <Wire.h>
#include <SparkFun_ENS160.h>
#include "sensors_ens160.h"

static SparkFun_ENS160 ens;
static uint8_t ensAddr = 0x53;

/* DATA_STAT register — ENS160 datasheet register map.
 * Bits 2:3 = VALIDITY_FLAG (0 normal / 1 warm-up / 2 start-up / 3 invalid). */
#define ENS160_REG_DATA_STAT   0x20   /* TODO-VERIFY(datasheet) on arrival */

bool ens160_begin(uint8_t i2c_addr) {
  ensAddr = i2c_addr;
  /* SparkFun_ENS160::begin(uint8_t address) defaults to 0x53. */
  if (!ens.begin(i2c_addr)) return false;
  /* Operating mode STANDARD (raw mode value 0x02, datasheet-registered).
   * TODO-VERIFY(datasheet/library): current SparkFun library names the
   * enum SFE_ENS160_STANDARD; older revisions used ENS160_STANDARD.
   * If the compiler rejects this name, swap to the other spelling —
   * do not invent a numeric mode here. */
  ens.setOperatingMode(SFE_ENS160_STANDARD);   /* STANDARD: full AQ, 29 mA avg */
  delay(20);
  return true;
}

bool ens160_read(Ens160Data &out) {
  out.ok = false;

  /* Validity flag: direct I2C read of DATA_STAT (0x20), mask bits 2:3. */
  Wire.beginTransmission(ensAddr);
  Wire.write(ENS160_REG_DATA_STAT);
  if (Wire.endTransmission(false) == 0 && Wire.requestFrom((int)ensAddr, 1) == 1) {
    uint8_t stat = (uint8_t)Wire.read();
    out.validity_flag = (stat >> 2) & 0x03;
  }

  /* Field mapping against the data dictionary:
   * voc_idx <- getTVOC()   (library returns TVOC in ppb; used as the
   *                         qualitative VOC signal, index-style)
   * nox_idx <- getAQI()    (library returns the AQI-UBA composite index,
   *                         1..500 — used as the NOx slot)
   * NOTE: the ENS160 datasheet exposes AQI-UBA, not a dedicated NOx
   * index register (NOx index is an ENS16x-generation feature).
   * TODO-VERIFY(datasheet): confirm whether this module's firmware
   * reports NOx on the AQI register before publishing nox_idx. */
  out.voc_idx  = (float)ens.getTVOC();
  out.nox_idx  = (float)ens.getAQI();
  out.eco2_idx = (float)ens.getECO2();    /* ppm proxy */
  out.ok = true;
  return true;
}
