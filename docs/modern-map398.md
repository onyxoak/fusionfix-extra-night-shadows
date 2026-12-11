# Modern map geometry and fallback lifetime

The modern native manager can keep a light's key, position, direction and radius
while switching the shadow map between warped and perspective projection. Its
uncached perspective projection also has a separate far plane. The historical
fallback packet comparison does not describe that entire projection.

`core/ModernMapProjection398.hpp` reads the native projection type, cone tangent,
projection far plane, camera matrix and world-to-shadow matrix. It recognizes
the upstream warped and uncached perspective layouts, refuses invalid numeric
or uninitialized matrices, and leaves its output unchanged on refusal. It does
not impose a new range, change attenuation or construct replacement matrices.

The production vehicle fallback now carries this additional geometry alongside
its existing source, frame, pool identity, texture reset and actual map-content
witnesses. A modern geometry mismatch refuses exclusion, preparation, copied
bank admission and consumption, including a change during consumer validation.
Legacy publication keeps its existing contract. Brightness animation can reuse
the same genuine map content when geometry and source context remain compatible.

This does not activate modern support. No production caller publishes the modern
geometry flag yet: the native manager observer, complete installation transaction,
shader binding and resource admission still have to be integrated. Neither
fallback family was removed or disabled. No shader or game installation changed.

`modern-map398-tests` exercises the actual production callbacks and the existing
native-command/content fixture in owned memory. It changes each of 35 projection
words independently at preparation, copy and consumption boundaries, including
changes during validation. It also tests cached/uncached warped maps, unsupported
layouts, invalid matrices, texture reset and preserved brightness animation.
These checks are not GPU rendering or gameplay tests and establish no FPS gain.

Field semantics follow [FusionFix's pinned shadow implementation](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix/blob/e9475a748b5d4c74de4e4a0e8858282ba648653f/source/nightshadows.ixx),
by ThirteenAG and contributors under GPL-3.0. Existing Alexey/MrBulkinAleksey
fallback credits and all upstream notices remain applicable.
