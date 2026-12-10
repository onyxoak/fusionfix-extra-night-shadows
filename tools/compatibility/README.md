# Offline compatibility tools

Run from an x86 MSVC developer prompt. No tool here installs files, loads an ASI,
launches GTA IV or changes runtime memory. Keep upstream and old donor packages
separate, including their original notices. Outputs are development artifacts.

```
tools\compatibility\BuildAudit.cmd
build-compat391\InspectFusion391.exe <official-pinned-FusionFix.asi>
python -B tools/compatibility/AuditShader391.py --upstream <modern-shader-directory> --candidate <older-shader-directory> --output <new-report.json>
python -B tools/compatibility/AuditMotion391.py --upstream <modern-gta_default.fxc> --candidate <older-gta_default.fxc> --output <new-motion-report.json>
python -B tools/compatibility/AppendPrivate391.py --upstream <modern-shader-directory> --donor shader-source/world-local/patched/update/common/shaders/win32_30 --output <new-directory>
python -B tools/compatibility/TestAppend391.py <modern-shader-directory> shader-source/world-local/patched/update/common/shaders/win32_30
```

`AppendPrivate391.py` generates only the27 rigid private caster extensions. It
preserves all original modern program records and parameter/technique bytes.
It does not migrate the deferred receiver, vehicle fallback or native allocator.
Its output must not be treated as a complete installation or temporal-AA fix.
`AuditMotion391.py` needs Windows' d3dcompiler_47.dll for offline disassembly.

The C++ audit reports old discovery patterns at two relocated bases, retaining
refusals as evidence. It does not broaden activation signatures. A matching
pattern does not authenticate a running callback or its installed owner.

See [the pinned investigation](../../docs/compatibility-e9475a7.md) for findings,
attribution and runtime qualification gates.
