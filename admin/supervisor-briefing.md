# Supervisor Briefing — MSc Thesis (Dhaka Air-Quality IoT)

**Date:** 2026-11-16 · **From:** [Student name] · **To:** [Supervisor name] · **Read time:** ~5 min
**Companion docs:** Proposal v2 (`thesis-air-quality-proposal.md`) · DoE letter draft (`admin/doe-colocation-letter-draft.md`) · Evidence: 6 reports in `reports/` (2026-11-13 research round, ~100+ verified retrievals)

---

## 1. What changed since proposal v1 (research round 2026-11-13)

| Area | v1 (Nov 2026, before deep-research) | v2 (now) |
|---|---|---|
| **Verified gaps** | Assumed | Systematically verified against literature — every novelty claim now has a named closest-prior-work (reports/01–03) |
| **Particle set** | PMS5003 mass only | Finalized: **PMS5003 raw size bins + SPS30** (raw-bin size metrics → source fingerprinting; PM4/PNC never reported for BD) |
| **SPS30 addition** | — | **৳3,750, in Dhaka stock, MCERTS-certified** — only evaluation-certified PM sensor buyable inside Bangladesh; unlocks novelty #2 and a PMS5003-vs-SPS30-vs-CAMS dual-principle chapter |
| **Power/network** | A risk-table row | **Named contribution with 3 experiments**: E1 bench voltage stress test, E2 field telemetry (`v5_supply_mv`, `power_state`, `net_state`), E3 pairing with PGCB hourly load-shedding data (2015–2026, free). Report 04 confirms the physics: PMS5003 fan stall under-voltage silently collapses readings; ENS160 burn-in resets if power cut in first 24 h |
| **Novelty discipline** | Broad claims | 3 verifiable statements + an explicit **do-not-claim list** (§3) |
| **BOM** | Unpriced | All items verified in Dhaka stock with prices (reports/05): Basic ~৳6,000–7,200 · Upgraded ~৳13,500–15,000 |

**Bottom line:** the supervisor's directive (readings fluctuate with power/network) is now the thesis's most defensible original contribution, at near-zero extra cost (voltage divider + buck + bulk caps + firmware discipline).

## 2. Novelty statements — verification status

| # | Statement | Status | Closest prior work / risk |
|---|---|---|---|
| 1 | **First size-resolved low-cost measurements in Bangladesh** (PMS5003 raw bins: coarse/fine fraction, PM1/PM2.5 ratio, number metrics) | **Verified gap** — no BD low-cost bin study; only reference-grade APS data (2006) | Low |
| 2 | **First PM4 + particle-number-concentration report for BD ambient air** (SPS30), cross-benchmarked vs PMS5003 and CAMS PM2.5 | **Verified gap** — PM4/PNC never reported for BD ambient | Low |
| 3 | **First grid-representative, voltage-aware reliability characterization** — supply voltage + network state logged per reading; bench stress test incl. ripple/fast-brownout/gas-sensor axes + voltage-aware QC flag; completeness paired with national load-shedding | **Resolved and narrowed 2026-11-16**: Sitzia et al. (IEEE I2MTC 2024) is the sole prior controlled study — slow lab undervoltage of PM sensors only; full text obtained (reports/07), claim differentiated on disturbance class, gas sensors, method, field validation | Medium-low |

## 3. Do-not-claim list (protected by literature verification)

- "First PM2.5 monitoring/calibration in Dhaka" — exists (Hossain et al. 2025, PurpleAir vs BAM-1020)
- "First indoor PM2.5 in Dhaka" — 2024/2025 home studies exist
- "First low-cost gas sensing in Dhaka" — CUPI-G 2025; CAMS already measures SO2/NOx/CO/O3
- "Novel AQI forecasting for Dhaka" per se — LSTM/SARIMA/24-DL papers exist; our novelty is own-sensor training + outage-shaped-gap robustness
- UFP / black carbon — excluded (hardware cost $3–8k; already surveyed in Dhaka)
- ENS160 eCO2 as measured CO2 — index only

## 4. Hardware decision needed

**Basic (~৳6,000–7,200)** vs **Upgraded (~৳13,500–15,000)** BOM — details in reports/05.

> **Recommendation: Upgraded.** One line: the SPS30 is the only evaluation-certified PM sensor buyable in Bangladesh — it unlocks novelty #2, the dual-principle cross-validation chapter, better RH for correction, and GSM fallback that feeds the E2/E3 reliability data.

| Config | Buys you |
|---|---|
| Basic | Novelty #1, #3, calibration O2 — complete but thinner thesis |
| **Upgraded** | Novelty #1 + **#2** + stronger #3, AQ-SPEC-style dual-sensor chapter, SHT41 (±1.8% RH), GSM-backed completeness |

## 5. Timeline ask — action needed now

**Request: approve the DoE co-location letter today** (`admin/doe-colocation-letter-draft.md`, EN + BN, ready for letterhead and signature).

- **It gates Phase 1 (calibration)** — everything downstream depends on the co-location window.
- **Lead time 2–6 weeks** (government office); the earlier it goes out, the more dry-season (high-PM) days we capture.
- Nothing else is blocked on it: bench stress test (E1), firmware scaffold, and BOM ordering proceed in parallel this week.
- Fallbacks exist if permission stalls (CAMS-Agargaon public feed / campus station), but a granted window still beats a fallback for thesis-grade reference data.

## 6. Open questions for the supervisor

| # | Question | Why it matters |
|---|---|---|
| 1 | ~~IEEE 10560531 full text~~ **RESOLVED 2026-11-16** — obtained open-access from the authors' repository (reports/07); novelty #3 wording finalized | No action needed |
| 2 | **Co-location site preference:** CAMS-3 Darus Salam (Mirpur, proposed) vs CAMS-1 Sher-e-Bangla Nagar vs CAMS-2 Farmgate? | The letter names a preferred + alternates; your preference sets the ask |
| 3 | **Thesis format template** from the department (margins, citation style, chapter structure)? | LaTeX/IEEEtran is ready; switching later is costly |
| 4 | *(Optional)* Budget ceiling approval ~৳15,000 total for two nodes? | Unblocks immediate ordering; all items verified in stock |
| 5 | *(Optional)* Preferred registration semester / submission window? | Fixes the 10-week execution calendar |

---
*All prices and stock verified 2026-11-13 (point-in-time); re-check on order day. CAMS station names carry [verify] flags in the DoE letter draft — confirm before submission.*
