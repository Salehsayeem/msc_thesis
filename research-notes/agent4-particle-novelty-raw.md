# Particle & Metric Novelty Research — Low-Cost AQ IoT Dhaka (2026-11-13)

Compiled by research agent, 34 searches/article retrievals. Only cited sources actually retrieved.

## 1. Baseline everyone measures (confirmed)
- DoE Bangladesh CAMS: 6 criteria pollutants PM2.5, PM10, SO2, CO, NOx, O3; network grew 11 -> 16 real-time -> 31 CAMS/C-CAMS (DoE monthly reports 2025/2026; UNESCAP RAPAP presentation). Sources: https://objectstorage.ap-dcc-gazipur-1.oraclecloud15.com/n/axvjbnqprylg/b/V2Ministry/o/office-doe/2026/6/9d1016f6-54b7-4e69-9942-3f64fd228c61.pdf ; https://www.unescap.org/sites/default/d8-files/event-documents/Session 2a_RAPAP Presentation_Bangladesh.pdf ; https://www.envirotech-online.com/news/portable-field-testing/43/international-environmental-technology/bangladesh-redefining-air-quality-monitoring-developing-nations/65436
- Hourly CAMS dataset (Nov 2012–Jan 2025, 1.37M rows) public on Mendeley: https://data.mendeley.com/datasets/hwmzyh5w4w/1
- BAAQS: PM2.5 65 / PM10 150 µg/m³ (24h), 2022 revision under Air Pollution (Control) Rules 2022: https://objectstorage.ap-dcc-gazipur-1.oraclecloud15.com/n/axvjbnqprylg/b/V2Ministry/o/office-doe/2024/12/014a6e225cf849098389d835538afdc9.pdf
- Low-cost PM2.5 already well covered in Dhaka: PurpleAir indoor–outdoor, 17 homes, both seasons (Atmos. Environ. 2025): https://www.sciencedirect.com/science/article/pii/S1352231024006204 (PDF: https://depts.washington.edu/airqual/Marshall_189.pdf); 43-home 24-h indoor PM2.5: https://www.sciencedirect.com/science/article/pii/S2950362024000535; PurpleAir calibration vs BAM-1020 in Dhaka (dry+wet seasons): https://pubs.acs.org/doi/10.1021/acsestair.5c00105
- TVOC/eCO2 baseline: ENS160 outputs TVOC + algorithmic eCO2 proxy (NOT measured CO2): https://www.sciosense.com/wp-content/uploads/2023/12/ENS160-Technical-Article.pdf ; datasheet: https://cdn.sparkfun.com/assets/9/f/e/9/c/ENS160_datasheet.pdf

## 2. Rarely measured metrics + feasibility
### 2a. PMS5003 raw bins (0.3/0.5/1.0/2.5/5.0/10 µm cumulative counts)
- Key methods paper: Caseiro, Schmitz & von Schneidemesser 2024, Environ. Sci.: Atmos. 4, 1183 (RSC, field vs Grimm EDM-164): https://pubs.rsc.org/en-us/content/articlelanding/2024/ea/d4ea00086b — PM mass in 3 fractions computed from 6 bins via black-box; number-size agreement spans orders of magnitude; number "can be constrained as a function of the reported number"; recommendation: use PMS5003 for PM mass in smaller bins, treat number data as semi-quantitative.
- Response-function study: He et al. 2019 Aerosol Sci. Technol.: https://www.tandfonline.com/doi/full/10.1080/02786826.2019.1696015
- 2022 firmware change cut >0.3 µm bin counts by ~3x — log firmware/version: https://www.sciencedirect.com/science/article/pii/S0021850223001210
- Coarse-mode undercount during dust (PM10 underestimated when PSD dominated by >1 µm): https://amt.copernicus.org/articles/19/1077/2026/ ; PMS5003 missed large fraction of coarse particles in desert dust while OPC-N2 agreed with GRIMM: https://amt.copernicus.org/articles/16/2455/2023/
- Dhaka/Bangladesh low-cost raw-bin size-distribution study: NOT FOUND in any search (only RoboticsBD store listing). Only reference-grade PSD in Dhaka: Salam et al. 2012, APS, Jan–Apr 2006, coarse-mode: https://www.sciencedirect.com/science/article/pii/S1352231012004736 — VERIFIED GAP (low-cost, current, number-resolved).
### 2b. Sensirion SEN55/SEN65 (PNC + typical size + PM4)
- SEN55 datasheet: PM1/2.5/4/10 (PM4 = 0.3–4.0 µm), number concentration + typical particle size via I2C (read app note): https://www.alldatasheet.com/html-pdf/1462686/SENSIRION/SEN55/3419/6/SEN55.html ; https://sensirion.com/media/documents/DC018826/637B94B8/Sensirion_SEN5x_Read_Mass_and_Number_Concentrations.pdf ; SEN65: https://sensirion.com/products/catalog/SEN65
- SPS30 PNC field evaluations (international, none Bangladesh): https://www.mdpi.com/2071-1050/18/16/8097 ; https://www.mdpi.com/1424-8220/23/17/7657 ; community CPC+OPC+SPS30 field eval: https://www.tandfonline.com/doi/full/10.1080/02786826.2025.2590103
- PM4: reported in almost no ambient study; device-level examples only (solar SEN55 kit: https://www.sciencedirect.com/science/article/pii/S2950345025000053; Ethiopian SPS30/SEN55 preprint focuses PM2.5: https://egusphere.copernicus.org/preprints/2026/egusphere-2026-2537/). VERIFIED GAP in Bangladesh.
### 2c. Ultrafine <0.1 µm — OUT OF BUDGET, and already surveyed in Dhaka
- Saha et al. 2024 Atmos. Environ. 327:120497 (BUET/UW/CMU): PNC at 35 Dhaka sites 2020–22 with research-grade MAGIC 200P water CPC (5 nm cut); urban bg 20–30k #/cm³; PNC/PM2.5 slope 600 vs Pittsburgh 1600 → Dhaka PM2.5 dominated by larger accumulation-mode solid-fuel/dust particles: https://www.sciencedirect.com/science/article/pii/S1352231024001729 (full PDF retrieved: https://depts.washington.edu/airqual/Marshall_184.pdf)
- Also in-vehicle UFP Dhaka: https://www.sciencedirect.com/science/article/pii/S1352231024000153 ; transport modes: https://www.researchgate.net/publication/367000940_Comparison_of_Ultrafine_Particles_Exposure_in_Different_Transportation_Modes_in_Dhaka_City
- Cost of entry: TSI P-Trak 8525 (0.02–1 µm) is rental/quote class (~US$6k+): https://tsi.com/products/indoor-air-quality-meters-instruments/indoor-air-quality-meters/p-trak-ultrafine-particle-counter-8525/ ; https://www.pine-environmental.com/products/tsi_8525_p-trak_ultra_fine_par . NOTE: Alphasense OPC-N3 is an OPC (0.35–40 µm, 24 bins), NOT a UFP counter: https://www.alphasense.com/products/view-by-target-gas/opc-n3 — it cannot reach <0.1 µm either. Optical LCS stops at ~0.3 µm nominal. Exclude UFP.
### 2d. Black carbon — OUT OF BUDGET
- Instrument class: microAeth MA200, 5-wavelength wearable aethalometer: https://aethlabs.com/products/ma200 (class pricing ~US$3–5k; quote-only distributors). BC IS already measured in Dhaka by research groups (BC vehicle contribution fell after 2003 CNG adoption): https://www.sciencedirect.com/science/article/pii/S1309104215304025 . No validated sub-$500 BC sensor exists. Exclude, justify on cost + prior research coverage.

## 3. Bangladesh source fingerprints (what a cheap node can see)
- Brick kilns: 30–47% of Dhaka PM2.5 in dry season (Begum et al. 2014; World Bank/JSTOR: https://www.jstor.org/stable/pdf/resrep16347.7.pdf ; urbanemissions 30–40%: https://urbanemissions.info/cities/dhaka-bangladesh/ ; vehicles 22%, kilns 36% per https://www.sciencedirect.com/science/article/pii/S2405844024014518 ). Kilns operate Oct–Mar, ~1000+ kilns in Greater Dhaka (https://link.springer.com/article/10.1007/s11869-012-0187-2). Kiln PM is sulfate+ammonium-rich (NAMaSTE PM1 speciation: https://repository.library.noaa.gov/view/noaa/21596 ) → SO2/SO4-rich + accumulation-mode fingerprint; stack PSD measured in 2009 study (https://link.springer.com/article/10.1007/s10661-009-1285-y). Detectable via: fine-mode mass rise + winter timing + PM1/PM2.5 shift.
- Road/construction dust: coarse-dominated; PM10−PM2.5 (coarse fraction) is the dust indicator; PMS5003 undercounts coarse → apply AMT 2026 correction or treat qualitatively.
- Solid fuel/biomass/waste burning: fine mode; Saha 2024 slope analysis (wood-smoke/dust-like PNC-per-mass) confirms dominance over traffic in Dhaka.
- Mosquito coils: one coil ≈ PM2.5 mass of 75–137 cigarettes (Liu et al. 2003: https://pubmed.ncbi.nlm.nih.gov/12948883/ ; https://www.jstor.org/stable/3435458); indoor PM2.5+CO ventilation study CHEST 2015: https://www.sciencedirect.com/science/article/pii/S0012369215001099 ; chamber EFs PM1/PM2.5/PM5 = 1.0–6.3 / 7.2–37.3 / 7.2–106.4 mg/h (https://link.springer.com/article/10.1007/s12647-021-00474-w). BANGLADESH: KUET 2018 chamber study (VOC 71–83%): https://iccesd.kuet.ac.bd/2018/Papers/r_p4908.pdf ; 2026 BD study on insecticide efficacy + indoor AQ: https://www.sciencedirect.com/science/article/pii/S2950362026000366 → chamber/efficacy covered; CONTINUOUS in-situ home event capture with size resolution = still open.
- Incense: mass PSD 0.06–2.5 µm, peak 0.26–0.65 µm (https://www.sciencedirect.com/science/article/pii/S0048969702000438); nanoparticle dynamics study (https://link.springer.com/article/10.1007/s11869-023-01474-2) → bin shift + TVOC co-spike detectable.
- Sea salt: >80% coarse; proper quantification needs Na+/Cl− chemistry (https://pmc.ncbi.nlm.nih.gov/articles/PMC11097965/); Dhaka filter-based SA did resolve a sea-salt factor (https://www.sciencedirect.com/science/article/pii/S2212095521000341); Chittagong chloride deposition (wet candle) corrosion study exists (https://www.academia.edu/48415651/). Low-cost optics see only coarse bulk — LOW novelty, state honestly.
- Source apportionment canon (Begum & Hopke PMF: wood burning, soil, brick kiln, road dust, vehicles, sea salt): https://aaqr.org/articles/aaqr-17-12-ac3-0604 ; https://link.springer.com/article/10.4209/aaqr.2009.12.0082 ; haze sources: https://www.tandfonline.com/doi/full/10.1080/10962247.2013.784716
- PM-ratio source-ID literature basis: global SA reviews (https://www.sciencedirect.com/science/article/pii/S0048969720336111); size-resolved LCS field performance (https://pubs.acs.org/doi/10.1021/acs.estlett.3c00030); LCS real-time source apportionment with ML (https://link.springer.com/article/10.1007/s41810-024-00271-3); microsensor real-time pollutant ID incl. size distributions (https://arxiv.org/html/2503.10724v1)

## 4. Gas species
- CAMS DOES measure SO2/NOx/CO/O3 → a "gases are unmonitored in BD" claim is FALSE. Gaps: only 3 Dhaka stations, no NH3, no BC, no bulk API (NH3+BC named as future inventory priorities in National AQM Plan 2024–2030: https://doe.gov.bd/site/publications/a49b8275-d8eb-4c9a-a15d-cc837b7476e6/bd-National-Air-Quality-Management-Plan-2024-2030 )
- Low-cost electrochemical gases ALREADY VALIDATED in Dhaka: CUPI-G (PM2.5, CO, NO, NO2, O3; residential/near-road/education sites): https://www.sciencedirect.com/science/article/pii/S2590162125000760 (DOAJ: https://doaj.org/article/cd13dae9ae4744ddb84896423530652e; press: https://sustainableconstructionreview.com/2025/12/05/bangladesh-air-quality-breakthrough-low-cost-cupi-g-device-revolutionizes-monitoring/). Also MQ-sensor IEEE Dhaka paper: https://ieeexplore.ieee.org/abstract/document/10939534 → claiming "first low-cost gas measurement in Dhaka" would be false.
- Electrochemical LCS reliability is weak/problematic generally (NO2 LCS review: https://www.sciencedirect.com/science/article/pii/S0269749125007912; field eval AMT 2023: https://amt.copernicus.org/articles/16/3313/2023/) → ENS160 TVOC/NOx-Index best framed as qualitative indices.

## 5. Forecasting
- Dhaka PM2.5/AQI ML forecasting already heavily published (LSTM/SARIMA: https://www.researchgate.net/publication/391325706_AI-Driven_AQI_Predictions_LSTM_And_SARIMA_For_Dhaka ; 6-model DoE-station comparison: https://www.sciencedirect.com/science/article/pii/S2950305124000226 ; LSTM/GRU ACM: https://dl.acm.org/doi/fullHtml/10.1145/3442555.3442582) → plain AQI forecasting NOT novel; forecasting from own size-resolved sensor features is the fresher angle.

## SUMMARY

(a) RECOMMENDED METRIC SET (ranked)
| Rank | Metric | Hardware | Novelty | Verified gap in BD | Key citation |
|---|---|---|---|---|---|
| 1 | PMS5003 raw-bin number metrics: N>0.3/0.5/1.0, coarse/fine fraction (PM10−PM2.5), PM1/PM2.5 ratio | Owned PMS5003 (free) | HIGH | YES — no BD low-cost bin study exists | Caseiro 2024 RSC d4ea00086b |
| 2 | PM4 + sensor PNC (NC_0.5–NC_10) + typical particle size | Add SEN55/SEN65 (~$40–60) | HIGH | YES — PM4/PNC never reported for BD ambient | Sensirion SEN5x app note; MDPI 18:8097 |
| 3 | Size-shift event fingerprinting (coil/incense/dust/kiln) via bins + TVOC/NOx index | ENS160 + bins | HIGH (indoor events) / MED (ambient) | Partial — BD coil studies are chamber-only | Liu 2003; KUET 2018; S11869-023-01474-2 |
| 4 | PM2.5/PM10 + local calibration vs CAMS | Owned | LOW (baseline, needed) | NO — done (PurpleAir studies) | ACSEST Air 5c00105 |
| 5 | SO2/NO2/CO/O3 electrochemical | Not recommended | LOW (done) | NO — CUPI-G validated in Dhaka | S2590162125000760 |
| 6 | UFP <0.1 µm / BC | CPC/MA200 ~$3–8k | — | EXCLUDE (cost); UFP surveyed by BUET 2024 | Saha 2024 120497; aethlabs MA200 |

(b) CANDIDATE NOVELTY STATEMENTS
1. "First size-resolved low-cost measurements in Bangladesh: raw-bin-derived particle number metrics and coarse/fine and PM1/PM2.5 ratios from Plantower PMS5003, continuously logged on ESP32 across dry/wet seasons, used to fingerprint brick-kiln-season, road-dust and combustion regimes."
2. "First reported PM4 and sensor-reported particle number concentration (Sensirion SEN55/65) for ambient air in Bangladesh, benchmarked against collocated PMS5003 and DoE CAMS PM2.5."
3. "First continuous in-situ characterization of indoor combustion events (mosquito coil, incense) in Dhaka homes using size-distribution shifts and VOC-index co-elevation, extending prior chamber-only Bangladeshi coil studies to real households."

(c) NOT NOVEL — DO NOT CLAIM
- PM2.5/PM10 monitoring or calibration vs BAM in Dhaka (PurpleAir studies 2024–2025; Saha/ACS).
- Indoor–outdoor PM2.5 in Dhaka homes (17-home 2025 study; 43-home 2024 study).
- UFP/PNC surveys in Dhaka (BUET-led CPC study 2024; in-vehicle UFP 2024) — and not affordable anyway.
- Low-cost gas sensing (CO/NO/NO2/O3) in Dhaka (CUPI-G 2025) — a "gas monitoring gap" claim is false: CAMS measures SO2/NOx/CO/O3 at 31 stations (gaps are spatial density, NH3, BC, API access).
- AQI/PM2.5 ML forecasting for Dhaka (many LSTM/SARIMA papers).
- Filter-based source apportionment incl. brick-kiln % (Begum & Hopke 2009–2014) and reference-grade PSD (APS 2006).
- Mosquito-coil emission characterization in general (BD chamber 2018; 2026 efficacy study) — the angle must be continuous in-situ + size-resolved.
- eCO2: report as ENS160 proxy only, never as measured CO2. Treat PMS5003 number data as relative/semi-quantitative (Caseiro 2024), log firmware (2022 bin change), and flag coarse-bin undercount during dust events (AMT 2026).
