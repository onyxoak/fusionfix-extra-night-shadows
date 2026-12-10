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
  for(int i=0;i<paths.Length;i++) if(!String.IsNullOrEmpty(paths[i])) text=Regex.Replace(text,Regex.Escape(paths[i]),tokens[i],RegexOptions.IgnoreCase);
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
   foreach(string folder in new[]{game,Path.Combine(game,"plugins")}) if(Directory.Exists(folder)) foreach(string path in Directory.GetFiles(folder)) {
    string name=Path.GetFileName(path);
    if(!name.EndsWith(".asi",StringComparison.OrdinalIgnoreCase)&&name!="GTAIV.exe"&&name!="d3d9.dll"&&name!="vulkan.dll"&&name!="ScriptHook.dll") continue;
    try {inventory.Add(new {file=path.Substring(game.Length+1).Replace('\\','/'),bytes=new FileInfo(path).Length,version=System.Diagnostics.FileVersionInfo.GetVersionInfo(path).FileVersion,sha256=Hash(path)});}catch {errors.Add("Cannot identify "+name);}
   }
   var identity=new {schema=1,utc=DateTime.UtcNow.ToString("o"),diskInventory=inventory,
    cpu=Hardware("SELECT Name FROM Win32_Processor",new[]{"Name"}),gpu=Hardware("SELECT Name,DriverVersion FROM Win32_VideoController",new[]{"Name","DriverVersion"}),
    ram=Hardware("SELECT TotalPhysicalMemory FROM Win32_ComputerSystem",new[]{"TotalPhysicalMemory"}),windowsBuild=Environment.OSVersion.Version.ToString(),
    note="Files on disk; not loaded-module, runtime-activation or visual evidence."};
   string archive=Path.Combine(output,"Libertys-Shadows-support-"+DateTime.UtcNow.ToString("yyyyMMddTHHmmssfffZ")+".zip");
   using(var stream=new FileStream(archive,FileMode.CreateNew,FileAccess.Write,FileShare.None)) using(var zip=new ZipArchive(stream,ZipArchiveMode.Create)) {
    Text(zip,"identity.json",new JavaScriptSerializer().Serialize(identity));
    foreach(string relative in new[]{"plugins/OnyxOak.ExtraNightShadows.ini","plugins/OnyxOak.ExtraNightShadows.log","plugins/GTAIV.EFLC.FusionFix.ini","plugins/GTAIV.EFLC.FusionFix.cfg","DLSS-IV.cfg","plugins/DLSS-IV.cfg","commandline.txt"}) {
     string path=Path.Combine(game,relative);if(!File.Exists(path)) continue;
     try {Text(zip,"files/"+relative,Tail(path));}catch {errors.Add("Cannot read "+relative);}
    }
    Text(zip,"REPORT.txt","What went wrong:\r\nLocation / time / weather:\r\nSteps to reproduce:\r\nExpected behavior:\r\nDid illumination disappear, or only its shadow?\r\nAttach a short clip for flicker with the road/floor visible.\r\n\r\nReview before posting. Known local paths are redacted, but custom settings/logs can contain information you want to remove.\r\nNo saves, account files, bindings, screenshots or dumps collected. Nothing uploaded or changed. Logs limited to last 2 MiB.\r\nLogging is not enabled by this collector. Startup failures are already recorded by the mod. For gameplay evidence temporarily use [SUPPORT] Logging=1, restart/reproduce/collect, then restore the old logging value. Keep logging off during FPS measurements.\r\n");
    Text(zip,"collection-errors.txt",String.Join("\r\n",errors));
   }
   Console.WriteLine(archive);return 0;
  } catch(Exception e) {Console.Error.WriteLine(e.Message);return 1;}
 }
}
