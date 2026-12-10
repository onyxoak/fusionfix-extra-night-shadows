# Reporting a problem

Run `Collect-Support.cmd` from your game folder. The compiled .NET executable requires no administrator access or script-policy changes. It writes a support ZIP to your Desktop without changing game files, enabling logging, collecting saves/bindings or uploading anything. Review its contents before attaching it to a GitHub or Nexus report.

Add the location, time/weather, reproduction steps and a short clip showing the affected floor or road. For flicker, a still image alone cannot show the problem. Say whether illumination or only shadows disappear.

The bundle identifies files on disk, not actual loaded modules or successful activation. Existing startup failures are retained by the mod even when routine logging is off. If the report needs gameplay diagnostics, temporarily use `[SUPPORT] Logging=1`, restart and reproduce, collect again, and restore the previous logging value. Keep detailed logging off during FPS benchmarks.

The executable hashes the installed FXC shaders as well as selected mod/renderer
binaries, so a report can expose an older shader package mixed with a newer ASI.
It includes both possible DXVK log locations separately and records
each collected file's UTC write time in `collected-files.json`. Check freshness
before associating an error with the current run: logging off can leave old mod
logs, and a root DXVK log may be stale while the active log is in `plugins`.
Changing logs are flagged; collection is a bounded snapshot, not a synchronized
frame capture.

Advanced use: `./support/Collect-Support.ps1 -GameDirectory 'D:\Games\GTAIV' -OutputDirectory 'D:\Reports'`. It accepts Windows PowerShell5.1 or PowerShell7. If execution policy blocks the script, report that message; the launcher does not override machine policy.

Build the executable from source with support\Build-Collector.cmd. Advanced executable usage: support\Collect-Support.exe --game <game folder> --output <existing output folder>. The optional PowerShell script follows machine policy and is not required by the launcher.
