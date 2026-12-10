<#
Read-only queries through FusionFixUtils AsiSettings LiveLink protocol 1.
Requires exact process identity and a pinned loaded FusionFix file. Sends only
hello/settings.get; never sets, reloads, invokes or applies a preset. No game
memory writes or remote threads. Each connection and I/O has a bounded deadline.
Protocol reference: ThirteenAG/FusionFixUtils, asi_settings.hpp at
8e9051ce65093d1f48d4cb6d5ce57f5fdbff02db (no upstream code copied).
#>
param(
 [Parameter(Mandatory=$true)][int]$GameProcess,
 [Parameter(Mandatory=$true)][long]$Creation,
 [Parameter(Mandatory=$true)][string]$GameExecutable,
 [Parameter(Mandatory=$true)][string]$FusionSha256,
 [Parameter(Mandatory=$true)][string]$OutputPath
)
$ErrorActionPreference='Stop'
if (Test-Path -LiteralPath $OutputPath) {throw 'Refuse to overwrite a previous settings report'}
$settings395Process=Get-Process -Id $GameProcess
if ($settings395Process.StartTime.ToUniversalTime().ToFileTimeUtc() -ne $Creation) {throw 'Process creation mismatch'}
if (![StringComparer]::OrdinalIgnoreCase.Equals($settings395Process.MainModule.FileName,$GameExecutable)) {throw 'Executable path mismatch'}
$settings395Modules=@($settings395Process.Modules)
$settings395Fusion=@($settings395Modules | Where-Object ModuleName -eq 'GTAIV.EFLC.FusionFix.asi')
if ($settings395Fusion.Count -ne 1) {throw 'Expected exactly one loaded FusionFix module'}
$settings395Expected=Join-Path (Split-Path -Parent $GameExecutable) 'plugins\GTAIV.EFLC.FusionFix.asi'
if (![StringComparer]::OrdinalIgnoreCase.Equals($settings395Fusion[0].FileName,$settings395Expected)) {throw 'FusionFix module path mismatch'}
if ((Get-FileHash -LiteralPath $settings395Expected).Hash -ne $FusionSha256) {throw 'Pinned FusionFix file mismatch'}
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using Microsoft.Win32.SafeHandles;
public static class AsiSettingsPipe395 {
 [DllImport("kernel32.dll",SetLastError=true)]
 public static extern bool GetNamedPipeServerProcessId(SafePipeHandle pipe,out uint process);
}
'@
$settings395Rows=[Collections.Generic.List[object]]::new()
$settings395Ids=@('MAIN.GraphicsAPI','SHADOWS.StreetlightShadows','SHADOWS.HeadlightShadows','SHADOWS.VehicleNightShadows','MISC.Antialiasing','FRAMELIMIT.FpsLimitPreset')
$settings395Requests=@(@{id=1;cmd='hello'})
for ($settings395Index=0;$settings395Index -lt $settings395Ids.Count;$settings395Index++) {
 $settings395Requests+=@{id=($settings395Index+2);cmd='settings.get';plugin='GTAIV.EFLC.FusionFix';setting=$settings395Ids[$settings395Index]}
}
try {
 foreach ($settings395Request in $settings395Requests) {
  if ($settings395Process.HasExited) {throw 'Authenticated game exited'}
  $settings395Pipe=[IO.Pipes.NamedPipeClientStream]::new('.','AsiSettings.'+$GameProcess,[IO.Pipes.PipeDirection]::InOut,[IO.Pipes.PipeOptions]::Asynchronous)
  try {
   $settings395Pipe.Connect(2000)
   [uint32]$settings395Server=0
   if (![AsiSettingsPipe395]::GetNamedPipeServerProcessId($settings395Pipe.SafePipeHandle,[ref]$settings395Server) -or $settings395Server -ne $GameProcess) {throw 'Named pipe server identity mismatch'}
   $settings395Bytes=[Text.Encoding]::UTF8.GetBytes(($settings395Request | ConvertTo-Json -Compress)+"`n")
   $settings395Write=$settings395Pipe.WriteAsync($settings395Bytes,0,$settings395Bytes.Length)
   if (!$settings395Write.Wait(2000)) {throw 'Named pipe write deadline'}
   $settings395Memory=[IO.MemoryStream]::new()
   try {
    $settings395Deadline=[DateTime]::UtcNow.AddSeconds(2)
    do {
     $settings395Remaining=[int]($settings395Deadline-[DateTime]::UtcNow).TotalMilliseconds
     if ($settings395Remaining -le 0) {throw 'Named pipe read deadline'}
     $settings395Buffer=[byte[]]::new(8192)
     $settings395Read=$settings395Pipe.ReadAsync($settings395Buffer,0,$settings395Buffer.Length)
     if (!$settings395Read.Wait($settings395Remaining)) {throw 'Named pipe read deadline'}
     $settings395Count=$settings395Read.Result
     if (!$settings395Count) {throw 'Named pipe closed before reply'}
     $settings395Memory.Write($settings395Buffer,0,$settings395Count)
     if ($settings395Memory.Length -gt 1048576) {throw 'Named pipe reply exceeds bound'}
     $settings395Text=[Text.Encoding]::UTF8.GetString($settings395Memory.ToArray())
    } until ($settings395Text.Contains("`n"))
    $settings395Reply=$settings395Text.Split("`n")[0] | ConvertFrom-Json
    if ($settings395Reply.id -ne $settings395Request.id) {throw 'Reply request identity mismatch'}
    if ($settings395Request.cmd -eq 'hello' -and (!$settings395Reply.ok -or $settings395Reply.pid -ne $GameProcess -or $settings395Reply.protocol -ne 1 -or ![StringComparer]::OrdinalIgnoreCase.Equals($settings395Reply.exe,$GameExecutable))) {throw 'Protocol hello identity mismatch'}
    $settings395Rows.Add([ordered]@{request=$settings395Request;reply=$settings395Reply})
   } finally {$settings395Memory.Dispose()}
  } finally {$settings395Pipe.Dispose()}
 }
 [ordered]@{utc=[DateTime]::UtcNow.ToString('o');pid=$GameProcess;creation=$Creation;game=$GameExecutable;fusion_sha256=$FusionSha256;settings_mutated=$false;memory_written=$false;queries=$settings395Rows} | ConvertTo-Json -Depth 15 | Set-Content -LiteralPath $OutputPath
 $settings395Rows | ForEach-Object { $_.reply | ConvertTo-Json -Depth 8 -Compress }
} catch {
 [ordered]@{utc=[DateTime]::UtcNow.ToString('o');pid=$GameProcess;creation=$Creation;settings_mutated=$false;queries=$settings395Rows;error=$_.Exception.Message} | ConvertTo-Json -Depth 15 | Set-Content -LiteralPath $OutputPath
 throw
}
