# Compatibility boundary and scheduling control450

Scope: preserve the qualified mod's lighting/fallback features while supporting
the pinned modern FusionFix; eliminate visible flicker without new regressions.
No public release has been qualified. Production/main remain unchanged.

450 adds a startup-only diagnostic control, SUPPORT.ModernNativeScheduling450=1.
It leaves the extra light producers, source validation, emergency/signal weighting,
native owner/resource bindings, geometry filters, High and both fallback systems
enabled. It passes allocation and fade decisions to FusionFix by suppressing our
cache-fade publication, draw-local fade override, live-rank adjustment and
cache-rank normalization. No upstream hook/memory validation is bypassed; these
are our own optional interventions. Default0 preserves the prior adapter path.
The control applies only to modern backend routines, preserving legacy behavior.

All13 focused checks passed. The actual runtime fixtures verify that this mode
preserves the upstream priority return, does not publish adapter fades, does not
modify live-list rank, and still invokes the upstream shader callback. Source
producers and fallback selectors are unchanged. Runtime qualification is pending.

ASI SHA256:577d06f278873ae55394806940b91a2dea255ebebb36d7cebae7dfc429ef7de2.
PDB SHA256:edfd9b60abe1903130130d224dde910bece6b15d407c4e60912f6ed6283dbbd9.
Receiver SHA256:b2a3b1cc883e3c9f38f0a800fa7731adecdedf96196f1774200c8e33a3ed74da.
Helper446 and the official pinned FusionFix e9475a7 development binary are
unchanged. This is not a qualification for the stable release or every legacy
version. All licenses and attribution are retained.

## Previous experiments

447's completed-live-release cache-rank extension was not accepted: the bounded
capture still contained fade cycles. It was removed in449. Traffic differed,
and published fades alone do not prove a causal pixel regression.

449 corrected a separate ordering issue in the adapter path. At the first
priority callback, later queued sources have not passed native cache lookup.
Their packet index may be unresolved even when a native cache is resident.
The adapter now finds a candidate in the previous complete priority table and
checks both current native owner tags plus the fresh source/owner proof.
The new runtime fixture covers unresolved queued indices and changed native
owner tags. All13 checks passed, and449 was deployed/captured. It did not
establish a general flicker pass, motivating this ownership control.

Two-minute records:445 had1645 images,447 had1454,449 had1634. The previously
used static forecourt patch had at most1 green-channel median step between
adjacent captures in all three. That verifies only that patch; it does not
qualify the lamppost, white source, whole image or other scenes. Published
slot/cache fades are diagnostic inputs, not final rendered fade or pixel proof.

## Corrected-clock performance observations

Normal High, both fallback systems in the combined build,2560x1440,uncapped,
traffic100,21:00 clear,configured native DLAA4. Quiet60second PresentMon runs.
Actual CClock21:00 was independently read before and after each, with unchanged
player/camera matrices apart from AA projection jitter. Traffic is stochastic.
The owned vehicle was placed through the same controls at the same anchor and
heading in both runs; this differs slightly from the historical exact quaternion.

| Configuration | Average FPS | 1% low FPS | Mean msGPUActive |
| --- | ---: | ---: | ---: |
| Pinned FusionFix, LS lighting/28 shader overlays disabled | 100.97 | 45.09 | 7.57 |
| Combined447, quiet | 59.00 | 30.38 | 12.62 |

The substantial combined cost remains. These do not establish regression
against qualified2.1.0, which still needs a matched measurement; FusionFix-only
has less lighting/shadow work. No performance improvement is claimed for447.
The native control retains the established standalone400 AA/ScriptHook bridge
equivalent to the bridge embedded in the combined ASI. It modifies no lighting.
An initial control omitted that bridge; a startup ScriptHook rendering-wrapper
fault and a later benchmark guard failure were retained. That incomplete
control was rejected. The corrected control reached gameplay and completed.
The bridge sidecar recorded41983 calls,0 refusals/protection errors for that run;
configured AA is not by itself a temporal-image quality qualification.

The underlying-clock/visual-force mismatch described in the445 report was fixed
in the temporary helper446. Earlier441/442 FPS pairs remain unqualified. No
missing illumination or apparent FPS gain during an advancing underlying daytime
clock is counted as a rendering/performance fix.

Remaining: whole-scene flicker, delayed fades and performance investigation are
Unresolved. Native450 ownership control is Not yet tested. Other compatibility,
highway/tunnel/interior/Bahama Mamas regression status is unchanged. Neither a
clean build nor absent errors qualifies a release.
