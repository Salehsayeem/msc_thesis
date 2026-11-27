# Front Matter

> **Demo-mode draft.** Experiments EXP-1..6 have not been executed. Every quantitative statement that depends on their outcomes appears only as a `TBD: EXP-n` marker. No numeric placeholder, mock table, or simulated measurement exists in this manuscript.

---

## Title

**English:** Low-Cost IoT-Based, Size-Resolved Air Quality Monitoring with Power/Network-Aware Reliability, ML Calibration, and 48-Hour AQI Forecasting for Dhaka

**Bangla:** ঢাকার জন্য লো-কস্ট IoT ভিত্তিক, সাইজ-রেজলভড বায়ু মান পর্যবেক্ষণ, পাওয়ার/নেটওয়ার্ক-সচেতন রিলায়েবিলিটি, সেন্সর ক্যালিব্রেশন ও ৪৮-ঘণ্টার AQI পূর্বাভাস

*(Source: thesis proposal v2, `D:\research\thesis-air-quality-proposal.md`, §Title — unchanged.)*

---

## Degree / Administrative Block (placeholders, fill at submission)

- Candidate: TBD: student name
- Department: TBD: department name
- University: TBD: university name
- Supervisor: TBD: supervisor name
- Submission date: TBD: date
- Degree: Master of Science (MSc)

---

## Abstract (structure — quantitative claims pending experiments)

**Background.** Dhaka is among the world's most polluted megacities; the national assessment of the health burden of ambient PM2.5 attributes 102,456 deaths per year in Bangladesh, and the city's worst recorded day in January 2025 reached an AQI of 622 (CREA 2025) [42]. The Bangladesh Ambient Air Quality Standard (BAAQS) 24-hour limit for PM2.5 is 65 µg/m³, and PM2.5 exceeded that limit on more than 144 days per year, roughly 13 times the WHO guideline, according to the problem framing consolidated in the thesis proposal §1 [42,45]. The US Embassy monitor — for years the city's most-trusted independent public source — stopped publishing in March 2025 when the program was defunded, with last data on 2025-03-04 [43,44]. The Department of Environment (DoE) Continuous Air Monitoring Stations (CAMS) provide reference-grade data from only 3 stations in Dhaka, with no bulk API and substantial gaps [33].

**Gap.** Three problems block low-cost sensors from filling this hole in Dhaka specifically: (i) no calibration model exists for the sub-$40 sensor class (PMS5003) in Dhaka's high-concentration, high-%RH, brick-kiln/dust aerosol regime — only premium PurpleAir units have been locally validated [29]; (ii) the only controlled evidence that supply quality changes reading *values* is a slow-undervoltage laboratory study of PM sensors [52]; ripple, fast brownouts, gas sensors, voltage-aware bad-data methods, and field validation on developing-grid power remain unquantified [49,50,52]; (iii) no public hyperlocal 24–48 h AQI forecast tool exists for Dhaka, and published Dhaka forecasters train on gap-ridden reference data without testing robustness to outage-shaped missingness [70–74].

**Proposed system.** This thesis builds a size-resolved, power/network-aware ESP32 monitor (Unit A basic field node; Unit B upgraded evaluation node adding the MCERTS-certified Sensirion SPS30, an SHT41 humidity channel, and GSM fallback), logging PM1/PM2.5/PM10 mass in both atmospheric and cf1 modes, raw PMS5003 size bins n03–n100, derived coarse/fine fraction and PM1/PM2.5 ratio, SPS30 PM4 / particle number concentration / typical size, ENS160 TVOC and NOx indices with validity-flag gating, temperature/%RH/pressure, and — with every record — 5 V rail telemetry in mV, power state, network state, and reset reason, using DS3231-timestamped SD store-and-forward buffering (Chapter 3).

**Methods.** Phase 0 is a bench power stress test (EXP-1): two identical PMS5003 units breathing the same air, one on a clean rail and one on a programmably stressed rail with 4.5–5.5 V ramps, ripple injection, and brownout dips. Phase 1 co-locates the upgraded node with a DoE CAMS reference station for 2–3 weeks and fits a calibration ladder (OLS → polynomial → RandomForest → XGBoost) with relative-humidity-stratified error analysis and the Barkjohn et al. (2021) correction as a transfer baseline [1] (EXP-2). Phase 2 quantifies field reliability conditioned on power/network state (EXP-3), joins completeness with PGCB hourly load-shedding data (EXP-4) [63], and trains 24/48-hour AQI forecasts on the calibrated own-sensor series with walk-forward validation and outage-shaped vs random gap stress tests (EXP-5). Phase 3 deploys a public Bangla dashboard (EXP-6).

**Results.** TBD: EXP-1 — value-drift vs supply-voltage curves and paired clean-vs-stressed variance with confidence intervals. TBD: EXP-2 — calibrated-vs-reference agreement (target R² ≥ 0.80, holdout MAE ≤ 10 µg/m³, RH-stratified bias reported; proposal §7). TBD: EXP-3 — completeness % conditioned on power/network state. TBD: EXP-4 — completeness-vs-load-shedding association statistics. TBD: EXP-5 — 24 h RMSE improvement over persistence (target ≥ 15 %) and the 48 h degradation curve, with outage-gap vs random-gap deltas. TBD: EXP-6 — dashboard uptime, end-to-end latency, and SD backfill success rate.

**Conclusion.** TBD: EXP-1..6 — the conclusion will state whether the three novelty claims (size-resolved low-cost measurement first reported for Bangladesh; first PM4 + particle number concentration report for ambient air in Bangladesh; first power/network-state-aware quantification on an ESP32 air-quality node paired with national grid data) are supported by the measured evidence, and under what scope limitations.

---

## Keywords

air quality; low-cost sensors; PM2.5; PMS5003; SPS30; ENS160; ESP32; machine-learning calibration; load-shedding; store-and-forward; AQI forecasting; Dhaka; Bangladesh

---

## Terminology ledger (first use, abbreviation, notation)

| Term | Abbrev. | First used | Convention |
|---|---|---|---|
| Particulate matter ≤ 2.5 µm aerodynamic diameter | PM2.5 | Abstract | µg/m³ |
| Particulate matter ≤ 1 / ≤ 4 / ≤ 10 µm | PM1 / PM4 / PM10 | Ch. 2, Ch. 3 | µg/m³ |
| Plantower PMS5003 laser particulate sensor | PMS5003 | Abstract | fixed model name |
| Sensirion SPS30 (MCERTS-certified) | SPS30 | Abstract | fixed model name |
| ScioSense ENS160 MOX gas sensor | ENS160 | Abstract | outputs are *indices*, never concentrations |
| Maxim/Analog Devices DS3231 real-time clock | DS3231 | Ch. 3 | ±2 ppm class (0…+40 °C) [61] |
| Department of Environment (Bangladesh) | DoE | Abstract | — |
| Continuous Air Monitoring Station | CAMS | Abstract | DoE CAMS |
| low-cost sensor | LCS | Ch. 2 | — |
| relative humidity | %RH | Abstract | unit written %RH |
| co-location (calibration against a reference) | — | Abstract | hyphenated noun/verb |
| store-and-forward buffering | — | Abstract | hyphenated |
| load-shedding | — | Abstract | hyphenated |
| supply-voltage telemetry field | `v5_supply_mv` | Ch. 3 | millivolts (mV) |
| 5 V sensor rail | 5 V rail | Ch. 3 | — |
| dry-bulb temperature | temp | Ch. 3 | °C |
| Bangladesh Ambient Air Quality Standard | BAAQS | Abstract | 24-h PM2.5 limit 65 µg/m³ [45] |
| air quality index | AQI | Abstract | — |
| experiments 1–6 | EXP-1..EXP-6 | Abstract | experiment IDs, Ch. 4–5 |
| research objectives / questions | O1–O5 / RQ1–RQ4 | Ch. 1 | fixed lists |
| literature gaps | G1–G12 | Ch. 2 | fixed list, reports/01 §2 |

---

## Table of contents (skeleton; file map)

1. **Introduction** — `chapters/01-introduction.md`
2. **Literature Review** — `chapters/02-literature-review.md` (consolidated gap table G1–G12 + full reference list)
3. **System Design** — `chapters/03-system-design.md` (hardware architecture, power-integrity design, I2C map, data schema, power budget)
4. **Methodology** — `chapters/04-methodology.md` (Phase 0 bench E1; Phase 1 co-location/calibration; Phase 2 reliability + forecasting; Phase 3 dashboard; evaluation plan)
5. **Results** — `chapters/05-results.md` (EXP-1..EXP-6 skeletons only; `TBD` markers; no numbers)
6. **Discussion** — `chapters/06-discussion.md` (per-objective discussion points, limitations, future work)
7. **Conclusion** — `chapters/07-conclusion.md`
- **References** — consolidated list at the end of Chapter 2 (numbered [1]–[84], cited throughout)
- **Appendix A (planned):** firmware listing and data dictionary (Ch. 3 schema)
- **Appendix B (planned):** analysis pipeline (`analysis/calibrate.py`, `analysis/forecast.py`) and derived figures
- **Appendix C (planned):** E1 bench protocol log template and interlock threshold justification

> Mapping note: the thesis proposal §10 lists a 10-chapter outline (E1 bench test, calibration, reliability, forecasting, dashboard as separate chapters). This manuscript consolidates those into Chapters 3–5 with EXP-1..6 experiment blocks so that every experiment has one results section; the chapter-to-proposal mapping is: proposal ch. 3 → Ch. 3 here; proposal ch. 4 (E1) → Ch. 4 Phase 0 + Ch. 5 EXP-1; proposal ch. 5 → Ch. 4 Phase 1 + Ch. 5 EXP-2; proposal ch. 6 → Ch. 4 Phase 2 + Ch. 5 EXP-3/EXP-4; proposal ch. 7 → Ch. 4 Phase 2 + Ch. 5 EXP-5; proposal ch. 8 → Ch. 4 Phase 3 + Ch. 5 EXP-6; proposal ch. 9–10 → Ch. 6–7 here.
