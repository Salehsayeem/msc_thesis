# Analysis pipeline — thesis-air-quality (EXP-2 / EXP-5 skeletons)

Python 3.9-compatible skeletons for the two analysis stages that produce Chapter 5 content. They are runnable-shaped but **require real data files**: nothing here generates synthetic measurements, and every stage that depends on experiment outcomes is marked `TODO(EXP-n)`.

## Files

| File | Feeds | Input files | Output |
|---|---|---|---|
| `calibrate.py` | EXP-2 (Ch. 4 §4.3, Ch. 5 §5.3) | `data/node_unitB.csv` (Ch. 3 §3.5 schema, 60 s cadence), `data/cams_hourly.csv` (Mendeley `hwmzyh5w4w` export) | `analysis/calibration_report.md` |
| `forecast.py` | EXP-5 (Ch. 4 §4.5, Ch. 5 §6) | `data/exp2_calibrated_hourly.csv` (calibrated hourly series), outage mask (from `data/exp3_reliability.csv` + `data/exp4_grid_join.csv`) | `analysis/forecast_report.md` |

## Requirements

- Python >= 3.9 (tested shape for 3.9; no 3.10-only syntax).
- `pandas` — optional at import time: scripts exit with a clear install message if missing.
- `scikit-learn` — same graceful handling.
- XGBoost / PyTorch are **not** imported: the ladder uses sklearn `GradientBoosting` as the documented fallback; `TODO(XGBOOST)` and `TODO(LSTM)` mark where they plug in.

## Usage

```bash
python analysis/calibrate.py            # after data/node_unitB.csv + data/cams_hourly.csv exist
python analysis/forecast.py             # after data/exp2_calibrated_hourly.csv exists
```

## Honest-status notes

1. **EXP-2 has not run.** The co-location campaign (Ch. 4 §4.3) has not happened, so `calibrate.py` has never seen real data. Column names for the CAMS export are parameterized — adjust `CAMS_PM25_COL` / `CAMS_TIME_COL` to the actual Mendeley export header when it is downloaded.
2. **EXP-5 has not run.** `forecast.py`'s `gap_stress_test(series, mask)` is the skeleton of the outage-shaped vs random comparison (RQ4); the outage-shaped mask itself must be derived from real EXP-3/EXP-4 records, not simulated arbitrarily.
3. Splitting strategy: `calibrate.py` uses a single temporal split as a placeholder; the accepted evaluation is walk-forward (`TODO(EXP-2)` marks the upgrade point), matching the proposal §5.3–§5.4 requirement and the Ch. 5 reporting conventions.
4. Flagged-record policy: rows with `power_state == "SKIP"` are dropped before aggregation (interlock, Ch. 3 §3.3.2); the LOW_V suspect band and `ens160_flag` gating are left as explicit TODOs so the policy is decided once real firmware logs are inspected.
5. These scripts never fabricate data: if the input CSV is missing they stop with a message instead of generating placeholders (Demo-mode rule).
