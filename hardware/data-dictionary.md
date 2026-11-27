# Final Data List — What Data This Thesis Will Work With

**The frozen data contract.** Every thesis chapter, experiment, figure, and analysis script consumes exactly these fields. Cadence: **60 s per record per node**, two nodes (A: upgraded, B: GSM). ~2,880 records/day; ~260k records over 90 days — comfortably SQLite/CSV scale.

## 1. Per-record fields (node → SD first, then server)

| Field | Unit/Type | Source | Why it exists (chapter that eats it) |
|---|---|---|---|
| `ts_utc` | ISO8601 | DS3231 RTC | Outage-proof timestamping (Ch.3/6) |
| `node_id` | str A/B | config | Multi-node joins |
| `fw_version`, `schema_version`, `sensor_fw` | str | firmware | Plantower's silent 2021/22 revisions changed bins (Ch.3 caveat, reports/01 §A) |
| `pm1_0_cf1, pm2_5_cf1, pm10_cf1` | µg/m³ | PMS5003 | Standard-particle factory calibration fields (Ch.4) |
| `pm1_0_atm, pm2_5_atm, pm10_atm` | µg/m³ | PMS5003 | Ambient-environment fields — primary PM channels (Ch.4) |
| `n03, n05, n10, n25, n50, n100` | counts/0.1 L | PMS5003 raw bins | **Novelty #1**: size-resolved metrics (Ch.5, reports/03) |
| `coarse_frac` | µg/m³ | derived: pm10−pm2.5 | Road-dust fingerprint (Ch.5/7) |
| `pm1_pm25_ratio` | – | derived | Combustion/kiln fingerprint (Ch.5/7) |
| `sps_pm1_0, sps_pm2_5, sps_pm4, sps_pm10` | µg/m³ | SPS30 | **Novelty #2**: PM4 first for BD (Ch.5) |
| `sps_nc0_5, sps_nc1_0, sps_nc2_5, sps_nc4_0, sps_nc10` | #/cm³ | SPS30 | Number concentration vs PMS bins benchmark (Ch.5) |
| `sps_typical_size` | µm | SPS30 | Regime shifts (Ch.5) |
| `pm_a_vs_sps_delta` | µg/m³ | derived | Cross-principle QC flag (Ch.4/6) |
| `voc_index, nox_index` | index | ENS160 | Event co-detection — **qualitative only** (Ch.5/7) |
| `eco2_idx` | ppm proxy | ENS160 | Index only — never "measured CO₂" (Ch.3 caveat) |
| `ens160_validity_flag` | 0–3 | ENS160 | Discard warm-up/start-up data (Ch.3/6) |
| `temp_c, rh_pct, pres_hpa` | °C/%/hPa | BME280 | Hygroscopic correction features (Ch.4) |
| `sht_temp_c, sht_rh_pct` | °C/%RH | SHT41 (A only) | Higher-grade RH for correction chapter (Ch.4) |
| `v5_supply_mv` | mV | ADC1 divider | **Novelty #3**: power telemetry (Ch.6, reports/04) |
| `power_state` | enum mains/battery/brownout | derived by firmware | Reliability conditioning (Ch.6) |
| `wifi_rssi_dbm` | dBm | ESP32 | Network-state conditioning (Ch.6) |
| `net_state` | enum up/down/gsm | firmware | E3 contrast (Ch.6) |
| `buffer_depth` | int | store-and-forward | Outage impact quantification (Ch.6) |
| `reset_reason` | enum | esp_reset_reason() | Brownout attribution (Ch.6) |
| `boot_count`, `uptime_s` | int | firmware | Stability metrics (Ch.6) |

## 2. External joined datasets

| Dataset | Fields used | Join key | Source |
|---|---|---|---|
| **DoE CAMS hourly** | pm25_ref, pm10_ref, so2, no2, co, o3, temp_ref, rh_ref | hourly ts + nearest-station | Mendeley `hwmzyh5w4w` (2012–2025) + live AQICN |
| **PGCB grid/load-shedding hourly** | shed_flag, shortfall_mw | hourly ts | Mendeley `vpk8spw2mm` (2015–2026) |
| **Open-Meteo** | wind_speed, wind_dir, temp, rh, precip, pressure | hourly ts | API, free |
| Derived AQI | BD DoE AQI from PM2.5/PM10 | computed | Bangladesh BAAQS breakpoints |

## 3. Derived feature set (analysis layer)

- Lags: 1/2/3/24/48 h · Rolling means: 6 h/24 h · hour-of-day, day-of-week, season flag (dry/monsoon) — feeds O4 forecasting (proposal RQ4)
- Hygroscopic features: rh_pct, abs humidity, delta-T(dewpoint) — feeds O2 calibration
- Reliability features: power_state dummies, outage-duration-so-far, hours-since-last-reboot — feeds O3
- QC rules: checksum failures dropped; `ens160_validity_flag` ∈ {1,2} rows dropped; v5 < 4.5 V rows skipped by firmware and flagged; |pm_a_vs_sps_delta| > threshold → QC flag column.

## 4. Experiment ↔ data mapping

| EXP | Consumes |
|---|---|
| EXP-1 bench stress test | two PMS5003 streams + v5 telemetry (bench CSVs) |
| EXP-2 calibration | Unit A vs CAMS hourly during co-location |
| EXP-3 field reliability | v5/power_state/net_state/buffer_depth/reboot log |
| EXP-4 grid pairing | EXP-3 log + PGCB hourly |
| EXP-5 forecasting | calibrated series + Open-Meteo features |
| EXP-6 dashboard uptime | server-side uptime/latency log |
