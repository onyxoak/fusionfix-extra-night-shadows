# Release history

## 2.1.0

- Added pedestrian and supported prop/pole fallback shadows to reduce visible
  pop-in when detailed shadow maps are unavailable. Both fallback systems are
  enabled in High; pedestrian/prop fallback has its own PROXY_SHADOWS setting.
- Improved interior shadow stability, including hospital lighting and transitions
  between rooms in the same interior.
- Improved interior shadow draw distance and priority, addressing cases such as
  the Chinatown gun-dealer shadow appearing only at close range.
- Stabilized fallback selection and transitions between detailed and simplified
  shadows. Added fallback support for more environmental and traffic lights.
- Fixed temporary shadow settings carrying over between light draws and improved
  building-caster checks to preserve relevant shadow geometry.
- Extended fixture self-shadow fixes across additional light paths, preserving
  port, airport and floodlight illumination when approaching the fixtures.
- Added headlight shadow filtering that stays within each shadow map's tile.
- Reduced repeated CPU and fallback shader work while retaining High lighting
  and both fallback systems.
- Improved rendering callback safety, FusionFix integration and menu startup.
- Fixed world-light shadows shutting down when object unloading overlaps light
  processing, which could leave High reporting "backend limited."
- Clarified installation: keep both FusionFix and Liberty's Shadows ASIs, and
  install the complete matching shader set.

KNOWN ISSUES
- A few lights are still positioned incorrectly.
- Headlight shadows can flicker or cut off in some tunnels and on certain highway
  turns/bridge roads. This remains a work in progress.
- Some scenes remain demanding. I currently average around 65-70 FPS at night
  on High at 1440p on my setup; results vary with hardware, settings and other mods.

SPECIAL THANKS
Special thanks to Alexey (MrBulkinAleksey) for the pedestrian and prop shadow
fallback, alongside his original vehicle fallback. Adapted and integrated into
Liberty's Shadows by OnyxOak. Full credits and licenses are included.

## 2.0.6

- Fixed missing headlight shadows from supported street, park and breakable lamps.
- Fixed supported dock, arrival-port, airport and industrial worklights losing
  ground illumination as you approach.
- Fixed supported lamp fixtures blocking their own light and becoming dim when
  their shadows activate, while retaining shadows from other light sources.
- Fixed severe lamp flicker caused by active lights overwriting each other's
  self-shadow records.
- Corrected matching between a fixture's native geometry copies so unused matrix
  values no longer prevent the lighting correction.
- Updated lamp-shadow integration to find the active local-light shader binding.
- Made functional lamp repairs independent of diagnostic logging.
- Added a portable test runner with separate working folders for each check.


## 2.0.5

- Reduced repeated validation, vehicle scans and unnecessary shadow-caster processing; added configurable conservative caster culling.
- Uses discovered hooks and required bindings rather than unfamiliar FusionFix version numbers as a rejection criterion. Includes tested FusionFix 5.1.2 / Volumetric Lights 2.00 integration improvements.
- Added vehicle shadow-box fallback, with special thanks to **MrBulkinAleksey** for the original implementation in his FusionFix fork. Adapted and integrated by OnyxOak.
- Improved layered callback handling and night-state status; fixed the captured invalid-negative-index MMA10 shutdown corruption.
- Added the optional **Fix Only — No Enhancements** configuration using the same core, with the preset menu and enhancements disabled and no replacement shaders required.
- Headlight shadows from lamp poles remain unresolved. Further performance, edge-case flicker and shadow transitions remain under refinement.

See [full changes and test limits](release-notes/2.0.5.txt) and [fix-only changes](release-notes/2.0.5-fix-only.txt). The full changelog's roughly 15% result compares development builds in one controlled scene; it is not a direct 2.0.4 performance result or a universal FPS promise.

## 2.0.4

- Corrected version-specific startup adapters for official FusionFix 5.0.1 and 5.1.0, including the matching VolumetricLights paths.
- Added clearer headlight-conflict diagnostics: the first mismatched instruction and callback-owner details where available.
- Added the camera-weighted indoor shadow-priority bubble, extending up to 35 feet around the player.
- Includes the fully commented configuration INI and tuning guide. High remains the default; routine diagnostic tools are off.
- Retains the performance and scenery-shadow improvements from 2.0.3. No additional measured FPS gain is claimed for 2.0.4.


## 2.0.3

- Added compatibility with official VolumetricLights v2.00.
- Reduced repeated CPU work in shadow processing and light validation.
- Added scenery-shadow transitions near the distance limit and brief retention of available static maps.
- Updated lamp-pole handling using existing shadow maps and corrected two low arcade-light placements.
- Added clearer startup errors and compatibility troubleshooting. High remains the default; routine profiling and recording are off.


## 2.0.2

- Added protection against the native model-reference queue overflow investigated during nighttime crashes.
- Reduced redundant shadow-caster CPU work while retaining the same lighting, range, brightness and geometry coverage.
- Kept High as the default, with routine diagnostic tools off.
- This historical version predates the VolumetricLights compatibility adapter; do not use that combination with 2.0.2.


## 2.0.1

- Improved priority for visible scenery lights; High considers scenery shadows out to 250 feet.
- Reduced unnecessary background processing and disabled routine diagnostics.
- Reduced headlight brightness by 15 percent and raised traffic-light spill by 5 percent. Headlight and taillight reach remained unchanged.
- Physical lamp-pole shadows and brightness changes when leaving a car remained known issues.


## 2.0

- Expanded supported shadow interaction across city lights, people, vehicles and scenery.
- Added dual-headlight and taillight enhancements on High, with traffic and emergency-light shadows from Medium.
- Added Low, Medium and High presets and the matching shader package.
- Expanded lighting coverage while keeping further optimization and visual refinement ongoing.


Older versions: see their original GitHub release notes and historical/ce-1.6/.
