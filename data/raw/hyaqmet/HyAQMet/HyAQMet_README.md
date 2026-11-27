# HyAQMet
## Hybrid Atmospheric & Air Quality Meteorology Dataset
**Dhaka, Bangladesh | 2017–2022 | Hourly Resolution**  
*Multi-Source Fusion: MERRA-2 · CAMS EAC4 · ERA5-Land · ERA5 Single Levels*

---

## 1. Overview

HyAQMet is a harmonized, hourly-resolution dataset integrating meteorological and atmospheric composition variables for Dhaka, Bangladesh, spanning 2017 to 2022. It fuses four state-of-the-art satellite and reanalysis products into a single analysis-ready file, covering **52,584 hourly timesteps** aligned to Bangladesh Standard Time (BST, UTC+6).

| Attribute | Details |
|---|---|
| **Dataset Name** | Hybrid Atmospheric & Air Quality Meteorology Dataset (HyAQMet) |
| **Geographic Scope** | Dhaka, Bangladesh (~23.8°N, 90.4°E) |
| **Temporal Coverage** | 2017-01-01 00:00 to 2022-12-31 23:00 BST |
| **Temporal Resolution** | Hourly (52,584 rows) |
| **Number of Variables** | 42 columns |
| **Data Sources** | MERRA-2, CAMS EAC4, ERA5-Land, ERA5 Single Levels |
| **Timezone** | Bangladesh Standard Time (BST = UTC+6) |
| **License** | Creative Commons Attribution 4.0 (CC BY 4.0) |

---

## 2. Data Sources

| Source | Spatial Resolution | Temporal Resolution | Variables Contributed |
|---|---|---|---|
| **MERRA-2** | 0.5° × 0.625° | Hourly | PM2.5, aerosols, AOD, wind, humidity, ozone, SO2 |
| **CAMS EAC4** | 0.75° × 0.75° | 3-hourly → interpolated | PM2.5, PM10, NO2, O3, CO, SO2, dust AOD |
| **ERA5-Land** | 0.1° × 0.1° | Hourly | Temperature, humidity, wind, precipitation, solar radiation |
| **ERA5 Single Levels** | 0.25° × 0.25° | Hourly | Boundary layer height, total cloud cover |

---

## 3. Variables

### 3.1 Meteorological Variables (ERA5-Land & ERA5)

| Column Name | Description | Unit |
|---|---|---|
| `t2m_celsius` | 2-meter air temperature | °C |
| `dewpoint_celsius` | 2-meter dewpoint temperature | °C |
| `relative_humidity_pct` | Relative humidity (derived via Magnus formula) | % (0–100) |
| `wind_speed_ms` | Wind speed (derived: √(u²+v²)) | m/s |
| `wind_u_ms` | 10m U-component of wind | m/s |
| `wind_v_ms` | 10m V-component of wind | m/s |
| `precip_mm` | Total precipitation | mm |
| `surface_pressure_hpa` | Surface pressure | hPa |
| `boundary_layer_height_m` | Boundary layer height | m |
| `solar_radiation_wm2` | Surface solar radiation downwards | W/m² |
| `total_cloud_cover_fraction` | Total cloud cover fraction | 0–1 |

### 3.2 MERRA-2 Variables

| Column Name | Description | Unit |
|---|---|---|
| `merra_bc_surface_ugm3` | Black Carbon surface mass concentration | µg/m³ |
| `merra_oc_surface_ugm3` | Organic Carbon surface mass concentration | µg/m³ |
| `merra_so4_surface_ugm3` | SO4 surface mass concentration | µg/m³ |
| `merra_dust_pm25_ugm3` | Dust surface mass concentration (PM2.5) | µg/m³ |
| `merra_aot_extinction_550nm` | Total aerosol extinction AOT at 550nm | — |
| `merra_angstrom_470_870` | Angstrom parameter (470–870 nm) | — |
| `merra_dust_ext_aot_pm25` | Dust extinction AOT 550nm (PM2.5) | — |
| `merra_wind_speed_ms` | Surface wind speed | m/s |
| `merra_specific_humidity_gkg` | Surface specific humidity | g/kg |
| `merra_precip_mmhr` | Total surface precipitation | mm/hr |
| `merra_so2_col_mgm2` | SO2 column mass density | mg/m² |
| `merra_col_ozone_du` | Total column ozone | DU |
| `merra_so2_surface_ugm3` | SO2 surface mass concentration | µg/m³ |

### 3.3 CAMS Variables

| Column Name | Description | Unit |
|---|---|---|
| `cams_pm25_ugm3` | PM2.5 mass concentration | µg/m³ |
| `cams_pm10_ugm3` | PM10 mass concentration | µg/m³ |
| `cams_no2_ugm3` | NO2 mass concentration | µg/m³ |
| `cams_o3_ugm3` | O3 mass concentration | µg/m³ |
| `cams_co_mgm3` | CO mass concentration | mg/m³ |
| `cams_so2_ugm3` | SO2 mass concentration | µg/m³ |
| `cams_dust_aod_550nm` | Dust aerosol optical depth at 550nm | — |

### 3.4 Time & Cyclical Features

| Column Name | Description |
|---|---|
| `ts` | Timestamp (BST, hourly) |
| `hour` | Hour of day (0–23) |
| `dayofyear` | Day of year (1–366) |
| `month` | Month (1–12) |
| `year` | Year (2017–2022) |
| `hour_sin` / `hour_cos` | Cyclical encoding of hour |
| `doy_sin` / `doy_cos` | Cyclical encoding of day of year |
| `season` | Season label (e.g., Winter, Pre-Monsoon) |
| `season_code` | Numeric season code |

---



## 4. File Formats

| File | Format | Description |
|---|---|---|
| `HyAQMet.csv` | `.csv` | Primary dataset — analysis-ready, universal compatibility |
| `HyAQMet.parquet` | `.parquet` | Efficient binary format for large-scale data science workflows |
| `HyAQMet.json` | `.json` | Variable schema, units, and source metadata |
| `README.md` | `.md` | This documentation file |

---



## 5. License

This dataset is released under the **Creative Commons Attribution 4.0 International License (CC BY 4.0)**. You are free to share and adapt the material for any purpose, provided appropriate credit is given.

🔗 https://creativecommons.org/licenses/by/4.0/

---

## 6. Contact

For questions or feedback, please open an issue on the associated Zenodo record or contact the corresponding author listed in the dataset metadata.
