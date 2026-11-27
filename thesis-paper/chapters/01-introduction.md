# Chapter 1 — Introduction

## 1.1 Background: Dhaka's air quality problem and the collapse of its most trusted data source

Dhaka routinely ranks among the world's most polluted megacities. The most recent national health-impact assessment of ambient PM2.5 in Bangladesh attributes 102,456 deaths per year to exposure, and records the city's worst day in January 2025 at an air quality index (AQI) of 622 (CREA 2025) [42]. Under the Bangladesh Ambient Air Quality Standard (BAAQS, 2022 revision) the 24-hour PM2.5 limit is 65 µg/m³ [45]; per the problem framing consolidated in the thesis proposal §1, PM2.5 exceeded that limit on more than 144 days per year — roughly 13 times the WHO guideline (proposal §1, drawing on [42]).

Public monitoring capacity in Dhaka is thin. The Department of Environment (DoE) operates a national Continuous Air Monitoring Station (CAMS) network that grew from 16 to 31 real-time stations, of which only 3 sit in Dhaka (CAMS-1 Sher-e-Bangla Nagar, CAMS-2 Farmgate, CAMS-3 Darus Salam/Mirpur) for a metropolitan population in excess of 20 million; the published hourly dataset covers November 2012 – January 2025 (1.37 million rows), is gap-ridden, and has no bulk API [33] (reports/01, §D). For years the one independent, internationally trusted source was the US Embassy's AirNow monitor — until the program was defunded in March 2025 and the Dhaka feed ended, with last data published on 2025-03-04 [43,44] (reports/01, §D). The result is a city of ~20 million people whose reference-grade, publicly accessible, real-time air-quality information dropped essentially to three stations at the exact moment public attention to the problem peaked.

Low-cost sensors (LCS) are the only affordable route to hyperlocal coverage in this setting. A complete ESP32-based monitoring node can be built in Bangladesh for roughly ৳6,000–7,200, with an upgraded evaluation configuration at ৳13,500–15,000, using components verified in local stock (reports/05, §2). But three open problems — measurement, reliability, and prediction — currently prevent the sub-$40 hardware class from producing trustworthy, decision-grade data in Dhaka. They form the three gaps this thesis addresses.

## 1.2 Limitations of existing approaches

**Calibration science is geographically bounded.** The dominant PM2.5 correction equations — most prominently the US-wide relative-humidity (RH) correction of Barkjohn et al. [1] and its regional high-humidity extensions [3], and the kappa-Köhler hygroscopic calibrations of BEACO2N [4] — were derived on North American/European aerosol. Documented failure in dust regimes is severe: even after correction, PurpleAir units underestimate PM2.5 by a factor of 5–6 in dust-influenced events [5] (reports/01, §A). Dhaka's aerosol is dominated in the dry season by brick-kiln and road-dust contributions — brick kilns contribute an estimated 30–47 % of dry-season PM2.5 [38] — an aerosol regime far outside the validated envelopes of these corrections. The only local calibration work is Hossain et al. (2025) [29], which validated 10 PurpleAir PA-II-SD units against a BAM-1020 across dry and wet seasons — premium hardware, PM-only, with no sub-$40-class node, no gases, and no power/outage analysis (reports/01, §D).

**IoT system designs ignore power quality.** Dozens of ESP32/LoRa air-monitor architectures exist (IEEE/Springer/MDPI, 2020–2026), and purpose-built low-resource networks such as AirQo in Kampala [22,23] publish monthly data-availability percentages as a first-class metric [24]. What none of them report is how the *quality* of the power supply — voltage dips, ripple, brownouts — changes the *values* the sensors produce. The literature quantifies power/network effects on data *availability*: 26.2 % of PurpleAir sensor-days missing, attributed to power or WiFi loss, across 11,938 sensors [49]; solar-power budgets and winter outage fractions [50]; monthly availability percentages across African networks [24]. At the value level, the only controlled prior study (Sitzia et al. [52], IEEE I2MTC 2024) demonstrated manufacturer-dependent reading biases under *slow, large-magnitude* undervoltage of three *PM* sensor models in the *laboratory* (ramps to 2 V and 5↔4 V fluctuations; overestimation below ≈3.5 V). Its own authors call the study preliminary, and it leaves open supply ripple and switching-regulator noise, fast sag/brownout transients, gas/MOX sensors, battery-source dynamics, compensation methods, and field validation — exactly the axes this thesis occupies.

**Forecasting research trains on the wrong data and never tests the failure mode.** Dhaka's PM2.5/AQI forecasting literature is crowded — LSTM/GRU models [72], LSTM vs SARIMA [73], six-model comparisons on DoE stations [71], a BiLSTM-Attention + XGBoost hybrid [70], a 24-deep-learning-model retrospective thesis [48], and joint weather–AQ model comparisons [74]. All of these train on gap-ridden CAMS or (now defunct) embassy data; none trains on own-sensor LCS data, and none tests robustness to outage-shaped missingness — the realistic failure mode in a load-shedding city (reports/01, §E).

## 1.3 Research gaps (thesis framing)

From the consolidated gap analysis (reports/01, §2; full table G1–G12 in Chapter 2), this thesis targets three gaps:

- **Gap M (measurement).** No calibration model exists for the sub-$40 sensor class (PMS5003) in Dhaka's >200 µg/m³-episode, high-%RH, brick-kiln/dust regime; only premium PurpleAir units are locally validated [29] (proposal §1, gap 1).
- **Gap R (reliability).** Dhaka's grid load-shedding and correlated WiFi outages corrupt both data completeness and the readings themselves — undervoltage silently stalls the PMS5003 fan [56], and ENS160 burn-in restarts after power cuts inside the first 24 h [56,57] — but the only controlled evidence on reading values is a laboratory study of slow undervoltage in PM sensors [52]; no published study covers grid-representative disturbances (ripple, fast sags/brownouts), gas-sensor value effects, or a field-validated voltage-aware bad-data method (proposal §1, gap 2; reports/04, §2; reports/07).
- **Gap P (prediction).** No public hyperlocal 24–48 h AQI forecast exists for Dhaka; published forecasters train on gap-ridden reference data and none test outage-shaped missingness (proposal §1, gap 3).

## 1.4 Research objectives (SMART, from proposal §2)

| # | Objective | Measurable target |
|---|---|---|
| O1 | Build a size-resolved, power/network-aware low-cost monitor | ESP32 node logging PM mass + raw size bins + PM4/PNC + TVOC/NOx index + supply-voltage telemetry; ≥ 90 % data completeness across deployment despite outages (local SD + DS3231 buffering) |
| O2 | ML calibration in Dhaka's regime | Calibrated vs reference: R² ≥ 0.80, MAE ≤ 10 µg/m³, RH-stratified error reported; PMS5003 cross-validated against SPS30 (evaluation-grade) |
| O3 | Reliability characterization (EXP-1–EXP-4) | First quantification of reading variance and completeness vs power-source/network state on an ESP32 AQ node; completeness paired with PGCB hourly load-shedding data [63] |
| O4 | 24/48-h AQI forecast from own sensor data | ≥ 15 % RMSE improvement over persistence at 24 h; degradation curve to 48 h; robustness tested under simulated outage-shaped gaps |
| O5 | Public Bangla dashboard | Live readings + forecast + health advice, daily auto-refresh |

*(Targets are design acceptance criteria from the proposal §2 and §7; measured outcomes appear only after experiments run — Chapter 5.)*

## 1.5 Research questions

- **RQ1:** How much does adding temperature/%RH features (hygroscopic correction) reduce low-cost PM error in Dhaka's climate, and does the SPS30's built-in compensation close the remaining gap?
- **RQ2:** Do PMS5003 raw-bin-derived size metrics (coarse/fine fraction, PM1/PM2.5 ratio) distinguish Dhaka's source regimes (brick-kiln season, road dust, combustion events) at hourly resolution?
- **RQ3:** How do supply-voltage state and outage patterns affect reading values and completeness — and can voltage telemetry + interlocks make low-cost readings trustworthy in load-shedding conditions?
- **RQ4:** Which model family (tree-based vs LSTM) forecasts best, and how does performance degrade under outage-shaped missingness vs random missingness?

## 1.6 Contributions

Consistent with the verified-gap constraints (reports/01 §3, reports/03 §3 — claims that prior work already covers are explicitly *not* made):

1. **C1 — Calibration for the sub-$40 class in Dhaka.** The first published calibration model for the PMS5003 class in Dhaka's aerosol regime, RH-stratified, cross-validated against an MCERTS-grade SPS30 [77] (novelty contingent on EXP-2 outcomes; the premium-class equivalent exists [29] and is cited as such).
2. **C2 — Size-resolved measurement first for Bangladesh.** Raw-bin-derived particle-number metrics, coarse/fine fraction, and PM1/PM2.5 ratios from PMS5003 logged continuously, plus the first PM4 + particle-number-concentration report for ambient air in Bangladesh from SPS30 [77,84] (verified gap: reports/03 §1–§2; only reference-grade APS data from 2006 exists locally [35]).
3. **C3 — Power/network-state-aware monitoring.** First deployment logging supply voltage (mV), power state, and network state alongside every reading; bench stress test (EXP-1) quantifying value drift vs voltage; field completeness paired with national load-shedding data [63] (EXP-3/EXP-4). Closest prior work [52] is lab-only per its abstract; full text to be obtained before final wording (proposal §3, risk table).
4. **C4 — Outage-aware forecasting.** Model-family comparison trained on own-sensor data with the first outage-shaped-gap robustness analysis for Dhaka (EXP-5).
5. **C5 — Open, post-embassy proof of concept.** Open-source node design plus a public Bangla dashboard as a demonstration of the LCS replacement path after the embassy shutdown [43,44].

## 1.7 Thesis organization

Chapter 2 reviews the literature in five strands and closes with the consolidated gap table (G1–G12) and the full reference list. Chapter 3 presents the hardware architecture (Unit A/Unit B), the power-integrity design, the I2C address map, the data schema, and the power budget. Chapter 4 details the four methodology phases and the six experiments EXP-1..EXP-6 with acceptance criteria from the proposal §7. Chapter 5 contains the results structure with `TBD: EXP-n` markers — experiments are pending, so no numbers exist yet. Chapter 6 discusses the findings against each objective, states limitations, and outlines future work. Chapter 7 concludes. Appendices cover firmware, the data dictionary, and the analysis pipeline (`analysis/calibrate.py`, `analysis/forecast.py`).
