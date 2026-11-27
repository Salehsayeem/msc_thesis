# Report 03 — Which Particles We Will Analyze (Determined for Maximum Novelty)

**Date:** 2026-11-13 · Decision document: this fixes the thesis's particle/metric set so every claim maps to a verified gap. Evidence: `research-notes/agent4-particle-novelty-raw.md` (34 targeted searches; each gap verified by negative search).

---

## 1. The decided measurement set

### PRIMARY (core thesis data — all from hardware you already planned)
| Metric | Source | Why it's in |
|---|---|---|
| PM1, PM2.5, PM10 mass | PMS5003 | Baseline needed for calibration vs CAMS (not novel alone, but required) |
| **Raw-bin number counts N₀.₃, N₀.₅, N₁.₀ (and 2.5/5/10)** | PMS5003 UART frames — data you already receive but everyone else discards | **Verified BD gap:** no low-cost size-resolved study exists in Bangladesh. Caseiro 2024 (RSC Env. Sci.: Atmos.) shows bin-derived number metrics are usable as semi-quantitative outputs |
| **Coarse/fine fraction = PM10−PM2.5** | derived | Dust indicator (road/construction dust is a top Dhaka source) |
| **PM1/PM2.5 ratio** | derived | Combustion (brick-kiln, biomass) fingerprint |
| Temp, RH, pressure | BME280 | Hygroscopic correction features (your O2) |
| TVOC index + NOx index (qualitative) | ENS160 | Event co-detection (coil/incense/combustion); MUST be framed as index, not concentration |
| **Supply-voltage telemetry + power/network state flags** | voltage divider → ADC1 + firmware | The supervisor's axis; nobody logs this alongside readings (see Report 04) |

### SECONDARY (one added sensor unlocks a second novelty claim)
| Metric | Source | Why |
|---|---|---|
| **PM4 mass** | **Sensirion SPS30 — ৳3,750, IN STOCK at RoboticsBD** (MCERTS-certified, gives PM1/2.5/4/10 + number concentration + typical size); alternative: SEN55/SEN65 (import ~$40–60, adds internal T/RH + VOC/NOx indices) | Almost never reported in ambient studies anywhere; **never for Bangladesh** |
| **Particle number concentration + typical particle size** (sensor-reported) | SPS30 (same outputs as SEN55 for PM) | Benchmark against PMS5003 raw bins — a methods contribution in itself |

### EXPLICITLY EXCLUDED (with defensible justification for your viva)
| Excluded | Why |
|---|---|
| Ultrafine particles <0.1 µm | Needs CPC-class hardware ($6k+); already surveyed in Dhaka by BUET-led CPC study (Saha et al. 2024, 35 sites) — so both unaffordable AND not novel |
| Black carbon | microAeth-class ($3–5k); already measured in Dhaka by research groups; no validated sub-$500 sensor exists |
| Electrochemical SO2/NO2/CO/O3 | CUPI-G already validated exactly this in Dhaka (2025); electrochemical LCS reliability is weak anyway |
| "Measured CO2" | ENS160's eCO2 is an algorithmic proxy — report only as eCO₂ index or omit |

---

## 2. The three novelty statements you can defend

1. **Size-resolved low-cost monitoring, first for Bangladesh:** raw-bin-derived particle-number metrics + coarse/fine + PM1/PM2.5 ratios from PMS5003 on ESP32, logged continuously across dry/wet seasons in Dhaka, used to fingerprint brick-kiln-season vs road-dust vs combustion regimes. *(Verified gap: negative searches found no BD low-cost bin study; only reference-grade APS data from 2006 exists locally.)*
2. **First PM4 + particle-number-concentration report for ambient air in Bangladesh** (SEN55/SEN65), cross-benchmarked against co-located PMS5003 and DoE CAMS PM2.5. *(Verified gap: PM4/PNC never reported for BD ambient.)*
3. **Power/network-state-aware monitoring:** first deployment logging supply voltage + network state alongside every reading, quantifying how power-source state and outage patterns affect reading stability and data completeness in a load-shedding-prone city (see Report 04 for the experiment design). *(Update 2026-11-16: the one prior controlled study — Sitzia et al., IEEE I2MTC 2024 — is lab-only, slow undervoltage, PM-only; our claim narrows to ripple/fast brownouts, gas sensors, voltage-aware QC flag, field validation. Details: reports/07.)*

Indoor add-on (optional, cheap, high-interest): continuous in-situ capture of mosquito-coil/incense events in your own home with size-shift + TVOC co-spike — BD coil studies are chamber-only, so real-home continuous data is open. Use as a chapter section or conference paper, not the core.

---

## 3. Do NOT claim (already done — protects you in the viva)

- "First PM2.5 monitoring / calibration in Dhaka" — PurpleAir studies (Hossain 2025) cover it.
- "First indoor PM2.5 in Dhaka homes" — 17-home (2025) and 43-home (2024) studies exist.
- "First ultrafine / particle-count survey in Dhaka" — BUET CPC study 2024.
- "First low-cost gas sensing in Dhaka" — CUPI-G 2025. Also CAMS already measures SO2/NOx/CO/O3, so "gases unmonitored in BD" is false.
- "Novel AQI forecasting for Dhaka" — LSTM/SARIMA/24-DL-model papers exist. **Your forecasting novelty = trained on your own size-resolved sensor data + robustness to outage-shaped gaps** (nobody has done that).
- Source apportionment percentages (brick kilns 30–47% etc.) — established by Begum & Hopke PMF work; you *detect regimes*, you don't re-derive SA.

## 4. Data-schema changes this forces (firmware + analysis)

`ts, pm10, pm25, pm1, n03, n05, n10, n25, n50, n100, coarse_frac, pm1_pm25_ratio, [pm4, pnc, typ_size if SEN55], voc_index, nox_index, eco2_idx, temp_c, rh_pct, pres_hpa, v5_supply_mv, wifi_rssi, power_state, net_state, uptime_s, reset_reason, sensor_fw, ens160_validity_flag`

Notes: log PMS5003 **firmware version** (silent 2021/2022 hardware+firmware revisions changed bin behavior); discard ENS160 validity-flag 1/2 data; treat bin-derived numbers as semi-quantitative; expect coarse-bin undercounting during dust events (AMT 2023/2026) — report it, don't hide it.
