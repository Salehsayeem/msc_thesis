"""Calibration pipeline skeleton (EXP-2). Python 3.9 compatible.

Loads the node CSV (chapters/03-system-design.md section 3.5 schema) and the DoE
CAMS hourly reference (Mendeley hwmzyh5w4w), aligns hourly, fits OLS ->
RandomForest -> GradientBoosting, reports RH-stratified errors, writes
calibration_report.md. No measurement is fabricated; missing inputs stop the run.
"""

import os
import sys


def _require(name, pip_name):
    try:
        return __import__(name)
    except ImportError:
        sys.exit("%s is required for calibrate.py. Install with: pip install %s" % (name, pip_name))


pd = _require("pandas", "pandas")
_sk = _require("sklearn", "scikit-learn")
LinearRegression = _sk.linear_model.LinearRegression
RandomForestRegressor = _sk.ensemble.RandomForestRegressor
GradientBoostingRegressor = _sk.ensemble.GradientBoostingRegressor
r2_score = _sk.metrics.r2_score
mean_absolute_error = _sk.metrics.mean_absolute_error

NODE_CSV = os.path.join("data", "node_unitB.csv")
CAMS_CSV = os.path.join("data", "cams_hourly.csv")
REPORT_MD = os.path.join("analysis", "calibration_report.md")
CAMS_TIME_COL = "datetime_local"   # TODO(EXP-2): match the real Mendeley hwmzyh5w4w export header
CAMS_PM25_COL = "pm25_ugm3"        # TODO(EXP-2): match the real export column name
RH_STRAT_THRESHOLD = 70.0          # %RH stratum (proposal 5.3)
SPLIT_FRACTION = 0.7               # TODO(EXP-2): replace with walk-forward folds (no shuffle across boundary)
FEATURES = [
    "pm25_cf1", "pm25_atm", "pm10_cf1",
    "coarse_frac", "pm1_pm25_ratio",
    "temp_c", "rh_pct",
    # TODO(EXP-2): add n03..n100 raw bins and SPS30 channels (pm4, pnc, typ_size) for Unit B.
]
TARGET = "pm25_ref"


def load_and_align():
    """Load node + CAMS CSVs, drop interlock-skipped rows, aggregate hourly, join."""
    if not (os.path.exists(NODE_CSV) and os.path.exists(CAMS_CSV)):
        sys.exit("Missing %s and/or %s. No data, no run (Demo-mode rule)." % (NODE_CSV, CAMS_CSV))
    node = pd.read_csv(NODE_CSV, parse_dates=["ts_utc"]).set_index("ts_utc")
    node = node[node["power_state"] != "SKIP"]  # interlock, chapters/03 3.3.2
    # TODO(EXP-2): decide LOW_V (4,500-4,600 mV suspect band) policy on real logs.
    hourly = node[FEATURES].resample("1h").mean()
    cams = pd.read_csv(CAMS_CSV, parse_dates=[CAMS_TIME_COL]).set_index(CAMS_TIME_COL)
    cams_hourly = cams[[CAMS_PM25_COL]].resample("1h").mean().rename(columns={CAMS_PM25_COL: TARGET})
    return hourly.join(cams_hourly, how="inner").dropna(subset=[TARGET] + FEATURES)


def evaluate(df):
    split = int(len(df) * SPLIT_FRACTION)
    train, test = df.iloc[:split], df.iloc[split:]
    x_tr, y_tr = train[FEATURES], train[TARGET]
    x_te, y_te = test[FEATURES], test[TARGET]
    hi = x_te["rh_pct"] >= RH_STRAT_THRESHOLD

    models = {
        "OLS": LinearRegression(),
        "RandomForest": RandomForestRegressor(n_estimators=300, random_state=42, n_jobs=-1),
        "GradientBoosting": GradientBoostingRegressor(random_state=42),
        # TODO(XGBOOST): plug xgboost.XGBRegressor in here; GradientBoosting stays as the
        # reported fallback so the ladder remains comparable without extra dependencies.
    }
    rows = []
    for name, model in models.items():
        model.fit(x_tr, y_tr)
        pred = model.predict(x_te)
        rows.append({
            "model": name,
            "r2_holdout": r2_score(y_te, pred),
            "mae_holdout_ugm3": mean_absolute_error(y_te, pred),
            "bias_hi_rh_ugm3": float((pred[hi] - y_te[hi]).mean()) if hi.any() else float("nan"),
            "n_hi_rh": int(hi.sum()),
        })

    # Barkjohn 2021 transfer baseline (chapters/02 ref [1]):
    # PM2.5 = 0.524*PA_cf1 - 0.0862*RH + 5.75, applied unmodified.
    bj = 0.524 * x_te["pm25_cf1"] - 0.0862 * x_te["rh_pct"] + 5.75
    rows.append({
        "model": "Barkjohn2021_transfer",
        "r2_holdout": r2_score(y_te, bj),
        "mae_holdout_ugm3": mean_absolute_error(y_te, bj),
        "bias_hi_rh_ugm3": float((bj[hi] - y_te[hi]).mean()) if hi.any() else float("nan"),
        "n_hi_rh": int(hi.sum()),
    })
    return pd.DataFrame(rows), split, len(df)


def write_report(scores, split, n_total):
    lines = [
        "# Calibration report (EXP-2)",
        "",
        "Status: SKELETON OUTPUT - populated from real co-location data only (Demo-mode draft).",
        "Acceptance (proposal 7): R2 >= 0.80, holdout MAE <= 10 ug/m3, RH-stratified bias reported.",
        "Temporal split at row %d of %d (placeholder; walk-forward upgrade: TODO(EXP-2))." % (split, n_total),
        "",
        scores.to_string(index=False),  # plain text table; no tabulate dependency
        "",
        "## TODO(EXP-2) checklist",
        "- XGBoost ladder step (TODO(XGBOOST) marker); walk-forward folds instead of one split.",
        "- Figures 5.4-5.8 / Tables 5.3-5.4 exports (chapters/05 5.3); winter vs monsoon segments.",
    ]
    with open(REPORT_MD, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    data = load_and_align()
    if data.empty:
        sys.exit("No aligned rows after join/checks - inspect timestamps and flag filters.")
    scores, split, n_total = evaluate(data)
    write_report(scores, split, n_total)
    print("Wrote %s (%d aligned hourly rows)." % (REPORT_MD, n_total))
