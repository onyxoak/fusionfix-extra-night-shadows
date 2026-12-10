# Modern native shadow ownership adapter

Development only, candidate396 oncompatibility/ff-e9475a7. The modern integration
is incomplete and inactive; this is not a supported release. Keep the existing
legacy integration path and qualify old and modern versions separately.

FusionFix's modern headlight exclusions identify the vehicle by its native
tracking ID. Liberty's Shadows emits individual lamp IDs. Treating those IDs as
vehicle addresses loses native self/occupant exclusions. Its private fixture IDs
also need fresh owner resolution rather than the upstream600-frame address cache.

`ModernOwners396Runtime.inc` chains native setup first, then supplies the fresh
private vehicle and occupants to the native exclusion record. It preserves the
native overlay flag and workers' exclusion predicate. Other native IDs chain
unchanged. Fresh model-light owners use the existing registry, descriptor and
concurrent-retirement validation. Issued IDs stay private after retirement.
The adapter adds no competing allocation loop and does not change native cache
ownership, fades, temporal state or preferences.

`FusionNativeOwners396.hpp` discovers complete native function shapes and checks
their shared array/frame/call/slot-helper bindings. Live code and the game-frame
binding are validated before hook preparation. The enable entry requires the
modern manager/resource transaction, which is not complete or connected yet.
Neither modern submission394 nor ownership396 is installed by the legacy plan.

The x86 fixture runs the official exclusion predicate and slot readers in owned
memory for42cases: seven live slots, frame0/wrap, cache overlays, private vehicle
and occupants, unrelated entities and refusal without record mutation. It also
checks two relocated bases and inconsistent/live-mutated bindings. These are
offline ABI/behavior checks, not gameplay tests or visual acceptance.

The official pin is[e9475a7](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix/blob/e9475a748b5d4c74de4e4a0e8858282ba648653f/source/nightshadows.ixx).
Derived instruction shapes retain FusionFix contributors'GPL-3.0 attribution.
No upstream authorship or endorsement is claimed.

Runtime control findings: the independent modern build starts and renders under
Vulkan without LS loaded. Public AsiSettings protocol1/interface1000 confirms
native headlight and vehicle night shadows. Native TAA is selectable. Requesting
DLAA instead selects SMAA when required FusionFixHub/runtime files are absent;
this control does not prove or disprove the separate combined-install smearing.
The portable `tools/runtime/ReadFusionSettings395.ps1` queries only settings and
authenticates process creation/path, loaded FF identity and named-pipe server PID.

The apparent21:00 night controls showed sunset. They are excluded from night
acceptance and matched performance claims despite native clock readback. Capture
and timecycle controls need correction. No highway,tunnel,interior or nightclub
fix, overall speedup, or modern combined-install stability is verified.
