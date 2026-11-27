# MSc Thesis Proposal (v2 — post deep-research integration, 2026-11-14)

## Title
**English:** Low-Cost IoT-Based, Size-Resolved Air Quality Monitoring with Power/Network-Aware Reliability, ML Calibration, and 48-Hour AQI Forecasting for Dhaka
**Bangla:** ঢাকার জন্য লো-কস্ট IoT ভিত্তিক, সাইজ-রেজলভড বায়ু মান পর্যবেক্ষণ, পাওয়ার/নেটওয়ার্ক-সচেতন রিলায়েবিলিটি, সেন্সর ক্যালিব্রেশন ও ৪৮-ঘণ্টার AQI পূর্বাভাস

*Version note: v2 integrates the 2026-11-13 deep-research round (6 reports in `reports/`, raw evidence in `research-notes/`). v1 preserved as `thesis-air-quality-proposal-v1-backup.md`. Key changes: particle set finalized (raw size bins + SPS30), power/network elevated from "risk row" to a named contribution with 3 experiments, novelty statements made verifiable, do-not-claim list added, BOM verified against Dhaka shop stock.*

---

## 1. Problem Statement

Dhaka is among the world's most polluted megacities — PM2.5 exceeded 65 µg/m³ (BAAQS daily limit) on 144+ days/year, ~13× the WHO guideline (CREA 2025: 102,456 attributable deaths/yr nationally; worst day AQI 622, Jan 2025). The US Embassy monitor — the city's most trusted independent source — went silent in March 2025 when the program was defunded (last data 2025-03-04). DoE's reference network has only 3 CAMS stations in Dhaka, no bulk API, and large data gaps. Low-cost sensors are the only affordable path to hyperlocal coverage, but three open problems block them:

1. **(Measurement gap)** No calibration model exists for the sub-$40 sensor class (PMS5003) in Dhaka's >200 µg/m³, high-RH, brick-kiln/dust aerosol regime — only premium PurpleAir units have been locally validated (Hossain et al. 2025).
2. **(Reliability gap — supervisor's directive, verified with one boundary)** Dhaka's grid load-shedding and correlated WiFi outages corrupt both data completeness AND the sensor readings themselves (undervoltage silently stalls the PMS5003 fan; ENS160 burn-in resets after power cuts). The only controlled prior study (Sitzia et al., IEEE I2MTC 2024) covers *slow, large-magnitude* undervoltage of *PM* sensors in the *lab* — ripple, fast sags/brownouts, gas sensors (ENS160), a voltage-aware bad-data method, and field validation remain unquantified.
3. **(Prediction gap)** No public hyperlocal 24–48 h AQI forecast tool exists for Dhaka; published Dhaka forecasters train on gap-ridden reference data and none test robustness to outage-shaped missingness.

---

## 2. Research Objectives (SMART)

| # | Objective | Measurable target |
|---|---|---|
| O1 | Build a size-resolved, power/network-aware low-cost monitor | ESP32 node logging PM mass + raw size bins + PM4/PNC + TVOC/NOx index + supply-voltage telemetry; ≥90% data completeness across deployment despite outages (local SD+RTC buffering) |
| O2 | ML calibration in Dhaka's regime | Calibrated vs reference: R² ≥ 0.80, MAE ≤ 10 µg/m³, RH-stratified error reported; PMS5003 cross-validated against SPS30 (evaluation-grade) |
| O3 | Reliability characterization (E1–E3) | First quantification of reading variance & completeness vs power-source/network state on an ESP32 AQ node; completeness paired with PGCB hourly load-shedding data |
| O4 | 24/48-h AQI forecast from own sensor data | ≥15% RMSE improvement over persistence at 24 h; degradation curve to 48 h; robustness tested under simulated outage-shaped gaps |
| O5 | Public Bangla dashboard | Live readings + forecast + health advice, daily auto-refresh |

**Research Questions**
- RQ1: How much does adding temperature/RH features (hygroscopic correction) reduce low-cost PM error in Dhaka's climate, and does the SPS30's built-in compensation close the remaining gap?
- RQ2: Do PMS5003 raw-bin-derived size metrics (coarse/fine fraction, PM1/PM2.5 ratio) distinguish Dhaka's source regimes (brick-kiln season, road dust, combustion events) at hourly resolution?
- RQ3: How do supply-voltage state and outage patterns affect reading values and completeness — and can voltage telemetry + interlocks make low-cost readings trustworthy in load-shedding conditions?
- RQ4: Which model family (tree-based vs LSTM) forecasts best, and how does performance degrade under outage-shaped missingness vs random missingness?

---

## 3. Novelty Statements (verified against literature, 2026-11-13)

1. **First size-resolved low-cost measurements in Bangladesh** — raw-bin-derived particle-number metrics, coarse/fine fraction, and PM1/PM2.5 ratios from PMS5003, continuously logged across dry/wet seasons. *(Verified gap: no BD low-cost bin study exists; only reference-grade APS data from 2006.)*
2. **First PM4 + particle-number-concentration report for ambient air in Bangladesh** (Sensirion SPS30, MCERTS-certified), cross-benchmarked against co-located PMS5003 and DoE CAMS PM2.5. *(Verified gap: PM4/PNC never reported for BD ambient.)*
3. **First grid-representative, voltage-aware reliability characterization** — supply voltage + network state logged with every reading; bench stress test (E1) quantifying value drift under ripple, fast sags/brownout transients, and battery-source dynamics for PM **and gas** sensors, plus a voltage-aware data-quality flag validated in the field; completeness paired with national load-shedding data (E3). *(Resolved boundary, 2026-11-16: the only prior controlled study — Sitzia et al., IEEE I2MTC 2024, 10.1109/i2mtc60896.2024.10560531 — covers slow, large-magnitude undervoltage of PM sensors in the lab only. We cite it as the sole prior work and differentiate on disturbance class, sensor class, method, and field validation. Full text: reports/07.)*

### Claims explicitly NOT made (protected by literature verification)
- "First PM2.5 monitoring/calibration in Dhaka" — Hossain et al. 2025 (ACS ES&T Air, PurpleAir vs BAM-1020) exists.
- "First indoor PM2.5 in Dhaka" — 17-home (2025) and 43-home (2024) studies exist.
- "First low-cost gas sensing in Dhaka" — CUPI-G 2025 validated CO/NO/NO2/O3 locally; CAMS measures SO2/NOx/CO/O3.
- "Novel AQI forecasting for Dhaka" per se — LSTM/SARIMA/24-DL-model papers exist; our novelty is own-sensor training + outage-gap robustness.
- UFP (<0.1 µm) and black carbon — excluded: CPC/aethalometer hardware costs $3–8k and both were already surveyed in Dhaka (Saha et al. 2024; prior BC studies).
- eCO₂ reported as measured CO₂ — ENS160's eCO2 is an algorithmic proxy; framed as index only.

---

## 4. Literature Gap Summary (verified, brief)

| Prior work | What it did | Gap left |
|---|---|---|
| Hossain et al. 2025, ACS ES&T Air | 10 PurpleAir PA-II-SD vs BAM-1020 in Dhaka, dry+wet seasons | Premium hardware only; PM only; no power/outage analysis; sub-$40 class untested in Dhaka's regime |
| Barkjohn et al. 2021 (EPA correction) + kappa-Köhler studies 2024 | RH-dependent corrections, US/EU aerosol | Dhaka's dust/brick-kiln aerosol outside validated regimes |
| deSouza et al. (arXiv:2210.14759) / McCarron 2026 / AirQo 2025 | Power/WiFi loss → data availability %; solar power budgets | Availability only; no Dhaka/grid-pairing |
| AirQo (HardwareX 2023) | Low-resource node design, GSM/WiFi, solar | No accuracy-vs-power-quality analysis; Africa context |
| CUPI-G 2025 (Dhaka) | Low-cost multi-gas validation | Gases covered → our gas work stays qualitative indices only |
| Dhaka forecasting papers (2021–2025: LSTM/SARIMA/BiLSTM+XGBoost, 24 DL models) | Model comparisons on CAMS/embassy data | Nobody trains on own LCS data; nobody tests outage-shaped gaps |
| Sitzia et al., IEEE I2MTC 2024 (10.1109/i2mtc60896.2024.10560531) | Lab tests: PM sensors (HPMA115S0, PMS5003, SDS011 ×2 each) under slow ramps 5→2 V and 5↔4 V sawtooth/sinusoid — manufacturer-dependent biases; overestimation below ~3.5 V | **Full text obtained** (reports/07): slow disturbances only, PM only, lab only, no compensation method → contribution #3 differentiates on ripple/brownouts, gas sensors, voltage-aware QC flag, field validation |
| US Embassy shutdown + CREA 2025 | Documented the data hole and health burden | No LCS-replacement feasibility demonstration — our framing |
| PGCB hourly grid data 2015–2026 (Mendeley, free) | Quantifies national load-shedding | Never paired with AQ-network completeness — we do (E3) |

*(Full per-paper extraction: `reports/01`, `reports/02`; raw evidence with URLs: `research-notes/`.)*

---

## 5. Methodology

### 5.1 Hardware (verified in stock in Dhaka, 2026-11-13)

**Unit A — basic field node (~৳6,000–7,200):** ESP32 DevKit V1 (৳650) · PMS5003 (৳2,790) · BME280 (৳421) · ENS160+AHT21 (৳990) · DS3231 RTC (৳360) · microSD module + 16 GB card (৳490) · TP4056 + 18650 (৳312) · LM2596 buck (৳90) · enclosure/wiring (~৳400).

**Unit B — upgraded evaluation node (~৳13,500–15,000):** Unit A + **Sensirion SPS30 (৳3,750 — MCERTS-certified, gives PM4 + number concentration + typical size)** + SHT41 high-accuracy RH (৳954) + TTGO T-Call ESP32+SIM800L (৳2,550 — GSM fallback; 2G blanket coverage, sunset Dec 2029 = safe through thesis).

**Power/network integrity design (the supervisor's directive, in hardware):**
- PMS5003 fan on dedicated 5 V rail from buck (never from ESP32 3.3 V pin); 470–1000 µF bulk capacitor on sensor rail; star ground.
- Supply-voltage telemetry: resistor divider → **ADC1** (ADC2 unusable during WiFi); every record carries `v5_supply_mv`; readings flagged <4.6 V, skipped <4.5 V (fan-stall guard).
- DS3231 timestamps (±2 ppm) survive outages; SD store-and-forward (write-first, backfill on reconnect, unique message IDs); MQTT QoS 1 / Clean Session 0; `reset_reason` logged to attribute brownout resets.
- ENS160: validity-flag gating (discard warm-up/initial-start-up data; no power cuts in first 24 h of operation).
- PMS5003 duty-cycled via SET pin (≥120 s interval, 30 s wake-before-sample) for laser/fan life.

**Data schema (every record):** `ts, pm10, pm25, pm1, n03, n05, n10, n25, n50, n100, coarse_frac, pm1_pm25_ratio, [pm4, pnc, typ_size], voc_index, nox_index, eco2_idx, temp_c, rh_pct, pres_hpa, v5_supply_mv, wifi_rssi, power_state, net_state, uptime_s, reset_reason, sensor_fw, ens160_flag` — sensor firmware version logged (Plantower's silent 2021/2022 revisions changed bin behavior — J. Aerosol Sci. 2023).

### 5.2 Phase 0 (Weeks 1–2) — Bench power stress test (E1) *new*
Two identical PMS5003s breathing the same air: one on a clean rail, one on a programmable stressed rail (4.5–5.5 V fast ramps, ripple injection, brownout dips). Output: value-drift curves vs voltage state for PMS5003 (+ ENS160 baseline drift after first-24h power cuts). **Protocol now includes (2026-11-16 update):** (a) replication of Sitzia et al. 2024's slow-ramp case as a comparability baseline; (b) the axes they did not cover — switching-regulator ripple, fast sag/brownout transients (ms–s), battery/solar source dynamics; (c) ENS160 (MOX gas) under the same disturbances — no prior study covers gas sensors; (d) derivation of the voltage-aware data-quality flag that EXP-3 then validates in the field.

### 5.3 Phase 1 (Weeks 3–5) — Co-location & calibration
- Unit B co-located near a reference source (DoE CAMS area / IQAir-AQICN public station) 2–3 weeks; DoE permission requested **week 1** (2–6 week lead time; fallback: CAMS_Agargaon live feed / campus station).
- Reference data: CAMS hourly dataset (Mendeley, 2012–2025) + AQICN/OpenAQ/IQAir cross-check.
- Model ladder: OLS → polynomial → Random Forest → XGBoost (features: raw PM cf1/atm, size-bin features, temp, RH, time-of-day); **RH-stratified error analysis** (≥70% RH segment) — the literature's known weak point.
- Dual-sensor chapter: PMS5003 vs SPS30 vs reference (AQ-SPEC-style comparison, first for Bangladesh); Barkjohn 2021 equation tested as transfer baseline.

### 5.4 Phase 2 (Weeks 5–8) — Reliability analysis (E2) + forecasting (O4)
- **E2 (field):** reading variance and completeness conditioned on `power_state`/`net_state`; **E3:** join with PGCB hourly load-shedding (2015–2026, Mendeley) — first Bangladesh grid-vs-AQ-completeness pairing.
- Forecasting on calibrated own-sensor series + Open-Meteo weather features (lags 1/2/3/24/48, rolling means, hour-of-day, season flag); persistence → SARIMA → LightGBM/XGBoost → LSTM (PyTorch); walk-forward validation, 24 h & 48 h horizons; **outage-shaped-gap stress test** (mask hours matching real outage patterns vs random masking — RQ4, unpublished anywhere).

### 5.5 Phase 3 (Weeks 8–10) — Dashboard & deployment
- Streamlit (fast) or ASP.NET Core API + minimal front; Bangla UI with AQI color codes + health advice; GitHub Actions daily refresh; system metrics: uptime, end-to-end latency.

---

## 6. Data Sources

| Source | Provides | Cost |
|---|---|---|
| Own ESP32 units (×2) | Hourly size-resolved PM + indices + power/network telemetry | ~৳12–15k hardware total |
| DoE CAMS (case.doe.gov.bd; Mendeley hwmzyh5w4w) | Reference PM2.5/PM10/SO2/CO/NOx/O3 hourly 2012–2025 | Free |
| AQICN / OpenAQ v3 / IQAir Dhaka | Cross-checked reference + history (embassy feed dead since 2025-03-04) | Free |
| **PGCB hourly grid/load-shedding (Mendeley vpk8spw2mm)** | National grid instability 2015–2026 for E3 pairing | Free |
| Open-Meteo / NASA POWER | Weather features + satellite auxiliaries | Free |

---

## 7. Evaluation Plan

- **Calibration:** R² ≥ 0.80 calibrated-vs-reference; holdout MAE ≤ 10 µg/m³; RH-stratified bias reported.
- **Reliability:** completeness % vs outage hours; value-variance (clean vs stressed rail) with confidence intervals; interlock false-skip rate.
- **Forecast:** 24 h RMSE ≥15% better than persistence; 48 h degradation curve; outage-gap vs random-gap performance delta.
- **System:** dashboard uptime; end-to-end latency; SD-buffer backfill success rate.
- **Seasonal robustness:** winter (high PM) vs monsoon (high RH) segments reported separately; season-coverage limitation stated honestly (90-day window).

---

## 8. Risks & Mitigation

| Risk | Likelihood | Mitigation |
|---|---|---|
| DoE co-location permission delay (2–6 wks) | Medium | Apply week 1; fallback CAMS_Agargaon feed / campus station; Unit A deploys at home regardless |
| Sensor saturation >500 µg/m³ | Low | Flag extreme days; document saturation range (SPS30 rated to 1000 µg/m³) |
| Sensor drift/failure | Medium | Dual PM principles (PMS5003+SPS30) cross-check; inter-unit agreement run before deployment |
| Power/network outages corrupt data | High (by design) | Now a *contribution*, not just a risk: telemetry + interlocks + store-and-forward + E3 analysis |
| Co-location weeks cover only one season | Low | Stated as limitation; Barkjohn-transfer baseline covers the other regime |
| LSTM underperforms | Medium | Story is model-family comparison; LightGBM winning is still a complete thesis |
| Sitzia 2024 overlap with contribution #3 | **Resolved** | Full text read (reports/07): slow-lab-undervoltage only — E1 extended to ripple/fast-sag/gas-sensor axes + voltage-aware QC flag; claim wording narrowed 2026-11-16 |

---

## 9. Expected Contributions

1. First published calibration model for the sub-$40 PMS5003 class in Dhaka's aerosol regime (RH-stratified), cross-validated against an MCERTS-grade SPS30.
2. First size-resolved (raw-bin) + PM4/PNC ambient measurements for Bangladesh, with source-regime fingerprinting (kiln-season / dust / combustion).
3. First quantification of grid-representative supply disturbances (ripple, fast sags/brownouts) and gas-sensor value effects under sub-nominal power, with a voltage-aware data-quality flag — field-validated on an ESP32 node and paired with national load-shedding data (E1–E3), extending beyond the slow-undervoltage lab characterization of Sitzia et al. 2024.
4. Model-family forecasting comparison trained on own-sensor data, with the first outage-shaped-gap robustness analysis.
5. Open-source node design + public Bangla dashboard — a post-embassy-shutdown proof-of-concept for hyperlocal monitoring in Dhaka.

## 10. Thesis Chapter Outline
1. Introduction 2. Literature Review (gap table) 3. System Design (hardware + power-integrity architecture + schema) 4. Bench Power Stress Test (E1) 5. Calibration Methodology & Results (co-location, dual-sensor) 6. Reliability Analysis (E2/E3, grid pairing) 7. Forecasting Methodology & Results 8. Dashboard & Deployment 9. Discussion, Limitations, Future Work 10. Conclusion — Appendix: firmware, data dictionary, plots

## 11. Tools & Stack
Python (pandas, scikit-learn, XGBoost/LightGBM, PyTorch, statsmodels, matplotlib), Arduino IDE/PlatformIO (C++), PostgreSQL, MQTT (Mosquitto) or HTTP, Streamlit/ASP.NET Core, Git + GitHub Actions, LaTeX/Word (IEEEtran available via Academic-Paper-Plugin).

## 12. Immediate Next Steps
1. ☐ Discuss this v2 with supervisor (novelty statements in §3 are literature-verified; bring Report 01/03/04 printouts)
2. ☐ **Week 1: draft + send DoE co-location permission request** (longest lead time)
3. ☐ Finalize BOM choice (Basic only vs + SPS30 upgrade — upgrade strongly recommended for contributions #2/#3) and order (all items verified in Dhaka stock, `reports/05`)
4. ☐ Firmware scaffold with schema from §5.1 (store-and-forward + voltage telemetry are must-haves from day one — they generate the E2 dataset)
5. ☑ ~~Obtain IEEE 10560531 full text~~ **DONE 2026-11-16** — full text obtained via authors' open repository; contribution #3 wording narrowed accordingly (reports/07)

---
*Evidence base: 6 research reports (`D:\research\reports\`) + 4 raw research-note files, produced 2026-11-13 by parallel deep-research agents (~100+ verified web retrievals; all citations flagged for author-list confirmation where search snippets truncated them — verify from DOI before final citation).*
