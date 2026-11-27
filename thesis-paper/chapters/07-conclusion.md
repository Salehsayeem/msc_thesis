# Chapter 7 — Conclusion (structure)

> **Demo-mode notice.** The conclusion is drafted as structure with `TBD: EXP-n` markers. It will be completed only from measured outcomes in Chapter 5; no claim is pre-written as true.

## 7.1 What this thesis set out to do

This thesis addressed three verified gaps in Dhaka's air-quality monitoring: the absence of a calibration model for the sub-$40 PMS5003 sensor class in Dhaka's high-concentration, high-%RH, brick-kiln/dust regime (gap M); the absence of any quantification of power-supply quality → measured values on deployed low-cost nodes, in a city whose grid load-shedding and correlated WiFi outages corrupt both completeness and readings (gap R); and the absence of own-sensor-trained, outage-robust 24–48 h AQI forecasting (gap P). It did so against the backdrop of the March 2025 US Embassy monitor shutdown, which ended the city's most trusted independent public data source [43,44], and a reference network of only 3 CAMS stations [33].

## 7.2 What was built (reportable now)

A size-resolved, power/network-aware monitoring system: two ESP32 nodes (Unit A basic; Unit B upgraded with the MCERTS-certified SPS30 [77], SHT41, and GSM fallback), logging PM mass (atm + cf1), raw size bins n03–n100 with derived coarse/fine and PM1/PM2.5 metrics, PM4/particle number concentration/typical size, ENS160 TVOC and NOx indices with validity-flag gating, temperature/%RH/pressure, and — with every 60 s record — 5 V rail telemetry in mV with flag/skip interlocks, power state, network state, WiFi RSSI, reset reason, and buffer depth, all protected by DS3231 timestamps and SD store-and-forward buffering [56,57,60,61,62]. The design was specified so that outages generate analyzable data rather than silent loss.

## 7.3 What the experiments will establish

- Whether the stressed-rail bench campaign (EXP-1) quantifies value drift vs voltage state and a defensible interlock false-skip rate — the gap the literature left open [49,50,52]. **TBD: EXP-1.**
- Whether the Dhaka calibration meets R² ≥ 0.80 and holdout MAE ≤ 10 µg/m³ with RH-stratified bias reported, how far the Barkjohn correction [1] transfers, and what the PMS5003-vs-SPS30-vs-CAMS comparison shows. **TBD: EXP-2.**
- What completeness and reading variance look like conditioned on power/network state, and how the first Bangladesh grid-vs-completeness pairing [63] explains the outage structure. **TBD: EXP-3, EXP-4.**
- Which forecasting family wins, whether the ≥ 15 % RMSE improvement over persistence at 24 h holds, and how much outage-shaped masking costs relative to equal-volume random masking. **TBD: EXP-5.**
- What service quality a public Bangla dashboard sustains in uptime, latency, and backfill success. **TBD: EXP-6.**

## 7.4 Contribution status (to be finalized after experiments)

| # | Contribution | Status |
|---|---|---|
| C1 | Calibration model for the sub-$40 PMS5003 class in Dhaka's regime, RH-stratified, SPS30 cross-validated | TBD: EXP-2 |
| C2 | First size-resolved (raw-bin) and PM4/PNC ambient measurements for Bangladesh, with regime fingerprinting | TBD: EXP-2 |
| C3 | First quantification of grid-representative supply disturbances (ripple, fast sags/brownouts) and gas-sensor value effects under sub-nominal power, with a field-validated voltage-aware data-quality flag, paired with national load-shedding data (extends Sitzia et al. [52], the sole prior slow-lab-undervoltage study) | TBD: EXP-1, EXP-3, EXP-4 |
| C4 | Model-family forecasting comparison on own-sensor data with the first outage-shaped-gap robustness analysis for Dhaka | TBD: EXP-5 |
| C5 | Open-source node design + public Bangla dashboard as a post-embassy proof of concept | TBD: EXP-6 |

## 7.5 Scope statement

Claims are bounded by the limitations in Chapter 6 §6.2: a ~90-day, one-season window; semi-quantitative bin metrics [14]; documented coarse-mode undercounting [16,17]; qualitative ENS160 indices; association-level (not causal) grid pairing; and a single co-location site. Within that scope, the thesis's closing claim — that a carefully engineered low-cost node can produce trustworthy, outage-attributable, size-resolved air-quality data and hyperlocal forecasts for Dhaka — will stand or fall on the measured outcomes above, and Chapter 5 will say which.

---

*End of manuscript body. References: Chapter 2 §2.8 [1]–[84]. Appendices planned: A firmware + data dictionary; B analysis pipeline; C bench protocol log template.*
