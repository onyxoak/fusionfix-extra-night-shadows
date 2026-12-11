# Modern graphics menu and native DLAA

The modern FusionFix frontend builds its advanced graphics page in a different
screen, with a Display header and named spacer. The older adapter accepted only
the legacy graphics screen IDs and the blank immediately after Anti-aliasing.
Lighting could run while its quality row was absent.

The adapter now validates the selected page's native control sequence and inert
spacer. It replaces that one row without changing the option count or any other
native row. Legacy layouts remain supported. Unknown headers, changed neighbours,
functional rows and lost ownership are refused. The publication fixture verifies
native-row preservation, renewal, changed-layout refusal and partial-write rollback.
The quality row was inspected in the running modern game after deployment.
Its separate native night-setting readout still reports unknown on this backend;
that old getter authenticator has not been loosened or its state forced.

Native DLAA requires the official FusionFixHub host and NVIDIA runtime beside the
game executable. The missing host/runtime was a setup limitation in the earlier
TAA-only test. The official site provides these components; the unavailable
guessed GitHub Hub repository was not an essential blocker.

Tested components: pinned FusionFix e9475a748b5d4c74de4e4a0e8858282ba648653f,
DXVK3.1.1 and NVIDIA DLSS310.9.1. Vendor DLL SHA256:
3975567b8943c53acce397f2b72380092f84f162d00b0d2c7d08a1025c563983.
These third-party binaries are not distributed in Liberty's Shadows.
Obtain them through the [official FusionFix download](https://fusionfix.io/games/gtaiv/).
Licenses and attribution for all retained upstream code/shaders remain in place.

DLAA was selected through the actual game menu. The documented, read-only
FusionFixUtils protocol3 reported DLSS backend, native2560x1440 input/output,
advancing evaluation serials and30/30 successful sampled responses with LS loaded.
The unpaused gameplay and benchmark captures were inspected. This demonstrates
bounded native DLAA operation; it is not an exhaustive temporal-artifact pass.
External DLSS-IV remained disabled only in the isolated modern test installation;
simultaneous providers are not claimed compatible.

The adjacent measurements describe60-second PresentMon application-present
observations. They do not establish an improvement over the public release.
Normal graphics/traffic settings were retained, including traffic100, view55,
detail57 and Very High game shadows/night shadows; the mod preset was High.
Weather was clear at23:00, using1440p uncapped and Vulkan. Verbose diagnostics
were off; a fatal-exception monitor remained attached.

All227 distinct offline checks passed across a fresh226-check run and a fresh
shader-math rerun with the documented local-execution flag. No assertion was
removed. Source/fixture compilation alone does not qualify rendering.

Still unqualified: matched public-release caster geometry, police flashers,
taillight shadows, Sprunk/thumbnail colour views, Westminster tunnel flicker,
original highway cutoff, broad interior distances/transitions, Bahama Mamas
stage/halo behaviour and legacy runtime comparisons. Both fallback consumers,
dual headlights and additional light families remain in the implementation;
these are preservation requirements, not universal visual coverage claims.

The private scene helper adds native traffic-aware driving, a cached follow
camera and bounded fixture-vehicle/colour/siren controls. Moving-camera helper
overhead is excluded from the fixed-view FPS measurements. The newest fixture
controls are compiled but await gameplay validation. This helper is not shipped
with the player mod and does not write saves or trainer favourites.
