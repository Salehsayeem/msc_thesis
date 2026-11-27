/* ============================================================
   Time sync — NTP (SNTP via lwIP configTime) -> system clock,
   with DS3231 RTC cross-check and drift logging to SD + serial.
   ============================================================ */
#ifndef TIME_SYNC_H
#define TIME_SYNC_H

#include <Arduino.h>
#include <RTClib.h>

/* Call once WiFi is up: configure SNTP, then sync system -> RTC. */
bool time_sync_start(RTC_DS3231 &rtc, const char *tz_spec);

/* True once SNTP has set the system clock (epoch > 2020-01-01). */
bool time_is_synced(void);

/* Drift check: RTC vs NTP-synced system clock.
 * Appends "<iso_ntp>,<drift_s>" to /rtc_drift.csv on SD and prints
 * to serial. Call at least once per WiFi session. Returns drift (s). */
long time_sync_rtc_drift_check(RTC_DS3231 &rtc, bool sd_ok);

/* ISO8601 UTC string from the RTC (the per-record timestamp source). */
void rtc_iso_utc(RTC_DS3231 &rtc, char *out, size_t n);

#endif /* TIME_SYNC_H */
