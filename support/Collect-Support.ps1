param([string]$GameDirectory,[string]$OutputDirectory)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression
if (!$GameDirectory) {
 $candidate=Get-Item $PSScriptRoot
 while ($candidate -and !(Test-Path (Join-Path $candidate.FullName 'GTAIV.exe'))) {$candidate=$candidate.Parent}
 if (!$candidate) {throw 'Place the support folder beside GTAIV.exe, or pass -GameDirectory with your game folder.'}
 $GameDirectory=$candidate.FullName
}
$game=(Resolve-Path -LiteralPath $GameDirectory).Path
if (!(Test-Path -LiteralPath (Join-Path $game 'GTAIV.exe') -PathType Leaf)) {throw 'GTAIV.exe was not found in this folder.'}
if (!$OutputDirectory) {$OutputDirectory=[Environment]::GetFolderPath('Desktop')}
if (!(Test-Path -LiteralPath $OutputDirectory -PathType Container)) {throw 'Output directory must already exist.'}
$out=Join-Path $OutputDirectory ('Libertys-Shadows-support-'+[DateTime]::UtcNow.ToString('yyyyMMddTHHmmssfffZ')+'.zip')
$utf8=New-Object Text.UTF8Encoding($false)
function Scrub([string]$text) {
 foreach ($pair in @(@($game,'<GAME>'),@($env:USERPROFILE,'<USER>'),@($env:COMPUTERNAME,'<PC>'))) {
  if ($pair[0]) {$text=[regex]::Replace($text,[regex]::Escape($pair[0]),[string]$pair[1],[Text.RegularExpressions.RegexOptions]::IgnoreCase)}
 }
 return $text
}
function AddText($zip,[string]$name,[string]$content) {
 $entry=$zip.CreateEntry($name,[IO.Compression.CompressionLevel]::Optimal)
 $stream=$entry.Open()
 try {$bytes=$utf8.GetBytes((Scrub $content));$stream.Write($bytes,0,$bytes.Length)} finally {$stream.Dispose()}
}
function ReadSharedTail([string]$path) {
 $stream=[IO.File]::Open($path,[IO.FileMode]::Open,[IO.FileAccess]::Read,[IO.FileShare]::ReadWrite)
 try {
  $length=[int][Math]::Min($stream.Length,2MB);$offset=$stream.Length-$length
  [void]$stream.Seek($offset,[IO.SeekOrigin]::Begin);$bytes=New-Object byte[] $length
  $read=0;while ($read -lt $length) {$n=$stream.Read($bytes,$read,$length-$read);if (!$n) {break};$read+=$n}
  $text=$utf8.GetString($bytes,0,$read)
  if ($offset -gt 0) {$text="[Last 2 MiB; earlier content omitted]`r`n"+$text.Substring([Math]::Max(0,$text.IndexOf("`n")+1))}
  return $text
 } finally {$stream.Dispose()}
}
$files=@('plugins/OnyxOak.ExtraNightShadows.ini','plugins/OnyxOak.ExtraNightShadows.log','plugins/GTAIV.EFLC.FusionFix.ini','plugins/GTAIV.EFLC.FusionFix.cfg','DLSS-IV.cfg','plugins/DLSS-IV.cfg','commandline.txt')
$errors=New-Object 'Collections.Generic.List[string]'
$inventory=@()
foreach ($folder in @($game,(Join-Path $game 'plugins'))) {
 if (!(Test-Path -LiteralPath $folder)) {continue}
 foreach ($file in Get-ChildItem -LiteralPath $folder -File | Where-Object {$_.Extension -eq '.asi' -or $_.Name -in @('GTAIV.exe','d3d9.dll','vulkan.dll','ScriptHook.dll')}) {
  try {$inventory += [ordered]@{file=$file.FullName.Substring($game.Length+1);version=$file.VersionInfo.FileVersion;bytes=$file.Length;sha256=(Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash}}
  catch {$errors.Add('Cannot identify '+$file.Name)}
 }
}
$hardware=[ordered]@{}
try {$hardware.cpu=@(Get-CimInstance Win32_Processor | Select-Object -ExpandProperty Name);$hardware.gpu=@(Get-CimInstance Win32_VideoController | Select-Object Name,DriverVersion);$hardware.memoryGiB=[Math]::Round((Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory/1GB,1);$hardware.windowsBuild=[Environment]::OSVersion.Version.ToString()} catch {$errors.Add('Hardware information unavailable')}
$fs=[IO.File]::Open($out,[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::None)
$zip=New-Object IO.Compression.ZipArchive($fs,[IO.Compression.ZipArchiveMode]::Create,$false)
try {
 AddText $zip 'identity.json' ([ordered]@{schema=1;utc=[DateTime]::UtcNow.ToString('o');diskInventory=$inventory;hardware=$hardware;note='Files on disk; this does not establish loaded modules, runtime activation or visual correctness.'} | ConvertTo-Json -Depth 8)
 foreach ($relative in $files) {
  $path=Join-Path $game $relative
  if (Test-Path -LiteralPath $path -PathType Leaf) {
   try {AddText $zip ('files/'+$relative.Replace('\','/')) (ReadSharedTail $path)} catch {$errors.Add('Cannot read '+$relative)}
  }
 }
 AddText $zip 'REPORT.txt' @'
What went wrong:
Location / time / weather:
Steps to reproduce:
Expected behavior:
Did illumination disappear, or just its shadow?
Attach a short clip for flicker, with the affected floor/road visible.

Review this ZIP before posting it publicly. Known local user/game paths are redacted,
but customized settings or log content can still contain information you want to remove.
No saves, account files, bindings, screenshots or memory dumps are collected.
No settings changed and nothing uploaded. Logs are limited to the last 2 MiB each.
The collector does not enable logging. Existing startup failures are recorded by the mod.
For missing runtime evidence, temporarily set [SUPPORT] Logging=1, restart and reproduce,
collect again, then return Logging to its previous value.
'@
 AddText $zip 'collection-errors.txt' ($errors -join "`r`n")
} finally {$zip.Dispose();$fs.Dispose()}
Write-Output $out
