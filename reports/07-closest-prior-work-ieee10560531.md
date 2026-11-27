# 07 — Closest Prior Work: IEEE 10560531 (Power Supply vs Low-Cost PM Sensors)

**Date:** 2026-11-16 · **For:** MSc thesis (Dhaka air-quality IoT) · **Status:** RESOLVED — full metadata + author-accepted-manuscript full text obtained via open routes only (UNICA IRIS institutional repository; no paywall/piracy routes used).

## 1. Verified metadata (FACT — cross-checked Crossref + OpenAlex + Semantic Scholar + IRIS)

- **Title:** Performance Evaluation of Particulate Matter Low-Cost Sensors Under **Power Supply Variations** (NOTE: not "Under Varying Power Supply Voltage" — correct this in any existing notes)
- **Authors:** Davide Sitzia; Paolo Castello; Carlo Muscas; Paolo Attilio Pegoraro; Sara Sulis; Serif Yildiz — all Dept. of Electrical and Electronic Engineering, University of Cagliari, Italy
- **ORCIDs:** Sitzia 0000-0003-3014-2555; Castello 0000-0002-8767-6243; Muscas 0000-0003-0553-5875; Pegoraro 0000-0003-4501-1195; Sulis 0000-0002-8848-426X; Yildiz none listed
- **Venue:** 2024 IEEE International Instrumentation and Measurement Technology Conference (I2MTC), Glasgow, UK, 20–23 May 2024, pp. 1–6; Publisher IEEE; ISSN 1091-5281
- **DOI:** 10.1109/i2mtc60896.2024.10560531
- **Indexing:** Scopus 2-s2.0-85197775193; WOS:001261521400006; OpenAlex W4400114912; DBLP conf/i2mtc/SitziaCMPSY24
- **Funding:** Fondazione di Sardegna, "IQSS, Information Quality aware and Secure Sensor networks for smart cities", call 2020, F75F21001400007
- **Keywords (IRIS):** Air quality monitoring; laboratory characterization; low-cost sensors; power supply fluctuations
- **Citations:** 1 (OpenAlex/Semantic Scholar, Nov 2026); sole citer unrelated (5G RF-EMF sensors, Sensors 2026, doi 10.3390/s26020533)
- **Open access:** Author's accepted manuscript (post-print, AAM) openly downloadable: https://iris.unica.it/handle/11584/470507 → PDF https://iris.unica.it/bitstream/11584/470507/3/I2MTC_2024_Air_Quality_Low_Cost_Sensors-cover.pdf (publisher VoR PDF restricted to repository managers)
- **No journal extension exists** (checked first author's full publication list to Nov 2026 — group's only other PM work is apparent-wind characterization, see §4)

### Abstract (verbatim, verified identical on IRIS, Semantic Scholar, and AAM)

"The deployment of mobile stations is a growing trend in air quality monitoring due to their ability to increase data spatial resolution. In this context, the use of low-cost platforms is a solution often considered for data collection and sensor powering. Among these platforms, power management can be quite different, but in any case it is worth noting that a low quality supply voltage can lead to sensor data degradation. This paper examines the behavior of low-cost particulate matter sensors under varying power supply voltage conditions. Laboratory tests were carried out under controlled conditions to assess the response of various sensors to changes in voltage. The results reveal a manufacturer-dependent variation in sensor performance that affects the accuracy of air quality monitoring."

## 2. What they did / did not do (from AAM full text; FACT unless labeled INFERENCE)

**FACT — setup:**
- Sensors (2 units each, "A"/"B"): S1 = Honeywell HPMA115S0-XXX (5 V ±0.25 per Table I; text cites ±0.2), S2 = Plantower PMS5003 (5 V ±0.5), S3 = Nova Fitness SDS011 (5 V ±0.3). A units fed by NI myRIO-1900 5 V rail; B units fed by Digilent Analog Discovery 2 programmable supply (700 mA).
- Reference: TSI DustTrak II Aerosol Monitor 8530 ("near-reference"). UART → myRIO → LabVIEW, 1 Hz. Conditions: 23 °C, 50% RH, shared volume <1 m³, incense-smoke aerosol.
- SBC pre-test (0–15 V adjustable DC input): Raspberry Pi 3B+ 5 V rail sags/noisy when input <5 V; Arduino Uno R3 5 V rail follows input below nominal (keeps powering sensor under-volted); myRIO cuts 5 V output below 5.5 V input.

**FACT — results:**
- Steady state (10 h): RMSE vs reference S1 61.8/59.0, S2 8.8/6.5, S3 71.9/74.1 µg/m³; A-vs-B RMSE 3.2/6.7/2.4 µg/m³ (units agree at nominal supply).
- Ramp 5→2 V over 2 h (background PM2.5 10–30 µg/m³): all three overestimate below ≈3.5 V; S3-B climbs toward ~1000 µg/m³ (matching field anomaly patterns they cite), S1-B >200, S2-B >100 µg/m³.
- Sawtooth and sinusoid 5↔4 V (≈80% of nominal), 10 h: S1-B overestimates when outside nominal band, recovers inside; S3-B slightly underestimates; S2-B affected at high concentrations; PM deviation timing tracks voltage (causal link). Sinusoidal-test A-vs-B RMSE 8.1/7.9/5.8 µg/m³ — exceeds intrinsic variability for S1/S3. Consistent for PM2.5 and PM10.

**INFERENCE — what they did NOT do (each item is an absence in the paper, but exact scope-of-claims is my reading):**
1. Only slow, quasi-static disturbances (ramp over hours; sawtooth/sinusoid periods of tens of minutes). No supply ripple/noise, harmonics/interharmonics, fast voltage dips/sags (ms–s brownout scale), swells, or flicker.
2. No compensation/correction model and no quantified detection algorithm — only a recommendation to monitor supply voltage in real time.
3. PM only — no gas sensors (electrochemical/MOX).
4. Lab only, one aerosol type (incense), one T/RH point, two units per model; no field deployment, no battery/solar source emulation, no low-cost DC-DC regulator stage in the disturbed path.
5. Positioning: their intro states in-depth studies "are yet to be done" (2024); the paper is a preliminary lab characterization (their word: "preliminary study").

## 3. Implications for novelty claim #3 (currently G1: "Power-supply quality → measurement values is unquantified")

**G1 as written is no longer defensible** for PM sensors under slow undervoltage in the lab. It must be narrowed along the axes they did not cover: disturbance class (ripple, fast sags/brownouts, harmonics, source dynamics), sensor class (gas sensors), deployment realism (field, developing-grid power), and contribution type (compensation/detection, not just observation).

**Draft wording A (gap framing, safest):**
"Prior laboratory work (Sitzia et al., IEEE I2MTC 2024) showed that slow, large-magnitude undervoltage — ramps to 40% of nominal and low-frequency 5↔4 V fluctuations — induces manufacturer-dependent biases in three optical PM sensor models. No published study, however, quantifies how power-supply disturbances characteristic of developing-grid, battery/solar deployments — fast voltage sags and brownouts, ripple and switching-regulator noise, and source-boundary dynamics — bias the reading values of low-cost PM **and gas** sensors, and no voltage-aware compensation or bad-data detection method has been validated in field conditions."

**Draft wording B (system framing, for the thesis chapter):**
"We characterize, under grid-representative disturbance waveforms (sag/brownout transients, ripple, solar-and-battery supply dynamics) and on a sub-$40 node, the reading bias induced in both PM and gas sensors by sub-nominal and noisy supply conditions, and derive a voltage-aware data-quality flag and correction validated against co-located references in Dhaka — extending beyond the single slow-fluctuation laboratory characterization of Sitzia et al. (2024)."

**Mandatory citation practice:** cite 10560531 as "the only prior controlled study" of supply voltage → PM readings; never write "first study of power effects on PM sensors". Differentiate explicitly on: (i) disturbance class incl. ripple/brownout; (ii) gas sensors; (iii) quantitative correction/detection; (iv) field validation on Dhaka-grade power.

## 4. Additional prior works (metadata verified unless noted)

1. **Sitzia et al. I2MTC 2024** — primary, above.
2. **Castello, Muscas, Pegoraro, Sitzia, Sulis, "Influence of Apparent Wind on Particulate Matter Monitoring through Low-Cost Sensors," 2024 IEEE MetroInd4.0 & IoT, Firenze, Italy, 29–31 May 2024, pp. 530–535, DOI 10.1109/MetroInd4.0IoT61288.2024.10584157** — same group; wind, not power (shows the group's broader PM-metrology program; cite in environmental-factors context).
3. **Choi, Kim, Cha, Ha, "Micro Sensor Node for Air Pollutant Monitoring: Hardware and Software Issues," Sensors 9(10):7970–7987, 2009, DOI 10.3390/s91007970** — field/system evidence (cited by 10560531) that battery/capacity power issues caused abnormal gas-sensor values; not controlled quantification. (Metadata verified via Crossref.)
4. **Mei et al., "Field Evaluation of Low-Cost Particulate Matter Sensors in Beijing," Sensors 20(16):4381, 2020, DOI 10.3390/s20164381** — 10560531 cites it as a field case where a power-supply issue caused abnormally high PM values (anecdotal, not controlled).
5. **Das, Ghosh, Chatterjee, De, "A Low Cost Outdoor Air Pollution Monitoring Device With Power Controlled Built-In PM Sensor," IEEE Sensors J. 22(13):13682–13695, Jul 2022, DOI 10.1109/JSEN.2022.3175821** — power control for consumption/lifetime, not reading accuracy (INFERENCE from title + citation context in 10560531; abstract not retrieved).
6. **Gap confirmation searches (2026-11-16):** OpenAlex full-text search "supply voltage particulate matter sensor accuracy" → 10560531 is top hit, rest are generic LCS evaluations; "brownout voltage low-cost sensor PM2.5 reading" → 3 tangential hits, none quantify reading bias; "voltage ripple optical particle counter measurement" → no relevant hits; MOX "heater voltage variation … response accuracy" → only heater-design/temperature-modulation literature, no supply-quality → reading-value studies in top hits.

## 5. Practitioner evidence (community-documented; NOT peer-reviewed)

1. **esp32.co.uk PMS5003/ESPHome troubleshooting guide** (pub. 2026-09-03) https://esp32.co.uk/pms5003-esphome-troubleshooting-uart-sleep-bad-pm-readings/ — lists "power brownouts" and relay/motor noise among causes of UART checksum/start-byte errors; "Power Problems Can Masquerade as UART Faults"; weak USB cable/overloaded regulator → resets and corrupt frames; prescribes clean 5 V rail. (Frame corruption evidence, not quantified reading bias.)
2. **opendata-stuttgart/sensors-software GitHub issue #797** ("wrong messurement SDS011") — maintainer guidance: SDS011 specified 4.7–5.3 V; raising supply above 5 V to offset cable losses damages the sensor.
3. **Arduino Forum thread 937790** ("Issues on power supply (ESP32, PCB)") — SDS011 + ESP32 WiFi current spikes on a 600 mA boost converter cause faults that disappear when the SDS011 is disconnected.
4. **Sensor.Community forum** — "SDS011 Incorrect readings" (PM10 1999.90 / PM2.5 999.90 after reactivation — the saturation/error-code pattern mirroring 10560531's S3 ramp-to-~1000 µg/m³ lab behavior); "Strange extra low readings from SDS011"; "SDS011 intermittent readings".
5. **AirGradient blog** — "Low Readings from Plantower PMS5003" (https://www.airgradient.com/blog/low-readings-from-pms5003/) and "Update on PMS5003 Calibrations" (late 2024): widespread batch-dependent low-bias/zero-stuck readings — a manufacturer/batch anomaly independent of power, corroborating 10560531's "manufacturer-dependent" framing.
6. **Reddit r/adafruit "PMS5003 low values"** — anecdote: persistent near-zero readings across different batteries/power supplies/boards.
7. (Peer-reviewed adjacent, from 10560531's own refs: Choi 2009; Mei 2020 — see §4.)

## Method note
WebSearch/WebFetch were blocked this session. All retrieval via web_reader MCP: Crossref REST (metadata), OpenAlex REST (abstract, citations, full-text search), Semantic Scholar Graph API (abstract, author paper list), UNICA IRIS (AAM full text + abstract), DuckDuckGo Lite (practitioner threads). No piracy sources used; full text obtained from the authors' institutional repository.
