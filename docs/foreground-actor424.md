# Controlled foreground pedestrian replay

The optional development helper in tools/runtime/Scene394.cpp now creates one
temporary business-model civilian for a bounded walking route. This is separate
from Niko, uses native game tasks and leaves the renderer, saves and trainer
favorites alone. It is excluded from the installation ZIP. Existing Aru SDK
licenses and attribution remain; native call signatures were checked against
[Aru/HazardX's headers](https://github.com/HazardX/gta4_scripthookdotnet/tree/master/ScriptHookDotNet).

After the existing scene helper reaches READY, set the six actor coordinates
from tools/runtime/ActorScene424.json in its opt-in scene INI. Then change Action
to actor-create and require a fresh ACTOR424_CREATED acknowledgment. actor-walk
starts the native task; actor-reset returns this same actor to its initial pose;
actor-inspect records actual position; actor-remove removes only this fixture.
Restore also removes the actor. Do not leave the helper holding gameplay controls.

The first three current-build runs captured227/229/235 sampled images. The
civilian traversed about16.7m and reached its target in about10.3sec. Reset actual
position matched the initial position exactly. Actual movement is logged at10Hz;
native task mode2 is not a guarantee of fixed speed or identical obstacle avoidance.
Consecutive actor-centred crops and native table diagnostics accompany the local
captures. The recorded route exercises cached/live handovers, but source tables,
static images and spawn/arrival success do not establish correct GPU shadow pixels.

Foreground NPC/object flicker remains unresolved. The helper provides a repeatable
reproduction method; it is not itself a rendering correction. Native DLAA,
clear23:00, actual player/camera, renderer and configuration must match across
comparisons.21:00 timing runs remain separate from genuinely dark visual tests.
