# Rendering ownership and preservation requirements

420 supplements only a validated private retained-cache draw's fade, using an
explicit synchronized scene-to-render certificate. Native priority results,
internal release progress, selection and resource management remain upstream.
This is a bounded experiment; foreground/NPC flicker remains unresolved.

For the modern FusionFix integration, each operation has one effective owner.
Delegating map management does not delegate away light eligibility or geometry
coverage. No existing caster, light family or required fallback may be removed
merely because upstream has a similarly named option.

| Operation | Intended owner | Integration requirement |
| --- | --- | --- |
| Native atlas/resources, allocation, eviction and live-overlay fades | FusionFix | Submit validated additional sources to its manager; do not install the legacy allocator/comparator/cache hooks alongside it. |
| Additional model-light static-cache continuity | Liberty's Shadows policy through the native manager | Preserve a freshly validated, uncontested resident cache through live-slot changes. Ordinary native lights, real cache contention and cut recovery stay upstream. No additional allocator or map is installed. |
| Ordinary native headlight/streetlight pass | FusionFix | Preserve its projection, filtering, render states and source lifetimes. Avoid a duplicate illuminating or shadow submission. |
| Native TAA/DLAA and motion-vector programs | FusionFix | Preserve upstream programs/bindings and let its supported backend resolve AA. |
| Additional eligible model/fixture, traffic, emergency and tail sources | Liberty's Shadows | Preserve identity, animation, eligibility and intentional colour/attenuation. Route them through the native manager where it can represent them. |
| Additional dual-headlight and self-shadow behaviour | Liberty's Shadows extension of native path | Keep established visible behaviour, with one submission and one effective shadow application per covered receiver. |
| Source reach and stability policy | Liberty's Shadows, integrated with FusionFix | Use validated source policy and scheduling inputs; no competing second owner for a native slot/cache entry. |
| Wall, building, foliage, fence, prop, vehicle and character caster coverage | Shared contract, one renderer per coverage domain | FusionFix renders domains it demonstrably covers; retain the necessary LS caster path for the remaining domains. |
| Supplemental fallbacks | Liberty's Shadows where required | Keep both established fallback systems until matched testing proves a specific overlapping domain can be handed off without lost coverage. Never stack two corrections on the same covered domain. |

The current modern manager bridge calls the upstream update and retains its
selection/eviction callbacks. Material overlays preserve ordinary upstream shader
programs and append private techniques. The paired receiver retains the native
result before supplemental fallback work. These implementation facts do not
prove that every domain is free of overlap or missing work.

Current playtesting reports missing police-lightbar shadows, missing or delayed
traffic/neon shadows, rapid fade cycling and some plaza geometry artifacts.
These remain incompletely qualified.416 improves a bounded retained-cache case;
close signal coverage and a low-speed occupied-police sequence were checked.
See [the current cache report](modern-cache416.md). Other interior scenes were reported improved
by the user. A bounded performance gain cannot count as acceptance if required
shadows disappeared or coverage decreased.

For each handoff, compare the same additional source and receiver geometry with
the previous public version. Record submission identity, native eligibility,
slot/cache ownership, projection/fade, caster classes and actual temporal images.
A path may be retired only after that comparison shows equivalent or better
coverage, stability and artistic appearance. Keep the rollback and attribution.


417 follow-up: the413-416 private priority-retention override also affected live
selection and could stall fully faded slots. It has been removed; native priority
returns are unchanged. Static-cache fade continuity remains separate. See
[the handover report](modern-handover417.md). General fading is not fixed.


418 restores both supplemental families across11 native light programs instead
of only the shadowed-textured program. It preserves the native pass before the
accepted supplemental suffix and corrects its position-reconstruction input.
See [receiver coverage and qualification](modern-fallback418.md). General fade,
full caster parity and performance acceptance are still open.
