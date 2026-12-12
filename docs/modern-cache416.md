# Static-cache continuity under the native manager

Development416 targets official FusionFix e9475a748b5d4c74de4e4a0e8858282ba648653f
on GTA IV CE1.2.0.59/DXVK/Vulkan. Production2.1.0 remains the rollback. This is
not a qualified public release or a claim of compatibility with every build.

The requested behavior is one admission fade, steady shadows while relevant,
and one distance fade on departure, including when looking back at the light.
The general live-slot disappearance/fade problem remains unresolved.

Source tracing distinguishes seven live maps from16 modern static-cache entries.
Moving people and cars still need live overlays; a cached scenery map cannot
replace those. The native fade state is shared between live and cache releases.
A live handover can fade a retained static map and remove its retention too.

414 publishes modern cache eligibility at the freshly authenticated model and
signal producer. The earlier late queued repair allowed the same stationary
source to alternate its static flag.166 replay samples confirmed the corrected
publication flags, but early eligibility alone did not solve fade cycling.
Queued validation still withdraws both added permissions on rejected owners.
Legacy, unknown and relocated projection paths retain their existing behavior.

415 adds independent continuity for valid, uncontested additional model caches.
A temporary submission gap no longer restarts a map's arrival while that actual
native map remains resident. Residency only preserves numeric phase: fresh
owner/descriptor/lifetime checks still authorize every fade write and priority
hint. Actual cache contention and distance departure remain available.416 adds
owner-thread isolation before touching pending continuity state.

FusionFix owns map allocation, eviction, resource management, ordinary native
lights, live-overlay fades, shaders and AA. Liberty's Shadows supplies additional
source eligibility and this private static-cache continuity policy. There is no
second allocator, resource-count patch, extra emission or changed light colour.
Both supplemental caster/fallback systems remain. Complete native priority and
consumer shapes, repeated data bindings, writable bounds, resource epoch and live
code are checked. Native camera cuts and recovery pass through unchanged.

| Bounded415 run | Result | Limit |
| --- | --- | --- |
| Stationary Star Junction,23:00 clear,165 samples/~12s |Eight model keys cached throughout held cache fade0 throughout. Occupied police had no positive-input sample without a live slot; its fade stayed0. |Other model live fades still varied;19 model cache-set changes. |
| Low-speed police drive,162 samples/~12s |About67m longitudinal emitter movement. No positive police input without a slot; fade0. |Target speed6m/s; no constant native-speed claim. Traffic/model allocations still change. |
| Close traffic-signal scene,162 samples/~12s |Signal source, live slot and cache present162/162; live fade0 throughout. Rendered car/ground shadow present. |Siren disabled to isolate the signal; no universal range or pixel-attribution A/B claim. |
| Native DLAA |30/30 successful sampled evaluations,2560×1440 input/output. |External DLSS-IV disabled in the test clone; simultaneous providers unqualified. |

Actual camera and player positions matched the pre-restart scene with zero
measured delta. Contact sheets and full captures were reviewed. These are sampled
sequences, not every game frame or deterministic traffic replays. Animated
billboards, flashing lamps and traffic differ; no direct pixel-error improvement
is claimed. Source admission and slot flags alone do not prove visual coverage.

60-second415 performance at requested21:00 clear/traffic100/1440p uncapped,
High/Logging0/nativeDLAA:60.3913FPS average,33.7262FPS1%low;16.5587ms mean,
25.6469ms p99,44.246ms maximum interval.599 foreground samples passed;
camera/player/projection deltas0. Application present cadence, not displayed FPS
or measured GPU execution.412 observed58.6203/34.0212 under comparable controls;
traffic differs, so no optimization gain or80FPS floor follows. Native21:00 is
warm/bright;23:00 captures are the separate dark visual runs. No matched public
2.1.0 performance comparison or global worst-case bound has been established.

415 runtime ASI382b07cd6ab1e08649bcef0475f636e6ab355cf3301d9337f8ad6f98a91dafe0.
CSV SHA25641152ef302f7414f659d7f204d8da0cc0956e1ecfda1c67880e35e5635f0f51d.
236 distinct offline checks comprise232 current cases, three fresh-directory
cases and the retained unchanged shader-math278 GPU check.416's thread-isolation
fixture also passes; final416 activation/replay is recorded in the build identity.

416 activated with ASI58e807d437edf1aa6646aa02ed6d2203033bd32934698914220db9ae2ceb55dc,
PDB805d422ab294f81538b2b07349ff24fb4a751c3b16fe63da4681e43237420613.
The first replay matched the camera but not the player position (8.83m delta),
so it was rejected as a matching comparison. Restoring the actual recorded
on-foot player pose and heading produced camera/player deltas0 before and after
the replacement164-sample sequence. Signal input, live slot and cache were
present164/164 with live fade0. The rendered car/ground shadow sequence was
reviewed. Native DLAA again evaluated successfully30/30 times. These checks
qualify this bounded replay only; general model live fades still reached1.

Remaining: general live-overlay fade cycling, coverage in dense overlapping
lights, signal/neon approach range, public-release geometry parity, highway
cutoff, Westminster tunnel, Bahama Mamas stage/halo scenes, night-state readout,
matched performance and broader legacy/runtime compatibility. Capacity expansion
requires validating native arrays, render lists, atlas, shaders, copies and
bounds together; no extra live capacity is implemented or advertised here.

See [the rejected413 experiment](cache-continuity413-experiment.md) for its failure
and why residency tracking changed. Preserve FusionFix GPL-3.0 attribution and
all existing fallback credits. Technical findings do not establish malicious
intent by another project's contributors.

## Captured evidence

Stationary cached-source sequence,23:00 clear:

![Stationary cache sequence](media/cache415-stationary.jpg)

Low-speed police sequence,23:00 clear; the flashing bar remains animated:

![Moving police sequence](media/cache415-moving.jpg)

Final416 close-signal replay with recorded player/view restored:

![Close signal sequence](media/traffic416-exact.jpg)

Separate21:00 performance endpoints; the native timecycle is warm and bright.
These are not the dark-night visual comparison:

![Performance endpoints](media/performance415-21.jpg)


417 follow-up: the413-416 private priority-retention override also affected live
selection and could stall fully faded slots. It has been removed; native priority
returns are unchanged. Static-cache fade continuity remains separate. See
[the handover report](modern-handover417.md). General fading is not fixed.
