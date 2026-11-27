/* ============================================================
   AQ Node firmware — simulation build (Wokwi)
   Set SIM_MODE 0 for the real hardware build.
   Schema follows D:\research\hardware\data-dictionary.md
   CSV header matches the buildRecord() format below exactly.
   ============================================================ */
#define SIM_MODE 1

#include <Wire.h>
#include <SD.h>
#include <SPI.h>
#include <math.h>
#include "RTClib.h"
#if SIM_MODE
RTC_DS1307 rtc;          /* Wokwi has DS1307; hardware uses DS3231 (same 0x68 time registers) */
#else
RTC_DS3231 rtc;
#endif

/* ---------------- config ---------------- */
#define PMS_BAUD        9600      /* UART2 */
#define SPS_BAUD        115200    /* UART1, hardware only */
#define PIN_PMS_RX      16        /* ESP32 RX2 <- PMS TX */
#define PIN_PMS_TX      17        /* ESP32 TX2 -> PMS RX */
#define PIN_PMS_SET     27        /* HIGH=run LOW=sleep */
#define PIN_SPS_RX      32
#define PIN_SPS_TX      33
#define PIN_VDIV        34        /* ADC1 ONLY (ADC2 unusable under WiFi) */
#define PIN_SD_CS       5
#define VDIV_RATIO      4.0303f   /* (100k+33k)/33k */
#define V5_SKIP_MV      4500
#define LOG_PERIOD_MS   10000     /* 10 s in sim; 60000 on hardware */
#define NODE_ID         "A"

/* ---------------- PMS5003 parser ---------------- */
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

/* ---------------- helpers ---------------- */
static float simSine(float base, float amp, float period_s, float phase = 0) {
  return base + amp * sinf(2 * M_PI * (millis() / 1000.0f + phase) / period_s);
}

static uint16_t v5_mv = 0;
static uint32_t bootCount = 0;
static uint8_t lastReset = 0;   /* TODO hardware: esp_reset_reason() */
static File logFile;

static void buildRecord(char *out, size_t n, bool ok) {
  float temp_c = SIM_MODE ? simSine(28, 4, 86400) : 0;      /* TODO hardware: BME280 driver */
  float rh     = SIM_MODE ? simSine(70, 12, 86400, 20000) : 0;
  float pres   = SIM_MODE ? 1008.0f : 0;
  float voc    = SIM_MODE ? simSine(120, 60, 3600) : 0;     /* TODO hardware: ENS160 + validity flag */
  float nox    = SIM_MODE ? simSine(15, 10, 3600, 600) : 0;
  float sps25  = SIM_MODE ? pms.pm25a * 0.92f + (rand() % 5) : 0;  /* TODO hardware: SPS30 UART1 */
  float pm4    = SIM_MODE ? sps25 * 0.97f : 0;
  float nc1    = SIM_MODE ? pms.n10 * 0.8f : 0;
  float tsize  = SIM_MODE ? 0.9f + (rand() % 30) / 100.0f : 0;

  const char *pstate = v5_mv < 4500 ? "brownout" : "mains";
  char ts[32] = "SIM";
#if SIM_MODE
  DateTime now = rtc.now();
  snprintf(ts, sizeof(ts), "%04d-%02d-%02dT%02d:%02d:%02dZ",
           now.year(), now.month(), now.day(), now.hour(), now.minute(), now.second());
#endif
  float coarse = (float)(pms.pm10a - pms.pm25a);
  float ratio  = (float)pms.pm1a / (float)(pms.pm25a ? pms.pm25a : 1);

  snprintf(out, n,
    "%s,%s,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%.1f,%.3f,%.1f,%.1f,%.1f,%.3f,%.1f,%.1f,%.1f,%.1f,%.1f,%u,%s,%d,%s,%lu,%u,%lu,%d",
    ts, NODE_ID,
    pms.pm1a, pms.pm25a, pms.pm10a, pms.pm1c, pms.pm25c, pms.pm10c,
    pms.n03, pms.n05, pms.n10, pms.n25, pms.n50, pms.n100,
    coarse, ratio, sps25, pm4, nc1, tsize, voc, nox,
    temp_c, rh, pres, v5_mv, pstate, -60 /* TODO hardware: WiFi.RSSI() */,
    "up", (unsigned long)bootCount, lastReset,
    millis() / 1000, ok ? 1 : 0);
}

/* ---------------- setup / loop ---------------- */
static const char *CSV_HEADER =
  "ts_utc,node_id,pm1,pm25,pm10,pm1_cf1,pm25_cf1,pm10_cf1,n03,n05,n10,n25,n50,n100,"
  "coarse_frac,pm1_pm25,sps_pm25,sps_pm4,sps_nc1,sps_tsize,voc_idx,nox_idx,"
  "temp_c,rh_pct,pres_hpa,v5_mv,power_state,wifi_rssi,net_state,boot_count,reset_reason,uptime_s,frame_ok";

void setup() {
  Serial.begin(115200);
  Serial2.begin(PMS_BAUD, SERIAL_8N1, PIN_PMS_RX, PIN_PMS_TX);
#if !SIM_MODE
  Serial1.begin(SPS_BAUD, SERIAL_8N1, PIN_SPS_RX, PIN_SPS_TX);
#endif
  pinMode(PIN_PMS_SET, OUTPUT);
  digitalWrite(PIN_PMS_SET, HIGH);                  /* run mode */
  analogSetPinAttenuation(PIN_VDIV, ADC_11db);

  if (!rtc.begin()) Serial.println("RTC FAIL");
#if !SIM_MODE
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); /* TODO: NTP sync on first WiFi */
#endif

  if (!SD.begin(PIN_SD_CS)) {
    Serial.println("SD FAIL");
  } else if (!SD.exists("/aq_log.csv")) {
    logFile = SD.open("/aq_log.csv", FILE_WRITE);
    logFile.println(CSV_HEADER);
    logFile.close();
  }
}

void loop() {
  bool ok = pmsPoll(3000);
  v5_mv = (uint16_t)(analogReadMilliVolts(PIN_VDIV) * VDIV_RATIO);   /* telemetry + interlock */
  bootCount++;

  static uint32_t lastLog = 0;
  if (ok && v5_mv >= V5_SKIP_MV && millis() - lastLog >= LOG_PERIOD_MS) {
    char line[400];
    buildRecord(line, sizeof(line), ok);
    Serial.println(line);
    logFile = SD.open("/aq_log.csv", FILE_APPEND);
    if (logFile) { logFile.println(line); logFile.close(); }
    lastLog = millis();
  }
  delay(200);
}
