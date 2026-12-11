# Extra Night Shadows Fix and Better Headlights — by OnyxOak

## Credit and link-back request

**If you use, adapt or redistribute code from Liberty’s Shadows, please credit OnyxOak as the original creator of Liberty’s Shadows and link to the [original mod on Nexus](https://www.nexusmods.com/gta4/mods/1459).**

Please distinguish your own additions from the original work, and do not present Liberty’s Shadows as something you created entirely yourself. Retain the applicable FusionFix, FusionShaders and third-party attribution and license notices as well.

Suggested credit:

> Includes work from Liberty’s Shadows by OnyxOak. Original mod: https://www.nexusmods.com/gta4/mods/1459

This credit and link-back request adds no restriction to the GPL or other applicable licenses. Existing license obligations, including preservation of required notices and access to corresponding source, remain unchanged.

**OnyxOak created and maintains this unofficial GTA IV shadow modification:** project concept and design direction, integration decisions, visual testing, refinement, and releases. Development used OpenAI Codex coding assistance.

**FusionFix is the upstream project, by ThirteenAG and its contributors.** Their original work, copyright notices, GPL-3.0 license and dependency credits remain applicable. This modification is not an official FusionFix release or an endorsement by its contributors.

## Identify this modification accurately

Suggested credit: **“Extra Night Shadows Fix and Better Headlights by OnyxOak, an unofficial modification of FusionFix by ThirteenAG and contributors.”**

Official downloads, current requirements and support:
https://www.nexusmods.com/gta4/mods/1459

Project history and source releases:
https://github.com/onyxoak/fusionfix-extra-night-shadows

Modification notices added 2026-09-27. Attribution packaging revision A1 retains the CE 1.5 / legacy 1.1 lighting behavior. Mod versions are separate from the upstream FusionFix version.

## For articles and download mirrors

Please identify OnyxOak as the author of this modification near its first mention, and distinguish mod authorship from upstream and photograph credits. Link to the official page so readers receive the current version and edition-specific instructions. Screenshots featuring other graphics or vehicle mods do not imply those mods are included here.

Linking to the official download instead of maintaining a mirror is a request, not an additional license restriction. Redistribution remains governed by GPL-3.0 and applicable dependency licenses, including their notice and corresponding-source requirements. This document does not claim ownership of upstream work or add a restriction to its license.

Standalone adaptation, 2026-10-01: separate guarded CE adapter for official FusionFix 5.0.1, 5.1.0 and 5.1.1. This CE 1.7 proposal preserves CE44 shadow behavior; Legacy is unchanged. The historical packaging-version note above describes prior releases.


CE 1.8 release, 2026-10-04: Liberty's Shadows - Extra Night Shadows Fix and Enhancements. OnyxOak's accepted standalone V10 implementation adds supported traffic/emergency-light enhancements. Historical version notes and original code notices above are retained. No experimental menu code is included; Legacy is unchanged.


## Current release notice — Liberty's Shadows 2.0, October 12, 2026

The version-specific adaptation and release notes above describe historical
releases. This package is Liberty's Shadows by OnyxOak and includes its guarded
native Graphics menu with Off, Low, Medium and High, plus INI-only Custom
settings. Master and feature-family changes require a game restart.

FusionFix remains the sole required companion mod, including its normal loading
support. This package is tested with Windows, GTA IV Complete Edition 1.2.0.59,
official FusionFix 5.1.1 and Vulkan/DXVK. Historical references to other versions,
standalone adaptations or releases without menu code do not establish this
package's compatibility or remove its FusionFix dependency. The developer
launcher, trainer, ScriptHook and recorder are not player prerequisites.

Original upstream authorship, copyright notices and license terms are preserved.
Matching ASI and shader source/build recipes are provided separately in
`Libertys-Shadows-2.0-source.zip`. This is an unofficial release by OnyxOak,
not an official FusionFix release or endorsement.



## Liberty's Shadows 2.0.5 — vehicle-shadow fallback

Special thanks to **MrBulkinAleksey** for the original vehicle shadow-box fallback implementation in his FusionFix fork. Adapted and integrated into Liberty's Shadows by OnyxOak. See `source/vendor/MrBulkinAleksey/` and `licenses/2.0.5/` for the preserved source and GPL notices. This enhancement is enabled in the Full package and disabled in Fix Only.


## Liberty's Shadows 2.1.0 — pedestrian and prop fallback

Special thanks to **Alexey (MrBulkinAleksey)** for the pedestrian and prop shadow
fallback, alongside his original vehicle fallback. Adapted and integrated by
OnyxOak. See `licenses/Proxy278-attribution.txt` for source revisions and retained
upstream notices. Current corresponding source: `Libertys-Shadows-2.1.0-source.zip`.

## Separate development helper

`tools/runtime` is an opt-in testing tool, separate from the mod ASI and release
installation. It uses original ScriptHook SDK headers by Aru (2009), with their
license and source-mirror revision retained in its vendor folder. The SDK's
non-commercial terms apply there; those headers are not relicensed as original
Liberty's Shadows work and are not linked into the mod ASI.

## Modern ownership adapter development

The instruction shapes in`source/FusionOwnerPatterns396.hpp` derive from
ThirteenAG and FusionFix contributors'GPL-3.0 code at revision
e9475a748b5d4c74de4e4a0e8858282ba648653f,source/nightshadows.ixx.
The separate offline fixture executes those official exclusion/slot-reader
bodies in owned memory. Existing upstream notices and corresponding-source
requirements remain applicable. No original upstream authorship or endorsement
is claimed. The optional audit generator preserves this origin in its output.

`source/FusionAtlasPatterns397.hpp` likewise derives from that revision's
`NightShadows::SetUpAtlasLayout`,by FusionFix contributors underGPL-3.0. The
separate offline atlas fixture executes the official body in owned memory and
does not claim upstream authorship. Existing licenses remain unchanged.

`source/core/ModernMapProjection398.hpp` follows that revision's native map
field semantics in `ChooseSlotProjection` and `SetUpPerspectiveSlot`. Its
fallback integration retains Alexey/MrBulkinAleksey's existing credits. All
existing GPL and third-party notices remain applicable.

`source/FusionManagerPatterns399.hpp` derives from the pinned FusionFix revision's
`CWarpShadowUpdate` and `SkipStillShadows`, by ThirteenAG and contributors under
GPL-3.0. The manager fixture executes the original wrapper in owned memory with
external boundaries stubbed. The separate diagnostic module reuses this project's
SafetyHook/Zydis dependencies and notices; it does not include the ScriptHook SDK.

`source/FusionTemporal400.hpp` and `tools/runtime/TemporalDeviceTrace400.hpp`
derive temporal install/draw instruction shapes and binding semantics from that
pinned revision's `source/temporal.ixx`, by ThirteenAG and contributors under
GPL-3.0. The separate interoperation experiment retains upstream temporal AA.
Its owned-memory fixture uses the installed ScriptHook forwarding instruction
shape for diagnosis, without linking or distributing its runtime DLL. Existing
ScriptHook, DXVK, SafetyHook and Zydis attribution and license files are preserved.

The modern compatibility integration in `ModernBackend402Runtime.inc`,
`ModernManager401Runtime.inc`, `CompatibleRange403Runtime.inc` and
`FusionCopyPattern403.hpp` follows the same pinned upstream revision's
`comvars.ixx`, `nightshadows.ixx` and `limits.ixx`, by ThirteenAG and FusionFix
contributors under GPL-3.0. Generated instruction shapes retain this origin;
they do not establish original authorship of upstream work. The read-only ASI
Settings ABI follows [FusionFixUtils](https://github.com/ThirteenAG/FusionFixUtils).
The paired receiver preserves FusionShaders contributors' native shadow code
and the existing Alexey/MrBulkinAleksey and Liberty's Shadows fallback credits.
All upstream license files and corresponding-source obligations are retained.
