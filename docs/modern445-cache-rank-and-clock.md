# Separate cache priority and correct the test clock

Development445 with temporary test helper446; unqualified,2026-12-15.

Actual upstream e9475a7 code uses ShadowPriorityDistance's one return value for
cache selection and live-list insertion. Its retained-live multiplier is.001;
the cache-only multiplier is.1. Changing live membership therefore also changes
static cache retention. The extended-light scene's trace recorded repeated cache
index moves and loss/reacquisition of important nearby lights.

The new adapter normalizes only the exact retained-live multiplier for freshly
owned static+dynamic cached model/native scenery sources to the existing.1
cache multiplier. A thread-local same-call certificate restores the original
live multiplier at the already-authenticated live insertion site. Actual packet,
frame, pointer, key, value and returned float bits must match; all existing pool,
cache, resource and owner validation remains mandatory. Completed releases,
camera cuts, uncached/unknown sources, zero/nonfinite values and ordinary vehicle
headlights retain the upstream return. The certificate resets before each
priority callback; no owner or memory-read permission is reused across frames.
There is no new hook address, allocation, shadow pass or per-frame heap work.
The existing444 native cache-continuity correction remains included.

The13 focused checks passed. Production runtime bodies are exercised, including
restoring the live multiplier, changed packet/frame rejection, certificate
reset and stale owner refusal. These do not establish rendered flicker behavior.

ASI SHA256:37f12c33e7a8b00b5ebd8ea7bf0dcd3474503d9129408d3a87817065f4746b60.
PDB SHA256:95629028967e20409271fd72abfdf54ad93dca219f64abe75549ab322b7a435e.
Receiver SHA256:b2a3b1cc883e3c9f38f0a800fa7731adecdedf96196f1774200c8e33a3ed74da.
Pinned FusionFix remains the same official e9475a7 development artifact. The
production version and accepted game installation remain unchanged.

## Test-clock correction446

The old helper called RELEASE_TIME_OF_DAY, SET_TIME_OF_DAY, FORCE_TIME_OF_DAY
and verified GET_TIME_OF_DAY. That verification could report23:00 while the
underlying CClock kept advancing. A unique live-verified instance of upstream's
official CClock discovery pattern independently read10:58:08 while the helper
still reported23:00. Actual light sources dimmed and disappeared during that
long session, producing a misleading FPS increase from roughly55 to95.

The temporary helper now releases the visual override and holds SET_TIME_OF_DAY
through its existing one-second control polling. Physics, traffic, camera and
global time scale are not frozen. Restore stops the hold and restores the saved
time through the existing native call. No engine memory write/clock patch is
used. The new isolated game independently read CClock23:00:12 after startup.
The reader resolves clock addresses from a unique matching live instruction
sequence and reads them without writes; it does not trust the helper's output.

Helper SHA256:2aa5696021d80e4fe3093709f95a8457aecaeaaada39fc0fd9791fe91a414635.
It is a temporary local test tool and is not part of the install package.

Earlier reported441/442 timing captures are real PresentMon observations but
their underlying native clocks were not held/independently verified. They are
not a qualified matched night-time comparison and cannot establish a causal
performance gain or exact overhead. The444 fade counts likewise remain bounded
observations with that test-control limitation. Both builds must be compared
again using the corrected helper and independently checked native clock.

## Runtime work

445 was launched and the original on-foot Star Junction pose/rendered camera
was restored with23:00 clear weather,High,both fallbacks,traffic100 and1440p.
A120second image/slot/cache/priority trace is being collected. Qualification is
pending comparison with444 using the same corrected helper; do not infer a
visual pass from published fades. General flicker and performance remain open.
Highway/tunnel/interior/Bahama Mamas regression qualification is unchanged.

The earlier444 session separately completed30/30 temporal-AA evaluation samples
with matching2560x1440 input/output. That establishes that evaluation path, not
universal temporal image quality or third-party DLSS-IV coexistence.
