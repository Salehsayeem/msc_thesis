"""Forecasting pipeline skeleton (EXP-5). Python 3.9 compatible.

Loads the calibrated hourly series produced by EXP-2, builds lag/rolling/calendar
features, compares persistence vs GradientBoosting (sklearn fallback; XGBoost and
LSTM are TODO stubs), evaluates with walk-forward splits, and provides
gap_stress_test(series, mask) for the outage-shaped vs random gap comparison (RQ4).
Writes forecast_report.md.

Demo-mode honesty: no synthetic series are generated; run only on real calibrated
data. TODOs are marked TODO(EXP-5) / TODO(LSTM).
"""

import os
import sys


def _require(name, pip_name):
    try:
        return __import__(name)
    except ImportError:
        sys.exit("%s is required for forecast.py. Install with: pip install %s" % (name, pip_name))


pd = _require("pandas", "pandas")
_sk = _require("sklearn", "scikit-learn")
GradientBoostingRegressor = _sk.ensemble.GradientBoostingRegressor
mean_squared_error = _sk.metrics.mean_squared_error

INPUT_CSV = os.path.join("data", "exp2_calibrated_hourly.csv")
SERIES_COL = "pm25_cal"        # calibrated PM2.5, ug/m3 (EXP-2 output)
TIME_COL = "ts_utc"
HORIZONS = (24, 48)            # hours (proposal 5.4)
LAGS = (1, 2, 3, 24, 48)
ROLLING = (6, 24)
REPORT_MD = os.path.join("analysis", "forecast_report.md")


def make_features(df, horizon):
    out = df.copy()
    for lag in LAGS:
        out["lag_%d" % lag] = out[SERIES_COL].shift(lag)
    for w in ROLLING:
        out["roll_%d" % w] = out[SERIES_COL].shift(1).rolling(w).mean()
    out["hour"] = out.index.hour
    # TODO(EXP-5): season flag (dry/monsoon) + Open-Meteo weather features (proposal 5.4).
    out["target"] = out[SERIES_COL].shift(-horizon)
    return out.dropna()


def walk_forward_scores(df):
    """Expanding-window walk-forward, refit per horizon (proposal 5.4)."""
    feature_cols = [c for c in df.columns if c != "target"]
    results = []
    n_test = 24 * 7  # last 7 days walked hour by hour
    for horizon in HORIZONS:
        feats = make_features(df, horizon)
        split = len(feats) - n_test
        train, test = feats.iloc[:split], feats.iloc[split:]
        if len(train) < 24 * 30:
            sys.exit("Need >= 30 days of history for walk-forward; got %d hourly rows." % len(train))
        model = GradientBoostingRegressor(random_state=42)
        model.fit(train[feature_cols], train["target"])
        rmse_model = mean_squared_error(test["target"], model.predict(test[feature_cols])) ** 0.5
        rmse_pers = mean_squared_error(test["target"], test["lag_%d" % horizon]) ** 0.5
        results.append((horizon, rmse_pers, rmse_model,
                        100.0 * (rmse_pers - rmse_model) / rmse_pers))
    return results


def gap_stress_test(series, mask):
    """Evaluate skill degradation under a missingness mask (RQ4).

    series : pd.Series of calibrated hourly values.
    mask   : boolean pd.Series aligned to series.index; True = hour missing.
    TODO(EXP-5): implement the masked-feature evaluation loop (decide drop vs
    forward-fill inside the lag window). The outage-shaped mask must be derived
    from REAL exp3/exp4 records + PGCB shed hours (Mendeley vpk8spw2mm); random
    masks are the equal-volume control. Identical gap volume is required for the
    delta in chapters/05 Table 5.10 to be meaningful.
    """
    if not mask.index.equals(series.index):
        sys.exit("mask must be aligned to series.index")
    holed = pd.DataFrame({SERIES_COL: series.mask(mask)})
    feats = make_features(holed, horizon=HORIZONS[0])
    return {"n_masked": int(mask.sum()), "n_rows_usable": len(feats), "rmse": "STUB - TODO(EXP-5)"}


def write_report(results):
    lines = [
        "# Forecast report (EXP-5)",
        "",
        "Status: SKELETON OUTPUT - populated from the real calibrated hourly series only.",
        "Acceptance (proposal 7): 24 h RMSE >= 15% better than persistence; 48 h degradation curve;",
        "outage-shaped vs random gap delta.",
        "",
        "horizon_h  rmse_persistence_ugm3  rmse_model_ugm3  skill_vs_persistence_pct",
    ]
    for horizon, rp, rm, skill in results:
        lines.append("%9d  %22.3f  %16.3f  %24.2f" % (horizon, rp, rm, skill))
    lines += [
        "",
        "## TODO(EXP-5) checklist",
        "- gap_stress_test is a stub: implement masked evaluation; outage-shaped mask from",
        "  real EXP-3/EXP-4 outage records + PGCB shed hours (Mendeley vpk8spw2mm).",
        "- TODO(LSTM): PyTorch LSTM as the deep-learning representative (model-family comparison).",
        "- TODO(XGBOOST): XGBoost/LightGBM beside GradientBoosting.",
        "- Export Figures 5.13-5.15 and Tables 5.9-5.10 for chapters/05 section 5.6.",
    ]
    with open(REPORT_MD, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    if not os.path.exists(INPUT_CSV):
        sys.exit("Missing %s. Run EXP-2 calibration first; no synthetic data (Demo-mode rule)." % INPUT_CSV)
    df = pd.read_csv(INPUT_CSV, parse_dates=[TIME_COL]).set_index(TIME_COL).asfreq("1h")
    df[SERIES_COL] = df[SERIES_COL].interpolate(limit=3)  # TODO(EXP-5): review gap policy
    results = walk_forward_scores(df.dropna(subset=[SERIES_COL]))
    write_report(results)
    print("Wrote %s" % REPORT_MD)
