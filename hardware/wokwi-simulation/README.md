# Wokwi Simulation — AQ Node

Run the thesis firmware + power-telemetry logic **before hardware arrives**. Free, browser-based ESP32 simulator: https://wokwi.com

## Files
| File | What it is |
|---|---|
| `diagram.json` | Wiring: ESP32 DevKit V1 + custom PMS5003 chip + DS1307 (as DS3231 stand-in) + microSD + voltage-divider resistors |
| `sketch.ino` | The real firmware skeleton (PMS parser w/ checksum, SD logging, ADC1 voltage telemetry + interlock, DS RTC, CSV schema per `data-dictionary.md`) |
| `pms5003.chip.c` / `pms5003.chip.json` | Custom Wokwi chip emitting **real 32-byte Plantower frames** (valid checksums, 9600 baud, 1 Hz, SET-pin sleep honored) |
| `libraries.txt` | Library deps (RTClib needed in sim; rest are for the hardware build) |

## How to run
1. Easiest: install **Wokwi for VS Code** extension → open this folder → press F1 → "Wokwi: Start Simulation".
2. Or on wokwi.com: create a new ESP32 project, then paste/copy these files in (same names).
3. Open the Serial Monitor → you should see one CSV line per ~10 s; the SD card icon shows `/aq_log.csv` filling up.
4. **E1 rehearsal:** disconnect `esp:5V` from `r1` mid-run → `v5_mv` collapses → records stop (interlock works). Reconnect to resume.

## Simulated vs mocked vs real
| Real in sim | Mocked in sketch (TODO on hardware) | Not in sim |
|---|---|---|
| PMS5003 UART framing + checksum parser (custom chip emits true byte format) | BME280/ENS160/SPS30 values (synthetic — replace with drivers) | WiFi/MQTT (Wokwi supports WiFi; add later) |
| SD logging, RTC time, voltage divider + interlock | | GSM |

## Known substitutions (honest)
- Wokwi has **DS1307**, not DS3231 — same 0x68 address, same time registers; `RTClib` class swapped by `SIM_MODE`. Hardware uses DS3231.
- Custom-chip integration: if the editor flags `wokwi-custom-chip`, create it via the editor's **+ → Custom Chip** and point it at `pms5003.chip.json` (Wokwi's chip feature is beta; exact diagram field names can shift between versions).
- Pin labels in `diagram.json` use GPIO numbers — the editor autocompletes correct labels if any differ on your Wokwi version.
