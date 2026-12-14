# Liberty's Shadows 2.1.1 development changelog

Development preview; not a qualified public release.

- Fixed a recurring Star Junction pavement flash caused by the supplemental
  prop-shadow fallback dropping a draw when its ranking witness became stale.
  The fallback reselects current casters once and retains both native maps and
  supplemental shadow systems. Two matched on-foot captures showed zero cyan
  flashes after the fix, including a two-minute run with tracing disabled.
  [On-foot test report](docs/modern438-flicker.md)
- Verified native FusionFix DLAA at 2560×1440. The 60-second close Star
  Junction observation at 21:00, clear weather, traffic 100, High and uncapped
  measured 58.2 FPS average and a 30.0 FPS 1% low. This is one scene.
  Delayed distance fades and remaining location regressions are under review.

- Experimental431 separates cache-only retention from live-list ranking for
  freshly validated model and native building/object lights, while leaving
  native cache ranking and allocation ownership with FusionFix. Sampled
  retention improved in the parked scene; rendered flicker remains unresolved.
- Modern physical-pole repair now prepares, but has no accepted draw scopes;
  no visual pole fix is claimed. Added bounded stationary-vehicle replay and
  a default-off scope diagnostic.239 current offline checks pass. See the
  [current investigation](docs/modern431-investigation.md).

- Restored the primary nearby police lightbar's preference when Niko is on
  foot in the pinned modern integration. It now receives the native protected
  priority already used in the occupied vehicle. Native allocation remains in
  control; the secondary siren retains distance weighting. Runtime selection
  recovered in the bounded test, and236 offline checks pass. General foreground
  flicker remains unresolved. See [test report](docs/modern-primary427.md).

- Added an optional repeatable civilian crossing to the development scene
  helper, with actual movement logs, reset and explicit cleanup. It is excluded
  from the installation package.

- Fixed an ownership-lock release error when a native owner retires during
  model-light registration. Stale light packets remain rejected, and subsequent
  valid registrations can proceed. A test reproduces the old failure and checks
  recovery; the new build also reached gameplay. This does not establish a fix
  for the separately reported intermittent foreground/NPC shadow flicker.

- Added a guarded retained-scenery fade adapter for the pinned modern renderer.
  Scene preparation publishes a synchronized certificate for the rendering
  thread; native allocation and internal handovers remain upstream-owned.
  Runtime execution and native DLAA were checked. Repeated foreground/NPC
  flicker and approach/departure behavior remain under investigation; this is
  not a verified general flicker fix. See [fade experiment](docs/modern-fade420.md).

- Publish modern model/signal cache eligibility at authenticated source
  submission, retaining queued lifetime validation and legacy behavior.
- Preserve a valid, uncontested additional model light's static-cache fade
  through live-slot changes and temporary submission gaps. Bounded night
  testing improved steady cached scenery; general live fade cycling remains.
- Confirmed occupied-police coverage during a low-speed drive and a close
  traffic-signal shadow scene. These bounded checks do not establish citywide
  feature/range parity. See [cache continuity qualification](docs/modern-cache416.md).

- Added a guarded integration for the pinned modern FusionFix renderer, with
  upstream ownership of native shadow allocation, caching and fading.
- Adapted additional model-light submission to FusionFix's wrapper and GTA IV's
  native source classification while retaining memory and hook validation.
- Updated the material/receiver pairing to preserve upstream rendering and
  motion-vector programs alongside Liberty's Shadows' supplemental techniques.
- Corrected the demonstrated temporal-AA startup interaction with ScriptHook.
- Verified bounded native DLAA operation using FusionFix's official host and
  NVIDIA runtime at native1440p. These third-party components are not bundled.
- Restored the Liberty's Shadows quality control in the modern Advanced Graphics
  menu, preserving the other native settings and legacy layout support.
- Retained the dual-headlight, taillight, emergency, traffic-signal and eligible
  environmental-light implementations, plus both established fallback systems.
  Retention in code is not a claim that every feature is currently verified.
- Extended repeatable scene capture, frame timing and private gameplay fixtures.

User playtesting reports improved interiors and substantially smoother gameplay.
Recorded fixed-view60-second results include native DLAA highway110.1FPS average /
56.3FPS1%low. Earlier TAA observations: dense Star Junction69.5/39.3, highway107.9/
55.2 and hospital177.2/98.6. Scenes and traffic differ; these are not matched
performance gains over2.1.0, and missing shadows can reduce rendering work.

Known regressions under investigation: missing police-lightbar shadows,
traffic/neon shadows missing or appearing several seconds late, rapid shadow
fade cycling and inconsistent plaza geometry shadows. The modern native night
setting readout still reports unknown. Highway cutoff, Westminster tunnel,
Bahama Mamas halos/stage lighting and broad legacy compatibility qualification
remain incomplete. Do not replace the previous public release with this preview.

The next release must preserve the public version's extra light families and
caster geometry. FusionFix handles native facilities it can cover correctly;
Liberty's Shadows extends those facilities and retains necessary fallbacks.
# Current source experiments409â€“412

Testing stable identities for additional model lights, native static-cache use
for added environmental/signal shadows, and nearby signal/emergency priorities
that run through FusionFix's own manager. Both supplemental fallback systems
remain. The stationary occupied-police-car test now retains its shadow through
the recorded flash cycle. Other emergency scenes and repeated environmental
fading remain under visual qualification. See
[the test report](docs/modern-source412.md). This is not a release candidate.



Development417: stop a private cache-retention hint from keeping fully faded live
shadow slots ahead of waiting lights. The bounded night replay shows shorter
handover stalls; nearby signal shadows and native DLAA remain active. General
fade cycling, dense coverage and full release qualification are still open.
See docs/modern-handover417.md for evidence and limits.


Development418 restores car/proxy fallback shader coverage across the11 light
programs used by the public version and initializes a missing receiver-position
input in the modern transplant. Native FusionFix lighting, projection, depth,
TAA/DLAA and allocator remain upstream. Bounded night replay and DLAA checks
passed; general fading and performance qualification remain open. The restored
coverage costs work; current busy-view50.3/30.4FPS observation is below the prior
partial receiver's58.7/33.9. See docs/modern-fallback418.md for conditions/limits.
