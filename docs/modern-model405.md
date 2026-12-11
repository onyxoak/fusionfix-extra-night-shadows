# Modern FusionFix model-light handoff — candidate405

Development build, not a qualified release. Target: CE1.2.0.59, official
FusionFix revision e9475a748b5d4c74de4e4a0e8858282ba648653f and DXVK3.1.1.
The accepted2.1.0 release and production branch remain unchanged.

FusionFix's ProcessOne2dEffectLight wrapper forwards thirteen arguments but
changes the inner call frame and saved ESI. Liberty's Shadows previously treated
that changed frame as an unrelated submission. The new bridge authenticates the
complete discovered callback, original outer return, original unrelocated inner
CALL, frame, invocation nonce and all thirteen forwarded argument words. Resolve
and submission normalize only copied evidence; native arguments remain untouched.
Owner generation, descriptor, model, pool and lifetime checks remain authoritative.

Native CE81E615..81E628 then changes its own source argument to zero for an
unshadowed packet. Submission now accepts exactly the emitted packet key dictated
by the final native shadow flags. The outer thirteen words must remain unchanged;
the other twelve inner words remain exact. Arbitrary key changes, argument changes,
foreign frames/returns and stale owner evidence are refused. The legacy callbacks
remain null. No old FusionFix allocator is installed into the modern manager.

The first405 run reached actual night gameplay with TAA3 and the main mod active.
Read-only exact-image/PDB snapshots confirmed both vehicle features active,
native projection active, zero observer/bridge association rejections, and2,910
persistent native projection identities in the observed Star Junction scene.
Native projection promotion/admission and model-deferred completion counters were
nonzero. The older ModelLightShadow20 promotion counter stayed zero because the
primary constructor adapter succeeded; that counter alone is not an activation test.
These counters do not prove visible shadows for every light or simultaneous coverage.

227 distinct offline checks passed across the full404 run and three reruns in
fresh directories. The initial three failures were existing test-file residue.
Seven focused model/constructor/optional-hook checks passed after the405 correction.
Both legitimate classified/unclassified source transitions and invalid transitions
are covered by the production bridge fixture.

Observed60-second405 Star Junction traffic stress:69.51FPS average,39.31FPS1%low,
14.39ms mean,22.02ms p99,4169 accepted presents.1440p,uncapped,TAA3,23:00,
clear weather1,High,traffic100 preserved. Actual view/projection/player pose
deltas zero; verbose diagnostics disabled. A fatal exception monitor remained
attached. Traffic is stochastic. This is one heavy scene, not a universal worst
case or a matched improvement over2.1.0. Raw data and timestamped visual sequences
are retained in the project evidence workspace. See the adjacent result JSON.

Dark highway, Star Junction and the recovered Schottler hospital view have been
visited and captures collected. Temporal sequences use measured capture times;
they sample about15frames/sec and are not gameplay FPS measurements. A tested
window-capture method returned black video and was rejected, despite decoding.

Still pending: final visual qualification, moving tunnel tests, highway cutoff
comparison, Bahama Mamas animated stage/halo tests, multiple interiors/transitions,
legacy runtime comparisons, matched performance comparison and packaging. Optional
pole depth/scenery fade compatibility refusals remain under investigation.
Native DLAA requires separately available components absent from the installed
upstream archive; TAA is the currently tested mode. No DLAA claim is made.
