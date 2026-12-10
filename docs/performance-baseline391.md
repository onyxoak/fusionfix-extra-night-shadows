# Baseline capture, December10

Qualification correction: Austin identified sunset in the new21:00 highway
controls. Native clock readback does not prove the actual timecycle is night.
The21:00 measurements below are retained telemetry, not an admitted nighttime
worst-case baseline or a matched candidate comparison. Resolve actual visual
conditions before admitting the new night suite. See[native-owners396.md](native-owners396.md).

Austin subsequently requested21:00. The18:00 observations below are retained
as historical measurements, not matched controls for the new21:00 suite.
A fresh21:00 baseline was captured as described below; candidate comparisons
must use matching21:00 conditions.

## Current21:00 control

The accepted389/official stable5.1.2 combination was relaunched with the temporary
scene helper393. Native clock/weather readback confirmed21:00/weather1 (Sunny),
and actual rendered before/after images were inspected. Only the functional
test helper changed; no modern rendering candidate was deployed.

Thirty-second capture `20261210T120038426217Z`,1777 valid intervals on one DXGI
swapchain, CSV SHA-256
`8b6f210a1321cabbdc33110be7de32875c238f096e7fd39a5f9d667d6b994d5e`:

| Metric | Result |
| --- | --- |
| Average application presents/s |59.2939 |
|1% low (mean of slowest1% intervals) |34.2198 |
| Mean / median interval |16.8651 /16.4820ms |
|95th /99th percentile |19.0520 /26.1166ms |
| Maximum interval |33.9482ms |
| View / projection / player-position maximum difference |0 /0 /0 |
| Foreground checks / maximum gap |300 /.101120s |

Traffic100 and normal world simulation continued; test car/camera alone stayed
fixed. Both images show the same nighttime scene with normal traffic changes.
No build, input or screenshots occurred during timing. This remains one bounded
scene, not the maximum across Liberty City. Formal comparison admission and a
traffic-heavy scene sweep remain pending. Different time/traffic populations
prevent interpreting the difference from18:00 as a performance improvement.

The preceding long18:00 process became unresponsive after the normal Quit
confirmation and required termination of that authenticated game process.
Its shutdown is an unresolved stability observation, not a clean pass. The
21:00 process reached gameplay successfully; long-session/exit checks remain.

### Second21:00 control

A second quiet21:00 control at `20261210T152956275224Z` measured63.4198 average
and29.3206 for1% low:1901 intervals,mean15.7679ms,p9518.2329ms,p9928.9271ms,
maximum67.6794ms. CSV SHA-256
`7d4140a706e57c6c2f01da26438597f2de90093ac8842cdf3d8bcd583387c92d`.
Fresh native clock/weather readbacks bracketed timing,300 foreground checks
passed and within-run pose/view/projection differences were0. Both images were
reviewed; traffic was differently congested. The normal accepted mod was still
running. This is baseline variation, not a candidate gain. Comparison admission
and the wider worst-case scene sweep remain pending.

## Historical18:00 observations

Accepted2.1.0/candidate389 with official stable FusionFix5.1.2, CE1.2.0.59 and
DXVK/Vulkan. Settings:2560x1440, uncapped, VSync off, High, both fallback families,
stock shadow/night-shadow VeryHigh, view55/detail57, traffic100,18:00/Sunny.
Remaining graphics retained. Native AA off with the existing external DLSS-IV
setup; the live DLSS-IV log confirms external DLAA (`quality=0`,upscaler=DLSS)
and DXVK3.1.1. This is not a native FusionFix TAA/DLAA qualification run.

Controlled Star Junction scene: original player, one temporary Banshee, fixed
scripted camera, only the test car frozen. Pedestrians, traffic, lighting and
world simulation continued. No saves, player clone or trainer favorites changed.

30-second PresentMon2.6 capture `20261210T074500438811Z`:

| Metric | Result |
| --- | --- |
| Average application presents/s |54.8577 |
|1% low (mean of slowest1% intervals) |31.3768 |
| Mean interval |18.2290ms |
| Median interval |17.8712ms |
|95th percentile |19.7717ms |
|99th percentile |26.4438ms |
| Maximum interval |37.6063ms |
| Valid intervals / single DXGI swapchain |1644 / yes |
| Before/after view, projection, player-position maximum difference |0 /0 /0 |
| Foreground observations / maximum observation gap |300 /.101664s |

Raw CSV SHA-256:
`95b5e20c7de23341d0fed1ba120f8f28c74f978655748d09c8aa872d5a4f95f7`.
Before/after images visually reviewed; weather/light/view consistent, traffic
and billboard animation changed normally. No compilation or screenshots during
the measured interval. Exact loaded389 identity and active High families checked
before timing. This is one reproducible bounded baseline, not a citywide worst
case, an optimization improvement, a temporal flicker pass or GPU timing.
Formal comparison admission and additional traffic-heavy views are pending.

Two earlier unpinned-car traffic observations measured58.0/65.8 average and
10.1/22.1 for1% lows. Their view/car drift prevents matched A/B admission; they
are retained as stress observations rather than discarded or called a gain.

A later30-second observation at the same18:00 fixed view measured46.2108
average and30.0193 for1% low (`20261210T100100904112Z`,1384 valid intervals).
Pose/view/projection deltas remained0, with301 foreground observations. Traffic
had become more congested; before-image reviewed, after-image review pending.
This variability cannot be called an optimization result or matched A/B.
A separate repeat produced no CSV despite PresentMon exiting0 and is excluded.
