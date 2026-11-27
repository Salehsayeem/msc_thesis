# External Datasets — Dhaka Air-Quality IoT Thesis (data contract: D:\research\hardware\data-dictionary.md §2)
Compiled 2026-11-16. Join keys per contract: all datasets join on hourly `ts` (contract key `ts_utc`); CAMS additionally needs nearest-station mapping.

## 1. DoE CAMS hourly (Mendeley `hwmzyh5w4w`)
- Source: https://data.mendeley.com/datasets/hwmzyh5w4w (Version 1, DOI 10.17632/hwmzyh5w4w.1)
- Title: "CAMS-BD: Hourly Air Quality and Meteorological Measurements Dataset" — Ansari, Nafis Wadud; Rafi, Abid Hasan. Published 23 Jul 2026.
- Content (verified from official description): Nov 2012–Jan 2025; >1.37M records; 15–16 stations (Bangladesh-wide); FOUR Microsoft Excel (.xlsx) files covering 2012–2021, 2022, 2023, 2024. Variables: SO2, NO, NO2, NOX, CO, O3, PM2.5, PM10 + wind speed/dir, temperature, RH, solar radiation, barometric pressure, rainfall, vertical wind speed.
- Known data-quality issues (documented by authors): Savar station Solar-Radiation/Barometric-Pressure column swap in the 2012–2021 file; embedded header+unit rows inside each station block; station-name/column-order changes across yearly files; missing dates.
- Dhaka-relevant stations (verified via third-party project using this exact dataset, github.com/cottonflesh/Dhaka-Air-Quality-CSE299): BARC, Darussalam, DoE.
- File names/sizes: UNVERIFIED (Files panel is JS-rendered; Mendeley public-api JSON endpoint unreachable via available tools).
- Download instructions:
  1. Browser: open dataset URL → "Download all (ZIP)", or click each file.
  2. curl (whole-dataset ZIP, standard Mendeley S3 pattern — UNVERIFIED, confirm name after browser download):
     `mkdir -p /d/research/data/raw/cams` then
     `curl -L -o /d/research/data/raw/cams/hwmzyh5w4w-v1.zip "https://prod-dcd-datasets-cache-zipfiles.s3.eu-west-1.amazonaws.com/hwmzyh5w4w-1.zip"`
  3. File list + direct per-file links (JSON): `curl "https://data.mendeley.com/public-api/datasets/hwmzyh5w4w/files?version=1"` (each entry carries a download URL under data.mendeley.com/public-files/...).
- License: **CC BY 4.0 — VERIFIED 2026-11-16 via Mendeley public API** (standard CC BY description).
- Schema: not directly observed (files are per-year Excel with station blocks + embedded unit rows; requires preprocessing). Pollutant + met variable list above is from the official description.
- Join: hourly ts (CAMS is local BST, UTC+6 — convert to ts_utc, −6h) + nearest Dhaka station → feeds `pm25_ref, pm10_ref, so2, no2, co, o3, temp_ref, rh_ref`.

## 2. PGCB grid/load-shedding hourly (Mendeley `vpk8spw2mm`)
- Source: https://data.mendeley.com/datasets/vpk8spw2mm (Version 1, DOI 10.17632/vpk8spw2mm.1)
- Title: "Hourly Electricity Generation, Demand, Load Shedding, and Fuel Mix Dataset for Bangladesh (2015–2026)" — Shekh, Md Ibrahim; Rafi, Rakibul Hasan. Published 30 Mar 2026.
- Coverage: Apr 2015 – Mar 2026; ~92,000+ hourly records; scraped from PGCB ERP portal (erp.powergrid.gov.bd), Bangla numerals converted, duplicates dropped, 222 outliers cross-checked then interpolated.
- Format: CSV (method description says pandas CSV export). Exact filename/size: UNVERIFIED.
- Schema (VERIFIED from official column description): `datetime` (ISO 8601, Asia/Dhaka UTC+6), `generation_mw`, `demand_mw`, `load_shedding`, `gas`, `liquid_fuel`, `coal`, `hydro`, `solar`, `wind`, `india_bheramara_hvdc`, `india_tripura`, `india_adani`, `nepal`, `remarks` (Evening_Peak / Day_Peak / blank).
- Download: same three routes as §1 with id `vpk8spw2mm`:
  `mkdir -p /d/research/data/raw/pgcb` then
  `curl -L -o /d/research/data/raw/pgcb/vpk8spw2mm-v1.zip "https://prod-dcd-datasets-cache-zipfiles.s3.eu-west-1.amazonaws.com/vpk8spw2mm-1.zip"`
  File API: `curl "https://data.mendeley.com/public-api/datasets/vpk8spw2mm/files?version=1"`
- License: **CC BY 4.0 — VERIFIED 2026-11-16 via Mendeley public API**.
- Join: hourly ts → `shed_flag = load_shedding > 0`; `shortfall_mw = load_shedding`. National-level series (no station dimension).
- **Download automation result (2026-11-16):** S3 whole-dataset ZIP pattern → `AccessDenied`; `/public-api/datasets/<id>/files` → `{"error":400}` (dataset metadata endpoint `/public-api/datasets/<id>?version=1` DOES work and returns license + contributors). **→ Manual browser download required**: open https://data.mendeley.com/datasets/vpk8spw2mm → "Download all (ZIP)" → save to `data/raw/pgcb/`. Same for CAMS (§1).

## 3. HyAQMet (Geoscience Data Journal 10.1002/gdj3.70111)
- Paper: DOI 10.1002/gdj3.70111, rmets.onlinelibrary.wiley.com (Cloudflare-protected; content confirmed via search snippets). Data descriptor by Adity Barua (Premier University, Chittagong).
- Deposit (VERIFIED): Zenodo record https://zenodo.org/records/20705735 — DOI 10.5281/zenodo.20705735 (concept DOI ...534). "Hybrid Atmospheric & Air Quality Meteorology Dataset for Dhaka", Barua & Basak Shuvo, published 15 Jun 2026, v1.0.0. Published under CC BY 4.0 (verified on Zenodo page).
- File: HyAQMet.zip — 30.3 MB, md5 449a8f7a530161f9aee2dd5f135f8ea4; contains HyAQMet.csv (52,584 rows × 42 cols), HyAQMet.parquet, HyAQMet.json, HyAQMet_README.md.
- Coverage: 2017-01-01 00:00 → 2022-12-31 23:00 BST, hourly, zero missing values. Sources: ERA5-Land, ERA5 Single Levels, CAMS EAC4, MERRA-2.
- Direct download: `curl -L -o hyaqmet.zip "https://zenodo.org/records/20705735/files/HyAQMet.zip?download=1"`
- **STATUS: DOWNLOADED + VERIFIED 2026-11-16** — `data/raw/hyaqmet/HyAQMet.zip` (30,322,101 bytes, md5 `449a8f7a530161f9aee2dd5f135f8ea4` = exact match), unzipped; probed HyAQMet.csv: 42 columns, schema matches docs, first ts `2017-01-01 00:00:00`. NOTE: first download attempt was truncated (28.9 MB, corrupt) — always verify the md5 after download.
- Reproducibility repo (source CSVs + notebooks): https://github.com/AdityBarua10/HyAQMet (CAMS_3hourly_2017-2022_bst.csv; ERA5_hourly_2017-2022_bst.csv; MERRA-2_hourly_2017-2022_bst.csv).
- Key columns (verified from repo): ts, hour, dayofyear, month, year, hour_sin/cos, doy_sin/cos, season(+code); t2m_celsius, dewpoint_celsius, relative_humidity_pct, wind_speed_ms, wind_u_ms, wind_v_ms, precip_mm, surface_pressure_hpa, solar_radiation_wm2, boundary_layer_height_m, total_cloud_cover_fraction; cams_pm25_ugm3, cams_pm10_ugm3, cams_no2_ugm3, cams_o3_ugm3, cams_so2_ugm3, cams_co_mgm3, cams_dust_aod_550nm; 13 merra_* (post-VIF).
- Join: hourly ts (BST → ts_utc −6h). Useful as reanalysis cross-check/benchmark vs DoE CAMS.
- Cite: Barua, A., & Basak Shuvo, M. (2026). Hybrid Atmospheric & Air Quality Meteorology Dataset for Dhaka (v1.0.0) [Dataset]. Zenodo. https://doi.org/10.5281/zenodo.20705735

## 4. OpenAQ v3
- Access route (VERIFIED, docs.openaq.org): Base `https://api.openaq.org/v3/`; auth header `X-API-Key`; free key via https://explore.openaq.org (account settings).
- Rate limits (VERIFIED): free tier 60 requests/minute and 2,000/hour per key; HTTP 429 when exceeded; monitor headers `x-ratelimit-used|reset|limit|remaining`. Bulk alternative: Open Data on AWS S3 bucket (docs.openaq.org "Open Data on AWS"). Attribution required per Terms of Use.
- Dhaka location IDs: UNVERIFIED (JSON API not callable from research-agent session). Discovery commands (run with your key):
  `curl -H "X-API-Key: $KEY" "https://api.openaq.org/v3/locations?coordinates=23.8103,90.4125&radius=5000"`
  bbox variant: `.../v3/locations?bbox=90.25,23.65,90.45,23.95&limit=1000` — filter results for the DoE/CAMS stations (BARC/Farm Gate, Darus Salam, Sangsad Bhaban, Gabtoli). Then per sensor: `/v3/sensors/{id}/measurements/hourly?datetime_from=...&datetime_to=...`.

## 5. Open-Meteo historical API (VERIFIED parameter names against open-meteo.com docs)
- Endpoint: https://archive-api.open-meteo.com/v1/archive — free for non-commercial use; no key. Default units: °C, %, mm, km/h, degrees, hPa; timestamps ISO8601 in GMT (UTC) when timezone omitted → joins directly to `ts_utc`.
- Ready-to-use URL (Dhaka 23.8103, 90.4125; 2026-01-01→2026-06-30):
  https://archive-api.open-meteo.com/v1/archive?latitude=23.8103&longitude=90.4125&start_date=2026-01-01&end_date=2026-06-30&hourly=temperature_2m,relative_humidity_2m,precipitation,wind_speed_10m,wind_direction_10m,surface_pressure
  Optional suffixes: `&timezone=Asia%2FDhaka` (local-hour output), `&wind_speed_unit=ms` (m/s instead of km/h).
- Cite: Zippenfenig (2023) https://doi.org/10.5281/ZENODO.7970649 (+ ERA5/ERA5-Land DOIs in docs).
- Join: hourly ts → wind_speed/wind_dir/temp/rh/precip/pressure features (EXP-5).

## 6. AQICN (WAQI) Dhaka
- Dhaka city page: https://aqicn.org/city/dhaka/ (each station card shows its Cloud API link pattern `aqicn.org/data-platform/api/Hxxxx`). Bangladesh map with DoE stations (appear as "Department of Environment" entries): https://aqicn.org/map/bangladesh/
- Real-time JSON feed: `https://api.waqi.info/feed/<station-slug-or-@ID>/?token=<TOKEN>`; token free at https://aqicn.org/data-platform/token/; stated quota 1,000 req/s; attribution to WAQI + originating EPA mandatory; policy prohibits selling/redistributing cached-archived API data.
- Historical data: separate Historical Data Platform, registration at https://aqicn.org/data-platform/register/ — institution & university registration required (not the free real-time token).
- Exact feed URLs for the 3 Dhaka CAMS stations: UNVERIFIED slugs/@IDs (map + station cards are JS-rendered). Procedure: open the Bangladesh map, click each Dhaka DoE station, copy the shown `data-platform/api/Hxxxx` link and station name. Note: DoE CAMS-BD Mendeley dataset (§1) remains the archival source of record; use AQICN only for live gaps.
