# MSc Thesis Proposal (চূড়ান্ত)

## Title
**English:** Low-Cost IoT-Based Air Quality Monitoring and 48-Hour AQI Forecasting for Dhaka: Sensor Calibration and Time-Series Machine Learning
**Bangla:** ঢাকার জন্য লো-কস্ট IoT ভিত্তিক বায়ু মান পর্যবেক্ষণ ও ৪৮-ঘণ্টার AQI পূর্বাভাস: সেন্সর ক্যালিব্রেশন ও টাইম-সিরিজ মেশিন লার্নিং

---

## 1. Problem Statement

ঢাকা বিশ্বের সবচেয়ে দূষিত শহরগুলোর একটি — গবেষণায় দেখা গেছে বছরে ১৪৪+ দিন PM2.5 দৈনিক গড় ৬৫ µg/m³ ছাড়িয়ে যায় (WHO গাইডলাইনের ~১৬ গুণ)। ২০২৫ সালে US Embassy-র এয়ার মনিটরের ডেটা বন্ধ হওয়ায় শহরের সবচেয়ে বিশ্বস্ত স্বাধীন মনিটরিং সোর্সটি অদৃশ্য হয়ে গেছে। রেফারেন্স-গ্রেড সরকারি স্টেশন সংখ্যায় কম এবং লো-কস্ট সেন্সর (PMS5003) বাংলাদেশের উচ্চ-আর্দ্রতা পরিবেশে সরাসরি ব্যবহারযোগ্য নয় — ক্যালিব্রেশন ছাড়া রিডিং বিশ্বস্ত নয়। ফলে দুটি খোলা সমস্যা:

1. **(Measurement gap)** লো-কস্ট সেন্সরকে বাংলাদেশি আবহাওয়ায় বিশ্বস্ত করার স্থানীয় ক্যালিব্রেশন মডেল নেই।
2. **(Prediction gap)** এলাকাভিত্তিক (hyperlocal) ২৪–৪৮ ঘণ্টার AQI পূর্বাভাস দেওয়া কোনো পাবলিক টুল নেই।

---

## 2. Research Objectives (SMART)

| # | Objective | মাপযোগ্য লক্ষ্য |
|---|---|---|
| O1 | লো-কস্ট PM মনিটর ডিজাইন ও ডিপ্লয় | ESP32+PMS5003+DHT22 ইউনিট, ≥২৪/৭ আপটাইম, hourly log |
| O2 | ML ক্যালিব্রেশন মডেল | রেফারেন্স ডেটার বিপরীতে R² ≥ 0.80, MAE ≤ ১০ µg/m³ |
| O3 | ২৪/৪৮ ঘণ্টার AQI ফোরকাস্ট মডেল | persistence baseline-এর চেয়ে ≥১৫% RMSE উন্নতি |
| O4 | পাবলিক বাংলা ড্যাশবোর্ড | লাইভ রিডিং + ফোরকাস্ট + স্বাস্থ্য পরামর্শ, daily auto-refresh |

**Research Questions**
- RQ1: আর্দ্রতা ও তাপমাত্রা ক্যালিব্রেশন মডেলে যোগ করলে লো-কস্ট সেন্সর রিডিংয়ের ত্রুটি কতটা কমে?
- RQ2: বাংলাদেশের ধুলো/মনসুন মৌসুমে কোন মডেল পরিবার (tree-based vs LSTM) ফোরকাস্টে ভালো কাজ করে?
- RQ3: ২৪ ঘণ্টার বদলে ৪৮ ঘণ্টা হরাইজনে পারফরম্যান্স কতটা পড়ে যায়?

---

## 3. Literature Gap (সংক্ষিপ্ত রিভিউ টেবিল)

| আগের কাজ | কী করেছে | ফাঁক যা রইল |
|---|---|---|
| Sarwar et al., 2023 (Atmospheric Environment) | ঢাকা US Embassy hourly PM2.5 (২০১৬–২১) ক্যারেক্টারাইজ করেছে | লো-কস্ট সেন্সর নেই; এমব্যাসি ডেটা এখন বন্ধ |
| PurpleAir/লো-কস্ট সেন্সর ক্যালিব্রেশন স্টাডিজ (মূলত ইউরোপ/আমেরিকা) | RH-bias correction, ML calibration | বাংলাদেশের জলবায়ুতে ভ্যালিডেশন নেই |
| ঢাকার AQI প্রেডিকশন পেপারসমূহ | সিটি-লেভেল মডেল | hyperlocal সেন্সর + ফোরকাস্ট + লাইভ টুল একসাথে নেই |
| CREA, 2025 | এমব্যাসি ডেটা বন্ধের প্রভাব বিশ্লেষণ | "এরপর কী?" — বিকল্প মনিটরিং সমাধান প্রস্তাব করেনি |
| Hossain et al., 2025 (ACS ES&T Air) | ঢাকায় **PurpleAir (প্রিমিয়াম)** সেন্সর ক্যালিব্রেশন — টপিক internationally active | সাব-$20 ক্লাস (PMS5003/SDS011/SEN55) ঢাকার >200 µg/m³ রেজিমে টেস্ট হয়নি |
| Patel et al., 2024 (AMT) | hygroscopic growth ক্যালিব্রেশন পদ্ধতি | দক্ষিণ এশিয়ার ফিল্ড ভ্যালিডেশন নেই |
| Zhivkov 2026 / Mahajan 2025 | ক্যালিব্রেশন-ট্রান্সফার + dynamic calibration | LMIC (১–২ রেফারেন্স স্টেশনের শহর) প্রায় টেস্ট-শূন্য |

**নভেলটি বক্তব্য:** এমব্যাসি মনিটর বন্ধের *পরের* পরিস্থিতিতে বাংলাদেশি প্রেক্ষাপটে ক্যালিব্রেশন+ফোরকাস্ট+পাবলিক টুলের ফুল-স্ট্যাক সমাধান — এই তিন স্তর একসাথে প্রথম।

---

## 4. Methodology

### 4.1 Hardware (সিনার্জি: Tekko BD)
- **ESP32 DevKit V1** (WiFi, সস্তা, আপনার হাতেই অভিজ্ঞতা)
- **PMS5003** — PM1.0/2.5/10, UART আউটপুট
- **BME280** (DHT22-এর বদলে সুপারিশ) — তাপমাত্রা + আর্দ্রতা + চাপ; hygroscopic করেকশনের মূল ফিচার (৳620–780)
- ঐচ্ছিক: MQ-135 (CO2/NH3 আনুমানিক) — মূল থিসিসে PM2.5-ই ফোকাস রাখুন
- প্রতি ইউনিট ব্যয় ≈ ২,৫০০–৩,৫০০৳ × ২ ইউনিট (একটি রেফারেন্স-কাছে, একটি ভিন্ন এলাকায়)
- ফার্মওয়্যার: Arduino IDE (C++), প্রতি ৬০ সেকেন্ডে রিডিং → WiFi → HTTP POST/MQTT → PostgreSQL
- ডেটা স্কিমা: `ts, pm1, pm25, pm10, temp_c, rh_pct, raw_deck`

### 4.2 Phase 1 — সেন্সর ক্যালিব্রেশন (Regression)
- **Co-location:** ইউনিট-১ কোনো রেফারেন্স রিডিংয়ের কাছে (IQAir/AQICN পাবলিক স্টেশন, অথবা সরকারি CAMS এলাকা) ২–৩ সপ্তাহ পাশাপাশি চালান
- **রেফারেন্স ডেটা:** AQICN হিস্টোরিক্যাল টেবিল + OpenAQ API
- মডেল ল্যাডার: OLS (baseline) → Polynomial → Random Forest → **XGBoost** (ফিচার: raw PM, temp, RH, time-of-day)
- মেট্রিক্স: R², MAE, RMSE, ক্যালিব্রেশন-কার্ভ প্লট; RH-স্ট্র্যাটিফাইড ত্রুটি বিশ্লেষণ (≥৭০% RH-এ বায়াস আলাদা দেখান — এটাই লিটারেচারের পরিচিত দুর্বলতা)

### 4.3 Phase 2 — AQI ফোরকাস্টিং (Time Series)
- ক্যালিব্রেটেড hourly সিরিজ + আবহাওয়া ফিচার (Open-Meteo: wind, RH, temp, pressure, precipitation)
- ফিচার ইঞ্জিনিয়ারিং: lag-1/2/3/24/48, rolling mean-6/24, hour-of-day, season flag
- মডেল: Naive persistence (baseline) → SARIMA → LightGBM/XGBoost → **LSTM** (PyTorch)
- **Walk-forward validation** (data leakage হবে না), horizon 24h ও 48h
- মেট্রিক্স: RMSE, MAE, R², skill score vs persistence

### 4.4 Phase 3 — ড্যাশবোর্ড (Full-stack এজ)
- Streamlit (দ্রুত) বা ASP.NET Core API + সরল ফ্রন্ট (ব্র্যান্ড-কনসিস্টেন্ট)
- বাংলা UI: AQI রঙ-কোড + স্বাস্থ্য পরামর্শ ("আজ দুপুরে জোগিং এড়িয়ে চলুন")
- GitHub Actions: দৈনিক রিফ্রেশ + ফোরকাস্ট রি-রান

---

## 5. Data Sources

| সোর্স | কী দেবে | খরচ |
|---|---|---|
| নিজস্ব ESP32 ইউনিট (×২) | hourly PM/টেম্প/RH গ্রাউন্ড-ট্রুথ | ~৫–৭,০০০৳ হার্ডওয়্যার |
| [CASE/DoE CAMS](https://case.doe.gov.bd) | রেফারেন্স-গ্রেড লাইভ AQI (ঢাকায় ৩টা CAMS; CAMS-3 অ্যাকাডেমিক রেফারেন্স) | ফ্রি; bulk API নেই |
| [CAMS hourly dataset (Mendeley)](https://data.mendeley.com/datasets/hwmzyh5w4w) | hourly রেফারেন্স + আবহাওয়া হিস্ট্রি | ফ্রি |
| [AQICN BD ম্যাপ + হিস্টোরিক্যাল](https://aqicn.org/map/bangladesh/) | রেফারেন্স PM2.5 হিস্ট্রি (এমব্যাসি শেষ ডেটা ২০২৫-০৩-০৪) | ফ্রি |
| [OpenAQ v3](https://explore.openaq.org) | এগ্রিগেটেড স্টেশন ডেটা, API key ফ্রি | ফ্রি (v1/v2 বন্ধ) |
| [IQAir Dhaka](https://www.iqair.com/air-quality/bangladesh/dhaka) | রিয়েল-টাইম+হিস্ট্রি+ফোরকাস্ট তুলনা | ফ্রি |
| [Open-Meteo](https://open-meteo.com) | historical+forecast আবহাওয়া | ফ্রি |
| [NASA POWER](https://power.larc.nasa.gov) | স্যাটেলাইট অক্সিলিয়ারি ফিচার | ফ্রি |

---

## 6. Evaluation Plan

- **ক্যালিব্রেশন সাফল্য:** R² ≥ 0.80 (ক্যালিব্রেটেড vs রেফারেন্স), holdout-সপ্তাহে MAE ≤ ১০ µg/m³
- **ফোরকাস্ট সাফল্য:** 24h horizon RMSE persistence-এর চেয়ে ≥১৫% ভালো; 48h-এ ডিগ্রেডেশন রিপোর্ট
- **রোবাস্টনেস:** শীত (উচ্চ PM) vs বর্ষা (উচ্চ RH) আলাদা সেগমেন্ট রিপোর্ট
- **সিস্টেম:** ড্যাশবোর্ড আপটাইম, এন্ড-টু-এন্ড latency (সেন্সর→DB→UI)

---

## 7. 90-Day Timeline (Gantt-স্টাইল)

| সপ্তাহ | ১ | ২ | ৩ | ৪ | ৫ | ৬ | ৭ | ৮ | ৯ | ১০ | ১১ | ১২ |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| প্রপোজাল+লিট রিভিউ | █ | █ | | | | | | | | | | |
| হার্ডওয়্যার বিল্ড+ডিপ্লয় | | █ | █ | | | | | | | | | |
| Co-location ডেটা সংগ্রহ | | | █ | █ | █ | | | | | | | |
| ক্যালিব্রেশন মডেলিং | | | | | █ | █ | | | | | | |
| ফোরকাস্টিং মডেলিং | | | | | | █ | █ | █ | | | | |
| ড্যাশবোর্ড | | | | | | | | █ | █ | | | |
| থিসিস লেখা | | | | | | | | | █ | █ | █ | |
| পলিশ+ভাইভা প্রস্তুতি | | | | | | | | | | | █ | █ |

**Critical path:** co-location শুরু দ্রুত করুন — এটা ৩ সপ্তাহ সময় নেয় এবং মডেলিং এর ওপর নির্ভরশীল। হার্ডওয়্যার ২ সপ্তাহের মধ্যে লাইভ করুন।

---

## 8. Risks & Mitigation

| ঝুঁকি | সম্ভাবনা | প্রতিকার |
|---|---|---|
| রেফারেন্স স্টেশন বন্ধ/দুর্লভ ডেটা | মাঝারি | IQAir+AQICN+OpenAQ একাধিক সোর্স ক্রস-চেক; মনিটর আবাসিক এলাকায় রাখুন |
| DoE co-location অনুমতি দেরি (২–৬ সপ্তাহ) | মাঝারি | **সপ্তাহ ১-এ আবেদন**; ফলব্যাক: CAMS_Agargaon লাইভ ফিড / IUB-BUET ক্যাম্পাস স্টেশন |
| PM >500 µg/m³-এ সেন্সর saturation | কম | এক্সট্রিম দিনগুলো আলাদা ফ্ল্যাগ; saturation রেঞ্জ ডকুমেন্ট করুন |
| সেন্সর ফেইল/ড্রিফট | মাঝারি | ২ ইউনিট পাশাপাশি ১ সপ্তাহ চালিয়ে ইন্টার-ইউনিট সামঞ্জস্য প্রমাণ রাখুন |
| পাওয়ার/নেট আউটেজ লগ মিস | উচ্চ | ESP32 এ লোকাল SD/EEPROM বাফার; retry লজিক |
| LSTM ফলাফল দুর্বল | মাঝারি | গল্পটা মডেল-কম্পারিজন — LightGBM জিতলেও থিসিস সম্পূর্ণ বৈধ |
| ৩ সপ্তাহ co-location এ ভিন্ন মৌসুম | কম | সময়ের সাথে মৌসুম-কভারেজ সীমিততা limitation হিসেবে লিখুন |

---

## 9. Expected Contributions

1. বাংলাদেশি আবহাওয়ায় PMS5003-এর প্রথম প্রকাশিত ক্যালিব্রেশন মডেল (RH-স্ট্র্যাটিফাইড ত্রুটি সহ)
2. ঢাকার জন্য ২৪/৪৮ ঘণ্টার AQI ফোরকাস্টে মডেল-পরিবার তুলনা (persistence→SARIMA→GBDT→LSTM)
3. ওপেন-সোর্স লো-কস্ট মনিটর ডিজাইন + বাংলা পাবলিক ড্যাশবোর্ড
4. এমব্যাসি-মনিটর-পরবর্তী যুগে হাইপারলোকাল মনিটরিংয়ের প্রমাণ-অব-ধারণা

## 10. Thesis Chapter Outline

1. Introduction (সমস্যা, প্রেক্ষাপট, অবদান)
2. Literature Review (গ্যাপ টেবিল সহ)
3. System Design (হার্ডওয়্যার + ডেটা পাইপলাইন ডায়াগ্রাম)
4. Sensor Calibration Methodology & Results
5. Forecasting Methodology & Results
6. Dashboard & Deployment
7. Discussion, Limitations, Future Work
8. Conclusion
Appendix: ফার্মওয়্যার কোড, ডেটা ডিকশনারি, অতিরিক্ত প্লট

## 11. Tools & Stack

Python (pandas, scikit-learn, XGBoost/LightGBM, PyTorch, statsmodels, matplotlib), Arduino IDE, PostgreSQL, MQTT (Mosquitto) বা HTTP, Streamlit/ASP.NET Core, Git+GitHub Actions, Jupyter নোটবুক (EDA), LaTeX/Word (IEEEtran টেমপ্লেট ব্যবহার করা যাবে — আপনার Academic-Paper-Plugin রিপোতে `ieee-journal` টেমপ্লেট আছে)

## 12. Next Steps (এবছরই শুরু করুন)

1. ☐ সুপারভাইজারের সাথে এই ডকুমেন্ট ডিস্কাস → ফিডব্যাক নিন
2. ☐ Google Scholar-এ সার্চ করুন: `low-cost PM sensor calibration humidity`, `PM2.5 forecasting Dhaka machine learning`, `AQI forecasting LSTM` — ১৫টা পেপার শর্টলিস্ট
3. ☐ ২× ইউনিটের বিল অফ মেটেরিয়ালস Tekko BD স্টক থেকে রেডি করুন
4. ☐ সপ্তাহ ২-এর মধ্যে হার্ডওয়্যার প্রোটোটাইপ লাইভ (আপনি MAX30102 ESP32 করেছেন — এটা তার চেয়ে সহজ)
5. ☐ Git রিপো: `thesis-air-quality-dhaka` (firmware/, data/, notebooks/, dashboard/, thesis/)

---
*ভিত্তি-সূত্র: Dhaka PM2.5 2016–21 স্টাডি (PMC10581604), CREA এমব্যাসি-ডেটা-হল্ট রিপোর্ট ২০২৫, Health Policy Watch ২০২৬, WHO DON ২০২৩, IQAir/AQICN/OpenAQ/Open-Meteo/NASA POWER পোর্টালসমূহ।*
