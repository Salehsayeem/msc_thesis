# Report 06 — Next Steps (choose from these)

**Date:** 2026-11-13 · All prior reports: `01` literature+gaps · `02` particles+hardware in existing work · `03` decided particle set · `04` power/network plan · `05` sensor options + BOM. Raw evidence: `research-notes/agent{1..4}-*.md`.

---

## Option A — Revise the proposal to v2 (recommended first)
Integrate everything into `thesis-air-quality-proposal.md`: new particle set (raw bins + SPS30 PM4/PNC), power/network as a named contribution (E1/E2/E3 experiments), revised novelty statements + do-not-claim list, corrected gap table, updated BOM. Produces the single document you show your supervisor.
*Effort: one session. Depends on: nothing. Unblocks: supervisor meeting.*

## Option B — Finalize BOM and place the order
Lock Basic vs Upgraded (Report 05), produce a one-page shopping list per unit (RoboticsBD + TechShopBD links, quantities, prices, adapters you'll forget: PMS5003 1.25 mm adapter, CR2032 for DS3231, microSD card, enclosure, cable).
*Effort: half session. Depends on: A (so the BOM matches the revised design). Unblocks: hardware build (critical path — co-location needs the node live by week 2–3).*

## Option C — Firmware architecture + data schema (code-ready)
Write the firmware design: sensor drivers (UART frame parse with checksums, ENS160 validity flags), SD store-and-forward + MQTT QoS 1 backfill, DS3231 time discipline, ADC1 voltage telemetry + skip-and-flag interlock, reset-reason logging, OTA + watchdogs, the full JSON/CSV schema from Report 03. Optionally scaffold the actual Arduino/PlatformIO project with the esp32-development skill.
*Effort: 1–2 sessions. Depends on: nothing (schema already decided in Report 03). Unblocks: flashing the moment hardware arrives.*

## Option D — Close the last literature loose ends
(a) ~~Obtain IEEE 10560531 full text~~ **DONE 2026-11-16** (reports/07 — claim #3 re-worded and folded into proposal + manuscript); (b) pull the Barkjohn 2021 equation + CAMS Mendeley dataset and prepare the calibration pipeline notebook skeleton — pipeline skeletons done (thesis-paper/analysis/), dataset access documented (data/DATASETS.md; HyAQMet downloaded+verified; Mendeley direct-download needs browser); (c) draft the DoE co-location permission request (send week 1 — it takes 2–6 weeks) — **drafted 2026-11-16** (admin/doe-colocation-letter-draft.md, EN+BN).
*Effort: 1 session. Depends on: nothing. Unblocks: calibration chapter + co-location timeline.*

## Option E — Indoor event pilot (optional side paper)
Size-shift + TVOC co-spike capture of mosquito-coil/incense events in your own home (basic unit is enough). Chamber-only BD studies leave real-home continuous data open.
*Effort: comes free with deployment. Defer decision to month 2.*

**Critical path reminder:** DoE permission (2–6 weeks) and hardware-live-by-week-2/3 gate everything. A → B → (C in parallel with shipping) → D's co-location letter, is the sequence that protects your 90-day window.

**Housekeeping (one line):** `D:\research` still has no git repo/CLAUDE.md/.gitignore — worth a 5-minute setup session before code starts accumulating.
