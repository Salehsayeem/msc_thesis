# Measurement Map — Prior Work vs Our Project, with Sensor Assignments

**Purpose:** One place that answers three questions — (1) what has ALREADY been measured in air-quality work before us, (2) what WE will measure through this thesis journey, (3) which proven sensor measures what. Grounded in `reports/01–05` (2026-11-13 deep-research, ~100+ verified retrievals) and proposal v2 (`thesis-air-quality-proposal.md`). Created 2026-11-19.

**A note on the common assumption ("CO, CO2, NH2..."):** the standard monitored set is **six** parameters, not five, and CO₂/NH₂ are not in it:
- **CO** ✅ — yes, a criteria pollutant (CAMS + CUPI-G measured it).
- **CO₂** ❌ — a greenhouse gas, not an ambient-AQ criteria pollutant; no Dhaka AQ study measured it. Our ENS160 only gives an **eCO₂ algorithmic proxy index** — never reportable as measured CO₂ (do-not-claim list, proposal §3).
- **NH₂** ❌ — does not exist as a measurable ambient gas (it's an unstable radical). **NH₃** (ammonia) is real but is **not** measured by Dhaka CAMS and is not in our plan.

---

## 1. What was ALREADY measured before us (the accurate list)

### 1a. Reference-grade / regulatory monitoring in Dhaka (DoE CAMS, 3 Dhaka + 31 BD stations, 2012–2025)
| # | Parameter | Notes |
|---|---|---|
| 1 | **PM2.5** | BAM-class reference; the headline Dhaka pollutant |
| 2 | **PM10** | reference-grade |
| 3 | **SO₂** | reference gas analyzer |
| 4 | **NO₂ / NOx** | reference gas analyzer |
| 5 | **CO** | reference gas analyzer |
| 6 | **O₃** | reference gas analyzer |
| + | Met (T/RH/wind) | station-grade |

### 1b. What low-cost / research studies measured in Dhaka–Bangladesh specifically
| Parameter | Study (hardware) | Status |
|---|---|---|
| PM2.5 (outdoor) | **Hossain et al. 2025** (ACS ES&T Air) — 10× PurpleAir PA-II-SD (= 2× PMS5003 each) vs BAM-1020, dry+wet seasons | done — we cannot claim "first" |
| PM2.5 (indoor) | 43-home (2024) + 17-home (2025) Dhaka studies | done — cannot claim |
| PM2.5, CO, NO, NO₂, O₃ | **CUPI-G 2025** (electrochemical gas cells, Dhaka residential/roadside/school sites) | done — gases are validated locally; our gas work stays index-only |
| PM2.5, PM10, AQI (modeling only) | Dhaka forecasting papers 2021–2025 (LSTM/SARIMA/BiLSTM+XGBoost/24 DL models) — on CAMS/embassy data, no own sensors | done — cannot claim "novel AQI forecasting" per se |
| Ultrafine particles (UFP) | **Saha et al. 2024** (BUET, reference CPC, 35 sites) | done, $6k-class hardware |
| Black carbon | prior BC studies in Dhaka (aethalometer-class) | done |
| Size-resolved PM | **only reference-grade APS data from 2006** — no low-cost size-resolved study exists in BD | **GAP → our novelty #1** |
| PM4 + particle number concentration | **never reported for BD ambient air** | **GAP → our novelty #2** |
| Power/network state vs readings | **nobody in the field** (closest: Sitzia et al., IEEE I2MTC 2024 — lab-only, slow undervoltage, PM-only) | **GAP → our novelty #3** |

### 1c. What the global low-cost IoT literature measured (pattern, from Report 02 master table)
- **PM2.5 alone dominates** (Barkjohn/EPA PurpleAir correction; BEACO2N 2024; AirQo; Clarity Kolkata ×20; Delhi networks; deSouza ×11,938 PurpleAir; McCarron 2026 solar).
- **PM10** second (AQ-SPEC evaluations, AirQo). **PM1** logged as a channel but rarely analyzed. **PM4** almost never reported anywhere.
- **Gases** only via electrochemical cells at a few networks (Malings 2019 Pittsburgh: NO/NO₂/O₃/CO; Wei 2019: O₃) + reference stations.
- **TVOC/eCO₂ from MOX sensors: almost never validated** in deployments.
- **Raw size bins / particle-number metrics from IoT nodes: essentially untested** — only count-level validation is Caseiro 2024 (PMS5003 vs Grimm EDM-164, RSC Env. Sci.: Atmos.).
- **NH₃, CO₂: not part of this literature** (agricultural NH₃ sensors exist elsewhere, but not in Dhaka AQ work).

**One-line summary:** before us = **PM2.5 (everywhere), PM10, SO₂/NO₂/CO/O₃ (reference + CUPI-G), UFP/BC (expensive instruments)** — and **nothing** on size bins, PM4/PNC, or power-quality-aware readings in Bangladesh.

---

## 2. What WE will measure through the journey

### 2a. PRIMARY — core thesis data (Unit A + B)
| # | Metric | Framing |
|---|---|---|
| 1 | PM1, PM2.5, PM10 mass (cf1 + atm) | calibration baseline vs CAMS (not novel alone, required) |
| 2 | **Raw-bin number counts N₀.₃, N₀.₅, N₁.₀, N₂.₅, N₅.₀, N₁₀** | data we already receive but everyone discards → **BD-first size-resolved monitoring** |
| 3 | **Coarse/fine fraction** = (PM10 − PM2.5)/PM10 (derived) | road/construction-dust indicator |
| 4 | **PM1/PM2.5 ratio** (derived) | combustion fingerprint (brick-kiln, biomass) |
| 5 | Temp, RH, pressure | hygroscopic-correction features (RQ1) |
| 6 | **TVOC index + NOx index** (ENS160) | qualitative event co-detection only — **index, never concentration** |
| 7 | **eCO₂ index** (ENS160 proxy) | index only — explicitly NOT measured CO₂ |
| 8 | **Supply-voltage telemetry (v5_supply_mv) + power_state + net_state** | the supervisor's axis → novelty #3 |

### 2b. SECONDARY — Unit B additions (SPS30)
| # | Metric | Why |
|---|---|---|
| 9 | **PM4 mass** | never reported for BD ambient → novelty #2 |
| 10 | **Particle number concentration (PNC) + typical particle size** | cross-benchmark vs PMS5003 raw bins — methods contribution |

### 2c. TELEMETRY (every record carries these)
`ts` (DS3231, ±2 ppm) · `wifi_rssi` · `power_state` · `net_state` · `uptime_s` · `reset_reason` · `sensor_fw` (PMS5003 firmware — silent 2021/22 revisions changed bin behavior) · `ens160_flag` (validity gating)

Full schema: `ts, pm10, pm25, pm1, n03, n05, n10, n25, n50, n100, coarse_frac, pm1_pm25_ratio, [pm4, pnc, typ_size], voc_index, nox_index, eco2_idx, temp_c, rh_pct, pres_hpa, v5_supply_mv, wifi_rssi, power_state, net_state, uptime_s, reset_reason, sensor_fw, ens160_flag` (proposal §5.1; server parser must match).

### 2d. EXPLICITLY EXCLUDED (defensible in viva)
| Excluded | Reason |
|---|---|
| UFP < 0.1 µm | CPC hardware $6k+; already surveyed (Saha 2024 BUET) |
| Black carbon | aethalometer $3–5k; no validated sub-$500 sensor |
| True SO₂/NO₂/CO/O₃ concentrations | CUPI-G validated exactly this in Dhaka; electrochemical LCS weak + import-only |
| Measured CO₂ | eCO₂ is algorithmic — index only |

---

## 3. Which sensor measures what (proven / trust-graded)

Trust hierarchy (Report 05): **evaluation-certified (MCERTS/AQ-SPEC) > published peer-reviewed correction > commonly cited > hobbyist analog.**

| Parameter | Sensor | Grade | Why it's PROVEN | Caveat / framing rule | ~BDT (point-in-time) |
|---|---|---|---|---|---|
| PM1/2.5/10 + raw bins | **Plantower PMS5003** | B+ | Most-cited LCS in literature; core of PurpleAir; Barkjohn EPA RH-correction built on it; bin-level validation exists (Caseiro 2024) | RH-biased without correction → that's our calibration chapter; log firmware version | 2,790 (RoboticsBD) |
| PM1/2.5/**4**/10 + PNC + typical size | **Sensirion SPS30** | **A** | **MCERTS-certified**; AQMD lab R²>0.99 vs GRIMM, accuracy 81–96%; field R² 0.83–0.84 | Only evaluation-certified PM sensor buyable inside BD | 3,750 (RoboticsBD, in stock) |
| Temp / RH / pressure | **BME280** | B (ubiquitous) | Standard met sensor in countless deployments | RH ±3% — adequate; SHT41 sharpens it | 421 (TechShopBD) |
| RH / T (high accuracy) | **Sensirion SHT41** | B | ±1.8% RH; feeds Barkjohn-style correction model | Was out of stock at last check — confirm before order | 954 |
| TVOC index / NOx index | **ENS160 + AHT21** | B | Digital MOX, on-chip RH/T compensation, stable baseline (vs CCS811/MQ-135 junk class) | **Index/event-detection only — never concentration**; validity-flag gating; 24 h continuous burn-in, no power cuts | 990 (RoboticsBD) |
| eCO₂ index | ENS160 (same chip) | — | Algorithmic proxy | Report as index only | (same) |
| Timestamp | **DS3231 RTC** | — | ±2 ppm; survives outages | — | 360 |
| Supply voltage | Resistor divider → **ADC1** | — | Custom telemetry = contribution #3 | ADC2 dead during WiFi — must use ADC1; flag <4.6 V, skip <4.5 V (fan-stall guard) | ~৳wiring |
| Connectivity | WiFi (ESP32) + **TTGO T-Call (ESP32+SIM800L)** GSM fallback | — | 2G blanket coverage; sunset Dec 2029 = safe through thesis | — | 650 / 2,550 |

### Deliberately NOT used (know why for the viva)
| Sensor | Why rejected |
|---|---|
| SDS011 | Grade C — R²~0.72, PM10 unreliable, overestimates at high RH; not stocked in BD |
| MQ-135 | Uncompensated heated SnO₂ — qualitative demo only, never thesis data |
| CCS811 | Documented drift/lock-up; costs MORE than ENS160 |
| Electrochemical CO/NO₂/O₃ cells (DFRobot SEN0321 etc.) | Import-only ~$50–85 each; CUPI-G already validated gases in Dhaka → low novelty per taka |
| Alphasense OPC-N3 | ~$500; field PM2.5 R² only 0.44–0.64 |
| Sharp GP2Y1010 / DSM501A | Toy class |
| SEN55 | Good (A, SPS30 core) but import-only — SPS30+SHT41 covers it cheaper locally |

---

## 4. Delta view — ours vs prior (the novelty in one table)

| Parameter | Before us | We measure | Newness |
|---|---|---|---|
| PM2.5 | extensively (Hossain 2025 etc.) | ✅ but as baseline | none alone — calibration model for sub-$40 class in Dhaka IS new |
| PM10 | reference + AirQo | ✅ baseline | — |
| PM1 | logged, rarely analyzed | ✅ + PM1/PM2.5 ratio as combustion fingerprint | analysis-level new for BD |
| Raw size bins | only APS 2006 (reference, BD) | ✅ N₀.₃–N₁₀ continuous | **BD-first (novelty #1)** |
| Coarse/fine fraction | not for BD | ✅ derived | BD-first |
| PM4 | almost never, anywhere | ✅ SPS30 | **BD-first ambient (novelty #2)** |
| PNC + typical size | not for BD ambient | ✅ SPS30 | **BD-first (novelty #2)** |
| TVOC/NOx/eCO₂ | almost never validated | ✅ index-only, gated | framed honestly as indices |
| SO₂ | CAMS only | ❌ excluded | CUPI-G/CAMS cover it |
| True gases CO/NO₂/O₃ | CUPI-G 2025 | ❌ excluded (indices instead) | deliberately not claimed |
| CO₂ / NH₃ | nobody (not criteria pollutants here) | ❌ (eCO₂ index only) | correct framing = viva protection |
| Supply voltage / power state | **nobody** (Sitzia 2024 = lab, PM-only) | ✅ every record | **first field, voltage-aware (novelty #3)** |
| Network state + outage-gap forecasting | availability % only (deSouza/AirQo) | ✅ + outage-shaped-gap stress test | first |

**Evidence pointers:** `reports/01` (lit review + gaps) · `reports/02` (who-measured-what master table) · `reports/03` (particle-set decision) · `reports/05` (sensor trust tiers + BD stock) · proposal v2 §3 (do-not-claim list), §5.1 (schema). Raw URLs: `research-notes/`.
