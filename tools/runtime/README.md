# Temporary scene helper

This separate opt-in test tool uses Aru's ScriptHook SDK. It does not link into
the Liberty's Shadows ASI and is not part of the installation/release package.
SDK copyright/license notices and mirror commit are retained in `vendor`.
The ScriptHook SDK's non-commercial terms apply to this helper and its headers.

From an x86 MSVC developer prompt, run `BuildScene394.cmd`. It builds from this
extracted source tree with the included original SDK headers and export list.
It requires the established compatible ScriptHook runtime in the test game.

Copy the built `LibertyScene394.asi` and an edited example INI into the test
game's `plugins` folder. Rename the INI `LibertyScene394.ini`. Set
`GameExecutable` to that game's exact absolute executable path and `Enabled=1`.
It refuses other executable paths and does nothing without explicit opt-in.
The log is written beside its own module. Keep it out of ordinary distribution.

The helper retains the existing player and original pose/time/weather, creates
one temporary car and camera, and starts at21:00/weather1 (Sunny). It makes no
save, favorite, clone, graphics or renderer-hook changes. Ordinary traffic and
NPC simulation continue. Only its own test car is initially frozen.

Change `Action` to a different value and wait for its log acknowledgment:

| Action | Effect |
| --- | --- |
| `inspect` | Player position, car/camera handles, native clock/weather and speed |
| `conditions` or `night` | Validated Hour/Minute, clear weather; default21:00 |
| `place` | Move the temporary car to configured XYZ/heading and load collision |
| `view` | Fixed scripted view of the car; optional CameraHeading overrides heading |
| `drive` | Native follow camera, unfreeze car, set initial Speed in m/s (0..45) |
| `park` | Stop/freeze car at its current pose and restore scripted view |
| `lights-off` / `lights-on` | All test-car lamps off/on; source-isolation only |
| `freeze` / `unfreeze` | Simulation timescale0/1; excluded from FPS measurements |
| `restore` | Remove owned camera/car, return original player/pose/time/weather |

Driving speed is an initial condition; traffic, slopes and collisions can alter
it. Read actual speed and capture temporal evidence. `place` uses the supplied
elevation and native ground placement: verify elevated roads visually before
driving. Native follow camera is not an exact replay of a historical view.
Inspect the actual rendered camera and compare before/after transforms. Do not
claim a scene pass from acknowledgments or selection telemetry alone.

Before replacing a running helper, record the existing player and actual camera
and pass the project's DirectInput mouse gate. Restore before ending a test;
an abrupt process exit cannot run the helper's restore routine. Preserve the
original game saves/settings and previously qualified installation.

`ReadFusionSettings395.ps1` is a separate portable read-only probe. Supply
GameProcess,Creation (Windows FILETIME),GameExecutable,FusionSha256 and a new
OutputPath. It authenticates loaded FF identity and the named-pipe server before
querying the public settings protocol. It never sets/reloads settings, invokes
actions or writes game memory. A missing pipe on older FF does not mean the
legacy lighting integration is unsupported. Record unavailable AA backends as
unavailable; a request for DLAA can be replaced by SMAA when dependencies are
missing. Inspect the live value instead of inferring activation from the cfg.

`BuildReadAtlas397.cmd` builds the separate x86`ReadNativeAtlas397` inspector
from an x86 MSVC developer shell. Arguments:PID,creationFILETIME,exact game exe,
new report path. It reads validated native atlas/slot metadata with query/read
process access only. It never injects,calls game/graphics APIs or writes game
memory. Reports mark GPU rendering unverified; metadata readiness is not scene
acceptance. Access failure is a limitation,not a successful or empty result.
