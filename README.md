# Liberty's Shadows — 2.1.0

Maintenance branch: see [verification status](docs/maintenance-390.md) and [support tools](support/README.md). This is not a qualified new release; accepted 2.1.0 remains the rollback.

Expanded dynamic nighttime shadows for GTA IV, created and maintained by **OnyxOak** with OpenAI Codex development assistance.

- [Nexus downloads, comparisons and support](https://www.nexusmods.com/gta4/mods/1459)
- [Changes since 2.0.6](release-notes/2.1.0.txt) · [Release history](CHANGELOG.md)

## Credit and link-back request

**If you use, adapt or redistribute code from Liberty’s Shadows, please credit OnyxOak as the original creator of Liberty’s Shadows and link to the [original mod on Nexus](https://www.nexusmods.com/gta4/mods/1459).**

Please distinguish your own additions from the original work, and do not present Liberty’s Shadows as something you created entirely yourself. Retain the applicable FusionFix, FusionShaders and third-party attribution and license notices as well.

Suggested credit:

> Includes work from Liberty’s Shadows by OnyxOak. Original mod: https://www.nexusmods.com/gta4/mods/1459

This credit and link-back request adds no restriction to the GPL or other applicable licenses. Existing license obligations, including preservation of required notices and access to corresponding source, remain unchanged.

## Full mod

Liberty's Shadows adds supported streetlight, headlight, taillight, traffic,
emergency and environmental shadow interactions. High includes the full supported
feature set. Low and Medium offer lighter feature presets; individual settings
are available through the INI's Custom preset. Restart after changing settings.

2.1.0 adds pedestrian and supported prop/pole fallback shadows alongside the
vehicle fallback. It improves interior shadow stability and draw distance,
refines detailed/fallback transitions, extends lamp and floodlight fixes, and
reduces repeated CPU/shader work. It also fixes a world-light lifecycle failure
that could leave High reporting "backend limited."

Install the matching ASI, INI and complete shader set together. **Keep both
FusionFix and Liberty's Shadows ASIs.** Requires an ASI loader and a working
FusionFix installation. The established playtested setup is Windows, GTA IV
Complete Edition 1.2.0.59 and Vulkan/DXVK. CE 1.2.0.43 is not verified.
See [installation](INSTALL.txt) and [tuning](TUNING-GUIDE.txt).

Special thanks to **Alexey (MrBulkinAleksey)** for the pedestrian and prop shadow
fallback, alongside his original vehicle fallback. Adapted and integrated into
Liberty's Shadows by OnyxOak. Upstream notices and licenses remain in
`source/vendor/`, `shader-source/`, `shader/` and `licenses/`.

## Fix Only — No Enhancements

The separate **2.0.5 Fix Only** download fixes original night shadows without the
enhanced lighting, preset menu or replacement shaders. Its tested source remains
at [the 2.0.5 revision](https://github.com/onyxoak/fusionfix-extra-night-shadows/tree/574b87942579ed027f20322734335ed507214d84).
See [Fix Only installation](INSTALL-FIX-ONLY.txt). It has not been repackaged as
2.1.0. Use one edition at a time; do not install duplicate Liberty's Shadows ASIs.

## Building

The current corresponding source matches the 2.1.0 source archive, including
dependencies, tests and shader recipes. See [BUILD.md](BUILD.md). Run `Build.cmd`
from an x86 Visual Studio developer prompt. Source files are for developers and
should not be copied into the game. The build generates the ASI and matching
receiver; the player package also supplies the full matching caster shader set.

## Validation and known issues

The qualified code passed **217 regression checks**. An independent extraction of
the packaged source compiled successfully, and its receiver rebuilt identically.
Live checks confirmed all five High features active without the backend-limited
warning. These checks do not establish universal coverage or a measured FPS gain.

- A few lights are still positioned incorrectly.
- Headlight shadows can flicker or cut off in some tunnels and on certain highway
  turns/bridge roads. This remains a work in progress.
- Some scenes remain demanding. OnyxOak reports around 65–70 FPS at night on
  High at 1440p on his setup; results vary with hardware, settings and other mods.

## Licensing and history

This is an unofficial mod. Preserve OnyxOak, FusionFix/FusionShaders,
MrBulkinAleksey and dependency notices. See [attribution](ATTRIBUTION.md) and
[LICENSE](LICENSE). Earlier releases remain in Git history and tags;
`historical/ce-1.6/` preserves the original imported snapshot.
