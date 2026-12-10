# PresentMon capture summaries

These file-only tools seal raw GTAIV DXGI PresentMon data and compare explicitly
admitted matched scenes. They make no process, input or graphics changes.

```
python -B tools/performance/TestPresent391.py
python -B tools/performance/SummarizePresent313.py summarize --csv <capture.csv> --timestamp-unit seconds --out <new-summary-directory>
```

The official PresentMon2.6 `--v1_metrics` columns Runtime, msBetweenPresents and
msUntilDisplayed are normalized in memory to the established313 schema. Mixed
column schemas and multiple swapchains are refused. The sealed CSV is unchanged.
With `--qpc_time_ms`, TimeInSeconds remains seconds; QPCTime is a separate column.
Verify the selected column and units rather than inferring them from a flag.

A summary without explicit admission metadata cannot support `compare`.
Admission includes reviewed before/after images and their hashes, actual scene
and camera, settings, High features, both fallbacks and foreground checks.
Application present cadence is not GPU time or measured displayed FPS.
