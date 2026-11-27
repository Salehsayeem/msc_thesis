# Schematic & Wiring — Unit A (Evaluation Node)

**Design rules applied (from the datasheet-verified research round):** PMS5003 fan on a dedicated 5 V rail (never ESP32 3V3); ADC2 is dead during WiFi → voltage telemetry on **ADC1/GPIO34** (input-only, safe); SPS30 on **UART**, not I2C (Sensirion warns I2C-mode sensors can pull in particles when unpolled — UART + standby between reads avoids it); ENS160 validity-flag gating; DS3231 + SD store-and-forward.

---

## 1. System block diagram

```mermaid
flowchart LR
  subgraph POWER["5 V rail (LM2596 buck from 5 V adapter or TP4056+18650)"]
    direction TB
    ADP["5V ≥2A adapter / 18650 bridge"] --> BUCK["LM2596"]
    BUCK --> RAIL5["5V sensor rail + 470–1000 µF bulk + 100 nF/10 µF at sockets"]
  end
  RAIL5 --> PMS["PMS5003\n(UART2, 9600)"]
  RAIL5 --> SPS["SPS30\n(UART1 remap, 115200)"]
  RAIL5 --> SD["microSD module\n(VSPI)"]
  RAIL5 --> ESP["ESP32 DevKit V1\n(3V3 pin feeds logic rail)"]
  ESP --> I2CBUS["I2C bus GPIO21/22\nBME280 0x76 · ENS160 0x53 · AHT21 0x38 · DS3231 0x68 · SHT41 0x44"]
  RAIL5 -->|"divider 100k/33k → 1.24 V"| ADC["GPIO34 (ADC1)"]
  PMS -- "TX→GPIO16 (RX2)" --> ESP
  SPS -- "TX→GPIO32 (RX1)" --> ESP
  ESP -- "GPIO17 (TX2)→RX" --> PMS
  ESP -- "GPIO33 (TX1)→RX" --> SPS
  ESP -- "GPIO27 → SET (H=run/L=sleep)" --> PMS
  ESP -->|"VSPI 18/19/23, CS 5"| SD
```

## 2. Pin map (Unit A — exact wiring table)

| ESP32 pin | Direction | Connects to | Notes |
|---|---|---|---|
| 3V3 | out | BME280 VCC · ENS160+AHT21 VCC · SHT41 VDD · DS3231 VCC | Logic rail only |
| 5V-in rail | — | PMS5003 VCC (pin1) · SPS30 pin1 · SD module VCC | Fan/heater loads on buck rail |
| GND | — | ALL module GNDs + buck GND + divider bottom (star ground) | Single ground point |
| GPIO16 (RX2) | in | PMS5003 TXD (pin2) | 3.3 V logic — direct |
| GPIO17 (TX2) | out | PMS5003 RXD (pin3) | 3.3 V logic — direct |
| GPIO27 | out | PMS5003 SET (pin4 via breakout EN?) | HIGH=run, LOW=sleep; 30 s settle after wake (datasheet) |
| GPIO32 (RX1) | in | SPS30 **TX** (pin 5 on the standard 6-pin SPS30 cable) | UART1 remapped from default flash-conflict pins |
| GPIO33 (TX1) | out | SPS30 **RX** (pin 4) | SPS30 cable pinout: 1=VDD(5V), 2/3=I2C (unused), 4=RX, 5=TX — **verify silkscreen on arrival** |
| GPIO21 | I2C SDA | BME280 SDI/ENS160 SDA/AHT21 SDA/DS3231 SDA/SHT41 SDA | 4.7 k pull-ups: modules usually have them; one set max |
| GPIO22 | I2C SCL | same five modules' SCL pins | |
| GPIO5 | SPI CS | SD module CS | |
| GPIO18/19/23 | SPI | SD SCK/MISO/MOSI | VSPI |
| GPIO34 | ADC1 in | divider mid: 5 V rail→100 kΩ→node→33 kΩ→GND, 100 nF node→GND | 5.0 V → 1.241 V; use `analogReadMilliVolts()` (eFuse-calibrated) |
| EN/BAT pins | — | TP4056 system output → 5 V-in | Battery bridge path |

*(PMS5003/SPS30 physical pin numbers differ per breakout — verify against silkscreen before soldering; the signal names above are the contract.)*

## 3. Power budget (5 V rail, corners)

| Load | Avg | Peak |
|---|---|---|
| ESP32 (WiFi TX bursts) | 120 mA | 350 mA |
| PMS5003 fan | 100 mA | ~100–200 mA start |
| SPS30 | 55 mA | 80 mA |
| ENS160 (STANDARD) | 29 mA | 79 mA (<5 ms) |
| microSD write | 20 mA | 100 mA |
| BME280+SHT41+DS3231 | <1 mA | <1 mA |
| **Total** | **~325 mA avg** | **~710 mA peak** |

- **Adapter: ≥2 A at 5 V** (700 mA peak + LM2596 dropout margin). Not a 500 mA phone charger.
- **Battery bridge honesty:** 18650 2500 mAh = 9.25 Wh ÷ ~1.7 W avg ≈ **4.6 h bridge** — good for short outages only. For ≥12 h: **3× 18650 in parallel** or accept flagged gaps (which is itself publishable via EXP-4).
- Current consumption drops if PMS duty-cycled (SET sleep): fan off ~90% of the time → rail avg ≈ 200 mA.

## 4. Unit B (TTGO T-Call) pin contract

Signals identical to Unit A minus SPS30/SHT41/ENS160 (PMS5003 on UART2 16/17, BME280+DS3231 on I2C 21/22, SD via SPI — **but the T-Call's onboard SD slot and SIM800 already claim specific GPIOs and share I2C with the AXP192 PMIC at 0x34**: verify the v1.4 pinout from LilyGO docs on arrival; do not guess. The modem UART and PWRKEY are internally routed to documented GPIOs — confirm before wiring your PMS adapter).

## 5. Bring-up verification checklist (acceptance before deployment)

| # | Check | Method | Accept |
|---|---| first 30 min | |
| 1 | 5 V rail ≈ 5.00–5.10 V under all loads on | multimeter | ≥4.90 V worst case |
| 2 | Divider reads real voltage | `analogReadMilliVolts()` vs meter | ±2% |
| 3 | PMS5003 checksum-valid frames at 1 Hz | serial console | 0 checksum errors/60 s |
| 4 | SPS30 115200 8N1 frames parse | serial console | data status bits clean |
| 5 | I2C bus scan finds exactly 0x38/0x44/0x53/0x68/0x76 | i2c scan sketch | 5 devices |
| 6 | SD write survives 20 brownout toggles | reset storm test | 0 corrupted files; buffered rows recovered |
| 7 | ENS160 flag sequence 1→2→0 | console over first hour | flag 0 within 60–90 min |
| 8 | DS3231 vs NTP skew | log diff | <2 s |
