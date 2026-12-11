# Independent control: startup AA isolation

This is diagnosis of the pinned modern FusionFix control, with Liberty's Shadows
absent. It is not a combined compatibility, visual or performance pass. Other
installed mods remain present. No production installation was changed.

| Case | Startup AA | Own observer | Result |
| --- | --- | --- | --- |
| A | TAA | Loaded, timed out before enabling hooks | Loading access violation; no helper first-tick marker |
| B | TAA | Disabled | Loading access violation captured in an x86 minidump |
| C | Off | Disabled | Reached gameplay; saved player pose and actual rendered view restored exactly |
| C, warm change | Changed Off to TAA after gameplay loaded | Disabled | Public settings API returned TAA; process remained responsive; no fatal dump observed at the check |

Case B retained the same replay helper, AA and other configuration as A, changing
only our observer's activation. Case C changed only the AA setting from B. These
are individual observations, not statistical startup reliability results.

The Case B exception is a read access violation in the installed ScriptHook's
`DrawIndexedPrimitive` forwarding method, at module offset `0x40f7`. The method
loads the object pointer's field at `+4`, then dereferences that backing pointer.
At the fault, the backing value was `0x58ca`. The captured draw arguments match
the x86 D3D9 `DrawIndexedPrimitive` ABI. The minidump does not include the heap
object body, so its corruption, lifetime or incorrect object type is not proven.

FusionFix's [pinned temporal code](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix/blob/e9475a748b5d4c74de4e4a0e8858282ba648653f/source/temporal.ixx)
also intercepts device vtable entry 82, saving a forwarding target and checking
hook ownership around resource updates. A bounded read-only inspection of the
surviving warm-TAA control found the expected chain: FusionFix's temporal draw
wrapper, then ScriptHook's draw forwarder, then the backing device. No cold-start
pointer transition trace has yet established where that chain becomes invalid.
Investigate initialization and device replacement ordering before changing any
hook or shipping an AA workaround. Do not bypass pointer or ownership checks.

The observer is not necessary to reproduce the captured failure, and Liberty's
Shadows is absent. This does not establish which component introduced the bad
pointer or qualify the modern combined installation.

The replay's player position and view matrices matched the pre-close reference
exactly. Its projection differed slightly between TAA and Off, consistent with
different AA states; this is not a pixel comparison or temporal-shadow pass.
The helper read back 21:00 and clear weather, but the scene still looked like
dusk. Both base and update SUNNY timecycle tables contain orange sun values at
their 9PM entries, with zero sun values at 10PM. This is consistent with the
appearance; actual loaded timecycle provenance still needs confirmation. Keep
the requested 21:00 conditions and preserve the installed timecycle. Do not call
the clock broken solely from the sky's color, or admit these as dark-night
headlight-cutoff comparisons.

No FPS qualification was attempted during this isolation: an attached fatal
dump monitor adds an instrumentation variable. Individual successful warm mode
selection is not proof of correct motion vectors, DLAA, long-session stability,
reset handling or restart behavior. The manager phase observer has not captured
an admitted trace. All original rendering fixes remain unverified.

Reusing native allocation, ownership and cache management could reduce duplicate
CPU work and shadow-map redraws. Liberty's Shadows' additional sources and both
fallbacks still have a cost. Compare equal feature scope and equal scene/settings
before claiming either better FPS or lower overhead.

Follow-up: [temporal-device400.md](temporal-device400.md) records the full-dump
root cause and one successful fresh-TAA startup with a separate guarded experiment.
