# Retained scenery and live-map fade experiment

Development420 targets the pinned official FusionFix Actions revision
e9475a748b5d4c74de4e4a0e8858282ba648653f. It is not a qualified release or a
claim of compatibility with every FusionFix build.

FusionFix uses a shared per-light release envelope for cached and live shadow
allocation. A live map includes its cached scenery; fading a live handover can
therefore fade that retained scenery too. Preserve the upstream allocator,
priority return values, internal release progress and resource ownership.

The adapter chains the exact upstream shader-constant callback once. For an
uncontested private model cache, it substitutes only the draw-local fade with
the independently retained arrival and native distance envelope. It requires
the full418 supplemental receiver. Unrelated lights, genuine cache contention,
camera cuts, stale frames, expired resource epochs, retired owners, unknown
copied-map layouts and inactive fallbacks retain upstream behavior. An older
recognized partial receiver keeps its previous behavior without this adapter.

Initial419 could not apply: this upstream callback runs on the render thread,
while the validated light-owner policy belongs to scene preparation. Its thread
guard correctly refused the calls. Do not remove that guard and read the owner's
mutable registry/table on another thread.420 publishes a fixed-size synchronized
certificate after the native manager update. The render thread reads it using a
nonblocking mailbox and checks the actual copied map, native cache key, frame,
resource epoch and atomic owner lifetime/activity again before uploading c205.
Neither side waits or allocates. Contention leaves the native draw unchanged.

The actual runtime fixture tests once-only dispatch, native-memory preservation,
distance fade, foreign-thread drawing, stale publication, owner retirement,
resource reset, map/bank/projection changes, failed upload and concurrent mailbox
publication. Full affected source/test build completed.234 current offline checks
passed; two fresh-directory-only fixtures were rerun in new directories after
the repeated CTest invocation found their retained output. No old evidence was
removed. Unchanged418 shader numerical/device results remain separate results.

Runtime420 uses native DLAA at2560x1440;30/30 sampled evaluations succeeded.
The saved player position, camera eye and view matrix match the previous replay
with maximum delta0.166 sampled images span11.986sec at clear23:00. Both this
sequence and419's sequence were visually inspected. Traffic and pedestrians
differ between runs; a still/contact sheet cannot prove absence of flicker.
The adapter executed8,763 times by the later snapshot, with0 failed uploads and
0 mailbox contention misses.653 stale certificates were refused. These are CPU
engagement/safety witnesses, not GPU-pixel or universal stability proof.

User reports nearby pedestrian and object shadows flickering as they pass the
foreground. This remains unresolved and requires separate moving-caster/native
map versus fallback correlation. General fade cycling, smooth approach/departure,
traffic/emergency coverage, highway/tunnel/nightclub parity and performance
acceptance remain open. No shadows or environmental lights were disabled.

ASI f041cd17fe29031377b41bbe062e93056ad0b27fd3b6c0b51fa374d1979e3196.
Receiver unchanged0a6c6ad04c9e9f894226dd4cd71eaccac2fdbf856f9e5c9864ce27f15dc588da.
Upstream licenses and attribution remain in the repository and package.

The60-second21:00 clear/traffic100/1440p uncapped/High/Logging0/nativeDLAA
observation measured51.1900 application presents/s average and31.4935 FPS1%low;
p99 frame interval28.1284ms.599 samples retained foreground, maximum gap.102926sec;
actual view/projection/player deltas0. Endpoint screenshots were inspected.
CSV SHA2569cad6cb677704c36a36035dc883aafe44028d6590f249dc7609b872b10d3d07a.
Traffic differs from418's50.2575/30.3992 observation; this does not establish a
causal gain, displayed FPS, GPU time, worst-case floor or public-release parity.
