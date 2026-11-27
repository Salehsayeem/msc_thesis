# Chapter 6 — Discussion (structure)

> **Demo-mode notice.** Discussion points are stated as the questions each result will answer once experiments complete. No finding is asserted; every "discuss whether/what" phrasing resolves to `TBD: EXP-n` outcomes in Chapter 5.

## 6.1 Points to discuss per objective

**O1 — the monitor itself (Ch. 3; EXP-3, EXP-6).**
- Did the store-and-forward architecture + DS3231 timestamps actually deliver ≥ 90 % completeness across the deployment (O1 target), and which failure modes (`reset_reason`, `buffer_depth` patterns) dominated the residual? TBD: EXP-3, EXP-6.
- Did the ADC1 supply telemetry + interlock (Ch. 3 §3.3.2) change the trustworthiness of the dataset — i.e., what fraction of records would have been silently corrupt without the 4,600/4,500 mV thresholds? TBD: EXP-1, EXP-3.
- Cost-coverage trade-off: does a ≈ ৳6,000–7,200 (basic) / ≈ ৳13,500–15,000 (upgraded) node deliver data quality justifying the spend in Dhaka's context (reports/05, §2)? TBD: EXP-2 quality of the basic-unit channel vs Unit B.

**O2 — calibration (EXP-2).**
- Which ladder step wins, and does the size-bin feature set (`n03`–`n100`, `coarse_frac`, `pm1_pm25_ratio`) add skill over mass-only features in Dhaka's regime? TBD: EXP-2 (RQ1, RQ2).
- How far does the Barkjohn US-wide correction [1] transfer — and does it fail specifically in dust-dominated segments, as the US dust evaluations predict [5]? TBD: EXP-2.
- Does the SPS30's built-in compensation close the remaining high-%RH gap (RQ1)? TBD: EXP-2.
- Do the acceptance thresholds (R² ≥ 0.80, MAE ≤ 10 µg/m³) hold, and what does the RH-stratified bias profile say about the ≥ 70 %RH stratum? TBD: EXP-2.

**O3 — reliability (EXP-1–EXP-4).**
- What is the value-level effect of rail quality (EXP-1) and does it confirm the datasheet-level mechanism chain (fan stall → readings collapse toward zero while UART still works [56])? TBD: EXP-1.
- How do power/network states move completeness and variance in the field, and how does the PGCB pairing (EXP-4) explain the outage structure — the first Bangladesh grid-vs-completeness quantification (gap G10)? TBD: EXP-3, EXP-4.
- What remains unexplained after voltage state — e.g., WiFi-only degradation — and does it matter for calibration validity or only completeness (gap G2)? TBD: EXP-3.

**O4 — forecasting (EXP-5).**
- Which family wins (persistence, SARIMA, tree-based, LSTM), does the accepted model clear the ≥ 15 % RMSE improvement over persistence at 24 h, and how steep is the degradation to 48 h? TBD: EXP-5 (RQ4).
- How much worse is skill under outage-shaped masking than under equal-volume random masking — the unpublished comparison (gap G7)? TBD: EXP-5.
- Methodological point for the discussion text: training on own-sensor calibrated data versus gap-ridden reference data [33,70–74] changes both the ceiling and the failure modes; this is argued qualitatively now and quantified after EXP-5.

**O5 — dashboard (EXP-6).**
- What service quality (uptime, latency, backfill success) can a low-budget public Bangla tool sustain, and what does the post-embassy replacement path [43,44] look like operationally? TBD: EXP-6.

**Novelty claims, revisited against evidence.**
- C1 (sub-$40-class calibration for Dhaka): supported iff EXP-2 meets thresholds; Hossain et al. [29] remains the premium-class prior.
- C2 (size-resolved + PM4/PNC first for Bangladesh): supported by the measurement record itself once EXP-2 reports size metrics and SPS30 channels; prior local size data is reference-grade 2006 APS only [35].
- C3 (power/network-state-aware quantification): supported by EXP-1–EXP-4; wording **finalized 2026-11-16** after obtaining the Sitzia et al. I2MTC 2024 full text [52] (reports/07) — C3 is narrowed to grid-representative disturbances (ripple, fast sags/brownouts), gas-sensor supply sensitivity, a voltage-aware bad-data method, and field validation; Sitzia is cited as the sole prior controlled study (slow lab undervoltage, PM-only).

## 6.2 Limitations

1. **90-day window / one-season coverage.** The deployment covers roughly one season (the proposal's 90-day window). Winter (high PM) and monsoon (high %RH) segments are reported separately where available, but the calibration is not a year-round model; no >1-year drift study is possible (gap G6 — stated, not claimed).
2. **Semi-quantitative bin metrics.** PMS5003 number data are treated as semi-quantitative per the field validation literature [14]; bin-derived metrics support regime fingerprinting (RQ2), not particle-size-distribution measurement.
3. **Coarse-mode undercount.** The PMS5003 undercounts coarse particles during dust events [16,17]; `coarse_frac` is reported as an indicator with this bias documented, not corrected away.
4. **ENS160 qualitative indices.** TVOC/NOx outputs are indices, never concentrations; eCO₂ is an algorithmic proxy and is never presented as measured CO₂ (reports/03, §1; Ch. 2 §2.3 [32]).
5. **Association vs causation in EXP-4.** The PGCB join quantifies association between shed hours and completeness; correlated confounders (heat, demand peaks) are not controlled (Ch. 4 §4.4).
6. **Single-site calibration transfer.** One co-location site cannot establish spatial transferability across Dhaka; Malings-style cross-node transfer [9] is future work.
7. **Interlock thresholds are conservative.** The 4,600/4,500 mV thresholds derive from the Plantower endurance-test envelope [56]; ripple tolerance is unspecified by the manufacturer, so EXP-1's ripple findings should be read as characterization, not as a safety certification.
8. **GSM fallback is end-of-life hardware.** 2G sunset is planned for December 2029 [68]; the fallback is valid for the thesis window only.
9. **Forecast horizon limited to 48 h**, horizons beyond that are not claimed; and the embassy reference feed is gone, so any historical embassy-based comparisons inherit third-party data [43,44].

## 6.3 Future work

1. **Multi-node network.** Extend from 2 units to a small hyperlocal network around kiln-cluster and roadside sites (gap G11 feasibility step), using the size-fingerprint metrics as the low-cost source indicator [38,40,41].
2. **NH3 and BC sensing.** NH3 and BC are named national gaps in the National AQM Plan 2024–2030 [46]; both require instrument classes beyond this thesis's budget (BC aethelometry ~USD 3–5k class; reports/03 §2d) — a partnership-scale follow-up.
3. **1-year drift and recalibration study.** Firmware-version-aware logging (Ch. 3 §3.5 [12]) is designed to enable a 12-month drift/recalibration study closing gap G6.
4. **Indoor event capture.** Continuous in-situ mosquito-coil/incense characterization with size-shift + TVOC co-spike detection — Bangladeshi coil work is chamber-only [82,83] and real-home continuous size-resolved data remains open (reports/03, §3).
5. **Cross-node calibration transfer.** Apply Pittsburgh-style transferable models [9] across future nodes to test whether one Dhaka calibration generalizes.
6. **Causal outage modeling.** Replace the EXP-4 association analysis with a design that can support causal claims (e.g., instrumented UPS toggle experiments paired with shed schedules).
7. **Longer-horizon forecasting with satellite auxiliaries.** NASA POWER / Open-Meteo satellite features beyond the 48 h horizon [proposal §6], retaining the outage-shaped-gap stress test as the standard evaluation.
