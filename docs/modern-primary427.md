# Primary nearby lightbar compatibility correction

The modern adapter applied the occupied-car preference but omitted the existing
nearby police policy's rank0 primary preference when Niko was on foot. The
primary emitter was present in the native source bank yet had no live shadow
slot in92/92 coherent samples. Its pre-retention priority was about0.754 while
several selected scenery lights had higher values. A source being eligible or
numerically closer was insufficient to establish native map selection.

427 classifies the fresh rank0 owner as PrimaryEmergency and passes the native
protected-priority input already used for an occupied siren. Only the existing
single primary receives that input. The secondary retains distance weighting;
unpromoted, stale, disabled, recycled or invalid owners are refused. Native
priority is still called exactly once, and its return is preserved. There are
no new slots, resource writes, pool scans or shader changes. Both geometry
fallbacks and the full418 receiver remain. Legacy routing is unchanged.

The actual extracted source classifier has a new regression fixture covering
primary/secondary/occupied selection and invalid identity, model, age, thread,
bank, flags, siren and lock cases. Restoring the old classifier in the negative
control returns7 at the primary assertion. The corrected build passes all236
current offline checks, including8 focused checks. The four previously excluded
checks are listed in [results](modern427-results.json); they were not newly run.

After rebuilding, deploying and restarting the isolated game, the saved Niko
pose, actual eye and view were restored with maximum delta0. At clear23:00,
the primary had a live map in97/97 coherent samples, priority0 and native fade0.
Three sampled pedestrian crossings recorded236/239/234 images; the last route
was5m closer to the lightbar and is a separate diagnostic configuration. Actor
creation, native movement, reset, arrival and explicit removal were verified.
Actual full frames and consecutive crops were inspected. They show the native
lighting changes, but do not establish a quantified general foreground-flicker
fix or attribute every visible silhouette to one light. That issue remains
**Unresolved**. The allocation omission is **Fixed and verified** in this bounded
scene. Broader lightbar visual/temporal coverage remains **Not yet tested**.

Native DLAA returned30/30 successful sampled evaluations at2560x1440 input and
output. Two quiet60-second observations used21:00 clear, traffic100, uncapped
1440p, normal High and Logging0, with actual player/view held. Siren off measured
54.9722 average application presents/s and32.6149 FPS1%low; siren on58.9530 and
34.2681. Both had599 foreground samples, no capture/build during timing, and
both endpoint images were inspected. Traffic is stochastic: these are not
displayed FPS, GPU execution timings, a causal speedup or a citywide minimum.

The optional [pedestrian replay helper](foreground-actor424.md) is development
infrastructure and is excluded from the install ZIP. Production2.1.0 and prior
candidate archives remain rollback options. No main merge, tag, public release
or Nexus upload is part of this checkpoint.
