# Agent 3 raw findings: sensor alternatives + Bangladesh availability (2026-11-13)

Method: web-reader fetches of vendor/evaluator/shop pages + DuckDuckGo HTML search. UNVERIFIED = not confirmed on a live fetched page. FX ~BDT 122/USD.

## 1. Particulate matter sensors

### PMS5003 (Plantower) — BDT 2,790, in stock
- RoboticsBD product page (price, pinout, specs: laser scattering 0.3–10 µm, PM1/2.5/10 in atmospheric + cf1 "standard" modes, 6-bin counts N0.3–N10 per 0.1 L, 5 V ≤100 mA active / <200 µA standby, UART): https://store.roboticsbd.com/sensors/1716-pm25-air-quality-sensor-pms5003-laser-dust-sensor-smoke-particle-sensor.html
- Category: https://store.roboticsbd.com/88-dust-air-quality (PMS5003 ৳2,990 "last items" on another listing; price varies per listing)
- itforbd ৳2,750: https://itforbd.com/product/pms5003-laser-dust-sensor/ ; Daraz listings: https://www.daraz.com.bd/products/pms5003-laser-dust-sensor-i331769141-s1362394825.html , https://www.daraz.com.bd/products/pms5003-laser-pm25-dust-sensor-i271273878.html
- Evaluation corpus: PurpleAir PA-II = 2× PMS5003; AQMD field eval https://www.aqmd.gov/docs/default-source/aq-spec/field-evaluations/purple-air-pa-ii---field-evaluation.pdf (tracks PM2.5 diurnal well; PM10 R²>0.60); Barkjohn et al. 2021, AMT 14, 4617–4636 — US-wide EPA correction: PM2.5 = 0.524·PA_cf1 − 0.0862·RH + 5.75 https://amt.copernicus.org/articles/14/4617/2021/amt-14-4617-2021.pdf ; hygroscopic-growth RH bias at high RH: https://amt.copernicus.org/articles/17/1051/2024/ ; number-distribution eval (RSC/Aerosol Research): https://publications.aeroscience.com/index.php/ar/article/view/49
- Requires 1.25 mm 6-pin adapter (~BDT 100) — sold as "PMS5003 adapter board" on RoboticsBD/Daraz.

### PMS7003 — BDT 2,450, in stock; PMSA003 — BDT 3,350 (A and C variants), in stock
- https://store.roboticsbd.com/88-dust-air-quality (verified listings). PMSA003: PM1/2.5/10, I2C (PMSA003I) or UART variants, 6 size bins; smaller/lower power than PMS5003.

### SDS011 — NOT FOUND in BD; import ~$15–20 (UNVERIFIED)
- Nova datasheet principle: ladder-laser + fan, PM2.5/PM10 only, UART, 5 V, ~60 mA fan+laser, no RH compensation.
- VAQUUMS factsheet (R² 0.72, bias −3.9 µg/m³ PM2.5): https://vaquums.eu/wp-content/uploads/2020/06/Factsheet-SDS011.pdf
- High-RH overestimation: Badura et al. 2018 Sensors https://www.mdpi.com/1424-8220/18/5/1557 ; Budde et al. dust 2018 https://www.mdpi.com/1424-8220/18/2/449
- AliExpress example listing (PMS5003/SDS011 class, ~$8–15): https://www.aliexpress.com/item/1005008314937050.html

### SPS30 — BDT 3,750, IN STOCK (the key BD find)
- RoboticsBD: https://store.roboticsbd.com/88-dust-air-quality (RBD-3171, ৳3,750, In Stock); also listed at RoboShop BD roboshop.makeitbd.com (UNVERIFIED exact page)
- Sensirion catalog (specs: PM1/2.5/4/10 ±10% 0–1000 µg/m³; number concentration + typical size; MCERTS certified; 4.5–5.5 V, avg 55 mA / max 80 mA; I2C+UART; contamination-resistance tech; price $28.49–37.22): https://sensirion.com/products/catalog/SPS30/
- AQMD lab eval (R²>0.99 PM1/PM2.5 vs GRIMM; accuracy 81–96%, fairly constant; high precision): https://www.aqmd.gov/docs/default-source/aq-spec/laboratory-evaluations/sensirion-sps30---lab-evaluation.pdf
- AQMD field eval 1-hr means (R² ~0.83 GRIMM / 0.64 BAM / 0.84 T640 for PM2.5; PM10 very weak): https://www.aqmd.gov/docs/default-source/aq-spec/field-evaluations/sensirion-sps30-evaluation-kit---field-evaluation.pdf

### SEN55 / SEN65 — NOT in BD; import
- Sensirion SEN55 catalog (PM1/2.5/4/10 ±10%; RH ±4.5%; T ±0.45 °C; VOC Index 0–500, ethanol-equiv 0–1000 ppm, LOD <0.05 ppm; NOx Index; on-chip RH/T compensation; 4.5 V (4.15–5.5), avg 63 mA / max 110 mA; I2C; RESET/WELL compliant; $19.34–27.38): https://sensirion.com/products/catalog/SEN55/
- Number concentration outputs documented in Sensirion app note "Read Mass and Number Concentrations" (11/2022, linked from SEN55 downloads).
- SEN65: 8 parameters (PM1/2.5/4/10, T, RH, VOC Index, NOx Index), newer small form factor: https://sensirion.com/products/catalog/SEN65/
- robu.in SEN55 ₹3,935 (Out of stock at check): https://robu.in/product/sensirion-sen55-sdn-t-environmental-sensor-pm2-5-co2-voc-temp-rh/ ; SparkFun SEN55 module $36.95: https://www.sparkfun.com/sparkfun-air-quality-sensor-sen55.html (UNVERIFIED price); DigiKey SEN55/SEN65 stock: https://www.digikey.com/en/products/detail/sensirion-ag/SEN55/15217802
- Note: robu.in page lists "Working Current 6.8–8 mA" — copy error on their site; Sensirion datasheet says 63 mA average.

### HPMA115S0 (Honeywell) — not in BD, ~$40–50 (UNVERIFIED)
- VAQUUMS factsheet: R² 0.84, bias −1.0 µg/m³: https://vaquums.eu/wp-content/uploads/2020/06/Factsheet-HPMA115S0.pdf
- RS listing (±15% PM2.5, 10-yr life, UART, 0–1000 µg/m³): https://uk.rs-online.com/web/p/air-quality-sensors/1829169

### Cubic PM2008/PM2012 — not in BD, ~$18–45 OEM (UNVERIFIED)
- AQMD field evaluation of Cubic PM2012SE-B exists (ran 05/29/2025–07/09/2025 vs T640): https://www.aqmd.gov/aq-spec/field-evaluations (results PDF linked there)

### Alphasense OPC-N3 — not in BD, ~$500 (UNVERIFIED)
- AQMD field eval (PM2.5 R² ~0.64 GRIMM / 0.44 BAM / 0.57 T640; underestimates): https://www.aqmd.gov/docs/default-source/aq-spec/field-evaluations/alphasense-opc-n3---field-evaluation.pdf
- AQMD lab eval (underestimates GRIMM/APS; PM10 accuracy ~4–5%): https://www.aqmd.gov/docs/default-source/aq-spec/laboratory-evaluations/alphasense-opc-n3---lab-evaluation.pdf
- Monodisperse 2–10 µm lab eval, AMT 2023: https://amt.copernicus.org/articles/16/191/2023/ ; dust-flux deployment, AMT 2025: https://amt.copernicus.org/articles/18/1201/2025/

### Not thesis-grade (avoid): Sharp GP2Y1010AU0F analog — TechShopBD ৳1,290.04 (it is the Waveshare module): https://techshopbd.com/product/dust-sensor ; DSM501A ৳3,950 OOS at RoboticsBD.

## 2. Gas / VOC sensors

- ENS160+AHT21 combo — BDT 990, in stock, RoboticsBD (RBD-2508): https://store.roboticsbd.com/88-dust-air-quality ; Daraz: https://www.daraz.com.bd/products/sciosense-ens160-air-quality-sensor-i527135440.html ; AliExpress ~$6–10. Digital MOX with internal compensation; outputs TVOC ppb, eCO2 400–65,535 ppm, AQI 1–5; requires RH/T feed (AHT21 on-module covers it); stable baseline after ~3-day conditioning. ScioSense datasheet: https://www.sciosense.com/products/environmental-sensors/ens160/
- SGP41 — BDT 1,850 in stock; SGP40 ৳1,490 (RoboticsBD): VOC + NOx raw → Sensirion Gas Index Algorithm; needs external RH/T compensation library. https://sensirion.com/products/catalog/SGP41/
- BME688 — BDT 2,788 in stock (RoboticsBD): gas resistance raw; needs Bosch BSEC library for IAQ/eCO2; includes T/RH/P. Compare BME680: https://www.bosch-sensortec.com/products/environmental-sensors/gas-sensors-bme680/
- CCS811 — BDT 2,099 in stock (RoboticsBD): documented baseline drift/lock-up issues; costs MORE than ENS160 — skip.
- MQ-135 — BDT 150–175 (TechShopBD ৳175.05: https://techshopbd.com/product/mq135-gas-sensor-module-hydrogen-sulfide-gas-sensing ; electronics.com.bd ৳150: https://electronics.com.bd/mq-135-gas-sensor ; RoboticsBD: https://store.roboticsbd.com/sensors/679-mq-135-gas-sensor-robotics-bangladesh.html ). Uncompensated heated SnO2; qualitative only.
- MiCS-4514 (SGX) — import ~$25 (DFRobot SEN0377 module; UNVERIFIED price). Dual MOX (RED: CO/CH4/H2/EtOH; OX: NO2), two independent heaters (RDRED 82 Ω / VHRED 2.4 V; RDOX 133 Ω / VHOX 1.7 V @5 V per datasheet): https://www.sgxsensortech.com/content/uploads/2014/08/1092_Datasheet-MiCS-4514.pdf — driver complexity high; not in BD.
- Electrochemical (true ppb, calibrated) — all import-only:
  - DFRobot SEN0321 (Winsen ZE27-O3 cell, 0–10 ppm O3, I2C/UART, temp-compensated): https://www.dfrobot.com/product-1942.html (~$60–85 UNVERIFIED)
  - SPEC Sensors DGS-O3 968-042 / DGS2 NO2 970-500 (factory-calibrated digital, temp compensation): https://www.spec-sensors.com/ (~$50–70 UNVERIFIED)
  - Winsen ZE07-CO / ZE08-CH2O ~$20–30 AliExpress (UNVERIFIED); Alphasense CO-A4/NO2-A43F reference-grade $80–150+ (overkill).

## 3. Environmental (RH/T for hygroscopic correction)

- BME280 — TechShopBD ৳421.72: https://techshopbd.com/product/bme280-humidity-temperature-barometric-pressure-sensor ; RoboticsBD ৳420–590: https://store.roboticsbd.com (RH ±3%, P ±1 hPa, T ±0.5 °C)
- SHT41 — BDT 954, OUT OF STOCK at check (RoboticsBD): RH ±1.8% typ, T ±0.2 °C, I2C — best-in-class for correction work; SHT45 ±1.0% RH. Sensirion: https://sensirion.com/products/catalog/SHT41/
- HTU21D — common in BD ~BDT 250–400 (UNVERIFIED), RH ±2%.
- Recommendation: keep BME280 (pressure is useful); add SHT41 (or SEN55 whose internal RH ±4.5% feeds PM channels) for the Barkjohn-style RH correction chapter.

## 4. Support hardware

- DS3231 RTC — BDT 360 RoboticsBD (https://store.roboticsbd.com); TechShopBD page: https://techshopbd.com/product/rtc-eeprom-module-ds3231 . TCXO ±2 ppm (±1 min/yr) + CR2032 backup keeps time through power loss; ESP32 internal RC RTC drifts ~min/hour and DevKits lack the 32 kHz crystal — keep DS3231.
- microSD vs LittleFS: microSD SPI module TechShopBD ৳70.04 (https://techshopbd.com/product/micro-sd-card-module) / RoboticsBD ৳90 (15–30 mA read, 100 mA write per listing: https://store.roboticsbd.com/storage/1121-micro-sd-card-tf-card-reader-module.html ); 16 GB card ~BDT 300–450 (Rokomari "from ৳300": https://rokomari.com/book/187519/16gb-memory-card-hp ; UNVERIFIED). LittleFS: no moving part but caps at ~4 MB flash and wears — SD primary + LittleFS ring-buffer fallback is the robust pattern.
- Power: TP4056 ৳29–32 (CityTech https://www.citytechbd.com/tp4056-charging-module ; RoboticsBD ৳32; TechShopBD boost combo ৳190: https://techshopbd.com/product/tp4056-boost-backup-battery-power-supply-module ). LM2596 buck ৳90–290 (electronics.com.bd ৳90: https://electronics.com.bd/dc-buck-lm2596-dc-dc-buck-converter-step-down-module ; TechShopBD with display ৳240.05: https://techshopbd.com/product/dc-dc-buck-converter-lm2596-with-display ); MP1584 smaller/cheaper ~BDT 50–120 (UNVERIFIED). 18650 cell ~BDT 200–350 + holder ~BDT 30–60 (UNVERIFIED). Supercap (5–6.8 F) ~BDT 100–300 (UNVERIFIED) — clean SD flush on power loss. Solar: 6 V 0.96–1.1 W mini panel BDT 290–350 (RoboticsBD ৳350: https://store.roboticsbd.com/solar-panel/2993-mini-solar-panel-cell-6v-160ma-096w-110mm-x-60mm-robotics-bangladesh.html ; Ready Electronics ৳290: https://readyelectronics.com.bd/product/details/mini-solar-panel-photovoltaic-panel-(diy-kit)-6v ; 2.5 W at electronics.com.bd).

## 5. Connectivity

- ESP32 DevKit V1 ৳525–650 (roboticsshop.com.bd ৳525 UNVERIFIED; RoboticsBD ~৳650).
- ESP32-C6: RoboticsBD C6-N8 ৳828; TechShopBD official ESP32-C6-DevKitC ৳2,860: https://techshopbd.com — WiFi6/BLE5/Zigbee/Thread, but does not solve WiFi dependence; skip unless mesh novelty wanted.
- GSM fallback: SIM800L ৳429–650 (TechShopBD ৳540: https://techshopbd.com/product/sim800l-module ; RoboticsBD ৳490/৳650; Dream RC ৳429 UNVERIFIED; electronics.com.bd ৳450 UNVERIFIED). Needs 3.7–4.2 V 2 A burst supply. 2G (GSM 900/1800) coverage is blanket across Dhaka operators. TTGO T-Call (ESP32+SIM800L+18650 holder) ৳2,550 TechShopBD: https://techshopbd.com/product/ttgo-t-call-esp32-wireless-module-sim800l — cleanest integration.
- SIM7000G (NB-IoT/Cat-M/GPRS): not stocked in BD; Daraz listing exists (UNVERIFIED): https://www.daraz.com.bd/products/lilygottgo-t-sim7000g-mcu32-wrover-e-wifi-bluetooth-development-board-i1584436076.html ; robu.in LILYGO T-SIM7000G: https://robu.in/product/ttgo-tsim7000g-module-esp32-wrover-b-chip-wifi-bluetooth-18560-battery-holder-solar-charge-development-board/ ; KathalTech BD lists it (price UNVERIFIED): https://kathaltech.com/product/lilygo-ttgo-t-sim7000g-4mb-esp32-wireless-communication-module-small-card-development-board
- LoRa: RA-02/SX1278 433 MHz ৳745–890 (CityTech ৳745: https://www.citytechbd.com/ra-02-lora-module ; RoboticsBD ৳859; electronics.com.bd ৳865; Megashop ৳890); RF96/SX1276 868 MHz ৳1,215 (CityTech). No public LoRaWAN network in BD — requires own gateway node (2nd ESP32+RA-02 at home base). Choose LoRa only for multi-node zero-data-cost surveys; otherwise WiFi+GSM is simpler.

## 6. Bottom line for the thesis build
Verified-in-BD, in-stock, one-stop (RoboticsBD): PMS5003 2,790 / SPS30 3,750 / PMS7003 2,450 / PMSA003 3,350 / ENS160+AHT21 990 / SGP41 1,850 / BME688 2,788 / DS3231 360 / microSD 90 / TP4056 32 / TTGO T-Display 2,750. TechShopBD covers ESP32, BME280, microSD, TTGO T-Call, LM2596, MQ-135 but NO thesis-grade PM sensor. Import-only: SEN55/SEN65, SDS011, HPMA115S0, Cubic, OPC-N3, electrochemical gas sensors. Thesis framing: PMS5003 (field channel) + SPS30 (evaluation-grade reference) + ENS160+AHT21 (VOC) + BME280/SHT41 (correction inputs) + DS3231/microSD (integrity) + GSM fallback (completeness) directly supports a validation-and-correction chapter citing AQMD AQ-SPEC, VAQUUMS, Barkjohn 2021, and AMT 2023/2024.
