# Report 05 — Sensor Options: Trust Grades, Acceptance Value, Bangladesh Availability

**Date:** 2026-11-13 · Answers: "which sensors raise trust/acceptance, and what's actually buyable in Bangladesh?" Evidence: live shop pages + evaluation reports fetched (`research-notes/agent3-sensors-bangladesh-raw.md`). Prices are point-in-time; UNVERIFIED items were not confirmed on a live page.

---

## 1. Trust tiers (what makes a reading "believable" in a thesis)

The acceptance hierarchy your examiners will apply: **evaluation-certified sensors (MCERTS / AQ-SPEC-tested) > sensors with published peer-reviewed correction equations > commonly-cited sensors > hobbyist analog sensors.**

| Sensor | Trust grade (evidence) | Adds to thesis | BD availability | ~BDT |
|---|---|---|---|---|
| **Sensirion SPS30** | **A** — MCERTS-certified; AQMD lab R²>0.99 (PM1/2.5 vs GRIMM), accuracy 81–96%; field R² 0.83–0.84 | **PM4 + particle number concentration + typical size** (unlocks novelty claim #2 in Report 03); premium cross-validation channel beside PMS5003 | **YES — in stock, RoboticsBD ৳3,750** | 3,750 |
| Sensirion SEN55 | A — SPS30 PM core + T/RH + VOC/NOx Index | All-in-one; but import-only and robu.in out of stock | NO — import | ~5,000–6,300 shipped |
| PurpleAir PA-II architecture | A — Barkjohn EPA correction | It's just 2× PMS5003 — you can replicate the redundancy DIY | DIY: 2× PMS5003 in stock | 5,580 |
| **PMS5003** | B+ — most-cited low-cost PM (PurpleAir's core); RH-biased without correction | Literature comparability + raw size bins (Report 03) | **YES — in stock** (RoboticsBD ৳2,790, itforbd ৳2,750, Daraz) | 2,790 |
| PMS7003 / PMSA003 | B — same Plantower family | Compact alternates, I2C option (PMSA003I) | YES — in stock (RoboticsBD) | 2,450 / 3,350 |
| Cubic PM2008/2012, HPMA115S0 | B — AQMD/VAQUUMS evals | Alternate-vendor cross-check | NO — import | $18–50 |
| SDS011 | C — R²~0.72, overestimates at high RH, PM10 unreliable | Only as a cheap second channel; NOT FOUND in BD | NO | ~$15–20 |
| Alphasense OPC-N3 | A− (24 size bins, but field PM2.5 R² 0.44–0.64) | Size-resolved alternative | NO — import | ~$500 |
| **ENS160+AHT21** | B — digital MOX with on-chip RH/T compensation, stable baseline | TVOC/NOx-index event detection (keep it) | **YES — in stock ৳990** (RoboticsBD) | 990 |
| SGP41 | B — dedicated VOC **+ NOx index** | NOx sensitivity ENS160 lacks; novel angle for Dhaka traffic | YES — in stock ৳1,850 | 1,850 |
| BME688 | B — needs Bosch BSEC library | Redundant if ENS160 kept | YES — ৳2,788 | — |
| CCS811 | C — documented drift/lock-up; costs MORE than ENS160 | Avoid | ৳2,099 | — |
| MQ-135 | C — uncompensated heated SnO₂, qualitative only | Demo only, never thesis data | ৳150–175 | — |
| Electrochemical O3/NO2/CO (DFRobot SEN0321, SPEC DGS) | B — factory-calibrated, temp-compensated | True ppb gas — but import-only AND CUPI-G already validated gases in Dhaka (Report 01) → low novelty per taka | NO — import | ~$50–85 |
| **SHT41** (RH/T) | B — ±1.8% RH vs BME280's ±3% | Sharper RH input for the Barkjohn-style correction chapter | YES — ৳954 but out of stock at check | 954 |
| Sharp GP2Y1010 / DSM501A | — | Not thesis-grade | available | avoid |

**Support hardware (all verified in BD):** ESP32 DevKit V1 ৳525–650 · BME280 ৳421 (TechShopBD) · DS3231 ৳360 · microSD module ৳70–90 + 16 GB card ~৳300–450 · TP4056 ৳29–32 · LM2596 buck ৳90 · 18650 ৳200–350 · supercap 5–6.8 F ~৳100–300 · mini solar 6 V ~৳290–350.

**Connectivity:** GSM fallback — **TTGO T-Call (ESP32+SIM800L integrated, ৳2,550, in stock TechShopBD)** is the cleanest node; bare SIM800L ৳429–650. 2G coverage is blanket in Dhaka; 2G sunsets Dec 2029 (fine for the thesis window). SIM7000G/NB-IoT: not stocked in BD, coverage unverified — skip. LoRa (RA-02 ৳745–890): only worth it for multi-node zero-data-cost surveys and needs your own gateway — not now. ESP32-C6 doesn't solve WiFi dependence — skip.

---

## 2. The recommended build (two configurations)

### Basic unit — your current plan, validated (~৳6,000–7,200 ≈ $50)
ESP32 (৳650) + PMS5003 (৳2,790) + BME280 (৳420) + ENS160+AHT21 (৳990) + DS3231 (৳360) + SD module+card (৳490) + PMS adapter (৳100) + power bits (TP4056 ৳32 + LM2596 ৳90 + 18650 ৳280) + enclosure/wiring ~৳400.
→ Fully supports novelty claims #1 (raw-bin size metrics) and #3 (power/network telemetry), plus O2 calibration.

### Upgraded unit — recommended if budget allows (~৳13,500–15,000 ≈ $111–123)
Basic + **SPS30 (৳3,750)** + SHT41 (৳954) + **TTGO T-Call as unit #2's brain (৳2,550)**.
→ Adds novelty claim #2 (PM4/PNC first for Bangladesh), a certified-sensor cross-validation chapter (PMS5003 vs SPS30 vs CAMS — mirrors exactly how AQ-SPEC/Barkjohn-grade papers are structured), better RH for the correction model, and GSM-backed data completeness (feeds Report 04's E2/E3).
SEN55-import variant (replaces SPS30+SHT41): ~৳13,000–14,500 — only worth it if you want the integrated VOC/NOx index inside the same package; you already have ENS160 for indices.

**Why SPS30 is the single highest-value addition:** it's the only evaluation-certified PM sensor buyable inside Bangladesh, it emits PM4 + number concentration + typical size (three never-reported-for-BD metrics) over the same I2C/UART you already wired for, and having two independent PM principles (Plantower laser-scattering + Sensirion contamination-resistant design) side-by-side is precisely the dual-sensor architecture that made PurpleAir papers credible. You run one basic unit as the field node and keep the SPS30 pair for co-location + the bench stress tests (Report 04 E1).

## 3. What NOT to spend on
- Electrochemical gas cells (import cost, CUPI-G already covered the novelty), CCS811/MQ-135 as data sources, ESP32-C6, SIM7000G, OPC-N3 ($500 for weak field R²), Sharp GP2Y (toy class).
