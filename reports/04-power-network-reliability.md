# Report 04 — Power Source & Network Connection: How They Move Sensor Readings, and What We Do About It

**Date:** 2026-11-13 · Answers the supervisor's directive ("sensor readings fluctuate depending on power source and network connection") with datasheet-grade evidence + a thesis-grade experiment plan. Evidence: `research-notes/agent2-power-network-raw.md` (~29 fetches; datasheets read in full).

---

## 1. The supervisor is right — the physical mechanisms, confirmed

### PMS5003 (Plantower 2016 manual V2.3, fetched in full)
- **Needs true 5 V because the internal fan runs on it** — data pins are 3.3 V logic. Working current ~100 mA, fan-start inrush ~100 mA (community figure), standby ≤10 mA.
- Plantower's own endurance test only claims reading consistency across **4.5–5.5 V cycled at 0.1 V/min** — i.e., *slow* ramps. **Nothing is specified or tested for ripple, brownouts, or fast dips.** The commonly quoted 4.8–5.3 V range could not be confirmed in the manual text.
- Undervoltage failure mode: fan stalls → airflow stops → **readings collapse toward zero** while the UART still "works" — silent corruption, worst kind. Repeated checksum/start-byte UART errors are the brownout symptom.
- After wake-up, **stable data only ≥30 s** (datasheet: "because of the fan's performance"). Laser lifetime ~8,000 h continuous (ESPHome) vs 30,000 h claimed elsewhere — unresolved; duty-cycle anyway.

### ENS160 (ScioSense datasheet v1.1, fetched)
- Die runs at **1.8 V and "must not drop below 1.71 V"**; breakouts regulate onboard — a dip on the module's 3.3 V input can starve the die silently. IDD 29 mA avg, **79 mA peak** (<5 ms) on mode switches.
- Warm-up flags: 3 min warm-up, then 1-hour "Initial Start-up" — and **footnote 24: the burn-in state is only committed to non-volatile memory after 24 h of continuous power. A power cut inside the first 24 h restarts the burn-in.** In a load-shedding city, an unattended first day can leave the ENS160 in start-up mode repeatedly. Raw resistances drift most in the first 48 h.

### ESP32
- Brownout detector is default-on and resets the chip (~2.43 V threshold on VDD33, secondary sources); WiFi TX transients **250–350 mA** stack on top of sensor loads — a weak USB adapter or thin cable is enough to trigger reset loops mid-deployment.
- ADC2 is unusable while WiFi is active (Espressif FAQ) — matters because your voltage telemetry must use **ADC1**. ADC is effectively "9 bits + 3 bits of noise" — fine for voltage telemetry, not for measurements.

### Data layer
- DS3231 (you planned it — keep it): ±2 ppm (≈1 min/month), battery-backed, keeps timestamps through outages. Without it, ESP32 time is lost without NTP exactly when WiFi is down.
- Watchdog/brownout resets mid-write corrupt SD files; MQTT QoS 1 retransmits survive flaky links; store-and-forward patterns (SD always written first, backfill on reconnect, unique message IDs) are proven designs (Industrial Shields reference implementation; two GitHub libraries).

## 2. What the literature has and hasn't done (the gap in one line)

- **Quantified:** power/network → data *availability*. 26.2% of PurpleAir sensor-days missing "likely due to power outages or loss of WiFi" (deSouza et al., 12M measurements, 11,938 sensors); solar-sizing outage percentages (McCarron 2026); monthly availability % (AirQo).
- **Value-level effects: one prior controlled study, resolved 2026-11-16.** Sitzia et al., IEEE I2MTC 2024 (10.1109/i2mtc60896.2024.10560531, full text via authors' open IRIS repository) showed slow 5→2 V ramps and 5↔4 V fluctuations bias HPMA115S0/PMS5003/SDS011 readings manufacturer-dependently (overestimation below ~3.5 V; SDS011 toward ~1000 µg/m³) — **lab-only, slow disturbances, PM-only, no compensation method**. Nobody logs supply voltage + network state alongside readings in an AQ deployment; ripple/fast-brownout/gas-sensor axes and a validated voltage-aware QC flag remain open — that is our contribution (details + rewordings: reports/07).

## 3. Bangladesh reality (what the node must survive)

- Load-shedding events of **9–12 h/day** documented in district towns during shortfalls >1,700 MW; Dhaka is relatively better served but multi-hour outage windows remain routine; routers die with the grid, so **WiFi outages correlate with load-shedding** — your node loses power and network at the same time.
- Free, ready-made datasets to pair with your completeness analysis: **PGCB hourly grid/load-shedding 2015–2026** (Mendeley) + daily grid dataset 2019–2024 (Data in Brief). Nobody has paired grid data with AQ-network completeness — instant, verifiable novelty for a systems chapter.
- GSM fallback exists (SIM800L, ৳380–450 in BD) but 2G sunsets Dec 2029 — viable through your thesis, weak as a long-term design choice; NB-IoT/LTE-M coverage in BD unverified.

## 4. The engineering fixes (ranked, cheap-first — build all of 1–4)

1. **Bulk capacitance + star ground:** 470–1000 µF electrolytic on the 5 V sensor rail, 100 nF/10 µF at each sensor socket; never power the PMS5003 fan from the ESP32 3.3 V pin.
2. **Real 5 V source ≥1 A** (quality adapter or buck module — MP1584/LM2596/DFRobot DFR0884 class) feeding the sensor rail; ESP32 alone off its own regulator.
3. **Voltage telemetry + skip-and-flag interlock:** divider on the 5 V rail → ADC1; log `v5_supply_mv` with every record; mark readings suspect below ~4.6 V and skip below ~4.5 V. This single feature is your Report 03 schema field `power_state` — and the thing no published AQ deployment does.
4. **DS3231 timestamps + SD store-and-forward:** every record written locally first; backfill on reconnect; unique message IDs; MQTT QoS 1 / Clean Session 0. Log `reset_reason` (esp_reset_reason()) so brownout resets are attributable in the dataset.
5. **ENS160 discipline:** never cut power during its first 24 h; discard flag-1/2 data; check the validity flag every read.
6. **PMS5003 duty-cycle via SET pin** (interval ≥120 s, wake 30 s before sampling) — for fan/laser life, not power saving (fan current dominates; savings negligible).
7. **Battery/UPS bridge** sized ≥12 h if you can afford it; otherwise accept flagged gaps — which is itself publishable with the PGCB pairing.

## 5. Turn this into thesis content (3 experiments, none need new hardware)

- **E1 — bench stress test (novel, cheap):** programmable PSU/buck + load steps; sweep 4.5–5.5 V fast ramps, ripple injection, brownout dips; two identical PMS5003s side by side (one on clean rail, one on stressed rail) reading the same air; quantify value drift vs voltage state; same for ENS160 (monitor validity flags + baseline drift after power cuts in the first 24 h window). **2026-11-16 update:** add a Sitzia-2024 slow-ramp replication case as a comparability baseline, then extend to their uncovered axes — switching-regulator ripple, fast sag/brownout transients (ms–s), battery-source dynamics, ENS160 as first gas/MOX supply-sensitivity characterization — and derive the voltage-aware QC flag EXP-3 validates in the field (full analysis: reports/07).
- **E2 — field deployment:** your two units log `v5_supply_mv`, `wifi_rssi`, `power_state`, `net_state`, `reset_reason` with every reading (schema in Report 03). Analysis: reading variance and data completeness conditioned on power/network state.
- **E3 — grid-pairing analysis:** join your completeness/fluctuation timeline with PGCB hourly load-shedding data → first Bangladesh quantification of grid instability vs AQ-data reliability; feeds directly into the forecasting chapter (outage-shaped missingness stress test — gap G7).

This converts the supervisor's caution into the thesis's most defensible original contribution — and it costs almost nothing: the sensors you already planned, plus a voltage divider, a buck, bulk caps, and firmware discipline.
