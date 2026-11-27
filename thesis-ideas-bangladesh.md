# MSc Thesis Idea Guide — Data Science & Machine Learning (বাংলাদেশ প্রেক্ষাপট)

> প্রোফাইল: BSc CSE (২০২০, IoT থিসিস), ২০২০–২৬ full-stack software engineer (.NET/Angular/SQL), মাস্টার্স কোর্সওয়ার্ক: data wrangling, Python, regression, time series, ML, deep learning, big data। Tekko BD — Arduino/ESP32 ইলেকট্রনিক্স বিজনেস।
> সময়সীমা: **৩ মাস (৯০ দিন)**। শুরুর প্ল্যান্ড: নভেম্বর ২০২৬।
> 🔬 **এই সংস্করণ (v2, ২০২৬-১১-১২):** ৫টি parallel research agent মোট ১০০+ ওয়েব-সার্চ করে প্রতিটি ডেটা-সোর্স, গ্যাপ ও দাম যাচাই করেছে — আর কোনো "অনুমান" নেই।
> 📄 চূড়ান্ত নির্বাচিত আইডিয়ার ফুল প্রপোজাল: `thesis-air-quality-proposal.md` (এই ফোল্ডারেই)

---

## কনসেপ্ট ইনডেক্স

| # | কনসেপ্ট | ধরন | রেটিং /10 | স্ট্যাটাস |
|---|---|---|---|---|
| 1 | এয়ার কোয়ালিটি IoT নেটওয়ার্ক + ক্যালিব্রেশন + AQI ফোরকাস্ট | IoT + Regression + Time Series | **8.7** | ✅ **চূড়ান্ত নির্বাচিত** |
| 2 | সোলার PV গ্রাউন্ড-ট্রুথ রিগ + irradiance বেঞ্চমার্ক + ফোরকাস্ট | IoT + Time Series | 8.4 | বিকল্প ১ |
| 3 | বন্যা/নদী-ড্রেইন স্তর IoT নেটওয়ার্ক + nowcasting | IoT + Time Series + Data Engineering | 7.6 | বিকল্প ২ |
| 4 | নিত্যপণ্যের দাম ফোরকাস্ট + স্পাইক ডিটেকশন + CPI nowcast | Data Engineering + Time Series | 7.5 | বিকল্প ৩ (হার্ডওয়্যার-মুক্ত) |
| A | 🌡️ ঢাকা হিট-স্ট্রেস ম্যাপিং + হিটওয়েভ nowcasting (লো-কস্ট sensor mesh) | IoT + Spatial ML | 8.3 | নতুন গ্যাপ-প্রপোজাল ১ |
| B | 💧 বুড়িগঙ্গা–ধলেশ্বরী দূষণ: continuous IoT + Sentinel-2 fusion | IoT + Remote Sensing + ML | 7.8 | নতুন গ্যাপ-প্রপোজাল ২ |
| C | 🥔 পটেটো কোল্ড-স্টোর টেলিমেট্রি + spoilage-risk | IoT + Anomaly Detection | 7.2 | নতুন গ্যাপ-প্রপোজাল ৩ |

- ❌ **সম্পূর্ণ বাদ:** ডেঙ্গু ফোরকাস্ট ও পাতার রোগ শনাক্তকরণ — আপনার নির্দেশে এই সংস্করণ থেকে সম্পূর্ণ সরানো হয়েছে।
- ❌ **রিসার্চে বাদ পড়া নতুন-প্রপোজাল প্রার্থী:** CML রেইনফল (টেলিকম ডেটা NDA ৯০ দিনে অসম্ভব), স্মার্ট-মিটার NTL/চুরি ডিটেকশন (utility ডেটা confidential), noise mapping (২০২৬-এই ঢাকার প্রথম সিটিওয়াইড ম্যাপ প্রকাশিত — নভেলটি শেষ)।

---

# কনসেপ্ট 1 (🥇 চূড়ান্ত): ঢাকা এয়ার কোয়ালিটি — লো-কস্ট IoT নেটওয়ার্ক + ML ক্যালিব্রেশন + AQI ফোরকাস্ট

## Thesis Goal
ESP32 + PMS5003 + BME280 দিয়ে লো-কস্ট PM মনিটর বানানো, DoE CAMS রেফারেন্সের সাথে co-location করে hygroscopic-correction + ML ক্যালিব্রেশন, ক্যালিব্রেশন-ট্রান্সফার টেস্ট, তারপর ২৪–৪৮ ঘণ্টার AQI ফোরকাস্ট — সব একটা বাংলা পাবলিক ড্যাশবোর্ডে।

## পরিস্থিতি কেমন (ভেরিফাইড, নভেম্বর ২০২৬)
- **US Embassy মনিটর মৃত:** State Dept প্রোগ্রাম মার্চ ২০২৫-এ শেষ; ঢাকার শেষ ডেটা-পয়েন্ট **২০২৫-০৩-০৪** ([AQICN হিস্টোরিক্যাল](https://aqicn.org/historical/#!city:bangladesh/dhaka/us-consulate), [CREA](https://energyandcleanair.org/us-embassy-aq-data-halt))। এয়ারনাউ-এর এমব্যাসি পেজ এখন 404।
- **সরকারি বুঝে নেওয়া:** DoE-র **১৬টা CAMS** স্টেশন (ঢাকায় ৩টা: Agargaon, BARC Farmgate, Darus Salaam/CAMS-3); নভেম্বর ২০২৩ থেকে লাইভ AQI ([CASE/DoE](https://case.doe.gov.bd)) — কিন্তু **bulk download API নেই**, শুধু লাইভ ভ্যালু + মাসিক PDF। DoE ২০২৫-এ ঢাকায় ~২০টা লো-কস্ট নোডও বসিয়েছে।
- **গবেষণা-সুবিধা:** CAMS-3 (Darus Salaam) ঢাকার স্ট্যান্ডার্ড অ্যাকাডেমিক রেফারেন্স স্টেশন; DoE-গবেষক সহযোগিতার প্রেসিডেন্ট আছে। একটা hourly CAMS+meteorology ডেটাসেট Mendeley-তে ওপেন: [hwmzyh5w4w](https://data.mendeley.com/datasets/hwmzyh5w4w)।
- ঢাকা প্রতি শীতে বিশ্বশীর্ষ দূষিত শহর-তালিকায়; ২০২৪-এ বাংলাদেশ দূষিত দেশ-তালিকায় ২য় ([IQAir](https://www.iqair.com/air-quality/bangladesh))।

## ডেটা সোর্সিং (সব ভেরিফাইড)

| সোর্স | কী দেবে | অ্যাক্সেস | সীমাবদ্ধতা |
|---|---|---|---|
| নিজস্ব ESP32 নোড (×2–10) | hourly PM1/2.5/10 + temp/RH গ্রাউন্ড-ট্রুথ | Tekko BD স্টক | ক্যালিব্রেশন ছাড়া বিশ্বস্ত নয় — এটাই থিসিস |
| [DoE CAMS / CASE](https://case.doe.gov.bd) | রেফারেন্স-গ্রেড PM2.5/PM10/গ্যাস, লাইভ AQI | ফ্রি লাইভ + মাসিক PDF; co-location-এর জন্য অনুমতি লাগবে | bulk API নেই |
| [CAMS hourly ডেটাসেট (Mendeley)](https://data.mendeley.com/datasets/hwmzyh5w4w) | hourly AQ+আবহাওয়া হিস্ট্রি | ফ্রি ডাউনলোড | কভারেজ সীমিত |
| [AQICN বাংলাদেশ ম্যাপ](https://aqicn.org/map/bangladesh/) | ~৫৪টা স্টেশন (ঢাকায় ~৩৭), রিয়েল-টাইম + হিস্টোরিক্যাল + [API](https://aqicn.org/api) | ফ্রি (token) | লো-কস্ট নোডগুলো unvalidated |
| [OpenAQ v3](https://explore.openaq.org) | স্টেশন-এগ্রিগেট ডেটা, ফ্রি API key (60 req/min) | ফ্রি | v1/v2 জানুয়ারি ২০২৫-এ বন্ধ — পুরনো টিউটোরিয়াল কাজ করবে না |
| [IQAir ঢাকা](https://www.iqair.com/air-quality/bangladesh/dhaka) | রিয়েল-টাইম + ফোরকাস্ট তুলনা | ফ্রি | বিস্তারিত আর্কাইভ paid |
| [Open-Meteo Air Quality API](https://open-meteo.com/en/docs/air-quality-api) | CAMS global PM2.5, hourly ফোরকাস্ট+আর্কাইভ | ফ্রি | ~৪৫ কিমি গ্রিড — শুধু সিটি-গড় |
| [Sentinel-5P TROPOMI](https://dataspace.copernicus.eu/data-collections/copernicus-sentinel-missions/sentinel-5p) | NO2/SO2/AOD স্যাটেলাইট ফিচার | ফ্রি | PM2.5 সরাসরি নয় |
| MERRA-2 (GOCART) | এরোসল স্পিসিজ | ফ্রি | S Asia PM2.5 ~১.৫–৩× কম দেখায়, bias-correction লাগবে ([প্রমাণ](https://www.nature.com/articles/s41598-026-37934-9)) |

## আন্তর্জাতিক গ্যাপ (২০২৪–২৬ লিটারেচার)
1. **সাব-$20 সেন্সরের ঢাকা-ক্যালিব্রেশন নেই:** ২০২৫-এ [Hossain et al., ACS ES&T Air](https://pubs.acs.org/doi/abs/10.1021/acsestair.5c00105) ঢাকায় শুধু প্রিমিয়াম PurpleAir টেস্ট করেছে — PMS5003/SDS011/SEN55 ক্লাসের সেন্সর ঢাকার >200 µg/m³ রেজিমে কেউ ক্যালিব্রেট করেনি।
2. **Hygroscopic correction নতুন ফ্রন্টিয়ার:** [Patel et al. 2024, AMT](https://amt.copernicus.org/articles/17/1051/2024) — আর্দ্রতা-নির্ভর bias ঠিক করার মডেল আছে, S Asia-তে ফিল্ড-ভ্যালিডেশন নেই।
3. **ক্যালিব্রেশন-ট্রান্সফার:** এক নোডে ক্যালিব্রেট করে অন্য নোডে transfer — LMIC-এ প্রায় টেস্টই হয়নি ([Zhivkov 2026](https://www.mdpi.com/2073-4433/17/4/335), [Mahajan 2025 npj CAS](https://www.nature.com/articles/s41612-025-01145-2))।
4. **মনসুন-ড্রিফট কোয়ান্টিফিকেশন:** concept-drift-triggered recalibration আছে ([D'Elia 2024](https://pmc.ncbi.nlm.nih.gov/articles/PMC11086340)), কিন্তু S Asia-র মনসুন-সিজন drift স্টাডি নেই (৯০ দিনে এটা কভার হবে না — future work)।
5. **স্ট্রিট-স্কেল nowcasting:** CAMS + সেন্সর + স্যাটেলাইট fusion করে ঢাকার AQI nowcaster — কেউ করেনি।

## IoT এক্সপেরিয়েন্স → প্ল্যান
- **হার্ডওয়্যার রিস্ক শূন্য:** BSc থিসিসে MAX30102+ESP32 করেছেন, Tekko BD-র স্টক+সাপ্লাই চেইন নিজের — প্রথম প্রোটোটাইপ সপ্তাহ ২-এর মধ্যে লাইভ।
- ফার্মওয়্যার: ESP32 → ৬০ সেকেন্ড প্রতি রিডিং → WiFi → MQTT/HTTP → PostgreSQL (নিজের .NET স্ট্যাকের সাথে সরাসরি ম্যাপ)।
- লোকাল SD বাফার + retry (লোডশেডিং-প্রুফ); BME280-এর RH ফিচার ক্যালিব্রেশনের মূল অস্ত্র।
- শেষ হলে ক্যালিব্রেটেড মনিটর = **Tekko BD-র প্রিমিয়াম প্রোডাক্ট** — ডিগ্রি + বিজনেস একসাথে।

## কম্পোনেন্ট + খরচ (BD retail ভেরিফাইড; bulk = AliExpress)

| কম্পোনেন্ট | কাজ | USD | BDT |
|---|---|---|---|
| ESP32-WROOM devkit | MCU + WiFi | $4–6 | ৳520–650 |
| PMS5003 | PM1/2.5/10 লেজার সেন্সর | $12–18 | ৳2,790 ([Robotics BD](https://store.roboticsbd.com/sensors/1716-pm25-air-quality-sensor-pms5003-high-precision-digital-output-module-robotics-bangladesh.html)) |
| BME280 | T/RH/P — RH-করেকশনের জন্য অপরিহার্য | $5–9 | ৳620–780 |
| microSD + কার্ড | অফলাইন বাফার | $2–4 | ৳250–500 |
| 18650 + TP4056 + 5W সোলার | লোডশেডিং-প্রুফ পাওয়ার | $6–10 | ৳750–1,200 |
| IP65 enclosure + মাউন্ট | আবহাওয়া-প্রুফিং | $3–8 | ৳400–1,000 |
| ঐচ্ছিক: SIM800L | GSM ব্যাকআপ | $3–6 | ৳540 |
| ঐচ্ছিক আপগ্রেড: SEN55 (PM+VOC/NOx+RH/T) | গ্যাস + PM এক মডিউলে | $45–70 | ৳5,500–8,600 |

- **সিঙ্গেল নোড:** BD retail ~৳5,300–6,900; AliExpress bulk ~৳4,300–6,800 ($35–55)
- **থিসিস-মিনিমাম ×২ নোড:** ~৳11,000–14,000
- **১০-নোড নেটওয়ার্ক:** ~$450–700 (**৳55,000–86,000**) + ১ গেটওয়ে
- **ক্লাউড:** ফ্রি টিয়ারে $0 (Supabase/InfluxDB Cloud/ThingSpeak); VPS হলে ৳500–740/মাস

## ফিজিবিলিটি (৯০ দিন, নভেম্বর শুরু)
- **টাইমিং পারফেক্ট:** Nov–Feb শীত-দূষণ মৌসুম = ক্যালিব্রেশনের সবচেয়ে বড় dynamic range।
- **সপ্তাহ ১-এই করুন:** DoE/CAMS co-location অনুমতির আবেদন (লিড টাইম ২–৬ সপ্তাহ)। ফলব্যাক: AQICN-এ লিস্টেড CAMS_Agargaon লাইভ ফিড + IUB/BUET ক্যাম্পাস স্টেশন।
- **রিস্ক:** সেন্সর saturation >500 µg/m³; RH-bias (BME280 + hygroscopic করেকশন দিয়ে মিটিগেট); ইমপোর্ট দেরি (প্রথম ইউনিট BD retail থেকে); CAMS bulk API নেই (Mendeley ডেটাসেট ফলব্যাক)।
- **নভেলটি বক্তব্য:** ঢাকার এক্সট্রিম রেজিমে সাব-$20 সেন্সরের প্রথম ওপেন ক্যালিব্রেশন + ক্যালিব্রেশন-ট্রান্সফার + fusion nowcasting — এক ডেটাসেট থেকে ৩টা পাবলিশেবল কন্ট্রিবিউশন।

**টাইম:** ~৮৫–৯০ দিন। **রেটিং: 8.7/10** 🥇

---

# কনসেপ্ট 2: রুফটপ সোলার — লো-কস্ট গ্রাউন্ড-ট্রুথ রিগ + irradiance বেঞ্চমার্ক + ফোরকাস্ট

## Thesis Goal
<$50-এর ESP32 + INA219 + BH1750 মনিটরিং রিগ বানিয়ে ঢাকায় NASA POWER, ERA5, Open-Meteo ও Himawari-derived GHI-এর **প্রথম লোকাল গ্রাউন্ড-ট্রুথ টেস্ট**, তারপর মাল্টি-ইয়ার হিস্ট্রি-ট্রেইনড শর্ট-টার্ম (১৫ মিনিট–৩ ঘণ্টা) প্রোবাবিলিস্টিক ফোরকাস্ট।

## পরিস্থিতি (ভেরিফাইড)
- BD GHI **4.33–4.95 kWh/m²/day** ([World Bank Global Solar Atlas](https://globalsolaratlas.info/map?c=23.647356,90.3458,8&r=BGD)); নেট-মিটারড রুফটপ ~179 MWp রেজিস্টার্ড; [Net Metering Guidelines-2025](https://solar.sreda.gov.bd/doc/Net%20Metering%20Guidelines-2025.pdf) প্রকাশিত।
- **সমালোচনামূলক ফাঁক:** বাংলাদেশের শেষ গ্রাউন্ড irradiance ক্যাম্পেইন **২০১৭–১৮** (World Bank/ESMAP + ৭টা UNDP/SREDA স্টেশন) — এরপর কিছু নেই; [BMD](https://dataportal.bmd.gov.bd) রেডিয়েশন ডেটা paid + আবেদন করতে হয় **৩ মাস আগে**। অর্থাৎ যেকোনো লো-কস্ট রিগই দেশের বর্তমান একমাত্র ওপেন গ্রাউন্ড-ট্রুথ হয়ে যায়।

## ডেটা সোর্সিং (সব ফ্রি)

| সোর্স | কী দেবে | সীমাবদ্ধতা |
|---|---|---|
| [NASA POWER](https://power.larc.nasa.gov/data-access-viewer) | hourly GHI/DNI/DHI, REST, key ছাড়া | স্যাটেলাইট-মডেলড, ~0.1° গ্রিড |
| [Open-Meteo](https://open-meteo.com/en/docs) + [Satellite Radiation API](https://open-meteo.com/en/docs/satellite-radiation-api) | hourly রেডিয়েশন, আর্কাইভ ১৯৪০/১৯৮৩ থেকে + ফোরকাস্ট | ~১০ কিমি |
| [Global Solar Atlas](https://globalsolaratlas.info/download/bangladesh) | BD GeoTIFF লেয়ার, লং-টার্ম ক্লাইমেটোলজি | টাইম-সিরিজ নয় |
| [ERA5 / ERA5-Land](https://cds.climate.copernicus.eu/datasets/reanalysis-era5-single-levels) | hourly SSR 1940–present | ~২৫–৩১ কিমি |
| [Himawari-9 (JAXA P-Tree)](https://www.eorc.jaxa.jp/ptree) / [NOAA AWS মিরর](https://registry.opendata.aws/noaa-himawari) | ১০-মিনিট স্যাটেলাইট ইমেজরি — cloud-motion nowcasting-এর মূল ডেটা | বড় ফাইল, প্রসেসিং লাগবে |
| [PVOutput.org](https://pvoutput.org/help/live_data.html) | কমিউনিটি PV আউটপুট | BD সিস্টেম প্রায় নেই |
| নিজস্ব রিগ (×২) | মিনিট-স্কেল পাওয়ার + লাক্স | — |

## আন্তর্জাতিক গ্যাপ
1. **BD-তে Himawari-ভিত্তিক কিছুই নেই:** রিজিওনাল সেরা কাজ থাইল্যান্ডের ([Suwanwimolkul 2025, Solar Energy](https://arxiv.org/html/2409.16320v1)); বাংলাদেশের GHI-ম্যাপিং/nowcasting স্টাডি শূন্য।
2. **Intra-hour fusion:** Himawari (১০-মিনিট) + গ্রাউন্ড (১-মিনিট) pairing মনসুন-শহরে অপ্রচলিত।
3. **Soiling:** ঢাকার ধুলোতে প্যানেল soiling স্টাডি ছোট-স্কেল/লো-ভেনু ([Al Mansur 2023](https://www.banglajol.info/index.php/GUBJSE/article/view/74947/49830)); continuous IoT soiling-rate মনিটরিং নেই।
4. **Probabilistic forecasting মনসুন জলবায়ুতে:** quantile পদ্ধতি আছে, monsoon-climate ইভালুয়েশন স্পার্স।
5. **DIY রিগ ভ্যালিডেশন:** lux→W/m² regression পদ্ধতি সদ্য প্রকাশিত ([MDPI Technologies 2025](https://www.mdpi.com/2227-7080/13/5/182)) — BD-প্রেক্ষাপটে প্রয়োগ নতুন।

## IoT এক্সপেরিয়েন্স → প্ল্যান
- পাওয়ার-ব্যাংক/প্যানেল প্রজেক্টের অভিজ্ঞতা সরাসরি কাজে; INA219 ডিসি লগিংয়ের সেরা চয়েস (I2C, V+I+P একসাথে)।
- ⚠️ **PZEM-004T প্যানেলের DC সাইডে চলবে না (AC-only)** — ইনভার্টারের AC আউটপুট লাগলে তবেই।
- দুই রিগ: একটা খোলা ছাদ (irradiance), একটা soiling-এক্সপেরিমেন্ট (পরিষ্কার vs অপরিষ্কার প্যানেল)।

## কম্পোনেন্ট + খরচ (প্রতি রিগ)

| কম্পোনেন্ট | কাজ | USD | BDT |
|---|---|---|---|
| 20W 12V প্যানেল | লগিং টার্গেট | $8–12 | ৳980–1,500 |
| ESP32 devkit | লগার + WiFi | $4–5 | ৳479–650 |
| **INA219** | PV DC V+I+P | $2 | ~৳200 |
| DS18B20 waterproof | প্যানেল টেম্প | $1.5 | ~৳180 |
| BH1750 | লাক্স → W/m² regression | $1.5 | ~৳180 |
| microSD + DS3231 RTC | অফলাইন টাইমস্ট্যাম্প | $4.7 | ৳500–570 |
| 18650 + TP4056 | ব্যাকআপ পাওয়ার | $3.5 | ~৳430 |

- **রিগ ≈ $38–48 (৳4,700–5,900); ×২ রিগ ≈ ৳9,400–11,800** — সব কনসেপ্টের মধ্যে সস্ততম IoT সেটআপ।
- রেফারেন্স pyranometer (Apogee SP-110, ~$255) না-কেনাই বরং নভেলটি — সস্তা রিগ কতটা যায় সেটাই থিসিস।

## ফিজিবিলিটি
- ৯০ দিনে মনসুন কভার হবে **না** — ডিসেম্বর–ফেব্রুয়ারি শুরু = ড্রাই-সিজন + ধুলো-সিজন (soiling অ্যাঙ্গেল পারফেক্ট, monsoon cloud সবচেয়ে কঠিন রেজিম — limitation হিসেবে লিখুন)।
- ভ্যালিডেশন "vs reanalysis/স্যাটেলাইট প্রোডাক্ট" ফ্রেমিং করুন — circular validation এড়াতে ট্রেইন ও টেস্টে একই সোর্স ব্যবহার নয়।
- ফোরকাস্ট মডেল মাল্টি-ইয়ার Open-Meteo/ERA5 হিস্ট্রিতে ট্রেইন, রিগ = টেস্ট সেট — শর্ট-রেকর্ড ফাঁদ এড়ানো।

**টাইম:** ~৭৫–৮৫ দিন। **রেটিং: 8.4/10**

---

# কনসেপ্ট 3: ঢাকা প্লুভিয়াল ফ্লাড + নদীর স্তর — IoT নেটওয়ার্ক + nowcasting

## Thesis Goal
৩টা ESP32 + JSN-SR04T + LoRa নোড দিয়ে ড্রেইন/খাল/নদীর জলস্তর মিনিট-স্কেলে লগ, GPM IMERG বৃষ্টি + GloFAS discharge-এর সাথে fusion করে ML nowcasting, FFWC/GloFAS operational ফোরকাস্টের বিপরীতে বেঞ্চমার্ক।

## পরিস্থিতি (ভেরিফাইড)
- **FFWC-র REST API আসলেই আছে:** [api.ffwc.gov.bd](https://api.ffwc.gov.bd/?format=api) — রিয়েল-টাইম লেভেল + 24/48-ঘণ্টা ফোরকাস্ট; ডকস রেজিস্ট্রেশনের পরে (api.support@bwdb.gov.bd — টার্নঅ্যারাউন্ড ধীর)। সাইট JS-heavy, স্ক্র্যাপার ভাঙে।
- BWDB লং-টার্ম হিস্ট্রির জন্য **ফরমাল চিঠি** লাগে (সপ্তাহ–মাস) — সপ্তাহ ১-এ ফাইল করুন।
- [IWM](https://www.iwmbd.org) ডেটা ওপেন নয় — paid consultancy asset; collaborator হিসেবেই ভাবুন।
- ২০২২/২০২৪ সিলেট ফ্ল্যাশ ফ্লাড এখনো লাইভ টপিক ([২০২৪ বান AGU বিশ্লেষণ](https://agupubs.onlinelibrary.wiley.com/doi/full/10.1029/2025WR042679))।

## ডেটা সোর্সিং (ফ্রি)

| সোর্স | কী দেবে | সীমাবদ্ধতা |
|---|---|---|
| [GPM IMERG](https://gpm.nasa.gov/data/imerg) | ৩০-মিনিট, 0.1° স্যাটেলাইট বৃষ্টি; Final জুন ২০০০ থেকে ([AWS](https://registry.opendata.aws/nasa-gpm3imergdf)) | Final ~৩.৫ মাস ল্যাগ; Early = NRT |
| [CHIRPS v2/v3](https://data.chc.ucsb.edu/products/CHIRPS-2.0/) | ১৯৮১–present, ~৫ কিমি ডেইলি বৃষ্টি | v3 [Sci Data 2025](https://www.nature.com/articles/s41597-025-05014-8)-এ প্রকাশিত |
| [Open-Meteo Flood API](https://open-meteo.com/en/docs/flood-api) | GloFAS discharge ১৯৮৪–present + ৭-দিন ফোরকাস্ট, BD বেসিন কভারড, key ছাড়া | ৫ কিমি, ছোট নদীতে ক্যালিব্রেশন দুর্বল |
| [Nature Sci Data: GBM streamflow ১৯৫১–২০২৩](https://www.nature.com/articles/s41597-025-05014-8) | ৯ কিমি ডেইলি গ্রিডেড স্ট্রিমফ্লো, ফ্রি | model-reconstructed, observed নয় |
| [Sentinel-1 SAR](https://sentiwiki.copernicus.eu/web/s1-mission) | মেঘ ভেদ করে বন্যা-ম্যাপিং; S1C থেকে ৬-দিন রিপিট ফেরত | ৬-১২ দিন — ফ্ল্যাশ-ফ্লাড ডাইনামিক্সের জন্য ধীর |
| [Global Flood Database](https://global-flood-database.cloudtostreet.info) | ৪,৫২৩ MODIS ইভেন্ট ১৯৮৫–২০১৬, GeoTIFF | ২০১৬-তে শেষ |
| [Dartmouth/FFWC বুলেটিন](https://ffwc.gov.bd) | দেশের danger-point লেভেল + হাইড্রোগ্রাফ | bulk CSV নেই |

## আন্তর্জাতিক গ্যাপ
1. **ঢাকার প্লুভিয়াল nowcasting-এ লো-কস্ট/সিটিজেন সেন্সর স্টাডি — একটাও নেই (ভেরিফায়েড অনুপস্থিতি):** ঢাকার কাজ শুধু MIKE+ হাইড্রোডাইনামিক ([২০২৪](https://www.preprints.org/manuscript/202409.0203)); USGS-পর্যায়ের লো-কস্ট নেটওয়ার্ক অন্যত্র প্রমাণিত ([উদাহরণ](https://www.usgs.gov/centers/upper-midwest-water-science-center/science/low-cost-sensor-networks-pluvial-flash-flood))।
2. **Haor ফ্ল্যাশ-ফ্লাড short-lead nowcasting:** susceptibility ম্যাপিং আছে, operational nowcasting নেই ([HaorFloodAlert arXiv 2026](https://arxiv.org/html/2605.20167))।
3. **ML vs GloFAS/FFWC operational বেঞ্চমার্ক GBM নদীতে:** গ্লোবাল LSTM-যুগের প্রেক্ষাপটে ([Nearing 2024, Nature](https://www.nature.com/articles/s41586-024-07145-1)) বাংলাদেশ-নির্দিষ্ট বেঞ্চমার্ক নেই।
4. **SAR + continuous IoT লেভেল fusion:** SAR-এর ৬-দিন ফাঁক মিনিট-স্কেল সেন্সর দিয়ে ভরাট করার কাজ নেই।
5. **Crowdsourced obs assimilation:** রিভিউ আছে, বাংলাদেশ অ্যাপ্লিকেশন প্রায় শূন্য।

## IoT এক্সপেরিয়েন্স → প্ল্যান
- এটা তিনটা IoT-কনসেপ্টের মধ্যে সবচেয়ে হার্ডওয়্যার-হেভি — আপনার জন্য বড় সুবিধা, অন্য কোহোর্টের জন্য ব্লকার।
- নতুন শেখা: LoRa (Ra-02, ৪৩৩ MHz) — নোড↔গেটওয়ে মেশ; WiFi নেই এমন জায়গায় SIM800L ফলব্যাক।
- নোড ডিপ্লয়: ক্যাম্পাস/চেনা ছাদ (চুরি-ঝুঁকি কমাতে); শুকনো মৌসুমে বেসলাইন ক্যালিব্রেশন।

## কম্পোনেন্ট + খরচ

| কম্পোনেন্ট | কাজ | USD | BDT |
|---|---|---|---|
| ESP32 devboard | নোড কন্ট্রোলার | $6 | ৳740 |
| JSN-SR04T (IP66 প্রোব) | নন-কন্ট্যাক্ট জলস্তর (২৫–৪৫০ সেমি) | $11 | ৳1,355 |
| Tipping-bucket রেইন গেজ (MISOL-type) | বৃষ্টি ইনপুট | $16 | ৳1,970 |
| LoRa Ra-02 (SX1278) | 433MHz নোড লিংক | $5 | ৳615 |
| গেটওয়ে (ESP32 + SX1278) | WiFi-বিহীন আপলিংক | $12 | ৳1,480 |
| SIM800L + ডেটা | GSM ফলব্যাক | $8 | ৳985 |
| 6W সোলার + TP4056 + 2×18650 | অফ-গ্রিড পাওয়ার | $16 | ৳1,970 |
| IP67 enclosure + গ্রন্থি + অ্যান্টেনা | প্রোটেকশন | $11 | ৳1,355 |

- **সিঙ্গেল নোড ≈ $62 (৳7,600); ৩ নোড + গেটওয়ে ≈ $210 (৳25,800)** + ক্লাউড ~৳2,200/৯০ দিন
- 80 GHz রাডার-লেভেল মডিউল (ফোম/টার্বিউলেন্স-প্রুফ) চাইলে ~$69 — থিসিসে দরকার নেই।

## ফিজিবিলিটি
- **বড় সীমাবদ্ধতা:** নভেম্বর শুরু = শুকনো মৌসুম; লাইভ বন্যা-ইভেন্ট ৯০ দিনে পাবেন না। প্ল্যান: হিস্ট্রি ব্যাকটেস্টিং (IMERG+GloFAS+FFWC, ২০২৪ বান ইভেন্ট সহ) + ড্রাই-সিজন হার্ডওয়্যার বেসলাইন — মনসুন ভ্যালিডেশন থিসিস-এক্সটেনশন/future work।
- BWDB চিঠি সপ্তাহ ১-এ; FFWC API রেজিস্ট্রেশন একই দিনে।
- রিস্ক: আল্ট্রাসনিক ড্রিফট/ফোম/ডেব্রি ফাউলিং; LoRa obstruction ঘন ঢাকায়; single-season ML ভ্যালিডেশন।

**টাইম:** ~৮০–৯০ দিন। **রেটিং: 7.6/10**

---

# কনসেপ্ট 4: নিত্যপণ্যের দাম ফোরকাস্ট + স্পাইক ডিটেকশন + CPI nowcast (হার্ডওয়্যার-মুক্ত)

## Thesis Goal
DAM+TCB থেকে দৈনিক দামের ওপেন পাইপলাইন → চাল/পেঁয়াজ/তেল/ডিমের মাল্টি-হরাইজন ফোরকাস্ট (ARIMA/GARCH vs GBDT) → unsupervised স্পাইক ডিটেক্টর → স্পাইক-ইনডেক্স দিয়ে BBS ফুড CPI-র nowcast (১ মাস আগাম) — ২০২৪ বন্যা ইভেন্ট-স্টাডিতে ভ্যালিডেটেড।

## পরিস্থিতি (ভেরিফাইড)
- BBS CPI **নতুন base year FY2021-22=100** (এপ্রিল ২০২৩ থেকে chained); রিলিজ ~১ মাস ল্যাগ; ফুড ইনফ্লেশন Oct 2026: **6.40%**, পিক Jul 2024: **14.10%** ([Trading Economics/BBS](https://tradingeconomics.com/bangladesh/food-inflation))।
- FPMU-র কোনো পাবলিক ডেটা পোর্টাল **নেই**।

## ডেটা সোর্সিং (সব ফ্রি)

| সোর্স | কী দেবে | সীমাবদ্ধতা |
|---|---|---|
| [DAM দৈনিক রিপোর্ট](https://market.dam.gov.bd/market_daily_price_report?L=E) | রাইস/তেল/পেঁয়াজ/ডিম রিটেইল+হোলসেল, ডিভিশন→মার্কেট লেভেল; গভীরতা ~৫ বছর | API নেই — ডেইলি স্ক্র্যাপিং; ইউনিট অসঙ্গতি (লিটার vs কেজি, হালি vs ডজন); পোর্টাল আউটেজ |
| [AgriPriceBD (Mendeley)](https://data.mendeley.com/datasets/bkmxnrn3hn) | DAM-PDF থেকে ডিজিটাইজড ডেটাসেট — ব্যাকফিল শর্টকাট | ~0.22% zero-gap রেকর্ড |
| [TCB দৈনিক দাম](http://tcb.gov.bd/pages/daily-rmps) | ঢাকা রিটেইল, last-30-days ভিউ | ঢাকা-অনলি, খুব ছোট হিস্ট্রি |
| [WFP VAM + HDX bulk CSV](https://data.humdata.org/dataset/global-wfp-food-prices) | দশক-গভীর মার্কেট-লেভেল রিটেইল দাম (40.5 MB) | মাসিক-ish |
| [FAO GIEWS/FPMA](https://fpma.fao.org) | BD-সহ ২,১০০+ মাসিক সিরিজ + কান্ট্রি ব্রিফ | bulk API নেই |
| [BBS CPI](http://bbs.gov.bd/pages/static-pages/6922de7a933eb65569e1ae8f) | মাসিক ফুড/নন-ফুড CPI (PDF) | ~১ মাস ল্যাগ — এটাই থিসিসের nowcast-টার্গেট |
| [Bangladesh Bank Open Data](https://www.bb.org.bd/en/index.php/econdata/) | Excel: এক্সচেঞ্জ রেট, মানি সাপ্লাই (২০ বছর+) | API নেই |
| [World Bank Pink Sheet](https://www.worldbank.org/en/research/commodity-markets) + [IMF PCPS](https://www.imf.org/en/Research/commodity-prices) | আন্তর্জাতিক রেফারেন্স দাম (transmission মডেলের জন্য) | মাসিক |

## আন্তর্জাতিক গ্যাপ
1. **BD লিটারেচার ARIMA-dominated:** সাম্প্রতিক কাজও এক-কমোডিটি ARIMA ([AJEBA 2025](https://journalajeba.com/index.php/AJEBA/article/view/1972)); মাল্টি-হরাইজন বেঞ্চমার্ক + এক্সোজেনাস কোভ্যারিয়েট + rolling-origin CV অনুপস্থিত।
2. **স্পাইক/"সিন্ডিকেট" ডিটেকশন:** FAO/UNCTAD এখনো heuristic indicator ব্যবহার করে ([সংজ্ঞা](https://sdgpulse.unctad.org/glossary/food-price-anomalies/index.html)); official thin-market ডেটায় applied detector নেই — জাতীয় আলোচনা আছে ([Daily Star](https://www.thedailystar.net/business/news/breaking-the-syndicate-ai-fair-prices-4137701)), কোয়ান্টিটেটিভ ভিত্তি নেই।
3. **জলবায়ু-শক → দাম transmission:** বন্যা→ফসল ডকুমেন্টেড ([FAO 2024](https://openknowledge.fao.org/bitstreams/2629aaaa-8252-4776-b4a9-4e7d512c3dc4/download)), রিটেইল-দামের event-study attribution পাতলা ([Rahman 2025](https://link.springer.com/article/10.1007/s43621-025-00848-z))।
4. **ফুড CPI nowcasting:** ভারতে আছে ([SSRN 2024](https://papers.ssrn.com/sol3/papers.cfm?abstract_id=5085513)), বাংলাদেশে BBS-এর ১-মাস ল্যাগ থাকতেও analogue নেই।
5. **ক্রস-কমোডিটি spillover নেটওয়ার্ক:** গ্লোবাল-গ্রেইন স্কেলে আছে, BD essentials-এ নেই। *(ঐচ্ছিক এক্সটেনশন: DSE স্টক-মার্কেট সিরিজ যোগ করে macro-স্পিলওভার।)*

## IoT এক্সপেরিয়েন্স → সত্যি কথা
- **এখানে হার্ডওয়্যার ঢোকাবেন না** — ESP32 কিছু যোগ করে না; জোর দিন full-stack পাইপলাইনে (GitHub Actions cron → Supabase/Postgres → Streamlit/ASP.NET ড্যাশবোর্ড)। ঐচ্ছিক এক্সটেনশন: ক্রাউড-সোর্সড দাম-রিপোর্টিং অ্যাপ (সেটাও সফটওয়্যার)।
- ডে-১-এই স্ক্র্যাপার লাইভ করুন — DAM আউটেজ জমা দিলে ব্যাকফিল WFP/HDX+FPMA থেকে।

## খরচ

| আইটেম | ৯০ দিনে |
|---|---|
| GitHub Actions cron (public repo) | $0 |
| Supabase Postgres free (keep-alive cron লাগবে — ৭ দিন idle-এ pause হয়) | $0 |
| Streamlit Community Cloud | $0 |
| ঐচ্ছিক VPS (DO $4–6/মাস) | $12–18 |
| ঐচ্ছিক LLM API (DAM PDF ডিজিটাইজেশন) | $5–10 |
| **মোট** | **$0–28 ≈ ৳3,400–4,800** |

## ফিজিবিলিটি
- ফ্রেমিং কঠোর রাখুন: "first BD food-price forecast" দাবি নয় — **"প্রথম reproducible daily pipeline + বেঞ্চমার্ক + unsupervised spike detector + CPI-nowcast link (২০২৪ বন্যা ভ্যালিডেশন)"।**
- ৫ বছরের ডেইলি ডেটায় deep learning পাতলা — gradient boosting + ক্লাসিক্যাল বেসলাইনই মূল গল্প।
- রিস্ক: স্ক্র্যাপার ভাঙা (সাইট রিডিজাইন), অ্যানোমালি-লেবেলের ground truth নেই (unsupervised + event-study ফ্রেমিং দিয়ে ডিফেন্ড)।

**টাইম:** ~৭০–৮০ দিন। **রেটিং: 7.5/10**

---

# 📊 রেটিং টেবিল (মূল ৪টি, দশে সর্বোচ্চ)

| Criteria | 🥇 এয়ার (1) | ☀️ সোলার (2) | 🌊 বন্যা (3) | 🧅 দাম (4) |
|---|---|---|---|---|
| নভেলটি/Gap (২০২৪–২৬ ভেরিফায়েড) | **9** | 8 | 8 | 7 |
| ডেটা কালেকশন সহজতা | 8 | 8 | 6 | **9** |
| স্কিল-সিনার্জি (IoT+FS+ML) | **10** | 9 | 7 | 6 |
| BD সোশ্যাল রিলেভেন্স | 9 | 8 | **10** | 8 |
| ৩ মাসে ফিনিশ রিস্ক (বেশি=নিরাপদ) | 7 | 8 | 6 | **9** |
| ডেমো-ওয়াও + ক্যারিয়ার/বিজনেস রিটার্ন | **9** | 8 | 7 | 5 |
| **মোট /60** | **52** | 49 | 44 | 44 |

**ফলব্যাক ল্যাডার:** DoE co-location আটকে গেলে → কনসেপ্ট 2 (রেফারেন্স-স্টেশনই লাগে না); "নিশ্চিত দ্রুত + হার্ডওয়্যার-মুক্ত" চাইলে → কনসেপ্ট 4; সোশ্যাল-ইমপ্যাক্ট সর্বোচ্চ চাইলে → কনসেপ্ট 3 (তবে মনসুন-টাইমিং ঝুঁকি)।

---

# 🆕 আন্তর্জাতিক গ্যাপ-ভিত্তিক অতিরিক্ত ৩টি প্রপোজাল

## প্রপোজাল A: 🌡️ ঢাকা হিট-স্ট্রেস ম্যাপিং + হিটওয়েভ nowcasting (লো-কস্ট sensor mesh + স্যাটেলাইট LST fusion)

- **আন্তর্জাতিক গ্যাপ:** ঢাকার UHI লিটারেচার পুরোটাই স্যাটেলাইট LST + স্পার্স WMO স্টেশনের ওপর — dense লো-কস্ট সেন্সর নেটওয়ার্ক ঢাকায় নেই, অথচ অন্যত্র প্রমাণিত ([MDPI 2019](https://www.mdpi.com/2071-1050/11/10/2759), [Springer 2025](https://link.springer.com/article/10.1186/s40807-025-00206-7))। WMO-র "Early Warnings for All 2027" টার্গেটে হিট EWS-এর হাইপারলোকাল ডেটা নাম-করা মিসিং লেয়ার ([Brimicombe 2024](https://www.research-collection.ethz.ch/server/api/core/bitstreams/4c6a24c8-212b-419f-b16a-8c915a738777/content), [Sheehan 2025](https://pmc.ncbi.nlm.nih.gov/articles/PMC12057222))।
- **BD অ্যাঙ্গেল:** ঢাকা UHI গড় 0.48°C (দশকে +0.21°C), শীতে পিক 0.95°C ([Tabassum 2024](https://link.springer.com/article/10.1007/s13143-024-00362-8)); এপ্রিল ২০২৩-এ 40.6°C — ৬০ বছরে সর্বোচ্চ; ২০২৩-এ হিট-ঘটিত প্রোডাক্টিভিটি লস ~$21B; দেশের প্রথম হিট অ্যাকশন প্ল্যান নারায়ণগঞ্জ ২০২৪ — **ঢাকার নেই।**
- **ডেটা:** নিজস্ব নোড (প্রাইমারি) + [Landsat LST (EarthExplorer)](https://earthexplorer.usgs.gov) + [MODIS LST](https://lpdaac.usgs.gov) + [NASA POWER](https://power.larc.nasa.gov) + [ERA5](https://cds.climate.copernicus.eu) — সব ফ্রি, কোনো gatekeeper নেই।
- **IoT + খরচ:** ১২ নোড (ESP32 + SHT40 + BMP280 + সোলার + DIY রেডিয়েশন শিল্ড) ~$300 (৳36,900) + ২ GSM নোড ৳4,920 + রেফারেন্স ইন্সট্রুমেন্ট ৳7,380 = **~৳49,200**
- **ফিজিবিলিটি:** চমৎকার — ডেটা নিজের, চোরাই-ঝুঁকি ছাড়া ক্যাম্পাস/ছাদে ডিপ্লয়; **নভে–ফেব্রুয়ারি নিজেই ঢাকার UHI-পিক সিজন** (টাইমিং আপনার পক্ষে!)। পাবলিশেবল: প্রথম dense sensor-mesh UHI ম্যাপ, LCS-vs-LST ক্যালিব্রেশন, ML fusion → স্ট্রিট-লেভেল টেম্প, nowcast।
- **রিস্ক:** নোড চুরি/ভাঙচুর; DIY রেডিয়েশন শিল্ড ভুল হলে radiative bias; ডিপ্লয়ের আগে ১–২ সপ্তাহ co-location ক্যালিব্রেশন বাধ্যতামূলক।

## প্রপোজাল B: 💧 বুড়িগঙ্গা–ধলেশ্বরী দূষণ: continuous IoT + Sentinel-2 fusion

- **আন্তর্জাতিক গ্যাপ:** বিদ্যমান বুড়িগঙ্গা রিমোট-সেন্সিং কাজ sporadic sampling-নির্ভর ([ICCEI 2025](https://icceiruet.org/wp-content/uploads/2025/12/138_Camera-Ready-Final-Paper_ICCEI-2025.pdf), [EarthArXiv 2026](https://eartharxiv.org/repository/view/15393)); **continuous in-situ IoT + স্যাটেলাইট fusion কেউ করেনি**; Global South-এর under-monitored নদীতে লো-কস্ট সেন্সরকে নাম-করা unmet need ([Essamlali 2024, Heliyon](https://www.sciencedirect.com/science/article/pii/S2405844024039513), [MDPI Sensors 2023](https://www.mdpi.com/1424-8220/23/8/3919))।
- **BD অ্যাঙ্গেল:** ট্যানারি দূষণ হাজারীবাগ থেকে ধলেশ্বরীতে সরে গেছে, ব্যাংকে ওপেন ক্রোমিয়াম-স্লাজ ([New Age, Aug 2025](https://www.newagebd.net/post/country/274648/pollution-shifts-from-buriganga-to-dhaleshwari)); ৪০ বছরের নথিভুক্ত দূষণ ([Uddin 2021](https://pmc.ncbi.nlm.nih.gov/articles/PMC7892934))।
- **ডেটা:** [Sentinel-2 (Copernicus Data Space)](https://dataspace.copernicus.eu) (৫-দিন রিভিজিট) + নিজস্ব নোড + ল্যাব ক্রস-ভ্যালিডেশন (ইউনিভার্সিটি কেমিস্ট্রি/বিভাগীয় ল্যাব)।
- **IoT + খরচ:** ৫ নোড (ESP32 + pH + EC/TDS + turbidity + DS18B20 + GSM + সোলার) ~$275 (৳33,825) + বাফার/স্পেয়ার ৳6,150 + ল্যাব ৳9,225 = **~৳49,200** (DO সেন্সর বাদ — বাজেটে ধরে না)
- **ফিজিবিলিটি:** ভালো — শুকনো মৌসুম = কম মেঘ (পরিষ্কার Sentinel-2) + কম স্রোত (পিক দূষণ-সিগন্যাল)। পাবলিশেবল: প্রথম continuous in-situ/স্যাটেলাইট-fused ওয়াটার-কোয়ালিটি সিরিজ, ML retrieval ভ্যালিডেশন, effluent-release event detection।
- **রিস্ক:** ট্যানারি-প্রবাহে সেন্সর fouling/drift — সাপ্তাহিক রিক্যালিব্রেশন; ল্যাব ক্রস-ভ্যালিডেশন ছাড়া absolute ভ্যালু পাবলিশেবল নয়; নদীতে ইনস্টলেশনে লোকাল সাপোর্ট লাগবে।

## প্রপোজাল C: 🥔 পটেটো কোল্ড-স্টোর টেলিমেট্রি + spoilage-risk মডেলিং

- **আন্তর্জাতিক গ্যাপ:** UNEP/FAO: বিশ্বের ১৪% খাবার রিটেইলের আগেই নষ্ট, ডেভেলপিং দেশে ঠান্ডা-চেইন ঠিক করলে ১৪৪ Mt/বছর বাঁচানো সম্ভব ([UNEP](https://www.unep.org/en/what-we-do/food-systems/food-loss-and-waste/sustainable-cold-chains)); ছোট S Asia কোল্ড স্টোরে continuous monitoring লিটারেচারে কার্যত অনুপস্থিত; নিকটতম BD কাজ ২০২৫-এর একটা smart-cooler ইভালুয়েশন ([HortiCool](https://link.springer.com/article/10.1007/s44279-025-00330-4))।
- **BD অ্যাঙ্গেল:** ~৪০০টা কোল্ড স্টোর, >৯০% পটেটো; >২৫% post-harvest লস; 2–4°C স্টোরেজ-টেম্পই নির্ধারক ভেরিয়েবল ([FAO](https://www.fao.org/hand-in-hand/previous-editions/investment-forum-2022/bangladesh/en))।
- **ডেটা:** নিজস্ব নোড + মালিক-ইন্টারভিউ (লস/টেম্প) + FAO কনটেক্সট।
- **IoT + খরচ:** ৯টা মেইনস-পাওয়ারড ESP32+SHT31 নোড ৳16,605 + ৩ গেটওয়ে (GSM+UPS) ৳7,380 + ইনস্টল/স্পেয়ার ৳5,535 = **~৳29,520** — সবচেয়ে সস্তা হার্ডওয়্যার প্রপোজাল।
- **ফিজিবিলিটি:** মোটামুটি — এখন পটেটো স্টোরেজ-সিজন, ডেটা এখনই সংগ্রহযোগ্য; কোল্ড-স্টোর মালিকরা Tekko BD-র প্রসপেক্টিভ কাস্টমার → অ্যাক্সেস সহজ। পাবলিশেবল: টেম্প-কমপ্লায়েন্স ম্যাপিং, কম্প্রেসার-ফেইলিওর anomaly detection, spoilage-risk স্কোরিং।
- **রিস্ক:** ML নভেলটি A/B-এর চেয়ে পাতলা — "engineering paper" পড়ার ঝুঁকি; মালিকের সম্মতি+ধারাবাহিকতা; লস-এস্টিমেশনে confounders।

### নতুন প্রপোজাল তুলনা

| | A: হিট | B: নদী দূষণ | C: কোল্ড-চেইন |
|---|---|---|---|
| আন্তর্জাতিক গ্যাপ শক্তি | **সবচেয়ে শক্ত (WMO EW4All)** | শক্ত | মোটামুটি |
| ডেটা নিয়ন্ত্রণ | ১০০% নিজের | নিজের + ল্যাব লাগবে | নিজের + মালিক-নির্ভর |
| খরচ | ~৳49,200 | ~৳49,200 | ~৳29,520 |
| টাইমিং (নভে শুরু) | **পারফেক্ট (UHI পিক সিজন)** | ভালো (ড্রাই সিজন) | ভালো (স্টোরেজ সিজন) |
| ML গভীরতা | fusion + nowcast | retrieval + event detection | anomaly detection |
| রেটিং /10 | **8.3** | 7.8 | 7.2 |

---

# 🗓️ কমন ৯০-দিনের এক্সিকিউশন প্ল্যান (যেকোনো কনসেপ্টে)

| ফেজ | দিন | কাজ |
|---|---|---|
| ১. প্রপোজাল + লিট রিভিউ | ১–১২ | ১৫–২০ পেপার (উপরের গ্যাপ-রেফারেন্সগুলোই শুরু), গোল/RRA, সুপারভাইজার সাইন-অফ; **এ ফেজেই:** DoE অনুমতি / BWDB চিঠি / কোল্ড-স্টোর মালিক-সম্মতি — লিড-টাইম আইটেমগুলো ফাইল |
| ২. ডেটা পাইপলাইন / হার্ডওয়্যার | ১৩–২৪ | স্ক্র্যাপার/API/সেন্সর → ক্লিন → PostgreSQL, Git রিপো, ডেটা ডিকশনারি |
| ৩. EDA + বেসলাইন | ২৫–৪০ | ভিজুয়ালাইজেশন, naive/ARIMA (বা ক্লাসিক্যাল) বেসলাইন, MAE/RMSE/R² |
| ৪. মূল মডেল | ৪১–৬০ | XGBoost/LightGBM + LSTM (কনসেপ্টভেদে), ফিচার ইঞ্জিনিয়ারিং, **walk-forward validation** (leakage নেই), টিউনিং |
| ৫. ড্যাশবোর্ড ডিপ্লয় | ৬১–৭২ | Streamlit বা ASP.NET Core API, বাংলা UI, GitHub Actions ডেইলি রিফ্রেশ |
| ৬. থিসিস লেখা | ৭৩–৮৫ | Intro → Related Work → Methodology → Results → Discussion → Conclusion |
| ৭. পলিশ | ৮৬–৯০ | প্লাজিয়ারিজম চেক, সুপারভাইজার রাউন্ড, ভাইভা স্লাইড, ডেমো রিহার্স |

**সোনার নিয়ম:** বেসলাইন আগে, ফ্যান্সি মডেল পরে।
**কনসেপ্টভিত্তিক critical path:** এয়ার = co-location ডেটা (৩ সপ্তাহ, সপ্তাহ ২-এর মধ্যে হার্ডওয়্যার লাইভ); বন্যা = BWDB চিঠি + হিস্ট্রি ব্যাকটেস্টিং; দাম = ডে-১ স্ক্র্যাপার; সোলার/হিট = দ্রুততম ডিপ্লয়, বাকি সময় মডেলিং।

---

# 🏆 ফাইনাল ভার্ডিক্ট: কেন কনসেপ্ট 1 (এয়ার কোয়ালিটি IoT) এখনো বেস্ট

ভেরিফায়েড রিসার্চ আরও পাকা করেছে:

1. **গ্যাপটা আরও প্রমাণিত হলো:** ২০২৫-এ PurpleAir-ঢাকা পেপার বেরিয়েছে — অর্থাৎ টপিক internationally active, কিন্তু সেই পেপারই দেখিয়েছে শুধু প্রিমিয়াম সেন্সর টেস্ট হয়েছে; সাব-$20 ক্লাস + ক্যালিব্রেশন-ট্রান্সফার + street-scale nowcasting এখনো ফাঁকা। Embassy মৃত (শেষ ডেটা ২০২৫-০৩-০৪), DoE-র কাছে রেফারেন্স আছে কিন্তু bulk ডেটা নেই — আপনার থিসিস ঠিক এই ফাঁকে বসে।
2. **টাইমিং পারফেক্ট:** নভেম্বর শুরু = শীত-দূষণ পিক সিজন — ক্যালিব্রেশনের সেরা dynamic range। (কনসেপ্ট 3-বন্যা আর সোলার-মনসুনের বিপরীতে এটা একমাত্র "সিজন-অ্যাডভান্টেজড" কনসেপ্ট।)
3. **ফুল-স্ট্যাক স্টোরি + ঝুঁকি শূন্য:** সেন্সর → ক্যালিব্রেশন → ফোরকাস্ট → ড্যাশবোর্ড — IoT+ML+full-stack তিন পরিচয়ই; হার্ডওয়্যার নিজের দোকানের স্টক; শেষে Tekko BD-র ক্যালিব্রেটেড প্রোডাক্ট।
4. **রানার-আপ:** প্রপোজাল A (হিট) — গ্যাপ সবচেয়ে আন্তর্জাতিক, gatekeeper-শূন্য, টাইমিংও পারফেক্ট; দ্বিতীয় থিসিস/জার্নাল-পেপার হিসেবে ভাবার মতো। দুটোর হার্ডওয়্যার-পাইপলাইন প্রায় একই — এয়ার কনসেপ্টের ফার্মওয়্যার+ড্যাশবোর্ড A-তে রিইউজ হয়।

📄 কনসেপ্ট 1-এর ফুল থিসিস প্রপোজাল (objectives, methodology, Gantt, risks): `thesis-air-quality-proposal.md`

---

# 🔗 সব সোর্স এক জায়গায় (ভেরিফায়েড ২০২৬-১১-১২)

**এয়ার কোয়ালিটি:** [CASE/DoE CAMS](https://case.doe.gov.bd) · [CAMS hourly dataset (Mendeley)](https://data.mendeley.com/datasets/hwmzyh5w4w) · [AQICN BD ম্যাপ](https://aqicn.org/map/bangladesh/) · [AQICN হিস্টোরিক্যাল (এমব্যাসি)](https://aqicn.org/historical/#!city:bangladesh/dhaka/us-consulate) · [OpenAQ](https://explore.openaq.org) · [IQAir BD](https://www.iqair.com/air-quality/bangladesh) · [Open-Meteo AQ API](https://open-meteo.com/en/docs/air-quality-api) · [Sentinel-5P](https://dataspace.copernicus.eu/data-collections/copernicus-sentinel-missions/sentinel-5p) · [Hossain 2025 PurpleAir-ঢাকা](https://pubs.acs.org/doi/abs/10.1021/acsestair.5c00105) · [Patel 2024 hygroscopic](https://amt.copernicus.org/articles/17/1051/2024) · [CREA এমব্যাসি-হল্ট](https://energyandcleanair.org/us-embassy-aq-data-halt)

**সোলার:** [NASA POWER](https://power.larc.nasa.gov/data-access-viewer) · [Open-Meteo](https://open-meteo.com/en/docs) + [Satellite Radiation](https://open-meteo.com/en/docs/satellite-radiation-api) · [Global Solar Atlas BD](https://globalsolaratlas.info/download/bangladesh) · [ERA5](https://cds.climate.copernicus.eu/datasets/reanalysis-era5-single-levels) · [Himawari JAXA P-Tree](https://www.eorc.jaxa.jp/ptree) / [NOAA AWS](https://registry.opendata.aws/noaa-himawari) · [SREDA Net Metering 2025](https://solar.sreda.gov.bd/doc/Net%20Metering%20Guidelines-2025.pdf) · [BMD Data Portal](https://dataportal.bmd.gov.bd) · [WB/ESMAP 2017-18 ক্যাম্পেইন](https://documents1.worldbank.org/curated/en/606871620637792963/pdf/Solar-and-Wind-Measurements-in-Bangladesh-12-Month-Site-Resource-Report.pdf) · [lux→irradiance পদ্ধতি](https://www.mdpi.com/2227-7080/13/5/182)

**বন্যা:** [FFWC](https://ffwc.gov.bd) + [FFWC API](https://api.ffwc.gov.bd/?format=api) · [BWDB Hydrology](http://www.hydrology.bwdb.gov.bd/index.php?pagetitle=water_level_data_view) · [GPM IMERG](https://gpm.nasa.gov/data/imerg) · [CHIRPS](https://data.chc.ucsb.edu/products/CHIRPS-2.0/) · [Open-Meteo Flood API](https://open-meteo.com/en/docs/flood-api) · [GBM streamflow 1951–2023 (Sci Data)](https://www.nature.com/articles/s41597-025-05014-8) · [Sentinel-1](https://sentiwiki.copernicus.eu/web/s1-mission) · [Global Flood Database](https://global-flood-database.cloudtostreet.info) · [Nearing 2024 Nature](https://www.nature.com/articles/s41586-024-07145-1) · [২০২৪ বান AGU](https://agupubs.onlinelibrary.wiley.com/doi/full/10.1029/2025WR042679)

**দাম/ইনফ্লেশন:** [DAM দৈনিক](https://market.dam.gov.bd/market_daily_price_report?L=E) · [AgriPriceBD](https://data.mendeley.com/datasets/bkmxnrn3hn) · [TCB](http://tcb.gov.bd/pages/daily-rmps) · [WFP VAM](https://dataviz.vam.wfp.org/economic/prices?iso3=BGD) / [HDX CSV](https://data.humdata.org/dataset/global-wfp-food-prices) · [FAO FPMA](https://fpma.fao.org) · [BBS CPI](http://bbs.gov.bd/pages/static-pages/6922de7a933eb65569e1ae8f) · [BB Open Data](https://www.bb.org.bd/en/index.php/econdata/) · [WB Pink Sheet](https://www.worldbank.org/en/research/commodity-markets) · [IMF PCPS](https://www.imf.org/en/Research/commodity-prices) · [ফুড ইনফ্লেশন সিরিজ](https://tradingeconomics.com/bangladesh/food-inflation) · [India nowcast টেমপ্লেট](https://papers.ssrn.com/sol3/papers.cfm?abstract_id=5085513)

**নতুন প্রপোজাল (হিট/দূষণ/কোল্ড-চেইন):** [Tabassum 2024 UHI ঢাকা](https://link.springer.com/article/10.1007/s13143-024-00362-8) · [Brimicombe 2024 EW4All](https://www.research-collection.ethz.ch/server/api/core/bitstreams/4c6a24c8-212b-419f-b16a-8c915a738777/content) · [Landsat LST](https://earthexplorer.usgs.gov) · [Sentinel-2](https://dataspace.copernicus.eu) · [ধলেশ্বরী দূষণ রিপোর্ট](https://www.newagebd.net/post/country/274648/pollution-shifts-from-buriganga-to-dhaleshwari) · [UNEP কোল্ড-চেইন](https://www.unep.org/en/what-we-do/food-systems/food-loss-and-waste/sustainable-cold-chains) · [FAO BD কোল্ড স্টোর](https://www.fao.org/hand-in-hand/previous-editions/investment-forum-2022/bangladesh/en)

**দাম যাচাইয়ের দোকান:** Techshop BD (ESP32 ৳520–650) · Robotics BD (PMS5003 ৳2,790) · robu.in / AliExpress (bulk রেঞ্জ) — সব দাম ~৳123/USD ধরে।
