# Native lamp cache continuity and performance investigation

Development444, 2026-12-15. Release status: unqualified. Production2.1.0 and
the accepted Steam installation are unchanged. Work targets the isolated
compatibility/ff-e9475a7 branch. FusionFix revision e9475a748b5d4c74de4e4a0e8858282ba648653f
is an official development artifact, not a stable-release qualification.

The author's new report describes a slow fill/reset/fade cycle at the lamp
behind Niko and a white source across the street. General flicker remains
Unresolved. The previous bounded438 pavement pulse fix remains included;
it did not establish that every lighting path was fixed.

## Actual correction444

A draw trace and matching frame sequence showed a native lamp with constant
photometry and an unchanged static cache owner/index while its cache fade
repeatedly followed live-slot release. The existing continuity adapter admitted
only private model-light IDs. Native engine-issued lamps therefore retained the
shared upstream live/cache fade cycle even with their scenery map resident.

The adapter now admits native static-map sources through the existing fresh
native owner resolver. It publishes the pool generation, owner identity and
model proof with the frame/atlas/cache certificate; the render thread freshly
checks that proof before and after a draw-local fade upload. Stale identities,
recycled owners, camera cuts, contested caches, genuine eviction, invalid
geometry, frame/epoch changes and failed reads retain ordinary refusal/native
behavior. The private light registry is not used to authenticate native IDs.
The native owner resolver was shared with the existing ranking adapter rather
than duplicated. FusionFix still owns maps, allocation, release state and native
rendering. High, both supplemental fallback systems, additional light families
and DLAA integration remain enabled.

Build: existing x86 MSVC CMake build. All13 focused checks passed, including
actual extracted cache/fade runtime fixtures, render-thread native generation
change, stale native owner refusal, original ranking tests and exact upstream
binary contracts. A new admission starts its ordinary arrival envelope; a test
that expected a previously-visible fade without setting that initial state was
corrected. Two compilation attempts exposed extracted test fixtures missing the
shared owner/trace declarations; those fixture dependencies are now explicit.

ASI SHA256:472c5795fcf66f719bab58817c3cb03c540f9400bd5c45f7590ded0cec96f14c.
PDB SHA256:f62ecf46d25b6e635988542c851b9084afa78b427c7df81535332aa2cc14d6ce.
Receiver SHA256:b2a3b1cc883e3c9f38f0a800fa7731adecdedf96196f1774200c8e33a3ed74da.
FusionFix ASI SHA256:08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c.

Initial visually forced23:00 clear capture (underlying native clock not verified; see446 limitation): before700 sampled frames/49.96seconds,
after703/49.93seconds. The native lamp near(-216.30,226.63,21.05) retained its
cache for every sampled frame. Its fade exceeded.5 in224 samples before and27
after; fade<=.01 occurred288 before and666 after. Upward crossings of.05 fell
from30 to10. This measures published fade behavior, not a universal visual pass.
The trace samples several game frames per captured image and stochastic traffic
differs. Residual cycles, source-specific visible shadows and contention still
need correlation; the improvement is not marked Fixed.

## Performance observations441/442 - not qualified

Same player/rendered camera,2560x1440,uncapped,normal High,traffic100,21:00 clear,
native DLAA4. Three quiet60second PresentMon captures, without visual recording:

| Configuration | Average FPS | 1% low FPS | Mean msGPUActive |
| --- | ---: | ---: | ---: |
| Combined440, complete418 receiver | 58.42 | 30.35 | 13.55 |
| FusionFix-only control | 101.70 | 45.75 | 7.44 |
| Combined442, inactive-work shader guards | 58.82 | 31.16 | 12.84 |

Subsequent446 clock diagnosis invalidates these as a qualified paired night-time comparison. The underlying native clock was not held or independently verified; GET_TIME_OF_DAY after a visual force was insufficient. See modern445-cache-rank-and-clock.md. These remain timing observations only. The native control's owned test-car
initial position differed slightly; camera/player/settings matched, but traffic
was not deterministic. Do not treat the whole difference as a component-level
causal measurement. GPU-active elapsed time is PresentMon's field, not an
exclusive GPU profile. Shader442 barely changed average FPS; performance is
not fixed. Diagnostic443 CPU timing found roughly1.6ms/frame in proxy lookup,
.35ms vehicle lookup and3ms inclusive cached-dynamic rendering in this scene.
Nested/inclusive phases cannot be added, and instrumentation changes overhead.

## Supplemental receiver442

The complete418 receiver is used, with uniform guards that skip inactive car,
pedestrian and prop work. It retains all11 paired programs and active predicates.
PairActiveFallback442.py reproduces it from the exact418 baseline;
TestActiveFallback442.py ran440 old/new assembled cases. Full receiver checks
passed1056 neutral and1056 active cases plus car-only/proxy-only paths. All11
programs were admitted on a hidden DXVK device; highest indexed instruction
budget597. These checks do not prove runtime pixels or performance. The433
pedestrian-contact receiver is not deployed in this experiment.

Opt-in443 profiling separates capture/lookup/modern-manager inclusive time.
Opt-in draw stages444/445 record actual source positions, flags, cache indices,
RGB and intensity. Partial asynchronous source-bank reads are not evidence that
a light disappeared; high-mounted unselected sources remain observable at draw.
All diagnostic recording remains lease/Logging controlled and off by default.

## Remaining acceptance

Native lamp fading: Improved at the published-fade level; visual qualification
and residual contention analysis pending. White-source cycle: Unresolved.
General flicker/delayed fade: Unresolved. Performance: Unresolved.
Highway, tunnel, interiors and Bahama Mamas are not requalified by these captures.
No legacy compatibility or universal stability claim follows from this work.
No public release or production/main update is authorized by this checkpoint.
