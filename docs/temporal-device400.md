# Temporal AA: device-wrapper transition

The pinned modern FusionFix control reproduced a loading crash with Liberty's
Shadows absent and our manager observer disabled. A read-only device trace and
a full x86 fatal dump now establish the forwarding mismatch in this case.

Before ScriptHook wraps the device, FusionFix installs its temporal draw hook on
the underlying device's vtable and remembers that table's original draw target.
When ScriptHook supplies a wrapper, FusionFix installs on the wrapper's different
table and replaces its single remembered target with ScriptHook's forwarder.
The earlier table still contains FusionFix's hook. A draw through that earlier
table consequently reaches ScriptHook with the underlying device as `this`.
ScriptHook interprets the underlying device's field at `+4` as a backing pointer
and dereferences an invalid address.

The failing dump confirms all of these witnesses together: both tables contain
FusionFix's temporal hook; its forwarding target is ScriptHook; the faulting
`this` is the wrapper's actual backing device; that object's field at `+4` is
the invalid address reported by the exception. The trace recorded the earlier
table being hooked, the wrapper appearing, and the forwarding target changing.
This explains the captured startup crash. It does not establish the cause of
the separate reported Liberty's Shadows temporal smearing or all startup faults.

| Configuration | Observed result |
| --- | --- |
| Startup TAA, observer disabled, official binary unchanged | Captured loading AV and device-chain mismatch |
| Startup Off, then switch to TAA in gameplay | Reached gameplay; warm chain had only the wrapper table intercepted; normal Quit exited with code 0 |
| Separate guarded interoperation experiment | Fresh startup with TAA selected reached gameplay; one stale table restored, zero recorded refusals/protection errors |

`source/FusionTemporal400.hpp` discovers the complete temporal install and draw
bodies, cross-checks their repeated bindings and validates unchanged live code.
The repair restores the earlier table's original method before upstream changes
its single forwarding target, only when the new wrapper demonstrably retains
that earlier device. The original method must remain in the authenticated
renderer image with matching instruction bytes. Every pointer witness is read
again, and an atomic ownership comparison guards the table write. Unknown
wrappers, foreign table ownership and changing witnesses are refused.

`LibertyTemporalInterop400` is an opt-in, separate experiment, excluded from the
default build and player packages. It authenticates the exact CE executable,
pinned FusionFix, installed ScriptHook and DXVK control modules, their paths and
code before chaining the upstream temporal install function. It changes no
lighting, shadow allocation or shader. It preserves upstream temporal processing
and the installed settings. This is not yet integrated into the main lighting
mod, and its narrow control hashes do not constitute cross-version support.

The `modern-temporal400` fixture executes the official compiled install and draw
bodies in owned memory, stubbing their memory-write helper boundaries. An owned
forwarder with the installed ScriptHook's layout reproduces wrong-object
dispatch without intentionally faulting the test runner. The guarded transition
then sends both raw-device and wrapper draws to the correct underlying object.
The fixture also refuses an unrelated backing object and a conflicting binding.
This is offline evidence, without a game, driver or GPU invocation.

The first instrumented runtime experiment reached gameplay with the same native
TAA setting that crashed in the captured control. Its trace shows the underlying
table restored to the renderer method and only the wrapper table retaining the
FusionFix temporal hook. The saved player pose and actual view were recovered.
The public settings API still returns TAA, and a subsequent live check observed
advancing frames and rendered gameplay. The report recorded one restoration,
103561 install callbacks, zero refusals and zero page-protection errors before
its 15-minute reporting window ended. Those counters are not a current continuous
session monitor. The process later remained alive; that is not a long driving
or scene-regression pass. This is one successful startup and a bounded mechanism
check, not statistical reliability or qualification of the full lighting mod.

`LibertyReadNative400` extends the existing read-only inspector with:

```text
LibertyReadNative400.exe PID CREATION_FILETIME GAME_EXE NEW_OUTPUT.jsonl --device-trace 120
```

The trace authenticates process path, birth, executable and pinned module identity,
discovers the loaded CE binding once, then samples a bounded pointer graph every
10 ms. It records changes and one-second heartbeats. Samples are explicitly
non-atomic; reread roots flag replacement during a sample. Fields are: real
device, its table/draw, field at +4, backing table/draw when readable, FusionFix
forwarding target, reread real device, engine facade/table/draw/field4 and reread
facade. Raw traces and full dumps stay private. A fatal capture monitor and these
diagnostics exclude a run from performance qualification.

Build the explicit CMake targets `LibertyReadNative400` and
`LibertyTemporalInterop400`; the fixture target is `modern-temporal400-tests`.
The experiment requires an adjacent INI:

```ini
[interop]
Enabled=1
GameExecutable=C:\YourIndependentTestInstall\GTAIV.exe
```

Do not enable it in the production installation or add it to a release package
on the strength of this one control. Repeated startup, actual TAA resolve,
motion, reset and AA switching still require runtime checks. The original
highway, tunnel, interior and Bahama Mamas lighting issues remain open.

Instruction shapes and field semantics derive from ThirteenAG and contributors'
[GPL-3.0 temporal module](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix/blob/e9475a748b5d4c74de4e4a0e8858282ba648653f/source/temporal.ixx).
Existing ScriptHook, DXVK, SafetyHook and Zydis credits and licenses are retained.
