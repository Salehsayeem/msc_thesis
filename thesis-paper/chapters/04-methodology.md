# Chapter 4 — Methodology

Four phases cover six experiments. Phase 0 is the bench power stress test (EXP-1). Phase 1 is co-location and calibration (EXP-2). Phase 2 is field reliability analysis (EXP-3, EXP-4) and forecasting (EXP-5). Phase 3 is the dashboard and deployment metrics (EXP-6). This chapter states what each experiment measures, its acceptance criteria (proposal §7), and its input data files. Results are reported only in Chapter 5, as `TBD: EXP-n` — experiments have not been executed.

## 4.1 Experiment register

| ID | Name | Objective(s) | RQ | Chapter 5 section |
|---|---|---|---|---|
| EXP-1 | Bench power stress test (E1) | O3 | RQ3 | §5.2 |
| EXP-2 | Co-location calibration + SPS30 cross-validation | O2 | RQ1, RQ2 | §5.3 |
| EXP-3 | Field reliability, state-conditioned (E2) | O1, O3 | RQ3 | §5.4 |
| EXP-4 | Grid pairing: PGCB load-shedding vs completeness (E3) | O3 | RQ3 | §5.5 |
| EXP-5 | 24/48-h forecasting + outage-gap robustness | O4 | RQ4 | §5.6 |
| EXP-6 | Dashboard uptime and end-to-end metrics | O5 | — | §5.7 |

## 4.2 Phase 0 — EXP-1: bench power stress test (weeks 1–2)

**Rationale.** Plantower's own endurance test claims reading consistency only across 4.5–5.5 V cycled at 0.1 V/min — slow ramps — and specifies nothing for ripple, brownouts, or fast dips [56]; the nearest published work is a laboratory study of PM sensors under varying supply voltage [52] whose full text must be obtained before novelty wording is finalized (proposal §8).

**Setup.** Two identical PMS5003 units (same purchase batch, firmware versions read and logged per Ch. 2 §2.1 [12]) breathe the same air inside a common enclosure with a small mixing fan. One runs on a clean, regulated 5 V rail; the other runs on a programmable stressed rail capable of (i) linear ramps across 4.5–5.5 V, (ii) sinusoidal and square ripple injection superimposed on 5 V, and (iii) brownout dips to defined floors with defined dwell times. An ENS160 arm is added to the stressed rail to monitor validity-flag transitions and baseline drift after power cuts inside the first-24-h burn-in window [57]. The interlock firmware of Ch. 3 §3.3.2 runs during the test so that skip/flag behavior is observed, not just raw sensor output.

**Protocol.**
1. Baseline: both rails at 5.00 V, ≥ 24 h simultaneous logging — establishes inter-unit agreement and the clean-rail noise floor.
2. Slow ramps: 4.5→5.5→4.5 V at 0.1 V/min (replicating the manufacturer endurance condition [56]) — paired-difference drift vs voltage.
3. Fast ramps: same span at 0.1 V/s and step changes — behavior outside the manufacturer-claimed envelope.
4. Ripple injection: superimposed ripple (frequency and amplitude sweep logged by the bench harness) — variance growth vs rail quality.
5. Brownout dips: dips to floors between 4.5 V and below-the-interlock-threshold, with dwell times from ms to minutes — fan-stall onset, UART frame integrity (checksum/start-byte error rate [56]), interlock false-skip rate.
6. ENS160 arm: controlled power cuts within the first 24 h of a fresh burn-in — validity-flag timeline and index baseline drift [57].
7. Recovery: return both rails to 5.00 V — characterize recovery time constants and any hysteresis.

**Measurements.** Paired-difference statistics between the two PMS5003s (median difference, interquartile range) conditioned on rail state; PM value drift vs `v5_supply_mv`; UART frame error rate vs voltage floor; ENS160 flag-transition timeline and baseline drift; interlock skip/flag counts vs true rail state.

**Acceptance criteria (proposal §7).** Value variance (clean vs stressed rail) reported with confidence intervals; interlock false-skip rate quantified. No numeric target exists in the proposal for drift magnitude — the deliverable is the first quantification on an ESP32-class air-quality node (gap G1).

**Inputs.** Bench harness CSV logs (rail voltage waveform, per-60 s sensor records in the Ch. 3 §3.5 schema). Output: `data/exp1_bench.csv`.

## 4.3 Phase 1 — EXP-2: co-location and calibration (weeks 3–5)

**Siting and reference data.** Unit B co-locates near a reference source (DoE CAMS site or an IQAir/AQICN-listed public station) for 2–3 weeks. DoE permission is requested in week 1 (2–6 week lead time); fallbacks are the CAMS Agargaon live feed or a campus station (proposal §5.3). Reference PM2.5/PM10 comes from the DoE CAMS hourly dataset (Mendeley hwmzyh5w4w, November 2012 – January 2025 [33]) cross-checked against AQICN/OpenAQ/IQAir; the embassy feed is dead since 2025-03-04 [43,44].

**Alignment.** Node records are aggregated to hourly means (60 s cadence → hourly), aligned to CAMS hourly stamps; flagged records (4,500–4,600 mV suspect band; `ens160_flag` ≠ 0) are excluded from the calibration set. A co-location completeness threshold for segment analysis is set before fitting; segments are reported separately for the ≥ 70 %RH stratum — the literature's known weak point (proposal §5.3; Ch. 2 §2.1 [1,4]).

**Model ladder.** Features: raw PM in atm and cf1 modes, size-bin features (`n03`–`n100`, `coarse_frac`, `pm1_pm25_ratio`), SPS30 channels (Unit B), temperature, %RH, time-of-day. Ladder: OLS → polynomial → RandomForest → XGBoost (XGBoost slot pending environment setup; scikit-learn GradientBoosting is the fallback implementation in `analysis/calibrate.py`). Evaluation: walk-forward split by time (no random shuffling across the temporal boundary), reporting R², MAE (µg/m³), and RH-stratified bias on the holdout segment.

**Transfer baseline.** The Barkjohn et al. (2021) equation, PM2.5 = 0.524·PA_cf1 − 0.0862·RH + 5.75 [1], is applied unmodified to the cf1 channel as the transfer baseline; its error vs locally fitted models quantifies how far US-trained corrections transfer to Dhaka's regime (expected to degrade in dust-influenced segments per Ch. 2 §2.1 [5]).

**Dual-sensor cross-validation.** PMS5003 vs SPS30 vs CAMS reference are compared in the AQ-SPEC-style pattern [6,7] — the first such comparison for Bangladesh (reports/05, §2). SPS30 channels (`pm4`, `pnc`, `typ_size`) are reported descriptively for the ambient record (novelty C2), with sensor-rated saturation ranges documented when extreme days are flagged (SPS30 rated to 1000 µg/m³ [77]; proposal §8).

**Acceptance criteria (proposal §7).** Calibrated vs reference R² ≥ 0.80; holdout MAE ≤ 10 µg/m³; RH-stratified bias reported.

**Inputs.** `data/node_unitB.csv` (Ch. 3 §3.5 schema), `data/cams_hourly.csv` (export from Mendeley hwmzyh5w4w [33]). Outputs: `data/exp2_coloc.csv`, `analysis/calibration_report.md`.

## 4.4 Phase 2a — EXP-3: field reliability (E2) and EXP-4: grid pairing (E3) (weeks 5–8)

**EXP-3 (field).** Both units log `v5_supply_mv`, `power_state`, `net_state`, `wifi_rssi`, `reset_reason`, `buffer_depth` with every record (Ch. 3 §3.5). Analysis: (i) data completeness conditioned on `power_state` × `net_state` (records present vs expected per 60 s cadence); (ii) reading variance (minute-level dispersion and hourly spread) conditioned on power/network state; (iii) brownout-reset clustering from `reset_reason`; (iv) store-and-forward performance — backfill success rate and `buffer_depth` drain time after reconnect. Completeness is defined before analysis: fraction of expected 60 s records that either arrived live or were backfilled with unique IDs.

**EXP-4 (grid pairing).** The completeness/fluctuation timeline is joined hourly with the PGCB load-shedding dataset (Mendeley vpk8spw2mm, April 2015 – March 2026, ~92k records [63]), with the daily grid dataset (Mendeley x7r7wdb39k [64]) as cross-check. This is the first Bangladesh quantification of grid instability vs air-quality data reliability (gap G10; reports/04, §3). The join is at hourly resolution with the node's local-time offset recorded explicitly; the analysis reports association statistics (completeness vs shed hours) and can only support association, not causal, claims — stated as such.

**Acceptance criteria (proposal §7).** Completeness % vs outage hours reported; value-variance (clean vs stressed rail) with confidence intervals carries over from EXP-1; interlock false-skip rate from EXP-1 firmware behavior in the field.

**Inputs.** `data/node_unitA.csv`, `data/node_unitB.csv`, `data/pgcb_hourly.csv` (from Mendeley vpk8spw2mm [63]). Outputs: `data/exp3_reliability.csv`, `data/exp4_grid_join.csv`.

## 4.5 Phase 2b — EXP-5: forecasting (weeks 5–8)

**Data.** The calibrated hourly own-sensor series from EXP-2 (PM2.5 and AQI), plus Open-Meteo weather features (proposal §6).

**Features.** Lags 1/2/3/24/48 h; rolling means over 6 h and 24 h windows; hour-of-day; season flag (dry/monsoon) (proposal §5.4).

**Models.** Persistence baseline; SARIMA; LightGBM/XGBoost (GradientBoosting fallback in `analysis/forecast.py`); LSTM (PyTorch) as the deep-learning representative. The story is a model-family comparison — a LightGBM/XGBoost win over LSTM is a complete result (proposal §8).

**Validation.** Walk-forward validation (expanding window, re-fit per step or per fold as fixed in `analysis/forecast.py`), horizons 24 h and 48 h.

**Outage-shaped gap stress test.** Two masking regimes: (i) outage-shaped — gaps whose start times and durations follow the empirical outage patterns observed in EXP-3/EXP-4 and the PGCB record [63]; (ii) random — equal-volume gaps at uniformly random hours. Reported: skill degradation per regime and the regime delta. This comparison is unpublished for Dhaka (gap G7; proposal §5.4).

**Acceptance criteria (proposal §7).** 24 h RMSE ≥ 15 % better than persistence; 48 h degradation curve reported; outage-gap vs random-gap performance delta reported.

**Inputs.** `data/exp2_calibrated_hourly.csv`, `data/open_meteo_hourly.csv`, outage masks derived from `data/exp3_reliability.csv` + `data/exp4_grid_join.csv`. Output: `analysis/forecast_report.md`.

## 4.6 Phase 3 — EXP-6: dashboard and deployment (weeks 8–10)

**Stack.** Streamlit for the fast path (ASP.NET Core API + minimal front end as the alternative), Bangla UI with AQI color codes and health advice, GitHub Actions daily refresh (proposal §5.5).

**Measurements.** Dashboard uptime (availability of the public endpoint over the deployment window); end-to-end latency (sensor record → dashboard display); SD-buffer backfill success rate (unique-ID dedup accounting from Ch. 3 §3.3.4 [60,62]).

**Acceptance criteria (proposal §7).** Dashboard uptime, end-to-end latency, and SD-buffer backfill success rate all reported. O1's ≥ 90 % completeness target across the deployment is assessed here together with EXP-3.

**Inputs.** Broker/dashboard logs, `data/exp3_reliability.csv` (backfill accounting). Output: `data/exp6_uptime.csv`.

## 4.7 Evaluation plan (from proposal §7)

| Dimension | Metric | Acceptance / reporting requirement |
|---|---|---|
| Calibration (EXP-2) | Calibrated vs reference agreement | R² ≥ 0.80; holdout MAE ≤ 10 µg/m³; RH-stratified bias reported |
| Reliability (EXP-1/3/4) | Completeness and variance | Completeness % vs outage hours; value variance (clean vs stressed rail) with confidence intervals; interlock false-skip rate |
| Forecast (EXP-5) | Skill vs baseline | 24 h RMSE ≥ 15 % better than persistence; 48 h degradation curve; outage-gap vs random-gap delta |
| System (EXP-6) | Service quality | Dashboard uptime; end-to-end latency; SD-buffer backfill success rate |
| Seasonal robustness | Segment analysis | Winter (high PM) vs monsoon (high %RH) segments reported separately; 90-day window / one-season coverage limitation stated honestly (Ch. 6) |

## 4.8 Ethics, permissions, and data management

DoE co-location permission is requested in week 1 with the 2–6 week lead time planned for (proposal §5.3, §12). No personal data are collected; the home deployment site is the candidate's own residence. All datasets used are free and openly licensed as listed in proposal §6: own-node CSVs, DoE CAMS (Mendeley hwmzyh5w4w [33]), PGCB (Mendeley vpk8spw2mm [63]), Open-Meteo. Firmware version logging [12] and unique message IDs [62] are data-integrity controls, documented in Appendix A.
