# Modern submission and test-control checkpoint

This is unqualified development on compatibility/ff-e9475a7. The normal game
still uses accepted389 and official stable5.1.2. No modern scene/AA pass follows
from the work below.

`FusionNativeSubmission394.hpp` discovers the complete modern player/traffic
callback shapes and checks their shared native submit binding, setting name and
GetRef function, camera components and player reach/intensity constants. It
validates installed-role agreement and live code/constants/native pointer,
including a repeated pointer read. It uses instruction/binding relationships,
not a release-number or file-hash activation allowlist. Audit RVAs on the pin
are player150B10,traffic1509A0,native-binding56D7B0; discovery works at two bases.
Those audit numbers are not a hardcoded runtime profile.

The offline x86 fixture executes the actual official callback forwarding bodies
in owned memory for1440 cases: all16 arguments, opaque keys, settings, shadow
flags, near/far traffic, intensity and radius. It skips only the compiler's TLS
initialization gate inside that fixture, supplies owned setting/native targets
and calls no GetRef initialization or game code. No original binary/live module
is patched. This proves bounded forwarding/scaling, not module initialization.

Prepared `ModernSubmission394Runtime.inc` callbacks chain through upstream first,
then split below it. Child submissions use the native trampoline, preventing a
second upstream scale. Actual production split tests retain modified range,
combined intensity, masks/rooms and both attachments, including packets whose
shadow bit upstream cleared. Legacy eligibility stays unchanged. Role scopes
restore after nesting/exceptions; unowned, disabled or refused packets reach the
native continuation. The legacy hook plan does NOT install these callbacks.

Native manager/layout,16-entry cache and resource validation need integration.
Upstream FindVehicle expects native vehicle-address tracking IDs, while Liberty
issues separate lamp IDs. A validated owner bridge must preserve native self
and occupant exclusions for those IDs. Do not activate this path just because
submission discovery passes, or install competing old allocation hooks.
Both fallback families and the modern shader contracts remain required.

All220 configured offline checks passed, including the official modern fixture,
retired-owner regression and configuration migration checks. The development
ASI now logs candidate394. Highway/tunnel/interior/nightclub, temporal AA,
performance and long-session runtime qualification remain outstanding.

The pin uses an embedded description and `GTAIV.EFLC.FusionFix.cfg`.
`MAIN.GraphicsAPI=1` selects Vulkan; its d3d9.dll is a pass-through placeholder.
Its source says old d3d9.cfg no longer selects the API. Native AA values:
0 Off,3 TAA,4 DLAA. Disable external temporal AA for native-AA controls.
The accepted baseline's actual DLSS-IV log confirms external DLAA (`quality=0`),
native FusionFix AA Off and DXVK3.1.1.

The binary exports `AsiSettings_GetApi` (auditRVA1BAF30). The pinned FusionFixUtils
ASI Settings1.0 C interface exposes version/size,Get/Set,choices/state and change
notifications. Prefer a validated public API reader over private CSettings
memory/old bool callback leases. Runtime integration of that reader is pending.
See the [pinned interface](https://github.com/ThirteenAG/FusionFixUtils/blob/8e9051ce65093d1f48d4cb6d5ce57f5fdbff02db/asi_settings/asi_settings.h).

An independent full copy of the current modded game is staged for FusionFix-only
controls. The official156-file modern overlay and portable helper394 are staged
there. Only that clone's Liberty's Shadows,external DLSS-IV and old test helper
are retained under inactive filenames. The normal install remains unchanged.
The later modern control reached gameplay withoutLS loaded; see
[ownership396 and control limitations](native-owners396.md). Existing cfg is preserved; the new cfg
migrates valid existing cfg values before old INI values, retains volumetric
fog/visual options, and explicitly selects Vulkan/uncapped/native AA Off.
Stock1440p,traffic100,view55/detail57 and uncapped settings were verified in the
actual menu. Native settings readback verifiedTAA3; requestedDLAA4 fell back to
SMAA2 with requiredHub files absent. Sunset invalidates night-scene acceptance.

Rejected/interrupted work remains recorded: a Windows macro collided with a
test variable; an older extraction boundary needed the new function name;
the support catalog initially lacked12 new codes. The first game copy could
not read the live ScriptHook log; a separate final copy excludes only that log.
Initial control staging stopped at an existing cfg, before any game launch.
All copied hashes/inactive files were reconciled and the cfg retained before
resuming. A first INI-only cfg was rejected because the existing cfg held more
of the normal visual settings. None of these failures was called a pass.
