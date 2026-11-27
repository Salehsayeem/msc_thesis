# AQ Node — hardware firmware (Unit A, ESP32 DevKit V1)

Real-hardware build. Architecture, PMS5003 parser, pin map and CSV schema are
carried over 1:1 from `D:\research\hardware\wokwi-simulation\sketch.ino`
(SIM_MODE=0 paths implemented). Field contract: `D:\research\hardware\data-dictionary.md`.
Wiring/power rules: `D:\research\hardware\schematic-and-wiring.md`.

## Files

| File | Role |
|---|---|
| `aq_node.ino` | main loop: 60 s cadence, PMS SET-pin duty cycle, store-and-forward, CSV |
| `sensors_sps30.h/.cpp` | SPS30 UART driver from scratch (115200 8N1, Sensirion framing, CRC-16/MCRF4XX) |
| `sensors_bme280.h/.cpp` | BME280 forced mode, 0x76 |
| `sensors_ens160.h/.cpp` | ENS160 via **SparkFun_ENS160** library, 0x53, validity-flag gating |
| `sensors_sht41.h/.cpp` | SHT41 high precision, 0x44 |
| `time_sync.h/.cpp` | SNTP -> system clock -> DS3231 adjust + drift log to `/rtc_drift.csv` |
| `wifi_mqtt.h/.cpp` | WiFi reconnect w/ backoff; PubSubClient QoS 1, unique `msg_id` per record |
| `secrets.h.example` | copy to `secrets.h`, fill in (never commit the copy) |
| `libraries.txt` | Library Manager install list |

## CSV schema

Same column order as the Wokwi sketch for every column the sketch had, extended
with the data-dictionary fields the sim mocked (`fw_version`, `schema_version`,
`sensor_fw`, `sps_pm1_0`, `sps_pm10`, `sps_nc0_5/2_5/4_0/10`, `pm_a_vs_sps_delta`,
`eco2_idx`, `ens160_validity_flag`, `sht_temp_c`, `sht_rh_pct`, `buffer_depth`).
Header string is `CSV_HEADER` in `aq_node.ino` — the server parser reads the
header row, so keep header and `buildRecord()` in lockstep when editing.

## Build (Arduino IDE)

1. Install **ESP32 Arduino core** (Boards Manager: `esp32 by Espressif`, 2.0.14
   or 3.x). Board: **ESP32 DevKit V1**, Flash 4 MB, Upload speed 921600.
2. Library Manager: install everything in `libraries.txt`.
3. `cp secrets.h.example secrets.h` and fill in WiFi + broker + topic.
4. Open `aq_node.ino`, Upload. Serial monitor 115200.

PlatformIO works too: `env = esp32dev`, `monitor_speed = 115200`, put the
headers/sources in `src/` (or `include/`) next to the .ino and add
`-D SIM_MODE=0` to `build_flags`.

## Behavior notes

- **PMS duty cycle:** GPIO27 HIGH 30 s before each read (fan settle per
  datasheet), then LOW for the rest of the 60 s cycle.
- **SPS30** runs only inside the same wake window: start measurement ->
  data-ready -> read -> stop, so the fan never runs unpolled.
- **Store-and-forward:** every record goes to `/aq_log.csv` (open, write,
  **flush+close** per record — brownout-safe). Unsent records are copied in
  full to `/outbox.csv`; `buffer_depth` counts them; on WiFi/MQTT reconnect
  the queue is replayed at QoS 1 then truncated. The counter is recounted
  from the file at boot (no NVS wear).
- **ENS160 gating:** values published only when the validity flag is 0
  (warm-up 1 / start-up 2 / invalid 3 → `-1` sentinel written, flag kept in
  the row for analysis-layer QC).
- **Interlock:** `v5_mv < 4500` → no record that cycle (brownout).
- **Time:** SNTP on every WiFi session; DS3231 re-programmed only if skew
  ≥ 2 s; hourly drift appended to `/rtc_drift.csv`.
- **reset_reason:** `esp_reset_reason()` numeric code (8 = BROWNOUT — name
  printed to serial at boot).

## TODO-VERIFY on arrival (nothing invented silently)

| Where | What | Action |
|---|---|---|
| `sensors_sps30.cpp` | CRC byte order + init (CRC-16/MCRF4XX, 0x8408 reflected) | check against printed SPS30 datasheet §UART |
| `sensors_sps30.cpp` | `0xC2` byte-stuffing entry | datasheet stuffing table |
| `sensors_sps30.cpp` | cmds 0x0104 stop / 0x0202 data-ready / 0x0300 read | datasheet command table |
| `sensors_sps30.cpp` | 16-bit format byte `0x02` vs brief's `0x0003`; tsize scale ×0.01 | datasheet start-measurement payload |
| `sensors_sps30.cpp` | device-info cmd 0xD0 + serial pointer 0x00 | datasheet device-info section |
| `sensors_ens160.cpp` | DATA_STAT register 0x20, validity bits 2:3 | ENS160 datasheet register map |
| `sensors_ens160.cpp` | nox slot uses library `getAQI()` (AQI-UBA, not a dedicated NOx register) | confirm on module |
| SPS30 cable | pins 4=RX / 5=TX mapping | **verify silkscreen before soldering** |

## Bring-up order (acceptance = schematic-and-wiring.md §5)

1. **Power** — 5 V adapter ≥ 2 A connected, buck set to 5.00–5.10 V *before*
   any sensor is plugged in. Rail ≥ 4.90 V under all loads.
2. **Rail check** — multimeter on 5 V rail and 3V3; divider midpoint ≈ 1.24 V
   at 5.0 V; `analogReadMilliVolts()` vs meter within ±2 %.
3. **I2C scan** — must find exactly 0x38 (AHT21), 0x44 (SHT41), 0x53 (ENS160),
   0x68 (DS3231), 0x76 (BME280). Extra/missing address → pull-up or wiring fault.
4. **PMS5003** — checksum-valid frames, 0 errors / 60 s.
5. **SPS30** — 115200 8N1 frames parse, data-status bits clean, serial reads.
6. **microSD** — write survives 20 reset toggles (reset-storm test), 0 corrupted
   files; verify `/aq_log.csv` + `/outbox.csv` recreate themselves.
7. **RTC** — DS3231 ticking; after first WiFi session, NTP-vs-RTC drift < 2 s.
8. **WiFi/MQTT** — connect, publish, broker echo; broker offline → outbox
   grows, `buffer_depth` rises; broker back → queue drains to 0.

## Top 5 wiring mistakes to avoid (from schematic-and-wiring.md)

1. **PMS5003 fan on ESP32 3V3** — the fan must live on the dedicated 5 V buck
   rail. Off the 3V3 pin it browns out the ESP32 during radio TX.
2. **Voltage telemetry on ADC2** — ADC2 is dead while WiFi is up. The divider
   goes to GPIO34 (ADC1, input-only) and nowhere else.
3. **SPS30 on I2C** — Sensirion warns I2C-mode sensors can pull in particles
   when unpolled. It's wired UART (TX→GPIO32, RX→GPIO33), GPIO32/33 chosen
   because the default UART1 pins collide with flash.
4. **Second set of I2C pull-ups** — the modules already carry 4.7 k pull-ups;
   stacking another set slows the bus. One set total.
5. **Daisy-chained grounds** — all module GNDs, buck GND and the divider bottom
   meet at one star ground; ground loops show up as PMS checksum errors.
   (And: the 5 V→100 k→33 k→GND divider must have its 100 nF cap node→GND or
   the ADC reading is noise.)
