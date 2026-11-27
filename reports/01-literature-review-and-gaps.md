# Report 01 — Literature Review & Gap Analysis: Existing Air-Quality Monitoring Work

**Date:** 2026-11-13 · **For:** MSc thesis (Dhaka air-quality IoT) · **Method:** 4 parallel deep-research agents, 100+ web searches; every entry below was actually retrieved by an agent — entries needing author-list confirmation are flagged. Full raw notes with all URLs: `research-notes/agent1-lit-review-raw.md`, `agent2-power-network-raw.md`, `agent4-particle-novelty-raw.md`.

---

## 1. Who has done what (grouped, brief)

### A. Reference-grade calibration of low-cost PM sensors (global)
- **Barkjohn et al. 2021** (Atmos. Meas. Tech.) — the US-wide PurpleAir RH-correction equation; raw PurpleAir reads ~40% high. Extended to wildfire smoke 2022 (Sensors). Later regional high-humidity versions 2024 (AMT 17:6735). **Gap:** derived on US aerosol only; dust regimes underestimate by factor 5–6 even after correction.
- **BEACO2N Plantower study 2024** (AMT 17:1051) — seasonal kappa-Köhler hygroscopic calibration for 10 co-located PMS5003s. **Gap:** hygroscopic growth + seasonal composition still bias results; San Francisco/LA only.
- **AQ-SPEC (South Coast AQMD)** — the standard lab/field evaluation series for SPS30, SDS011, and most low-cost sensors. Use as the trust benchmark when comparing sensors.
- **Malings et al. 2019** (AMT 12:903; Aerosol Sci. Technol.) — Pittsburgh RCM network: transferable calibration models, 1.5-yr drift showing recalibration is mandatory.
- **2023 J. Aerosol Sci. study** — discovered Plantower silently revised PMS5003 hardware (June 2021 "PMS-U"), biased low below ~16 µg/m³. **Implication:** your firmware must log sensor firmware version; readings are not comparable across hardware revisions.

### B. IoT system-design papers (ESP32/LoRa/solar)
Dozens of ESP32/ESP8266/LoRa air-monitor designs (IEEE/Springer/MDPI 2020–2026), e.g. PMS7003+BME280+ESP32-LoRa 3-tier rural architecture (IEEE 11468017 — Philippines, not South Asia; corrected 2026-11-16), solar+LoRaWAN LCS vs Palas Fidas Frog (Sensors 25:1614), solar+Li-ion 34-h backup designs. **Common gap across all of them:** they present architecture, cost, and coverage — but no accuracy-vs-power-quality analysis, and almost none report power architecture together with data completeness.

### C. Low-resource-setting networks (closest design philosophy to Dhaka)
- **AirQo (Kampala; Bainomugisha et al. 2023, HardwareX + Atmosphere)** — purpose-built nodes for grid-unstable, connectivity-poor cities; GSM/WiFi, solar/battery options; publishes **monthly data-availability %** as a first-class metric (AirQo pipeline paper, arXiv:2508.14451). **Gap:** availability % only — no causal analysis linking outage patterns to calibration validity or forecast skill.
- **Kolkata 2023** — 20 Clarity Node-S units, 3 co-locations vs WBPCB references, in-field calibration validated. The South-Asia template; but Clarity nodes are premium ($300+), not the sub-$40 class.

### D. Bangladesh-specific (the direct competitive field)
- **Hossain et al. 2025, ACS ES&T Air 2(9):1904** — THE key local paper: 10 PurpleAir PA-II-SD (dual PMS5003) co-located vs BAM-1020 in Dhaka across dry AND wet seasons, locally derived calibration models. **Gap:** premium PurpleAir only; PM only; no gases; no power/outage analysis. Your sub-$40 PMS5003-class unit in the >200 µg/m³ Dhaka regime is genuinely untested.
- **Indoor PM2.5 Dhaka:** 17-home indoor–outdoor study (Atmos. Environ. 2025) + 43-home 24-h study (2024). Indoor PM2.5 in Dhaka homes is covered.
- **CUPI-G 2025** — low-cost multi-pollutant device (PM2.5, CO, NO, NO2, O3) validated at residential/near-road Dhaka sites. **Implication:** do NOT claim "first low-cost gas measurement in Dhaka".
- **DoE CAMS:** 16→31 real-time stations; Dhaka has 3; hourly data Nov 2012–Jan 2025 published on Mendeley (1.37M rows); measures PM2.5, PM10, SO2, CO, NOx, O3. **Gap:** no bulk API, 3 stations for 20M+ people, no NH3/BC, big data gaps.
- **JKKNIU 2026 prototype** — solar ESP32-S3 AQ monitor with sensor-health tracking; explicitly notes most IoT AQ systems "rarely say how reliable their own sensors are". Unvalidated prototype — confirms the local interest and the local gap.
- **US Embassy monitor:** defunded March 2025 (last data 2025-03-04); CREA quantified health impact of PM2.5 (102,456 deaths/yr nationally; AQI 622 worst day Jan 2025) but no one has demonstrated the LCS replacement path. This is your timely motivation.
- **Brick kilns:** 30–47% of dry-season Dhaka PM2.5 (Begum et al.; World Bank); 2018 18-kiln stack study (research-grade only); Science 2025 intervention trial. **Gap:** zero low-cost source-network monitoring around kiln clusters.

### E. Dhaka forecasting (crowded — be careful with claims)
LSTM/GRU (ACM 2021), LSTM vs SARIMA (2025), 6-model comparison on DoE stations (2024), BiLSTM-Attention+XGBoost hybrid (BMD journal), 24 deep-learning models (DU MSc thesis 2025). **All train on gap-ridden CAMS/embassy data.** Plain "ML AQI forecast for Dhaka" is NOT novel. Nobody trains on own-sensor LCS data or stress-tests outage-shaped missingness.

### F. Power & network effects on readings (your supervisor's axis)
- Quantified for **data availability**: deSouza et al. (arXiv:2210.14759 / RSC Env. Sci.: Atmos.) — 26.2% of PurpleAir sensor-days missing, "likely due to power outages or loss of WiFi"; McCarron et al. 2026 (Front. Sustain. Cities) — full solar power budgets, 26% of winter days lost power at 30 W panel; Wisconsin DNR 2019 — telemetry-interval fix for completeness.
- **NOT quantified anywhere found:** how power-supply *quality* (voltage ripple, brownouts, USB noise) changes the sensor's *measured values*. Closest work: IEEE 10560531 (2024) "Performance Evaluation of Particulate Matter Low-Cost Sensors Under Varying Power Supply Voltage" — abstract confirms lab tests of sensor response vs supply voltage, full text behind paywall (**obtain and read this before finalizing your novelty claim — it is your closest prior work**). Adjacent only: a 2023 laser-imaging ripple paper; hobbyist ESP32 brownout guides.

---

## 2. Consolidated gap list (brief)

| # | Gap (verified against retrieved literature) | Status |
|---|---|---|
| G1 | Power-supply **quality** → measurement **values** is unquantified; only availability effects are documented | Core novelty candidate (check IEEE 10560531 first) |
| G2 | Network outages reported only as aggregate availability %, never linked causally to calibration validity / forecast degradation; zero Dhaka numbers | Core novelty candidate |
| G3 | RH/hygroscopic corrections calibrated on US/EU aerosol; Dhaka's ~66 µg/m³ annual + brick-kiln/dust regime outside validated ranges; only PurpleAir (premium) locally validated | Strong (your O2 directly targets this) |
| G4 | No published **Bangladesh multi-pollutant ESP32 node with SD+RTC local logging** designed to survive outages; local solar prototype unvalidated | Strong |
| G5 | Papers omit power-architecture ↔ data-completeness reporting (WMO 2024 flags it; nobody fixes it) | Strong (feeds G1/G2) |
| G6 | No >1-year drift/recalibration study of LCS in Dhaka (only one dry+wet-season co-location, PurpleAir) | Medium (90-day window limits you; state as limitation) |
| G7 | Dhaka forecasting trains on gap-ridden reference data; nobody trains on LCS data or tests outage-shaped missingness | Strong (upgrade O3 with this) |
| G8 | Embassy-monitor shutdown unquantified; LCS-replacement feasibility undemonstrated | Timely framing for Introduction |
| G9 | Solar/outage sizing guidance exists for temperate climates only, not Dhaka monsoon + load-shedding | Medium |
| G10 | Bangladesh grid instability is measurable hour-by-hour (PGCB datasets 2015–2026 on Mendeley) but never paired with AQ-network completeness | Ready-made dataset pairing (novel and free) |
| G11 | No low-cost source-impact network around Dhaka brick-kiln clusters (only research-grade stack studies) | Medium (feasible via size-fingerprint metrics, see Report 03) |
| G12 | WSN packet-loss/duty-cycle trade-offs never connected to AQI accuracy at forecast horizons | Weak-medium |

---

## 3. What this means for the thesis

1. Your proposal's core claim (local calibration + forecasting + public tool "post-embassy") stands, **but** plain PM2.5 calibration and plain forecasting are each individually NOT novel — the novelty is in the *combination*, the *sub-$40 hardware class in Dhaka's regime*, and — newly discovered in this review — the **power/network reliability axis (G1+G2+G10)**, which is the strongest verified hole and happens to be exactly what your supervisor told you to follow up.
2. Closest prior works you MUST cite and differentiate: **Hossain et al. 2025** (Dhaka PurpleAir calibration), **IEEE 10560531** (sensors vs supply voltage — get full text), **Barkjohn 2021** (RH correction), **AirQo HardwareX 2023** (low-resource node design), **CUPI-G 2025** (kills any "first gas in Dhaka" claim).
3. Particle-level novelty strategy is separated out in **Report 03**; hardware trust tiers in **Report 05**; the power/network engineering plan in **Report 04**.

**Citation caution:** entries in the raw notes marked *[verify]* had author lists truncated by search snippets — confirm authors/venues from the DOI before citing in the thesis. Do not cite anything you haven't opened yourself.
