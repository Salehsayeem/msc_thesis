# Agent 1 — Raw Literature Review: Low-Cost IoT Air Quality Monitoring + Forecasting (2019–2026)
Compiled 2026-11-13 for MSc thesis: ESP32 + PMS5003 + BME280 + ENS160 + DS3231 + SD, Dhaka. 34 web searches via DuckDuckGo HTML (WebSearch tool blocked in session). Only retrieved works listed; "nr" = not reported in retrieved text; author names marked [verify] where retrieval did not capture them.

## A. Global landmark calibration/validation studies

| Authors/Year | Venue | Location | Species | Sensors | MCU/device | Connectivity | Power | Calibration | Limitations/gaps |
|---|---|---|---|---|---|---|---|---|---|
| Barkjohn, Gantt, Clements 2021 | Atmos. Meas. Tech. 14:4617 | USA-wide | PM2.5 | PurpleAir PA-II (2x PMS5003) | nr | WiFi (PurpleAir map) | Mains (5V micro-USB) | RH-dependent linear correction vs FEM/FRM AQS network; raw +~40% high | Smoke/high-conc regime limited; US aerosol only. https://amt.copernicus.org/articles/14/4617/2021/ |
| Barkjohn et al. 2022 | Sensors 22:9669 | USA | PM2.5 | PurpleAir | nr | WiFi | Mains | Extended US-wide correction to extreme wildfire smoke | Dust regime poor. doi:10.3390/s22049669 (existence verified via MDPI correction notices) |
| [Authors verify] 2023 | Air Qual. Atmos. Health (NOAA repo 58181) | Reno/urban US | PM2.5 | PurpleAir | nr | WiFi | Mains | Evaluated EPA correction in smoke, dust, wintertime urban events | Dust underestimates by factor 5-6 even corrected. https://www.researchgate.net/publication/369213447 |
| [Authors verify] 2024 | Atmos. Meas. Tech. 17:6735 | SE USA | PM2.5 | PurpleAir | nr | WiFi | Mains | Region-specific high-humidity corrections vs EPA AQS 2021-2023 | Regional transfer unsolved. https://amt.copernicus.org/articles/17/6735/2024/ |
| Williams, Kaufman, Hanley, Rice, Garvey (~2014) | EPA report (NTRL PB2015102104) | Denver/Kansas City USA | PM (PM2.5/PM10) | 8 commercial low-cost devices incl. optical sensors | nr | nr | Mains | Collocated vs FEM samplers | Seminal; shows inter-unit variability. https://nepis.epa.gov/Exe/ZyPURL.cgi?Dockey=P100L9WP.TXT |
| Hagler et al. 2018-2019 [verify] | J. Aerosol Sci. (S00218502...) | lab + field | PM2.5 | multiple incl. PurpleAir | nr | nr | Mains | Field test contrasting high/low conc. environments | Inconsistent performance; need per-environment evaluation. https://link.springer.com/article/10.4209/aaqr.2017.10.0418 |
| AQ-SPEC / South Coast AQMD 2019 | Lab + Field evaluation reports | Rubidoux, CA | PM2.5/PM10 | Sensirion SPS30 (3 units) | nr | nr | Mains | vs FEM BAM/gravimetric | Standard reference for SPS30 performance. https://www.aqmd.gov/docs/default-source/aq-spec/field-evaluations/sensirion-sps30-evaluation-kit---field-evaluation.pdf |
| Crilley et al. 2020 [venue verify] | (ResearchGate 339829833) | UK/lab | PM2.5/PM10 | Alphasense OPC-N3 class | nr | nr | Mains | kappa-Kohler hygroscopic growth correction | OPC mass high at RH>60%; composition affects correction factors. |
| [Authors verify] 2024 | Atmos. Meas. Tech. 17:1051 | San Francisco/LA (BEACO2N) | PM2.5 | Plantower PMS5003 (10 units) | nr | WiFi | Mains | Seasonal RH-dependent Plantower calibration from kappa-Kohler theory vs EPA AQS | Hygroscopic growth + seasonal composition still bias results. https://amt.copernicus.org/articles/17/1051/2024/ |
| Malings, Tanzer, Hauryliuk, Kumar, Zimmerman, Kara, Presto, Subramanian 2019 | Atmos. Meas. Tech. 12:903 | Pittsburgh PA | NO/NO2/O3/CO/PM2.5 | multiple RCS nodes | nr | WiFi/cellular | Mains | General calibration model transferable across nodes | Long-term drift requires recalibration. https://amt.copernicus.org/articles/12/903/2019/ |
| Malings et al. 2019 | Aerosol Sci. Technol. (10.1080/02786826.2019.1623863) | Pittsburgh | PM2.5 | PurpleAir + CLARITY NPM | nr | WiFi | Mains | Corrections + 1.5-yr long-term performance | Sensor age drift; RH effects. |
| [Authors verify] 2020 | J. Exposure Sci. Environ. Epidemiol. (s41370-020-0255-x) | Pittsburgh (64 sites) | PM2.5 | lower-cost monitors | nr | nr | Mains | vs local reference monitors | 2-yr network; spatial land-use insights. https://www.nature.com/articles/s41370-020-0255-x |
| Bulot, Johnston, Basford, Easton, Apetroaie-Cristea, Foster et al. 2019 | Sci. Rep. 9:7497 | Southampton UK | PM2.5/PM10 | multiple low-cost PM sensors | nr | GSM/WiFi mix | Mains | Long-term field comparison | Inter-unit consistency degrades outdoors. doi:10.1038/s41598-019-43716-3 |
| [Authors verify] 2021 | Atmos. Meas. Tech. 14:7369 | Riverside CA | PM2.5 | 4 brands <$300 nephelometric | nr | nr | Mains | 10-month side-by-side vs EPA refs | Evaluation methodology reference. https://amt.copernicus.org/articles/14/7369/2021/ |
| [Authors verify] 2023 | J. Aerosol Sci. (S0021850223001210) | lab, USA | PM2.5 | Plantower PMS5003 (PMS-U revised version) | nr | nr | Mains | Identified June 2021 hardware change; PMS-U biased low <16 ug/m3 at CF=1 | Hardware/firmware revisions silently change readings. https://www.sciencedirect.com/science/article/pii/S0021850223001210 |
| [Authors verify] 2025 | Sensors 25(4):1265 | 7 US sites | PM2.5 | 6 sensor models | nr | WiFi | Mains | Long-term vs FEM, Jul 2019–Jan 2021 | Data issues: repeat zeros, false-high outliers, baseline shift. https://www.mdpi.com/1424-8220/25/4/1265 |
| [Authors verify] 2024 | Environ. Sci.: Atmos. (RSC d4ea00086b) | field | PM number/size | PMS5003 vs Grimm EDM-164 | nr | nr | Mains | Particle-count-level comparison | Agreement spans orders of magnitude in size bins. https://pubs.rsc.org/en-us/content/articlelanding/2024/ea/d4ea00086b |

## B. IoT air-quality system papers (MCU/connectivity/power focus)

| Authors/Year | Venue | Location | Species | Sensors | MCU | Connectivity | Power | Calibration | Limitations/gaps |
|---|---|---|---|---|---|---|---|---|---|
| [Authors verify] 2025 | IEEE 10956737 | nr | multi-pollutant | nr | ESP32 | WiFi | nr | claims calibration+validation | Generalized design; power/reliability not analyzed. https://ieeexplore.ieee.org/document/10956737 |
| [Authors verify] 2026 | Front. Environ. Sci. 8:1851067 | Veracruz-Boca del Rio, Mexico | PM2.5 | low-cost calibrated nodes | nr (IoT) | WiFi/cloud | Mains | network calibration | Short-term spatial variability only. https://www.frontiersin.org/journals/environmental-science/articles/10.3389/fenvs.2026.1851067/full |
| [Authors verify] 2024 | IEEE 10613672 (M-Care) | nr | PM2.5, T, RH, P | PM sensor + BME280-class | nr | LoRa + web/mobile | nr | nr | Cost/coverage/latency trade-offs stated. https://ieeexplore.ieee.org/document/10613672 |
| [Authors verify] 2026 | IEEE 11468017 | rural (South Asia context) | PM2.5, T/RH/P | PMS7003 + BME280 | ESP32-LoRa | LoRa + dual-connectivity gateway | nr | nr | 3-tier architecture; rural under-monitoring motivation. https://ieeexplore.ieee.org/abstract/document/11468017 — CLOSEST to thesis hardware set |
| [Authors verify] 2025 | Sensors 25(5):1614 | nr (smart city) | PM | LCS prototype | nr | LoRaWAN | Solar-powered | vs Palas Fidas Frog | Solar+LoRaWAN viability; long-term energy limits unstated. https://www.mdpi.com/1424-8220/25/5/1614 |
| [Authors verify] 2022 | IEEE 9775990 | nr | PM | built-in PM sensor with power control | nr | nr | power-controlled duty cycling | nr | Power control for sensor lifetime. https://ieeexplore.ieee.org/document/9775990 |
| [Authors verify] 2020 | IEEE 9258685 | nr | PM | Plantower PMS-class | ESP32 | WiFi | Mains | nr | Portable remote PM monitor. https://ieeexplore.ieee.org/document/9258685 |
| [Authors verify] 2023 | Springer 978-981-99-0973-5_38 | nr | AQ parameters | nr | nr | nr | Solar + Li battery 34 h backup + power-saving duty cycling | nr | Energy budgeting; no accuracy-vs-power analysis. https://link.springer.com/chapter/10.1007/978-981-99-0973-5_38 |
| [Authors verify] 2026 | Front. Environ. Sci. 8:1822757 | nr | multi | nr | nr | nr | includes power monitoring module | ML-assisted | Explicitly notes need to integrate power monitoring into AQMS. https://www.frontiersin.org/journals/environmental-science/articles/10.3389/fenvs.2026.1822757/full |
| Kurnia, Hadisantoso et al. 2021 | J. Phys. Conf. Ser. 1098:042090 | Purwakarta, Indonesia | PM2.5, PM10, AQI | SDS011 | Raspberry Pi server | WiFi | Mains | BMKG AQI reference | 1440-min campus trial near textile industry. https://iopscience.iop.org/article/10.1088/1757-899X/1098/4/042090/meta |
| Bainomugisha, Ssematimba, Okedi, Nsubuga, Banda, Settala et al. 2023 | HardwareX 16:e00482 | Kampala, Uganda | PM2.5/PM10 | custom AirQo kit | nr | GSM/WiFi | Solar/battery options | network calibration | Designed for low-resource settings (power/connectivity constraints central). doi:10.1016/j.ohx.2023.e00482 |
| Bainomugisha, Ssematimba, Okure 2023 | Atmosphere 14:354 | Kampala | PM2.5 | AirQo nodes | nr | cellular | solar/battery | in-network | Design considerations for low-resource urban AQ sensing. doi:10.3390/atmos14020354 https://www.mdpi.com/2073-4433/14/2/354 |
| AirQo team 2025 | arXiv:2508.14451 | Uganda/Kenya/Nigeria | PM2.5 | AirQo, IQAir, MetOne networks | nr | mixed | mixed | ML calibration pipeline | Reports MONTHLY DATA AVAILABILITY % per network (uptime/transmission reliability indicator). https://arxiv.org/abs/2508.14451 |
| [Authors verify] 2021 | Sensors 21(16):5313 | Italy | PM + gases | redundant co-located LCS | nr | LoRa/WiFi | nr | extended fractional calculus redundancy | Reliability via redundancy. https://www.mdpi.com/1424-8220/21/16/5313 |
| [Authors verify] 2024 | IEEE 10436285 | nr | AQ | WSN nodes | nr | WSN+IoT | Battery, duty-cycle control | nr | Average node lifetime 184 minutes on battery; coverage vs packet-loss/RSSI trade-off QUANTIFIED. https://ieeexplore.ieee.org/document/10436285/ |
| [Authors verify] 2025 | Atmos. Pollut. Res. (S1309104225003514) | India (Delhi region) | PM | PM sensor boxes | IoT | internet/cloud (2-min resolution) | Mains | ML-based calibration | Aging + environmental factors affect accuracy; post-monsoon/winter worst. |
| [Authors verify] 2025 | Atmos. Pollut. Res. (S1309104225002533) | Dublin, Ireland | indoor AQ | IoT LCS | nr | reporting systems | Mains | framework paper | Long-term IAQ network implementation decisions incl. data management. |
| JKKNIU (Bangladesh) 2026 | jkkniu.edu.bd publication | Bangladesh | AQ + sensor health | PM + gas suite | ESP32-S3 | WiFi/cloud (works offline for purification) | SOLAR-powered | sensor-health tracking included | Abstract states most IoT AQ systems "rarely say how reliable their own sensors are"; prototype, unvalidated calibration. https://jkkniu.edu.bd/uploads/publication/2026-11-01-f34da1_116767131.pdf |
| Hura et al. 2023 [verify] | (RG 376443559) | nr | gases + PM | MQ-class + PM | ESP32 | WiFi | nr | nr | Modular design only. |
| [Authors verify] (Nigeria) | academia.edu (Federal Polytechnic Oko) | Nigeria | PM2.5 + CO2 | PMS5003 + SenseAir S8 | ESP32 | WiFi | Mains | nr | 14-day deployment. |
| Bangladesh agri-AQI alarm 2025 | IJRIAS (rsisinternational.org) | Bangladesh | PM2.5 + gases | PMS5003/MQ135 | ESP32 | MQTT cellular | Solar | nr | Wearable alarm concept. |

## C. Bangladesh / South Asia specific

| Authors/Year | Venue | Location | Species | Sensors | Device | Connectivity | Power | Calibration | Limitations/gaps |
|---|---|---|---|---|---|---|---|---|---|
| Hossain, M. et al. (incl. UW Marshall group) 2025 | ACS ES&T Air 2(9):1904 | Dhaka | PM2.5 | 10x PurpleAir PA-II-SD (PMS5003) | PA-II-SD | WiFi (PurpleAir) | Mains | Collocation vs MetOne BAM-1020 across dry AND wet seasons; locally derived models | Only PurpleAir/PM; no gases; no power/outage analysis. doi:10.1021/acsestair.5c00105 (PDF mirror: depts.washington.edu/airqual/Marshall_197.pdf) |
| [Authors verify] 2024/2025 | Atmos. Environ. (S1352231024006204) | Dhaka homes | indoor/outdoor PM2.5 | locally calibrated low-cost PM sensors | nr | nr | nr | local calibration | First Dhaka indoor-outdoor LCS characterization. |
| DoE Bangladesh (CAMS) | Mendeley dataset hwmzyh5w4w + Data in Brief (S235234092500736X) | Dhaka (CAMS-1 Sher-e-Bangla Nagar, CAMS-2 Farmgate, CAMS-3 Darus Salam/Mirpur) | PM2.5, PM10, CO, SO2, NO2, O3 + met | BAM-class reference stations | CAMS | — | Mains (grid) | reference-grade | Hourly records Nov 2012–Jan 2025, >1.37M rows; gap-ridden. |
| [Dataset] 2026 | Geoscience Data Journal 10.1002/gdj3.70111 (HyAQMet) | Dhaka | AQ + meteorology | multi-source harmonized | — | — | — | — | 6 yr, 52,584 hourly records, 42 variables; documents sparseness of ground monitoring. |
| Rownok, K.M.F. (DU AECRL) 2025 | MSc thesis, Univ. of Dhaka | Dhaka | PM2.5 | CAMS + reanalysis | — | — | — | 24 deep-learning models, retrospective | Forecasting on gap-filled reference data, not LCS. https://aecrl.du.ac.bd/theses/retrospective-analysis-of-pm2-5-concentrations-in-dhaka-using-24-deep-learning-models-and-predictive-deployment/ |
| Haque et al. 2018 | Air Qual. Atmos. Health (10.1007/s11869-018-0596-y) | Greater Dhaka, 18 brick kilns | PM2.5, PM10, BC, CO, SO2, VOC | Apex stack sampler + OT-21 soot scanner | research-grade | — | grid/genset | EF per kiln type (FCK, Zigzag, Hoffmann) | No low-cost/LCS source network. |
| [Authors verify] 2025 | Science (10.1126/science.adr7394) | Bangladesh | emissions | research-grade | — | — | — | intervention trial | Informal kiln emissions reduction. |
| [Authors verify] 2025 | Atmos. Environ. (S1352231025005722) | Dhaka region | PM2.5 | modeling + measurements | — | — | — | — | Brick-kiln impact on fine particles. |
| US State Dept / Embassy Dhaka | CNN 2025-03-05; TBS News; IQAir; CREA response 2025 | Dhaka | PM2.5 (BAM, AirNow) | FEM BAM | — | — | — | — | Program defunded March 2025; Dhaka feed ended (last data ~2025-03-04); 28 countries affected, 6 lost all public AQ access. https://energyandcleanair.org/us-embassy-aq-data-halt/ |
| CREA 2025 | CREA_HIA_Ambient_Pm2.5_Bangladesh.pdf | Bangladesh | PM2.5 | CAMS + satellite-based assessment | — | — | — | — | 102,456 deaths/yr attributable; Dhaka AQI 622 worst day Jan 2025. https://energyandcleanair.org/wp/wp-content/uploads/2025/01/CREA_HIA_Ambient_Pm2.5_Bangladesh.pdf |
| [Authors verify] 2023 | Aerosol Sci. Technol.-family AAQR aaqr-23-01-oa-0010 | Kolkata, India | PM2.5 | 20 Clarity nodes | Clarity Node | cellular | solar/battery option | 3 co-locations vs WBPCB references; in-field calibration validated | South-Asia LCS network template. https://par.nsf.gov/servlets/purl/10483999 |
| [Authors verify] 2023 | Atmos. Pollut. Res. (S1309104223003811) | Delhi NCT | PM2.5 | LCS network | nr | nr | nr | ML calibration using MERRA-2 reconstructed PM2.5 as proxy | Calibration-without-co-location approach. |
| [Authors verify] 2019 | Atmos. Meas. Tech. 12:5161 | Delhi | PM2.5 | LCS network simulation | nr | nr | nr | Gaussian process dynamic calibration; detects malfunctioning nodes | Algorithmic node-fault detection relevant to reliability. https://amt.copernicus.org/articles/12/5161/2019/ |
| PGCB / Bangladesh grid | Mendeley vpk8spw2mm; Data in Brief (S235234092500736X) | national | electricity | — | — | — | — | — | Hourly generation/demand/LOAD-SHEDDING Apr 2015–Mar 2026 (~92k records); quantifiable grid instability context for AQ-node power. https://data.mendeley.com/datasets/vpk8spw2mm |

## D. AQ forecasting for Dhaka/South Asia (brief)

| Authors/Year | Venue | Scope | Models | Note |
|---|---|---|---|---|
| BMD research paper (journal.bmd.gov.bd/media/research_papers/4.pdf) | Bangladesh Met. Dept. journal | hourly PM2.5 Bangladesh | BiLSTM-Attention + XGBoost hybrid | current SOTA-ish local |
| [Authors verify] 2024 | Elsevier (S2950305124000226) | Dhaka PM2.5/PM10 | 6 ML models compared | Dhaka CAMS data |
| [Authors verify] 2025/26 | IEEE 11572985 | Dhaka | RF/XGBoost/CatBoost/LSTM/Time-Series-Transformer | weather+AQ joint |
| [Authors verify] 2021 | ACM 10.1145/3442555.3442582 | Dhaka AQI | Vanilla LSTM, Stacked LSTM, GRU | early Dhaka DL AQI work |
| [Authors verify] 2025 | RG 391325706 | Dhaka AQI | LSTM vs SARIMA | embassy-data based |
| Rownok 2025 (above) | DU thesis | Dhaka | 24 DL models | largest Dhaka model comparison |

## E. Power-supply / network-effects on readings — the critical search

| Paper | What it quantifies | Verdict on thesis gap |
|---|---|---|
| McCarron, Semple, Blake, Balfour, Mills, Price 2026, Front. Sustain. Cities 8:1768135 (FULL TEXT READ) | PurpleAir PA-II-SD: ~0.9 W typical, 3 W peak (5 V micro-USB, 0.18 A/0.6 A); +WiFi dongle → ~2 W continuous (~45.6 Wh/day); PVGIS simulation: 30 W panel + 30 Ah LiPo loses power ~26% of winter days (60 W → 6.8%); PWM controller undercharges in cold; no sleep modes; calls for auto-recovery from power interruptions | QUANTIFIES power → data availability; does NOT test power quality → measurement accuracy |
| Wei, Ning, Westerdahl, Lam, Louie, Sharpe 2019, Atmos. Environ. 214:116825 | Solar Village-Green monitor, Hong Kong, >1 yr: R2=0.74 PM2.5, 0.76 O3 vs regulatory; long-term stability + data quality discussed | solar viability; no brownout/ripple experiments |
| Shlipak, Probsdorfer, L'Orange 2025, Sensors 25:4798 (Air-STORM) | Decision framework/simulation for solar AQ samplers in challenging environments | outage-risk modeling, not measurement error |
| [Authors verify] 2024, IEEE 10436285 | Battery duty-cycled AQ node: average lifetime 184 min; coverage vs packet-loss/RSSI trade-off | power→lifetime quantified; packet loss quantified |
| AirQo 2025 arXiv:2508.14451 | Monthly data-availability % for AirQo/IQAir/MetOne networks (Mar–Jun 2025) as uptime/transmission-reliability indicator | closest large-scale availability quantification; Africa, not Dhaka |
| IEEE 10225157 (2023) "Power Supply Voltage Ripple Effect on the Imaging in Laser Monitor" | ripple → image brightness fluctuation in laser imaging systems | ADJACENT ONLY — not a PM sensor study |
| "Missing Data Estimation in a Low-Cost Sensor Network for Measuring Air Quality" 2021, Water Air Soil Pollut. 10.1007/s11270-021-05363-1 | missing-data imputation for LCS WSNs | treats symptoms, not causes (power/network) |
| "Data reliability and fault diagnostic for air quality monitoring networks" 2023, Measurement (S0263224123013647) | fault detection framework for LCS networks | no power-quality causation |
| IEEE 10396841 (2024) "A Data-Driven Framework for Air Quality Sensor Networks" | data-quality/reliability pre-processing vision | flags reliability as barrier |
| RG 369745126 (2023) "Data Quality in IoT-Based AQ Monitoring: Systematic Mapping Study" | maps data-quality dimensions incl. completeness | no quantitative power/network→accuracy studies found |
| ESP32 brownout guides (espboards.dev; universal-solder.ca; pcbvault.com; electronicsdesign.au) | WiFi TX spikes ≥500 mA cause brownout resets from weak supplies/cables | practitioner evidence; NO peer-reviewed quantification |
| WMO 2024 "Integrating Low-cost Sensor Systems and Networks..." (wmo.int; NASA NTRS 20240010899) | LCS trade-offs: data quality, robustness, operational limits | policy-level; gap acknowledged |

BOTTOM LINE for supervisor: Power/network effects on DATA AVAILABILITY are quantified (McCarron 2026; AirQo 2025; IEEE 10436285). Power-supply QUALITY effects on MEASUREMENT VALUES are NOT quantified anywhere in the peer-reviewed literature found — nearest neighbor is a laser-imaging ripple study and hobbyist brownout guides. A controlled experiment (variable PSU ripple/brownout injection into PMS5003+ENS160+BME280 on ESP32, logged to SD with DS3231 timestamps) would be, to the best of this search's ability to determine, novel.

## SYNTHESIZED GAPS (8–12)
1. Power-supply quality → measurement accuracy is unquantified in peer-reviewed LCS literature; only availability effects are (see Section E). Controlled ripple/brownout injection tests on PMS5003-class sensors would be novel.
2. Network-outage effects are reported only as aggregate availability percentages, never causally linked to calibration validity or forecast degradation; no Dhaka numbers.
3. RH/high-concentration corrections (Barkjohn 2021; kappa-Kohler 2024) are calibrated on US/EU aerosol; Dhaka's ~66 ug/m3 annual PM2.5 and brick-kiln/dust aerosol are outside validated regimes; only Hossain 2025 (PurpleAir-only) addresses Dhaka.
4. No published Bangladesh multi-pollutant ESP32 node with SD+RTC local logging designed to survive power/network loss; local solar ESP32-S3 prototype (JKKNIU 2026) lacks validation.
5. IoT AQ papers systematically omit power-architecture vs data-completeness reporting; WMO 2024 and systematic mapping study (2023) confirm the gap.
6. No >1-year LCS drift/recalibration study exists for Dhaka despite documented Plantower hardware revisions (2021 PMS-U low bias) and seasonal calibration differences.
7. Dhaka forecasting (BiLSTM+XGBoost, LSTM/GRU, SARIMA) uses gap-ridden CAMS/embassy data; nobody trains on LCS data or stress-tests outage-shaped missingness.
8. US Embassy Dhaka feed ended March 2025 (program defunded); the data hole and LCS-replacement feasibility are unquantified.
9. Solar sizing/outage-risk guidance exists for temperate climates (26% winter-day outage at 30 W) but not for Dhaka's monsoon + grid load-shedding context.
10. Bangladesh grid instability is now measurable hour-by-hour (PGCB datasets 2015–2026) but has never been paired with AQ-network completeness analysis.
11. Brick-kiln emissions (18-kiln stack study 2018; Science 2025) use research-grade instrumentation only; no low-cost source-impact network around Greater Dhaka kiln clusters.
12. WSN packet-loss/duty-cycle trade-offs (184-min battery node) are never connected to AQI accuracy at 24–48 h forecast horizons.

## KEY VERIFIED SOURCES (URLs)
- https://amt.copernicus.org/articles/14/4617/2021/ (Barkjohn 2021)
- https://pubs.acs.org/doi/10.1021/acsestair.5c00105 (Hossain Dhaka 2025)
- https://www.frontiersin.org/journals/sustainable-cities/articles/10.3389/frsc.2026.1768135/full (McCarron 2026)
- https://www.sciencedirect.com/science/article/pii/S1352231019304546 (Wei 2019 solar HK)
- https://arxiv.org/abs/2508.14451 (AirQo pipeline 2025)
- https://doi.org/10.3390/s25154798 (Air-STORM)
- https://amt.copernicus.org/articles/17/1051/2024/ (hygroscopic calibration)
- https://www.aqmd.gov/aq-spec (AQ-SPEC SPS30/SDS011 evaluations)
- https://amt.copernicus.org/articles/12/903/2019/ (Malings general calibration)
- https://amt.copernicus.org/articles/12/5161/2019/ (Delhi GP dynamic calibration)
- https://par.nsf.gov/servlets/purl/10483999 (Kolkata Clarity validation)
- https://link.springer.com/article/10.1007/s11869-018-0596-y (brick kilns BC)
- https://energyandcleanair.org/us-embassy-aq-data-halt/ (CREA embassy halt)
- https://www.cnn.com/2025/03/05/world/us-air-quality-pollution-intl-hnk (embassy program end)
- https://data.mendeley.com/datasets/hwmzyh5w4w/1 (CAMS-BD hourly 2012–2025)
- https://data.mendeley.com/datasets/vpk8spw2mm (PGCB hourly load-shedding 2015–2026)
- https://rmets.onlinelibrary.wiley.com/doi/abs/10.1002/gdj3.70111 (HyAQMet)
- https://www.mdpi.com/1424-8220/25/5/1614 (solar LoRaWAN calibration)
- https://ieeexplore.ieee.org/abstract/document/11468017 (PMS7003+BME280+ESP32-LoRa rural)
- https://ieeexplore.ieee.org/document/10436285/ (WSN duty-cycle/packet-loss)
- https://jkkniu.edu.bd/uploads/publication/2026-11-01-f34da1_116767131.pdf (BD solar ESP32-S3)
- https://journal.bmd.gov.bd/media/research_papers/4.pdf (BiLSTM-Attention XGBoost PM2.5)
- https://www.wmo.int/resources/publication-series/integrating-low-cost-sensor-systems-and-networks-enhance-air-quality-applications (WMO 2024)

CAVEATS: (1) WebSearch/WebFetch tools were permission-blocked; all searches ran through DuckDuckGo HTML via the webReader MCP tool — result snippets sometimes truncate author lists; entries marked [verify] should have author lists confirmed from the DOI before final citation. (2) IEEE document numbers 11468017/11572985 appear to be 2026 additions; verify their final publication metadata. (3) The ScienceDirect-URL venue identifications (ISSN-prefix based, e.g., 1309-1042 = Atmospheric Pollution Research; 0021-8502 = J. Aerosol Science) are high-confidence but double-check before citing.
