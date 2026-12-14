# Star Junction building-light flicker

Liberty's Shadows could remove the current prop-shadow fallback for a draw when
an optional emitter identity used to rank eligible casters changed between
selection and marker upload. The same cyan shadow footprint flashed both with
an assigned native map and during a longer gap with no map. The pinned native
FusionFix control had steady, brighter pavement at the same view.

The fallback now retries that draw once with a fresh caster selection and no
issuer-based ranking bonus. Before enabling its marker, it still verifies the
current light packet, drawn list, frame, fixture, and selected caster
generations. It leaves FusionFix's native allocator and shadow maps in place
and retains both supplemental fallback systems. This change is independent of
location, light color, and pedestrian contact-light behavior.

## On-foot replay

Matched player and actual camera position and view matrix, 23:00, clear
weather, High lighting, traffic 100, 2560×1440, native FusionFix DLAA. Vehicle
position/orientation matched and its lights were off. Rockstar's
Complete Edition 1.2.0.59 ran on DXVK/Vulkan with the pinned FusionFix Actions
revision e9475a748b5d4c74de4e4a0e8858282ba648653f.

| Run | Rendered samples | Cyan pavement flashes |
| --- | ---: | ---: |
| Diagnostic437 before retry, 49.95 s | 697 | 15 |
| Candidate438 with retry, 49.92 s | 704 | 0 |

Before the retry, all 15 exposed images bracketed the shadowed point-light
technique. Each was within two native frames of a fallback upload refusal.
Of 3,319 recorded draws for that source, 89 stopped after shape selection.
With the retry, the recorder saw 3,235 successful uploads for this source,
186 through the retry. Across all tracked lights, 378 recorded uploads
recovered through the same path. The 438 trace recorder reported one dropped
record across all stages. These draw observations and screenshots are
asynchronously bracketed. The screenshots establish the local visual result.

A second 119.96-second capture with the draw trace lease disabled retained
1,470 visible samples. The strongest full-frame changes included moving
traffic, idle animation and the phone HUD. The native DLAA protocol reported
30 successful evaluations at 2560×1440.

Thirteen focused offline checks passed, including recovery from an expired
ranking witness, refusal if the current packet changes during recovery, and
the existing paired car/prop marker cleanup and baseline equivalence checks.

Verified in the matched on-foot Star Junction scene. The separate
multi-second map-loss and approach/departure fade issues remain open.
This test does not qualify highway projection, tunnel lighting, nightclub
artifacts, physical pole shadows, or other FusionFix revisions.

## Frame-time observation

A separate 60-second PresentMon run with diagnostics off used 21:00 clear
weather, traffic 100, High, uncapped 2560×1440 and native DLAA. Both endpoint
images were reviewed. Actual camera and player remained fixed, with expected
temporal projection jitter and naturally varying traffic and HUD. The captured
59.95 seconds had 58.16 average presents/s, a 30.01 FPS 1% low, 29.34 ms p99 and
a 49.82 ms maximum present interval. This single view does not establish a
performance gain over 2.1.0 or a citywide minimum. The original unprivileged
ETW attempt returned access denied, and the authorized elevation route then
recorded the complete capture.

A second close on-foot camera angle faced the All About Me storefront at the
same 23:00 clear settings. Across 481 samples in 34.98 seconds, the reviewed
high-change windows showed changing signage and moving vehicles/pedestrians,
with the magenta pool still visible. This additional post-fix check had no
matched pre-fix capture at that angle.

All 243 distinct CTest checks passed across the initial run and focused retries.
The initial run passed 239. Three logging/config fixtures passed in fresh
output folders and the proxy numerical check passed with the existing local
worker opt-in. Earlier fixture output was preserved.
