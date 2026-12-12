# Additional sources under the modern native manager

Development experiments409–412 target the pinned official FusionFix revision
e9475a748b5d4c74de4e4a0e8858282ba648653f. They are not a qualified release or
a claim of compatibility with every FusionFix build. Production2.1.0 is retained.

The modern native configuration has seven live shadow slots and16 static cache
entries. A cache entry retains static geometry; moving people and vehicles need
live coverage as well. Visible shadow shapes do not measure either resource count.

Read-only temporal capture of a stationary police-car scene found positive
emergency-light emission without a live shadow slot. Additional model and signal
lights also reached the submitted bank while lacking live/cache coverage. Thus
successful promotion does not establish rendered coverage. Normal support mode
disables several older promotion counters, so zero counters in that mode cannot
be interpreted as missing features.

| Experiment | Police input/live samples | Model cache samples | Signal cache samples | Result |
| --- | --- | --- | --- | --- |
|409 stable model identities |171/126 of173 |0/173 |0/173 | Persistence problem reproduced. |
|410 native cache eligibility |170/0 of172 |172/172 |172/172 | Cache integration active; police slot starvation remains. |
|411 nearby-source importance |171/128 of173 |173/173 |173/173 | Police coverage returns intermittently; native fade still cycles. |
|412 occupied emergency protection |170/172 of172 |172/172 |172/172 | Occupied police slot retained; native fade0 throughout this sequence. |

These are sampled12-second sequences, not every game frame, performance numbers
or controlled traffic replays. Camera, fixture pose,23:00 clear weather and1440p
DLAA were held; traffic and the billboard animation differ. Packet sampling
precedes screen capture, with frame-after-capture recorded. A sample that has a
slot can still have native fade1, which means no shadow; fade0 is full shadow.
Sequence review confirmed that411 is not a persistence fix.412's stationary
occupied-police sequence and full frames show the projected car shadow during
the flashing light cycle, with no sampled slot loss or fade restart. This is an
improved and verified bounded case; moving/other emergency vehicles and the
general environmental fade problem remain unresolved.

Implementation:

- **409** routes freshly authenticated model lights through the existing stable model
  identity path immediately. It avoids switching from immutable projection IDs
  only when a projection class fills. Legacy, unknown-source and relocated-fixture
  paths retain their previous routing; no live identity is recycled.
- **410** requests native static-geometry cache eligibility only for private model
  and signal lights after their existing queued validators pass. Rejected
  private packets lose that additional permission. Vehicle/native/unknown
  projection domains and legacy rendering stay outside this operation.
- **411** extends the exact stored signal-packet contract with the additional static
  bit only after modern manager/resource activation. It also supplies a bounded
  near-player importance input for additional signals/emergency sources before
  the original native priority calculation. Both selection and native fade
  bookkeeping therefore see the same calculation, once.
- **412** protects the occupied vehicle's authenticated siren source like the
  occupied vehicle's headlights. Other nearby emergency/signal sources retain a
  smooth distance-dependent importance input. It does not force a map or change
  upstream fade state. The bounded stationary result is recorded above.

FusionFix continues to own native maps, cache allocation/eviction, filtering,
AA, priority hysteresis and fades. No second allocator is installed. Both
established supplemental caster/fallback systems remain. No added photons,
changed light colours or location-specific exceptions are used. Complete native
callback/helper bodies, their relationship and live code are validated before
the modern priority adapter is enabled; unfamiliar layouts refuse activation.

Source discovery patterns and the native contract derive from FusionFix's
GPL-3.0 source, especially nightshadows.ixx. Preserve ATTRIBUTION.md, GPL-3.0 and
all existing credits. Additional eligibility and policy are Liberty's Shadows
changes. This work does not attribute the original symptoms to malicious intent
or establish that FusionFix alone has the same rendering defect.

Acceptance includes one smooth distance/visibility fade on approach, steady
coverage while eligible and relevant, and one fade on departure. Repeated native
slot handover must not repeatedly restart that visual transition. More capacity
is a separate investigation: changing the slot count requires validating the
buffers, native arrays, atlas layout, shaders, copies and iteration bounds together.
There is no tested live-slot expansion in these experiments.

Still required: the native night-state readout, exact regression comparisons
against public2.1.0, geometry/fallback parity, traffic-car shadows, other police
vehicles, Sprunk/neon movement, highway/tunnel/Bahama Mamas tests, matched
performance and broad legacy-runtime qualification. Prior bounded nativeDLAA
evaluation passed at2560×1440; this does not qualify these shadow changes.

412 build: ASI1640d5b13111e5a14279ec950c341d3b2acf16531aef58c7d2d67a40c0ac7de6,
PDBf71fda02d8493e0ee2b6fb1d1b898ea8be6039b7283cfd9b8fe185c128ed28b5.
232 distinct offline checks passed across228 current CTest cases, three current
fresh-directory cases and the retained410 proxy-math278 GPU check. The full
source/test build completed. NativeDLAA again evaluated30/30 samples at1440p.
No matched public-release performance comparison or release qualification follows.

Requested21:00/clear/traffic100 performance observation:60seconds at2560×1440,
uncapped/nativeDLAA4/High/Logging0, fixed police-car camera, live traffic.
58.6203FPS average,34.0212FPS1%low,17.0589ms mean frame interval,25.9421ms p99.
CSV SHA256432549a0bbbe16192b48ed230d93808ca12a7e19ffafac73b2fa5c95980824b8.
599 foreground samples passed; view/player deltas0, temporal projection jitter
0.000309. Captures, builds and tests were idle during timing; fatal monitor was
attached. Before/after images reviewed; an incoming phone overlay was visible
before timing. The native21:00 timecycle is warm/bright, so this is not admitted
as a dark-night visual comparison. No assertion of an80FPS floor, optimization
gain or global worst-case bound follows. Matching public-release tests remain.
