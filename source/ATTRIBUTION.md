# Extra Night Shadows Fix and Better Headlights — by OnyxOak

## Special thanks: vehicle shadow-box fallback

Special thanks to **MrBulkinAleksey** for the original vehicle shadow-box fallback,
light/car retention, rounded shadow shape and real/box handoff in his FusionFix fork.
Adapted for Liberty's Shadows by OnyxOak with bounded state and native integration.
Original source (GPL-3.0), pinned commit:
https://github.com/MrBulkinAleksey/GTAIV.EFLC.FusionFix/blob/16318f97a79939c53bb0abda1c6aa247dc6078e0/source/vehicleboxshadows.ixx
Shader implementation: `shaders/patches/local_light_vehicle_box_shadows.patch` in the same commit.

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



Special thanks to Alexey (MrBulkinAleksey) for the pedestrian and prop shadow
fallback integrated in Liberty's Shadows 2.1.0, alongside his vehicle fallback.
See Proxy278-attribution.txt and the corresponding source vendor directory.
