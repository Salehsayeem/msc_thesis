/* ============================================================
   Time sync implementation.
   SNTP runs on lwIP (configTime); the system clock becomes the
   NTP truth. DS3231 keeps time through power loss; every WiFi
   session we (a) push NTP time into the RTC if it drifted past
   the threshold, (b) log the measured drift for Ch.3/6 QC.
   ============================================================ */
#include <WiFi.h>
#include <time.h>
#include <SD.h>
#include "time_sync.h"

#define NTP_SERVER_1  "pool.ntp.org"
#define NTP_SERVER_2  "time.nist.gov"
#define RTC_DRIFT_LOG "/rtc_drift.csv"
#define RTC_DRIFT_ADJUST_S   2     /* re-program RTC beyond this skew */
#define RTC_ACCEPT_EPOCH     1577836800UL  /* 2020-01-01 sanity floor */

static bool s_ntp_ready = false;

bool time_sync_start(RTC_DS3231 &rtc, const char *tz_spec) {
  configTime(0, 0, NTP_SERVER_1, NTP_SERVER_2);
  setenv("TZ", tz_spec, 1);   /* "UTC0" -> timestamps stay UTC */
  tzset();

  struct tm tmv;
  bool have_ntp = false;
  /* SNTP usually answers within a few seconds; cap the wait */
  for (int i = 0; i < 30 && !have_ntp; i++) {
    delay(500);
    if (getLocalTime(&tmv, 100)) have_ntp = true;
  }
  s_ntp_ready = have_ntp;

  if (have_ntp) {
    time_t now = time(nullptr);
    if ((uint32_t)now > RTC_ACCEPT_EPOCH) {
      DateTime ntp((uint32_t)now);
      DateTime rtcNow = rtc.now();
      long drift = (long)(ntp.unixtime() - rtcNow.unixtime());
      if (labs(drift) >= RTC_DRIFT_ADJUST_S) {
        rtc.adjust(ntp);   /* program DS3231 from NTP */
        Serial.printf("[time] RTC re-programmed from NTP, drift=%ld s\n", drift);
      }
    }
  }
  return have_ntp;
}

bool time_is_synced(void) {
  return s_ntp_ready && (uint32_t)time(nullptr) > RTC_ACCEPT_EPOCH;
}

long time_sync_rtc_drift_check(RTC_DS3231 &rtc, bool sd_ok) {
  DateTime rtcNow = rtc.now();
  long drift = 0;
  char iso[32];
  if (time_is_synced()) {
    DateTime ntp((uint32_t)time(nullptr));
    drift = (long)(ntp.unixtime() - rtcNow.unixtime());
    snprintf(iso, sizeof(iso), "%04d-%02d-%02dT%02d:%02d:%02dZ",
             ntp.year(), ntp.month(), ntp.day(),
             ntp.hour(), ntp.minute(), ntp.second());
    Serial.printf("[time] NTP-vs-RTC drift = %ld s at %s\n", drift, iso);
    if (sd_ok) {
      File f = SD.open(RTC_DRIFT_LOG, FILE_APPEND);
      if (f) { f.printf("%s,%ld\n", iso, drift); f.flush(); f.close(); }
    }
  } else {
    snprintf(iso, sizeof(iso), "%04d-%02d-%02dT%02d:%02d:%02dZ",
             rtcNow.year(), rtcNow.month(), rtcNow.day(),
             rtcNow.hour(), rtcNow.minute(), rtcNow.second());
    Serial.println("[time] NTP not synced; drift check skipped");
  }
  return drift;
}

void rtc_iso_utc(RTC_DS3231 &rtc, char *out, size_t n) {
  DateTime now = rtc.now();
  snprintf(out, n, "%04d-%02d-%02dT%02d:%02d:%02dZ",
           now.year(), now.month(), now.day(),
           now.hour(), now.minute(), now.second());
}
