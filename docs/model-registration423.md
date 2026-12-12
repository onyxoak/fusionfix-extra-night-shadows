# Retirement rejection must release its ownership lock

RegisterValidated68 snapshots the model registry's retirement epoch before
revalidating the current native owner and descriptor. Retirement may occur during
those reads. The subsequent current-epoch check must reject that stale packet.

Previously that rejection returned after acquiring the ownership lock, without
releasing it. Later registrations then failed their nonblocking lock acquisition.
423 makes the acquired lock scope-bound. It preserves every owner, descriptor,
ABI, packet and publication check. A contended caller never unlocks another
caller's lock, and an invalid lifetime still cannot publish a light.

The new test executes the actual extracted registration function with the real
registry. It triggers retirement after the lifetime snapshot, checks rejection,
then verifies that the next valid light can register. On the previous code it
fails at the lock-release assertion. With423 it passes, along with stale identity,
collision and contention cases.235 current offline checks and the affected source
build passed. This is a demonstrated code defect and tested correction; it is
not proof that the user's repeating foreground flicker has this cause. A leaked
lock would persist, whereas the reported shadows also recover intermittently.

423 reached gameplay and recorded277 sampled images over19.947sec at clear23:00,
with the saved player and actual camera restored. NativeDLAA succeeded in30/30
sampled evaluations. Model registration continued advancing and the lock was
clear at both bounded reader snapshots. These observations do not reproduce a
live retirement race or prove the intermittent visual symptom fixed.420's
retained-cache draw envelope and both fallback systems remain. Native FusionFix
allocation and rendering ownership are unchanged.

The60-second requested21:00 clear/traffic100/1440p uncapped/High/Logging0/nativeDLAA
observation measured52.6262 application presents/s average and32.0304 FPS1%low,
p99 frame interval27.1775ms.599 foreground samples, max gap.101343sec; actual
player/view delta0, projection jitter.0006348. The separate23:00 sequence and
timing endpoint images were inspected. Traffic differs from420, so these are
observations, not a causal optimization result, displayed FPS or worst-case floor.
The sampled sequence did not reproduce a pedestrian crossing the foreground;
that specific visual issue remains unresolved and needs a controlled actor route.
