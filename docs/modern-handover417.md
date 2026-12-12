# Completing native shadow handovers

Development417 removes the private cache-retention multiplier from the native
priority return. FusionFix uses that one rank for live and static-cache decisions;
there is no independent cache-only result at this boundary. An added multiplier
could keep a fully faded live slot ahead of the waiting light it was releasing to.
This was a regression in the413-416 experiment, not evidence of an upstream bug.

In416, one additional model light had value3.557 while a better light waited at
.853. Its protected cache rank became.3557, holding the live slot after fade1.
It was fully faded in131/164 samples; the longest continuous stall was78 samples.
417 returns the upstream priority bit-for-bit after exactly one original call.
It preserves the authenticated additional-source input weighting and the separate
freshly validated static-cache fade envelope. Neither map counts nor the native
allocator, fade-state container, lights, shaders or AA programs are replaced.

| Same close-signal view,23:00 clear |416|417|
|---|---:|---:|
|Sampled updates|164|165|
|Fully faded live-slot samples,seven slots per update|133/1148|7/1155|
|Longest continuously fully faded slot,consecutive samples|78|1|
|Fully faded additional-model slot samples|132|4|
|Signal input/live/cache present|164/164|165/165|
|Signal live fade|0|0|

Actual player position, view matrix and camera position matched before restart,
after restore and after capture. Native temporal projection jitter differs as
expected. Contact sheets were visually reviewed. The signal's car/ground shadow
remains visible. Sampling is about14Hz, not every game frame; moving traffic,
flashing sources and billboard animation differ. Counts do not establish a
citywide visual pass or deterministic pixel improvement.

Native DLAA again completed30/30 sampled evaluations at2560x1440.233 current
offline checks passed, including an actual-dispatch fixture for the recorded
release rank, once-only native call, gating and additional source inputs. Three
unchanged fresh-directory checks and the unchanged GPU shader-math check remain
retained evidence (237 distinct checks). No new performance measurement is claimed.

The general fade-once request remains unresolved. Live-slot handovers still occur,
and static-cache entries can still be evicted/recreated under contention. A second
read-only policy trace confirms occasional resident-source admission gaps and
actual cache churn; these require further diagnosis. Seven live maps and16 caches
remain distinct resources. No claim that all added lights can shadow simultaneously.

ASI SHA256:cb0e6588f858da15fb2020d97b590f3892e4e168ad311b475701986f798cf12d.
Production2.1.0 and earlier candidate archives remain the rollback. This targets
the pinned modern Actions revision, not every stable/legacy FusionFix release.
Preserve FusionFix GPL-3.0 attribution and the existing fallback credits.

![417 close-signal night sequence](media/traffic417-exact.jpg)
