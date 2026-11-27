# Chapter 5 — Results (structure only — Demo mode)

> **Demo-mode notice.** Experiments EXP-1..EXP-6 have not been executed. This chapter contains only the section skeletons, the named figures and tables that *will* exist, the acceptance criteria each must satisfy, and the input data files each consumes. Every quantitative outcome appears as `TBD: EXP-n`. No numeric value, error bar, significance mark, or trend statement may be inserted until the corresponding experiment completes (paper-orchestrator Demo rule; song-paper figure rules). Figures will be generated from analysis scripts; result tables will be typeset directly (song-paper experiment-and-figure rules).

## 5.1 Reporting conventions

- Units: µg/m³ (mass), %RH (humidity), mV (`v5_supply_mv`), ms (dip dwell times), dBm (RSSI), ppm-equivalent indices only for ENS160 (never concentrations).
- All model scores are computed on holdout segments under walk-forward validation (Ch. 4 §4.3, §4.5).
- Flagged records (`power_state` = LOW_V or SKIP; `ens160_flag` ≠ 0) are excluded from calibration sets and counted explicitly in reliability reporting.
- Confidence intervals are bootstrap over hours unless stated otherwise at write-up; the resampling scheme is fixed before results are examined.

## 5.2 EXP-1 — Bench power stress test

**Skeleton.**
1. Setup characterization: inter-unit agreement at 5.00 V baseline.
2. Slow-ramp response (manufacturer endurance condition [56]).
3. Fast-ramp and step response (outside manufacturer-claimed envelope).
4. Ripple response: variance growth vs rail quality.
5. Brownout response: fan-stall onset, UART frame integrity, interlock behavior.
6. ENS160 burn-in arm: flag transitions and baseline drift after first-24-h cuts [57].
7. Recovery and hysteresis.

**Figures and tables that will exist.**
- Figure 5.1 "PM2.5 paired difference vs rail voltage": x = rail voltage (mV, 4,500–5,500), y = paired PM2.5 difference between stressed and clean PMS5003 (µg/m³); separate panels for slow-ramp, fast-ramp, ripple, dip regimes.
- Figure 5.2 "UART frame error rate vs voltage floor": x = voltage floor (mV), y = frame error rate (fraction of frames); annotated with interlock thresholds 4,600 mV / 4,500 mV.
- Figure 5.3 "ENS160 validity-flag timeline under first-24-h power cuts": x = time since first power-on (h), y = flag state {0,1,2,3}; cut events marked.
- Table 5.1 "Inter-unit agreement and drift by rail regime": rows = regime (baseline, slow ramp, fast ramp, ripple levels, dip floors, recovery), columns = median paired difference (µg/m³), IQR (µg/m³), UART error rate, interlock skips.
- Table 5.2 "Interlock behavior": rows = true rail state, columns = firmware action (accept/flag/skip); false-skip rate derived.

**Acceptance criteria (proposal §7).** Value variance (clean vs stressed rail) reported with confidence intervals; interlock false-skip rate quantified.

**Input data.** `data/exp1_bench.csv` (Ch. 4 §4.2).

**Outcomes.** TBD: EXP-1 — all figures/tables above empty until the bench campaign completes.

## 5.3 EXP-2 — Co-location calibration and SPS30 cross-validation

**Skeleton.**
1. Co-location record: site, dates, completeness of aligned hours, reference availability.
2. Node-vs-reference raw agreement (both atm and cf1 modes).
3. Barkjohn transfer-baseline performance [1].
4. Model-ladder results (OLS → polynomial → RandomForest → XGBoost/GradientBoosting).
5. RH-stratified error analysis (≥ 70 %RH stratum highlighted).
6. PMS5003 vs SPS30 vs CAMS three-way comparison.
7. Size-metric behavior across regimes (RQ2): `coarse_frac`, `pm1_pm25_ratio`, bins.

**Figures and tables that will exist.**
- Figure 5.4 "Calibration scatter, holdout segment": x = CAMS reference PM2.5 (µg/m³), y = calibrated node PM2.5 (µg/m³), 1:1 line; one panel per model step.
- Figure 5.5 "RH-stratified bias": x = %RH bins, y = calibrated-vs-reference bias (µg/m³), with the ≥ 70 %RH stratum highlighted; Barkjohn baseline overlaid [1].
- Figure 5.6 "Time series overlay": x = date (hourly), y = PM2.5 (µg/m³); series = CAMS, raw node, calibrated node; flagged-record gaps shown.
- Figure 5.7 "PMS5003 vs SPS30 vs CAMS": x = CAMS reference PM2.5 (µg/m³), y = sensor PM2.5 (µg/m³), both sensors on one panel.
- Figure 5.8 "Size metrics across the deployment": x = date, y = `coarse_frac` and `pm1_pm25_ratio` (dimensionless); dust/kiln-season candidate windows marked.
- Table 5.3 "Model ladder scores": rows = OLS, polynomial, RandomForest, XGBoost/GradientBoosting, Barkjohn baseline [1]; columns = R², MAE (µg/m³), bias (µg/m³), all on the holdout segment, plus the ≥ 70 %RH stratum column.
- Table 5.4 "Three-way comparison": rows = PMS5003, SPS30; columns = R², MAE (µg/m³) vs CAMS.

**Acceptance criteria (proposal §7).** R² ≥ 0.80 and holdout MAE ≤ 10 µg/m³ for the accepted calibration model; RH-stratified bias reported. Whether these thresholds are met is itself a reported outcome, not an assumption.

**Input data.** `data/node_unitB.csv`, `data/cams_hourly.csv` [33] → `data/exp2_coloc.csv`, `analysis/calibration_report.md`.

**Outcomes.** TBD: EXP-2 — calibration accepted/rejected against thresholds pending the co-location campaign.

## 5.4 EXP-3 — Field reliability (E2)

**Skeleton.**
1. Completeness accounting: live records, backfilled records, skipped records, expected records (60 s cadence).
2. Completeness conditioned on `power_state` × `net_state`.
3. Reading variance conditioned on power/network state (minute-level dispersion, hourly spread).
4. `reset_reason` clustering (brownout loops vs clean reboots).
5. Store-and-forward performance: backfill success rate, `buffer_depth` drain time.

**Figures and tables that will exist.**
- Figure 5.9 "Completeness timeline": x = date, y = daily completeness (%); outage windows shaded; PGCB shed-hour overlay previewed (full join in §5.5).
- Figure 5.10 "Reading dispersion vs power state": x = `power_state` category {MAINS, BATT, LOW_V, SKIP}, y = hourly PM2.5 spread (µg/m³), box form.
- Table 5.5 "State-conditioned completeness": rows = `power_state` category, columns = `net_state` category {UP, DEGRADED, DOWN}; cells = completeness (%) and record counts.
- Table 5.6 "Reset-reason census": rows = reset reason enum, columns = counts, median preceding uptime (s).
- Table 5.7 "Store-and-forward accounting": backfill success rate (%), median `buffer_depth` at reconnect, median drain time.

**Acceptance criteria (proposal §7).** Completeness % vs outage hours reported; interlock false-skip rate carried from EXP-1 field behavior; O1 target of ≥ 90 % completeness assessed against these tables.

**Input data.** `data/node_unitA.csv`, `data/node_unitB.csv` → `data/exp3_reliability.csv`.

**Outcomes.** TBD: EXP-3 — completeness and state-conditioned variance pending the deployment window.

## 5.5 EXP-4 — Grid pairing (E3)

**Skeleton.**
1. Join construction: hourly node completeness vs PGCB shed hours [63]; time-zone and offset documentation.
2. Association analysis: completeness vs shed-hour incidence.
3. Case studies: named outage events with coincident sensor telemetry.
4. Limitations of inference (association, not causation — Ch. 4 §4.4).

**Figures and tables that will exist.**
- Figure 5.11 "Completeness vs load-shedding hours": x = PGCB shed hours per day (h/day), y = node completeness (%); each point = one day.
- Figure 5.12 "Event case studies": x = time (h), y = completeness and shed events; panels per named event.
- Table 5.8 "Hourly join summary": rows = shed-hour incidence {0, ≥1}, columns = completeness (%) statistics and record counts.

**Acceptance criteria (proposal §7).** Completeness % vs outage hours reported. This is the first Bangladesh grid-vs-completeness pairing (gap G10).

**Input data.** `data/exp3_reliability.csv`, `data/pgcb_hourly.csv` (Mendeley vpk8spw2mm [63]) → `data/exp4_grid_join.csv`.

**Outcomes.** TBD: EXP-4 — pairing statistics pending both the deployment and the join.

## 5.6 EXP-5 — Forecasting

**Skeleton.**
1. Data and feature setup (lags 1/2/3/24/48 h; rolling 6/24 h; hour-of-day; season flag; Open-Meteo features).
2. Persistence baseline skill at 24 h and 48 h.
3. Model-family comparison: SARIMA, tree-based (LightGBM/XGBoost; GradientBoosting fallback), LSTM.
4. Walk-forward skill curves by horizon.
5. Outage-shaped vs random gap stress test (`gap_stress_test` in `analysis/forecast.py`).

**Figures and tables that will exist.**
- Figure 5.13 "Forecast skill vs horizon": x = horizon (24 h, 48 h), y = RMSE (µg/m³); series = persistence, SARIMA, tree-based, LSTM.
- Figure 5.14 "Gap-regime stress test": x = gap volume (% hours masked), y = RMSE (µg/m³); series = outage-shaped masking, random masking.
- Figure 5.15 "Example 48 h forecast": x = time, y = PM2.5/AQI (µg/m³ / index); observed vs forecast for the best model and persistence.
- Table 5.9 "Model comparison": rows = models; columns = 24 h RMSE (µg/m³), 48 h RMSE (µg/m³), skill vs persistence (%), all under walk-forward validation.
- Table 5.10 "Gap-regime deltas": rows = gap volumes; columns = outage-shaped RMSE (µg/m³), random RMSE (µg/m³), delta.

**Acceptance criteria (proposal §7).** 24 h RMSE ≥ 15 % better than persistence for the accepted model; 48 h degradation curve reported; outage-gap vs random-gap delta reported.

**Input data.** `data/exp2_calibrated_hourly.csv`, `data/open_meteo_hourly.csv`, outage masks from `data/exp3_reliability.csv` + `data/exp4_grid_join.csv` → `analysis/forecast_report.md`.

**Outcomes.** TBD: EXP-5 — model selection and gap-regime deltas pending training runs.

## 5.7 EXP-6 — Dashboard uptime and end-to-end metrics

**Skeleton.**
1. Service availability over the deployment window.
2. End-to-end latency distribution (sensor record → dashboard display).
3. Backfill success accounting (unique-ID dedup [60,62]).
4. Public-tool observations (Bangla UI usage notes; no personal data).

**Figures and tables that will exist.**
- Figure 5.16 "Dashboard availability timeline": x = date, y = daily uptime (%).
- Figure 5.17 "End-to-end latency": x = latency bin, y = record count (or ECDF); broker-refresh and dashboard-render components stacked.
- Table 5.11 "Service metrics": rows = uptime (%), median/p95 end-to-end latency, backfill success rate (%), median `buffer_depth` at reconnect.

**Acceptance criteria (proposal §7).** Dashboard uptime, end-to-end latency, and SD-buffer backfill success rate all reported; O1's ≥ 90 % completeness assessed jointly with §5.4.

**Input data.** broker/dashboard logs, `data/exp3_reliability.csv` → `data/exp6_uptime.csv`.

**Outcomes.** TBD: EXP-6 — service metrics pending Phase 3 deployment.
