// Read-only, offline support collector. No administrator privileges required.
using System;
using System.Collections.Generic;
using System.IO;
using System.IO.Compression;
using System.Management;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;
using System.Web.Script.Serialization;

static class CollectSupport {
 static string game;
 static readonly UTF8Encoding Utf8=new UTF8Encoding(false);
 static readonly List<string> errors=new List<string>();
 static string Scrub(string text) {
  string[] paths={game,Environment.GetFolderPath(Environment.SpecialFolder.UserProfile),Environment.MachineName};
  string[] tokens={"<GAME>","<USER>","<PC>"};
  for(int i=0;i<paths.Length;i++) if(!String.IsNullOrEmpty(paths[i])) {
   foreach(string spelling in new[]{paths[i],paths[i].Replace('\\','/'),paths[i].Replace("\\","\\\\")})
    text=Regex.Replace(text,Regex.Escape(spelling),tokens[i],RegexOptions.IgnoreCase);
  }
  return text;
 }
 static void Text(ZipArchive zip,string name,string text) {
  using(var stream=zip.CreateEntry(name,CompressionLevel.Optimal).Open()) {
   byte[] bytes=Utf8.GetBytes(Scrub(text));stream.Write(bytes,0,bytes.Length);
  }
 }
 static string Tail(string path) {
  using(var stream=new FileStream(path,FileMode.Open,FileAccess.Read,FileShare.ReadWrite)) {
   int count=(int)Math.Min(stream.Length,2*1024*1024);long offset=stream.Length-count;
   stream.Position=offset;byte[] bytes=new byte[count];int read=0,n;
   while(read<count && (n=stream.Read(bytes,read,count-read))>0) read+=n;
   string text=Utf8.GetString(bytes,0,read);
   return offset==0?text:"[Last 2 MiB; earlier content omitted]\r\n"+text.Substring(Math.Max(0,text.IndexOf('\n')+1));
  }
 }
 static object Hardware(string query,string[] fields) {
  var rows=new List<Dictionary<string,object>>();
  try {using(var search=new ManagementObjectSearcher(query)) using(var found=search.Get()) foreach(ManagementObject obj in found) {
   using(obj) {var row=new Dictionary<string,object>();foreach(string field in fields) row[field]=obj[field];rows.Add(row);}
  }} catch {errors.Add("Hardware query unavailable");}
  return rows;
 }
 static string Hash(string path) {
  using(var stream=File.OpenRead(path)) using(var sha=SHA256.Create()) return BitConverter.ToString(sha.ComputeHash(stream)).Replace("-","").ToLowerInvariant();
 }
 static int Main(string[] args) {
  try {
   string output=Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory),specified=null;
   for(int i=0;i<args.Length;i+=2) {
    if(i+1>=args.Length) throw new ArgumentException("Expected --game folder or --output folder");
    if(args[i]=="--game") specified=args[i+1];else if(args[i]=="--output") output=args[i+1];else throw new ArgumentException("Unknown option");
   }
   var directory=new DirectoryInfo(specified??AppDomain.CurrentDomain.BaseDirectory);
   if(specified==null) while(directory!=null&&!File.Exists(Path.Combine(directory.FullName,"GTAIV.exe"))) directory=directory.Parent;
   if(directory==null||!File.Exists(Path.Combine(directory.FullName,"GTAIV.exe"))) throw new IOException("Place support beside GTAIV.exe or use --game with your game folder.");
   game=directory.FullName;if(!Directory.Exists(output)) throw new IOException("Output folder does not exist.");
   var inventory=new List<object>();
   var selectedNames=new HashSet<string>(StringComparer.OrdinalIgnoreCase) {"GTAIV.exe","d3d9.dll","vulkan.dll","ScriptHook.dll","dinput8.dll","dxgi.dll","d3d11.dll","d3d12.dll"};
   foreach(string folder in new[]{game,Path.Combine(game,"plugins")}) if(Directory.Exists(folder)) foreach(string path in Directory.GetFiles(folder)) {
    string name=Path.GetFileName(path);
    if(!name.EndsWith(".asi",StringComparison.OrdinalIgnoreCase)&&!selectedNames.Contains(name)) continue;
    try {inventory.Add(new {file=path.Substring(game.Length+1).Replace('\\','/'),bytes=new FileInfo(path).Length,version=System.Diagnostics.FileVersionInfo.GetVersionInfo(path).FileVersion,sha256=Hash(path)});}catch {errors.Add("Cannot identify "+name);}
   }
   var shaders=new List<object>();string shaderDirectory=Path.Combine(game,"update/common/shaders/win32_30");
   if(Directory.Exists(shaderDirectory)) foreach(string path in Directory.GetFiles(shaderDirectory,"*.fxc")) {
    try {var info=new FileInfo(path);shaders.Add(new {file=path.Substring(game.Length+1).Replace('\\','/'),bytes=info.Length,sha256=Hash(path),last_write_utc=info.LastWriteTimeUtc.ToString("o")});}
    catch {errors.Add("Cannot identify shader "+Path.GetFileName(path));}
   }
   var identity=new {schema=2,utc=DateTime.UtcNow.ToString("o"),diskInventory=inventory,shaderInventory=shaders,
    cpu=Hardware("SELECT Name FROM Win32_Processor",new[]{"Name"}),gpu=Hardware("SELECT Name,DriverVersion FROM Win32_VideoController",new[]{"Name","DriverVersion"}),
    ram=Hardware("SELECT TotalPhysicalMemory FROM Win32_ComputerSystem",new[]{"TotalPhysicalMemory"}),windowsBuild=Environment.OSVersion.Version.ToString(),
    note="Files on disk; not loaded-module, runtime-activation or visual evidence."};
   string archive=Path.Combine(output,"Libertys-Shadows-support-"+DateTime.UtcNow.ToString("yyyyMMddTHHmmssfffZ")+".zip");
   using(var stream=new FileStream(archive,FileMode.CreateNew,FileAccess.Write,FileShare.None)) using(var zip=new ZipArchive(stream,ZipArchiveMode.Create)) {
    Text(zip,"identity.json",new JavaScriptSerializer().Serialize(identity));
    var collected=new List<object>();
    foreach(string relative in new[]{"plugins/OnyxOak.ExtraNightShadows.ini","plugins/OnyxOak.ExtraNightShadows.log","plugins/GTAIV.EFLC.FusionFix.ini","plugins/GTAIV.EFLC.FusionFix.cfg","DLSS-IV.cfg","plugins/DLSS-IV.cfg","commandline.txt","plugins/GTAIV_d3d9.log","GTAIV_d3d9.log"}) {
     string path=Path.Combine(game,relative);if(!File.Exists(path)) continue;
     try {
      var before=new FileInfo(path);long size=before.Length;DateTime written=before.LastWriteTimeUtc;
      Text(zip,"files/"+relative,Tail(path));
      var after=new FileInfo(path);
      collected.Add(new {file=relative,source_bytes_before=size,source_last_write_utc=written.ToString("o"),
       source_changed_during_read=after.Length!=size||after.LastWriteTimeUtc!=written,
       tail_limit_bytes=2*1024*1024});
     }catch {errors.Add("Cannot read "+relative);}
    }
    Text(zip,"collected-files.json",new JavaScriptSerializer().Serialize(new {files=collected,
     note="Check source_last_write_utc before attributing a log to a current run. A stale error does not establish a new crash. Logging=0 may leave an older mod log. DXVK can log in plugins or the game root; both are kept separately. Logs can change during collection; only bounded redacted tails are included."}));
    Text(zip,"REPORT.txt","What went wrong:\r\nLocation / time / weather:\r\nSteps to reproduce:\r\nExpected behavior:\r\nDid illumination disappear, or only its shadow?\r\nAttach a short clip for flicker with the road/floor visible.\r\n\r\nReview before posting. Known local paths are redacted, but custom settings/logs can contain information you want to remove.\r\nNo saves, account files, bindings, screenshots or dumps collected. Nothing uploaded or changed. Logs limited to last 2 MiB.\r\nLogging is not enabled by this collector. Startup failures are already recorded by the mod. For gameplay evidence temporarily use [SUPPORT] Logging=1, restart/reproduce/collect, then restore the old logging value. Keep logging off during FPS measurements.\r\n");
    Text(zip,"collection-errors.txt",String.Join("\r\n",errors));
   }
   Console.WriteLine(archive);return 0;
  } catch(Exception e) {Console.Error.WriteLine(e.Message);return 1;}
 }
}
