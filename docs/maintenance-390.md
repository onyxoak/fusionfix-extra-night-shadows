# Maintenance390 development status

Development resumed December9,2026. This branch is work in progress, with proposed maintenance version2.1.1. The accepted2.1.0/candidate389 remains the rollback. No rendering correction or new release qualification is claimed here.

## Completed

- Recovered the accepted architecture, prior failed experiments and independent source baseline. The extracted2.1.0 source rebuilt;217/217 original regressions passed. Receiver shader SHA256 remained `acb300b0d83c34731101ef882a73520ec0604997612b1b34517fad8b8c1e45f7`. Rebuilt ASI hashes can differ with embedded build/debug paths; the installed accepted ASI remains `9384850c1a4f0b9fed3d9f65a7fa459915ece1a1013ee70b0849e1012f8bfd6c`.
- Queried the official FusionFix latest stable endpoint: v5.1.2. Downloaded official release and source and inspected5.1.1-to5.1.2 changes. Later actions builds remain a separate compatibility target.
- Implemented a read-only support collector, GitHub reporting form and header-refusal diagnostics. These do not change rendering or weaken validation.
- Collector ran against the installed mod stack and read the active log successfully. ZIP contents included the intended settings/logs and disk identities, no saves/bindings; known user/game paths were redacted and collection errors were empty. Windows PowerShell5.1 execution and the double-click launcher still require validation; PowerShell7 direct execution passed.

## Issue status

| Issue | Status | Evidence / remaining work |
| --- | --- | --- |
| Official stable5.1.2 integration | Not yet tested | Historical389 activation exists; installed files match. Fresh gameplay activation remains to be checked. |
| TAA/DLAA on actions builds | Unresolved | [Upstream1676](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix/issues/1676) reports full2.1 smearing on actions5.1.3/Vulkan; Fix Only reportedly unaffected. New upstream material shaders write motion to stencil G/B on COLOR3; old replacement shaders need a paired-contract audit. This is a lead, not a reproduced diagnosis. |
| Submit relay discovery | Unresolved | [Nexus reports](https://www.nexusmods.com/gta4/mods/1459?tab=posts) show unknown relay ownership in some combinations; exact module/code-chain evidence needed. |
| Headlight validation refusal | Unresolved | One reporter says Steam integrity repair resolved their case; others remain open. Added bounded header diagnostics for undersized/malformed images. Existing guards still refuse them. |
| Interior distances and stability | Unresolved | Recover and preserve35ft priority, camera weighting and accepted interior corrections; multiple-interior runtime comparisons pending. |
| Tunnel flicker | Unresolved | Westminster stationary and multi-speed routes, entry/exit, traffic and camera comparisons pending. |
| Highway headlight cutoff | Unresolved | Original375 screenshot inspected and12sec recording recovered; previous rotated point-map and shared-renderer experiments were rejected. Need matching before/after projection/culling evidence. |
| Stage-light flicker | Unresolved | Bahama Mamas evidence recovery and reproduction pending; preserve intentional animation. |
| Floor halos | Unresolved | Stock/FF-only/accepted/current comparisons pending. Treat separately from allocation flicker. |
| Performance baseline | Not yet tested | Requested18:00/clear/max traffic/full stack. Actual menu currently800x600/30FPS cap, view55/detail57/density100; documented prior normal1440p. Resolve settings before admitting a comparison. |
| Regression/stability suite | Not yet tested | Preserve dual lamps, tail/emergency/signal/world lights, both fallbacks, full High and original atmosphere. |

## Compatibility findings

Official stable5.1.2 predates the current upstream temporal-AA and night-shadow rewrites. Current upstream includes perspective spotlight selection and cached-projection fixes, substantially different from the historical ABI. A stable release label and an actions build must not share an untested compatibility claim.

Upstream commit [e6202fd](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix/commit/e6202fdfec5e1f1fbee7639f731fbaf26e4baa74) documents warped cache generation and restricts perspective to uncached dynamic shadows. This agrees with historical constraints on pairing map formats with receivers; importing a projection change without its cache/receiver contracts is unsafe. No such change is included here.

Community reports also describe weapon/radio-wheel interactions, distance-dependent car shadows and caster lighting changes, and requests for legacy support. They inform tests and remain reporter evidence. No public comments were posted. Full Nexus Bugs retrieval was unavailable; review coverage is incomplete.

## Next gates

Complete current diagnostic build/regressions, validate support launcher on Windows PowerShell, establish the requested admitted baseline, then reproduce and correct rendering issues one at a time with correlated temporal/slot/cache evidence. Do not ship the previous replay helper without diagnosing its recorded restoration exit. Compilation, quiet logs and eligible-light flags are not visual acceptance.

## December9 validation update

The diagnostic candidate passed all217 regressions, including new malformed-header checks at two relocation bases. The native collector compiled with the Windows .NET Framework compiler and produced the intended support ZIP without elevation. PowerShell5.1 policy blocked the optional script, so the player launcher uses the executable. Direct executable collection passed; the actual double-click flow still needs checking.

Fresh exact389 loaded ASI/PDB authentication passed. In gameplay, addonActive=1, ModelLightShadow active=1 and backendLimited=0. These establish initialization only; scene/feature visual checks remain pending. The current install was not replaced by the diagnostic candidate. Its inherited binary log label remains2.1.0; use the development manifest and SHA256 to identify this staged artifact.
