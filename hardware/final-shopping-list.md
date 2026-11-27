# Final Shopping List — Thesis Hardware (verified Dhaka stock, 2026-11-13/15)

**Two units + bench kit.** Unit A = evaluation-grade node (co-location + cross-validation + bench experiments). Unit B = basic GSM-backed field node (second location + outage-pattern diversity). Prices verified on live shop pages by the research round unless marked *(est.)*. Grand total ≈ **৳20,500–21,500 (~$170)** — trim options at the bottom.

## UNIT A — Evaluation node (~৳11,100–11,600)

| # | Item | Qty | ~BDT | Shop | Notes |
|---|---|---|---|---|---|
| A1 | ESP32 DevKit V1 | 1 | 650 | RoboticsBD | WiFi node |
| A2 | PMS5003 **+ 1.25 mm 6-pin adapter** | 1+1 | 2,790+100 | RoboticsBD/Daraz | Field PM channel; adapter easy to forget |
| A3 | **Sensirion SPS30** | 1 | 3,750 | RoboticsBD (RBD-3171, in stock) | MCERTS-certified; PM4 + number concentration + typical size |
| A4 | BME280 module | 1 | 421 | TechShopBD | T/RH/P; correction features |
| A5 | ENS160+AHT21 combo | 1 | 990 | RoboticsBD (RBD-2508) | TVOC/NOx indices; AHT21 feeds it RH/T |
| A6 | SHT41 | 1 | 954 | RoboticsBD (was OOS at check — recheck; fallback: rely on BME280 ±3%RH) | ±1.8% RH for correction chapter |
| A7 | DS3231 RTC + CR2032 | 1+1 | 360+40 | RoboticsBD/TechShopBD | ±2 ppm outage-proof timestamps |
| A8 | microSD SPI module | 1 | 90 | TechShopBD (৳70) | Store-and-forward buffer |
| A9 | 16 GB microSD card | 1 | ~350 *(est.)* | Daraz/Rokomari | ≥7 months of CSV at 60 s |
| A10 | TP4056 + 18650 + holder | 1+1+1 | 32+280+50 | CityTech/RoboticsBD | Battery bridge |
| A11 | LM2596 buck | 1 | 90 | electronics.com.bd | 5 V sensor rail |
| A12 | Passives kit: 470–1000 µF electrolytics ×6, 100 nF/10 µF ceramics ×10, 100 kΩ+33 kΩ resistors, jumper/header/heat-shrink | — | ~200 *(est.)* | Tekko BD stock | Power integrity + divider |
| A13 | IP65 enclosure + cable glands | 1 | ~500 *(est.)* | Daraz/local | Outdoor deployment |
| A14 | 5 V ≥2 A adapter + USB cable | 1 | ~400 *(est.)* | local | MUST be ≥2 A (see power budget) |

## UNIT B — GSM-backed field node (~৳7,900)

| # | Item | Qty | ~BDT | Shop | Notes |
|---|---|---|---|---|---|
| B1 | **TTGO T-Call (ESP32+SIM800L+18650 holder)** | 1 | 2,550 | TechShopBD | GSM fallback brain for Unit B — **verify the v1.4 pinout (modem RX/TX, I2C, SD pins) against the LilyGO docs on arrival before wiring** |
| B2 | PMS5003 + adapter | 1+1 | 2,790+100 | RoboticsBD | Same parser firmware |
| B3 | BME280 | 1 | 421 | TechShopBD | |
| B4 | DS3231 + CR2032 | 1+1 | 360+40 | RoboticsBD | |
| B5 | microSD module + 16 GB card | 1+1 | 90+350 *(est.)* | TechShopBD/Daraz | |
| B6 | LM2596 + TP4056 + 18650 | 1+1+1 | 90+32+280 | | |
| B7 | Passives + enclosure + 5 V ≥2 A adapter | — | ~1,000 *(est.)* | | |

## BENCH KIT for E1 (power stress test) (~৳1,500)

| # | Item | Qty | ~BDT | Notes |
|---|---|---|---| E1 needs a *variable* rail |
| C1 | LM2596 **with display** (adjustable rail) | 1 | 240 | TechShopBD — the "stressed rail" |
| C2 | DPDT switch + spare electrolytics + resistors | 1 set | ~150 | Toggle bulk-cap bank in/out; ripple injection RC |
| C3 | USB power meter (V/A/W display) | 1 | ~600 *(est.)* | Verify current draws against budget |
| C4 | Second PMS5003 already covered by Unit B's unit (E1 borrows it) | — | 0 | Two identical sensors breathe the same air |

## Trim options (if budget tight)

- Drop SHT41 (A6): −৳954 → BME280 ±3% RH is adequate for v1 (SPS30/SEN-class would cover later).
- Unit B on plain ESP32 instead of TTGO T-Call: −৳1,900 → lose GSM fallback (report-04 E2/E3 lose the GSM-vs-WiFi contrast; keep if budget < ~৳17k).
- Drop enclosure quality / reuse boxes: −~৳500.

## Non-hardware costs (budget for these)

- 2G SIM + data pack for TTGO (monthly; 2G sunset Dec 2029 = safe now).
- DoE co-location application (free; submit week 1 — 2–6 week lead time).
- Note: your own Tekko BD stock may already cover A12/passives/enclosure items — reconcile before ordering.

## Buy checklist (print this)

- [ ] 2× PMS5003 **adapters** (most-forgotten item)
- [ ] 2× CR2032 (DS3231 batteries)
- [ ] 2× 16 GB microSD
- [ ] Bulk electrolytics + divider resistors
- [ ] ≥2 A 5 V supplies (not 500 mA phone chargers)
- [ ] E1: adjustable LM2596 + toggleable cap bank
