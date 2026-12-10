# Baseline capture, December10

Accepted2.1.0/candidate389 with official stable FusionFix5.1.2, CE1.2.0.59 and
DXVK/Vulkan. Settings:2560x1440, uncapped, VSync off, High, both fallback families,
stock shadow/night-shadow VeryHigh, view55/detail57, traffic100,18:00/Sunny.
Remaining graphics retained. Native AA off with the existing external DLSS-IV
setup; this is not a native TAA/DLAA qualification run.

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
