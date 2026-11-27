# Report 02 — Which Particles Existing Work Analyzed, and What Sensors/Devices They Used

**Date:** 2026-11-13 · This is the "who measured what, on what hardware" extraction from the literature review. Every row came from a retrieved source (raw notes: `research-notes/agent1-lit-review-raw.md`). `nr` = not reported in retrieved text.

---

## 1. Master table — particles vs hardware in existing work

| Study (year) | Location | Particles/species analyzed | PM sensor | Gas/env sensors | MCU / device | Connectivity | Power | Validation ("test case") |
|---|---|---|---|---|---|---|---|---|
| Barkjohn 2021 / 2022 (EPA correction) | USA-wide | PM2.5 | PurpleAir PA-II (2× PMS5003) | — | PurpleAir internals (nr) | WiFi | Mains 5 V USB | Co-location vs FEM/FRM AQS network → RH-correction equation |
| BEACO2N Plantower study 2024 | San Francisco/LA | PM2.5 | PMS5003 ×10 | — | nr | WiFi | Mains | Seasonal co-location vs EPA AQS; kappa-Köhler correction |
| AQ-SPEC evaluations (2015–ongoing) | California lab+field | PM2.5, PM10 | SPS30, SDS011, PMS5003, most brands | some gas sensors | nr | nr | Mains | Lab chamber + field co-location vs BAM/gravimetric |
| Malings 2019 (RCP network) | Pittsburgh | PM2.5, NO, NO2, O3, CO | multiple LCS | electrochemical cells | nr | WiFi/cellular | Mains | Co-location vs reference; cross-node model transfer |
| Plantower revision study 2023 | Lab, USA | PM2.5 (+bin behavior) | PMS5003 old vs "PMS-U" revision | — | — | — | Mains | Lab comparison old vs new hardware revision |
| RSC 2024 bin study (Caseiro et al.) | Field | **PM number/size from raw bins** | PMS5003 vs Grimm EDM-164 | — | — | — | Mains | Count-level comparison vs reference OPC across size bins |
| AirQo nodes 2023 / pipeline 2025 | Kampala + Uganda/Kenya/Nigeria | PM2.5, PM10 | custom AirQo kit | — | custom | GSM/WiFi | **Solar/battery** | Network calibration + **monthly data-availability %** |
| Kolkata Clarity network 2023 | Kolkata | PM2.5 | Clarity Node-S ×20 | (+ optional NO2/O3 modules) | Clarity internals | Cellular | Solar/battery option | 3 co-locations vs WBPCB references |
| Delhi LCS studies 2019/2023 | Delhi | PM2.5 | LCS network | nr | nr | nr | nr | GP dynamic calibration; MERRA-2 proxy calibration |
| **Hossain 2025 (key local)** | **Dhaka** | **PM2.5** | **PurpleAir PA-II-SD ×10 (2× PMS5003 each)** | — | PurpleAir internals | WiFi (PurpleAir map) | Mains | **Co-location vs BAM-1020, dry AND wet seasons, local models** |
| Dhaka indoor studies 2024/2025 | Dhaka homes | PM2.5 (indoor+outdoor) | PurpleAir / low-cost PM | — | nr | WiFi | Mains | Indoor–outdoor characterization, calibrated |
| CUPI-G 2025 | Dhaka | PM2.5, CO, NO, NO2, O3 | PM channel + **electrochemical gas cells** | CO/NO/NO2/O3 cells | integrated | cellular | battery | Validation at residential + near-road + education sites in Dhaka |
| DoE CAMS (2012–2025) | Dhaka (3) + BD (31) | **PM2.5, PM10, SO2, CO, NOx, O3 + met** | BAM-class reference | reference-grade gas analyzers | station-grade | — | Grid | Reference-grade itself |
| ESP32-LoRa rural design 2026 (IEEE 11468017) | South Asia context | PM2.5, T/RH/P | PMS7003 | BME280 | **ESP32 + LoRa** | LoRa + gateway | nr | Architecture only, no accuracy validation |
| Solar LoRaWAN LCS 2025 (Sensors 25:1614) | Smart city | PM | LCS prototype | — | nr | LoRaWAN | **Solar** | vs Palas Fidas Frog (reference OPC) |
| Solar ESP32 system 2023 (Springer) | nr | AQ parameters | nr | nr | nr | nr | Solar + 34 h battery | Energy budgeting only |
| Wei 2019 solar monitor | Hong Kong | PM2.5, O3 | low-cost modules | O3 module | nr | cellular | **Solar, 16 months** | R²=0.74 PM2.5 vs regulatory over 1 yr |
| McCarron 2026 solar PurpleAir | UK (temperate) | PM2.5 | PurpleAir PA-II-SD | — | PurpleAir | WiFi | **Solar (30–60 W), power budgets + outage %** | Power-availability quantification, not accuracy |
| PurpleAir degradation study (deSouza, arXiv:2210.14759) | multi-city | PM2.5 | PurpleAir ×11,938 | — | PurpleAir | WiFi | Mains + some solar | 12M measurements; **26.2% missing days attributed to power/WiFi loss** |
| JKKNIU 2026 prototype | Bangladesh | PM + gas suite + sensor health | PM sensor suite | gas suite | **ESP32-S3** | WiFi (offline-capable) | **Solar** | Prototype only — no calibration validation |
| Dhaka forecasting papers 2021–2025 | Dhaka | PM2.5, PM10, AQI (from reference data) | none (uses CAMS/embassy data) | — | — | — | — | Model-vs-model comparison (LSTM/SARIMA/XGBoost/24 DL models) |
| IEEE 10560531 (2024) — **closest to power axis** | Lab | PM | multiple low-cost PM sensors | — | — | — | **Controlled variable supply voltage** | Lab test of sensor response vs supply voltage (paywall — obtain) |

---

## 2. Patterns (the brief answers you asked for)

**Did they run test cases on particles?**
- **Yes — but only for PM2.5 (and sometimes PM10), and only against reference BAM/gravimetric monitors via co-location.** That is the accepted "test case" in this field: AQ-SPEC-style lab chamber tests + field co-location.
- Gas sensors rarely get rigorous co-location validation in IoT papers (exception: CUPI-G in Dhaka; Malings 2019 Pittsburgh).
- **Particle NUMBER / size-bin metrics: essentially untested on deployed IoT nodes** — the only rigorous count-level PMS5003 validation found is the RSC 2024 methods paper. No IoT deployment paper uses raw bins as a validated output.
- PM4: reported in almost no ambient study anywhere. PM1: reported as a channel but rarely analyzed.

**Which particles did they analyze?**
- Overwhelmingly **PM2.5 alone** (calibration + exposure + forecasting). PM10 second. Gases (CO/NO2/O3/SO2) only at reference stations, CUPI-G, and a few electrochemical networks. **TVOC/eCO2 from MOX sensors (ENS160-class): almost never validated.** PM4, particle number concentration, and size distribution: effectively absent from low-cost IoT literature.

**What hardware did they use to find those particles?**
- PM sensor: **Plantower PMS5003 family dominates** (directly, or inside PurpleAir). Alternatives seen: PMS7003, SDS011, SPS30, Clarity, AirQo custom, OPC-N3-class.
- MCU: early papers Arduino/ESP8266 → **ESP32 is now the default** (one ESP32-S3 in BD); Raspberry Pi appears as server/gateway, not sensor node.
- Connectivity: **WiFi first**; GSM/cellular in low-resource networks (AirQo, Clarity); LoRa/LoRaWAN for rural/off-grid designs.
- Power: **mains USB dominates**; solar+battery for off-grid designs (AirQo, Wei 2019, McCarron 2026, JKKNIU). Almost nobody reports power quality, and nobody pairs power telemetry with readings.

**Raw notes for every URL and the entries needing author verification:** `research-notes/agent1-lit-review-raw.md` (Sections A–E).
