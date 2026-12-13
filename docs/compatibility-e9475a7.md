# Modern FusionFix compatibility investigation

Current431 evidence supersedes the historical checkpoint descriptions below: [live-selection and flicker investigation](modern431-investigation.md). Star Junction cyan/yellow flicker, missing streetlamp illumination and physical pole silhouettes remain unresolved. Runtime resumption is blocked by the DirectInput mouse preflight. The shader audit is offline evidence only.

Current423 evidence is recorded in [the registration report](model-registration423.md).

| Configuration | Current evidence | Distribution boundary |
| --- | --- | --- |
| CE1.2.0.59 + pinned official e9475a7 Actions build + DXVK/Vulkan + native DLAA |Combined423 initializes; native DLAA30/30 and exact23:00 replay checked. Draw adapter executes; foreground/NPC flicker and general fade/coverage qualification remain open. |Separate development playtest, not a qualified release. |
| Accepted2.1.0/candidate389 + preserved official FF5.1.2 stack |Existing qualified production baseline preserved; no matched current benchmark yet. |Keep its accepted package and rollback. |
| Older recognized FusionFix layouts |Legacy routing retained; offline contract/guard tests do not establish fresh runtime parity. |Do not mix modern shader overlays into legacy installs or claim universal compatibility. |
| Native DLAA together with external DLSS-IV |Not qualified; external provider disabled only in the isolated native-AA tests. |One verified provider in the current test stack. |

Development branch: `compatibility/ff-e9475a7`. Production remains accepted
2.1.0/candidate389. This branch is incomplete and must not be installed as a
release. The target below is an Actions build, not a newer official stable release.

## Reproducible upstream pin

- Repository: https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix
- Commit: `e9475a748b5d4c74de4e4a0e8858282ba648653f`
- Tree: `83fa7ddaa95a14b4b4d89778995f347effec8d0c`
- Official successful workflow: https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix/actions/runs/48241317178
- Full package artifact: `16255620324`, SHA-256
  `bc4af4c5fbdf09388f095ee74f448666c358422771f1e30cac115d973d74ae2e`.
- Extracted official ASI SHA-256:
  `08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c`.
- Source archive SHA-256:
  `9cf62243d9a0276331d2a3e16118484beb41b73be910ae1f2626f0f8a9943cfa`.

The forensic nightshadows and temporal source copies match the pinned source
bytes. The cached Git trees response's `sha` identifies its requested commit;
it is not a second, contradictory tree identity. The original stable-release API
snapshot identified v5.1.2; this is not a current latest-release claim. Keep the
two compatibility lanes separate.

## Hook and resource ownership

| Area | Accepted Liberty's Shadows path | Pinned FusionFix path / consequence |
| --- | --- | --- |
| Submission | Authenticates two player and two traffic call sites, then chains their callbacks | Still redirects player/traffic calls, but callback bodies and their dependencies changed. Discover actual installed owner and ABI; never overwrite an unknown relay. |
| Selection | CE selector RVA `5277F0`, distance `527CB8`, comparison `527D7B`, pre-cache `527DFC`, cache result `527E29` | Wraps CWarpShadow::Update; adds screen/radius weighting, visible-light preference, ownership hysteresis, release fading and cut recovery. The old independent priority/eviction policy must not fight it. |
| Cache | Several CE readers and policies assume eight cache entries at the old native storage | Native manager allocates sixteen entries, six-column atlas; eight slot records include cache-generation slot0 and seven live slots1..7. Discover relocated storage/count/layout rather than extending old loops blindly. |
| Projection | Private local-depth, receiver and cache policies form a paired contract | Perspective is only for eligible uncached per-frame spotlight slots; cache-generation and overlays stay warped. Reused tan-half-FOV is reset. Importing the projection alone is invalid. |
| Render submission | Native draw-list/vehicle/flags callback leases and fixture exclusions | New render-list exclusions, vehicle/self-shadow handling, still-shadow skipping and static-geometry admission overlap these responsibilities. Only one manager may own native slot selection. |
| Receiver/shader parameters | Older deferred-light programs with proxy/self-shadow fallback modifications and optional isolated receiver | Modern StartShader/SetMatrix/SetVector integration and PS c205 carry slot fade/projection type. Replacing the receiver with the old program would drop those semantics. |
| Deferred materials | Full older FXC files include added `wd_local_*` techniques | Modern deferred VS/PS write previous transforms and motion to COLOR3. Preserve original modern ordinary techniques and append only compatible private depth techniques. |
| Lifecycle | Existing guarded copier, pool-size and settings callbacks | Most old callback signatures no longer match. Validate new initialization and ownership before enabling any hook. |

`InspectFusion391.cpp` was compiled with x86 MSVC /W4 /WX and run against the
official pinned ASI at bases `10000000` and `73000000`. Both refuse the old
discovery contract with `fusionfix_integration_player_code_not_found`. Only the
dimensions and list callback patterns match; the other required old patterns
do not. This is an offline finding, not an observed startup of this revision.
No safety check was relaxed.

## Shader migration implemented so far

The existing bounded FXC reader found differences in all27 qualified rigid
material files. `AppendPrivate391.py` now starts from each modern upstream file
and appends only `wd_local_draw` and `wd_local_masked_draw`. It checks each private
binding's declaration and refuses duplicate techniques, malformed records and
count overflow. Existing upstream fragments including bindings, parameter bytes
and technique bytes remain identical. Existing upstream temporal outputs and
their program indices therefore survive this offline transformation.

Generated27 experimental materials; installed none. The private depth programs'
projection/resource contract still needs authentication against the modern
runtime. The deferred lighting receiver and fallback integration are unfinished;
this material overlay alone is not a compatibility fix.

`AuditMotion391.py` disassembled the official and installed `gta_default.fxc`:
six modern deferred passes read c240..243 previous transforms; four read PS
c200/c201 motion constants. None of the corresponding six installed passes
read either set. This establishes a missing modern shader contract in the old
package, not a verified cause of every temporal-AA complaint. The additive
material output preserves the exact modern programs containing those reads.

Modern motion contract: COLOR3 R=stencil, GB=current-minus-previous texture
coordinates, A=original stencil alpha; VS c240..246, PS c200..201. See upstream
`shaders/GTAIV.EFLC.FusionShaders-temp/snippets/MotionVectors.md` and
`source/temporal.ixx`. Native shadow fade/projection
uses PS c205. Preserve those contracts and both Liberty's Shadows fallback
families when adapting the receiver. Do not force native TAA and an external
temporal upscaler on simultaneously during comparison.

The pin's buildshaders.bat explicitly builds the checked-in
`GTAIV.EFLC.FusionShaders-temp` tree until the submodule catches up. Its shader
submodule is a8514056851f60b9332d772f37d536be9bc61883; that separate archive was
also downloaded (SHA-256788fa71b6e74fb5cce9c81bf904bbf069ab5ecdf109b8eea8901c40a9e11b7a9).
Do not mistake the submodule alone for the shaders shipped by this Actions build.

## Receiver392 experiment

The modern point-shadow receiver and accepted receiver use the same binding
table. The experiment runs the modern native lighting, projection/fade and
depth output, then the retained reachable vehicle and pedestrian/prop fallback
bodies. The existing equivalent16-tap PCF loop reduces static size without
changing tap order or reduction. No new textures, renderer or shadow-map bank
is introduced. An unreferenced old native-only leaf is omitted; retained fallback
bodies are unchanged. The prototype assembles to560 conservative static slots.

Differential execution of actual disassembled programs passed192 neutral cases
(162 with nonzero native RGB), including software filtering and perspective/fade
settings.96 active fallback cases passed against the unshared modern receiver
plus the same fallback bodies, using the compiled production bank/auxiliary
packer;36 changed RGB. A changed-sample-order mutant was detected. These are
synthetic CPU tests, not hardware comparison-sampler or rendered-pixel proof.

An owned hidden device using the current installed proxy/DXVK chain reports
32768 PS3 slots, accepts the560-slot program, returns identical GetFunction
bytecode, and refuses an invalid-version mutant. The standalone helper made
zero Draw/Present calls and changed no game files. This verifies device bytecode
admission only, on the current chain;560 exceeds the512-slot minimum and cannot
be claimed portable without a device-capability guard and testing.

`AppendReceiver392.py` appended the experimental program/technique to a separate
modern FXC container. All21 upstream vertex records,41 pixel records,19 original
techniques and parameter bytes remain identical. The appended technique is
`lightVolumeShadowTexPointLiberty392`, private pixel42; its game binding still
requires a validated adapter. Bytecode SHA-256
e2b214aa3b8828db524601c944a3173c6c85d8817ba9f8ee6af513fd16663970;
container54f3ac57572e4284368ae0967a4f586223093aef8f39db8fcc2ec62477ea5bbc.
Nothing from this experiment is installed or a supported release candidate.

Rejected intermediate attempts are retained locally: the first donor-tail
boundary assumed unoptimized syntax and safely refused; the next assembly
refused an unreferenced native-only leaf. A first randomized equivalence fixture
produced only black native RGB and was rejected as insufficient. Revised finite,
illuminated fixtures produced nonzero RGB and the results above. No failed test
was relabeled as passing and no runtime safety check was weakened.

## Qualification gates

See [submission394](submission394.md) for the new callback discovery/forwarding
tests, prepared inactive runtime path, public settings API and staged independent
control. These additions do not complete the runtime gates below.

| Gate | Verified status |
| --- | --- |
| Pinned upstream artifact identity/source correspondence | Fixed and verified (offline pin only) |
| Legacy callbacks safe to reuse unchanged | Unresolved; audit rejects them |
| Additive material transformation preserves upstream bytes | Fixed and verified (offline transformation only) |
| Native shadow manager integration and both fallback families | Unresolved |
| Native manager discovery/installed hook owner | Read-only live inspection and owned-memory wrapper tests passed; production observer publication and full integration remain incomplete. See[native-manager399.md](native-manager399.md). |
| Modern native atlas metadata | Live read verified7 live slots,16 cache entries and6144 atlas at1024 tiles; GPU/combined adapter qualification incomplete. See[native-atlas397.md](native-atlas397.md). |
| Modern map geometry and fallback certificates | Implemented in production callbacks with offline stale-map/refusal tests; modern observer publication and combined runtime qualification incomplete. See[modern-map398.md](modern-map398.md). |
| Native TAA/DLAA, DXVK, external DLSS-IV comparison | FF-only Vulkan gameplay and TAA selection observed; combined LS untested. DLAA unavailable with Hub absent; request fell back to SMAA. |
| Highway cutoff, Westminster tunnel, interiors, Bahama Mamas and other halos | Highway location/control captures excluded: sunset, traffic movement and approximate old pose. Other scenes not yet tested. |
| Matched baseline/candidate performance and long sessions | Not yet tested |

Each scene needs matched pose, actual rendered camera, weather/time/graphics,
temporal sequences and per-frame ownership/projection evidence. A build or a
successful initialization does not satisfy these gates. Do not merge into
production or package a supported release until the runtime gates pass.

## Attribution

Ownership adapter396 is described in[native-owners396.md](native-owners396.md).
It is implemented and compiled but remains inactive until the complete modern
manager/resource transaction is validated. The existing legacy installer stays
in place; modern support must not replace older FusionFix compatibility. Current
offline fixtures include5.0.1,5.1.0,5.1.1,5.1.2 and the modern pin. Fixture checks
are separate from runtime support evidence for each version.

FusionFix: ThirteenAG and contributors, GPL-3.0; FusionShaders: Parallellines0451
and contributors, GPL-3.0. Liberty's Shadows' existing MrBulkinAleksey/Alexey
proxy-shadow attribution, SafetyHook and Zydis notices remain intact. New tools
reuse this repository's FXC reader and qualified private shader donor files.
No upstream authorship claim is made and no upstream copyright/license is
removed. Retain original notices and corresponding source for any distributed
derived shader/ASI package. The upstream package is kept separately for tests.


418 runtime: the full11-program supplemental receiver and nativeDLAA were checked
in bounded night scenes. This does not add a version-support claim beyond the
pinned revision. Other legacy/current revisions require their existing separate
packages and runtime qualification. See [418 results](modern-fallback418.md).

427 follow-up: the on-foot primary nearby siren now receives its established
native protected preference. Bounded selection recovered0/92 to97/97 coherent
samples, native DLAA30/30,236 current offline checks. General foreground flicker,
broader lightbar coverage and legacy runtime qualification remain open. See
[primary siren report](modern-primary427.md).
