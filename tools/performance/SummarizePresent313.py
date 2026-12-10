"""Seal PresentMon2.6 CSV metrics; compare only explicitly admitted matching scenes.
No game/process/graphics calls. All outputs must be new paths.
"""
from pathlib import Path
import argparse,csv,datetime,hashlib,io,json,math,shutil,statistics
SCHEMA='libertys-shadows-present313-v1'
FEATURES={'dual_headlights','taillights','traffic_signals','emergency_lights','world_lights'}
CHECKS={'gameplay_unpaused','foreground_matched','resolution_verified','full_high_active','no_quality_changes','traffic_npcs_preserved','no_compilation'}
def require(value,why):
 if not value:raise ValueError(why)
def sha(data):return hashlib.sha256(data).hexdigest()
def finite(value):
 try:
  n=float(value);return n if math.isfinite(n) else None
 except (TypeError,ValueError):return None
def metrics(data,unit):
 rows=list(csv.DictReader(io.StringIO(data.decode('utf-8-sig'))));require(rows,'empty CSV')
 # Official 2.6 --v1_metrics uses these names. Preserve the sealed raw CSV;
 # normalize names only, and refuse a mixture of both schemas.
 aliases={'Runtime':'PresentRuntime','msBetweenPresents':'MsBetweenPresents','msUntilDisplayed':'MsUntilDisplayed'}
 if set(aliases)<=set(rows[0]):
  require(not(set(aliases.values())&set(rows[0])),'Mixed PresentMon column schemas refused')
  rows=[{aliases.get(k,k):v for k,v in row.items()} for row in rows]
 required={'Application','ProcessID','SwapChainAddress','PresentRuntime','TimeInSeconds','MsBetweenPresents','MsUntilDisplayed'}
 require(required<=set(rows[0]),'CSV is missing required PresentMon2.6 columns')
 require({r['Application'].lower() for r in rows}=={'gtaiv.exe'},'Expected only GTAIV.exe rows')
 pids={int(r['ProcessID']) for r in rows};chains={r['SwapChainAddress'].lower() for r in rows}
 require(len(pids)==1 and len(chains)==1 and next(iter(pids))>0,'Mixed/invalid PID or swapchain CSV refused')
 require({r['PresentRuntime'] for r in rows}=={'DXGI'},'Expected only DXGI runtime rows')
 require(next(iter(chains)) not in {'','0','0x0'},'Missing swapchain address')
 timestamps=[finite(r['TimeInSeconds']) for r in rows];require(all(x is not None for x in timestamps),'Invalid event timestamp')
 require(all(b>a for a,b in zip(timestamps,timestamps[1:])),'Nonmonotonic or duplicate event timestamps')
 intervals=[];invalid=[]
 for index,row in enumerate(rows):
  value=finite(row['MsBetweenPresents'])
  if value is None or value<=0:invalid.append(index)
  else:intervals.append(value)
 require(len(intervals)>=2,'Not enough positive finite present intervals')
 ordered=sorted(intervals);n=len(ordered);slow_count=math.ceil(n*.01);mean=statistics.mean(intervals)
 # Lower empirical quantile matches the historical accepted metric convention.
 quantile=lambda p:ordered[math.floor((n-1)*p)]
 displayed=sum(finite(row['MsUntilDisplayed']) is not None and finite(row['MsUntilDisplayed'])>=0 for row in rows)
 scale=.001 if unit=='milliseconds' else 1.
 return dict(pid=next(iter(pids)),swapchain=next(iter(chains)),runtime='DXGI',rows=len(rows),valid_interval_rows=n,invalid_interval_indices=invalid,
  endpoint_span_seconds=(timestamps[-1]-timestamps[0])*scale,endpoint_timestamp_column='TimeInSeconds',endpoint_timestamp_unit=unit,
  summed_valid_intervals_seconds=sum(intervals)/1000,average_present_fps=1000/mean,mean_ms=mean,median_ms=statistics.median(intervals),p95_ms=quantile(.95),p99_ms=quantile(.99),
  percentile_method='sorted[floor((n-1)*p)]',one_percent_low_fps=1000/statistics.mean(ordered[-slow_count:]),one_percent_slowest_count=slow_count,
  minimum_ms=ordered[0],maximum_ms=ordered[-1],displayed_record_count=displayed,not_displayed_record_count=len(rows)-displayed,
  metric='Application DXGI present cadence; displayed-record presence is not displayed FPS or GPU execution time')
def hash_value(value,label):require(isinstance(value,str) and len(value)==64 and all(c in '0123456789abcdefABCDEF' for c in value),label+' must be a SHA256')
def admission(path,m,copy_to=None):
 a=json.loads(path.read_text(encoding='utf-8-sig'));require(a.get('schema')==SCHEMA,'Wrong admission schema')
 require(a.get('fixture_only') is False,'Fixture-only or unspecified admission cannot support performance comparison')
 match=a.get('match');require(isinstance(match,dict),'Missing explicit match metadata')
 for name in ['scenario','resolution','weather','game_time','preset','features','fallbacks','configuration_sha256','shader_sha256']:
  require(name in match,'Missing match field '+name)
 require(isinstance(match['scenario'],dict) and all(match['scenario'].get(k) is not None for k in ['name','position','camera']),'Scenario must specify name, position and camera')
 scenario=match['scenario'];require(isinstance(scenario['name'],str) and bool(scenario['name']),'Missing scenario name')
 require(isinstance(scenario['position'],list) and len(scenario['position'])==3 and all(finite(v) is not None for v in scenario['position']),'Need explicit finite XYZ position')
 camera=scenario['camera'];require(isinstance(camera,dict) and all(finite(camera.get(k)) is not None for k in ['heading','pitch','fov']) and isinstance(camera.get('offset'),list) and len(camera['offset'])==3 and all(finite(v) is not None for v in camera['offset']),'Need explicit camera heading/pitch/FOV/XYZ offset')
 require(isinstance(match['resolution'],list) and len(match['resolution'])==2 and all(isinstance(n,int) and n>=16 for n in match['resolution']),'Invalid explicit resolution')
 require(isinstance(match['weather'],str) and bool(match['weather']) and isinstance(match['game_time'],str) and bool(match['game_time']),'Missing weather/time')
 require(match['preset']=='High','Only full High comparisons admitted')
 require(isinstance(match['features'],dict) and set(match['features'])==FEATURES and all(v is True for v in match['features'].values()),'All High feature families must be explicitly on')
 require(match['fallbacks']=={'vehicle':True,'pedestrian_prop':True},'Both Alexey fallback families must be explicitly on')
 for name in ['configuration_sha256','shader_sha256']:hash_value(match[name],name)
 require(a.get('pid')==m['pid'],'Admission PID differs from CSV')
 require(a.get('presentmon_exit_code')==0,'PresentMon capture did not exit successfully')
 require(isinstance(a.get('checks'),dict) and set(a['checks'])==CHECKS and all(a['checks'].get(name) is True for name in CHECKS),'Missing admission checks')
 require(not m['invalid_interval_indices'] or m['invalid_interval_indices']==[0],'Only a single initial missing interval may be admitted')
 captures=a.get('captures');require(isinstance(captures,list) and len(captures)==2 and {x.get('role') for x in captures}=={'before','after'},'Need actual before and after admission captures')
 sealed=[]
 for cap in captures:
  require(cap.get('pid')==m['pid'] and cap.get('foreground_pid')==m['pid'] and cap.get('reviewed') is True,'Unreviewed or mismatched admission capture')
  file=Path(cap['path']);file=file if file.is_absolute() else path.parent/file
  raw=file.read_bytes();require(raw.startswith(b'\x89PNG\r\n\x1a\n') or raw.startswith(b'\xff\xd8\xff'),'Admission capture is not PNG/JPEG')
  require(sha(raw)==cap['sha256'].lower(),'Admission capture hash mismatch')
  when=datetime.datetime.fromisoformat(cap['captured_utc'].replace('Z','+00:00'));require(when.tzinfo is not None,'Capture time must have timezone')
  copy=dict(cap);copy['path']=str(file.resolve())
  if copy_to:
   target=copy_to/'captures'/(cap['role']+file.suffix.lower());target.parent.mkdir(exist_ok=True);target.write_bytes(raw);copy['path']=str(target.resolve())
  sealed.append(copy)
 times={x['role']:datetime.datetime.fromisoformat(x['captured_utc'].replace('Z','+00:00')) for x in sealed};require(times['after']>times['before'],'Capture times are reversed')
 require((times['after']-times['before']).total_seconds()>=m['endpoint_span_seconds'],'Admission captures do not bracket the measured duration')
 a['captures']=sealed
 return a
def write_new(path,value):
 with path.open('x',encoding='utf-8') as f:json.dump(value,f,indent=2,allow_nan=False)
def summarize(args):
 source=args.csv.resolve();data=source.read_bytes();m=metrics(data,args.timestamp_unit)
 # Parse and validate before creating any output; never mutate historical inputs.
 require(not(args.fixture_only and args.admission),'Fixture-only summaries cannot claim admission')
 admitted=admission(args.admission.resolve(),m) if args.admission else None
 require(not args.out.exists(),'Output directory already exists');args.out.mkdir(parents=True)
 raw=args.out/'present.csv';raw.write_bytes(data);require(source.read_bytes()==data,'Input CSV changed during sealing')
 if admitted:
  admitted=admission(args.admission.resolve(),m,args.out);write_new(args.out/'admission.json',admitted)
 result=dict(schema=SCHEMA,csv_path=str(raw.resolve()),source_csv_path=str(source),csv_sha256=sha(data),timestamp_unit=args.timestamp_unit,metrics=m,
  admission_path=str((args.out/'admission.json').resolve()) if admitted else None,admitted_for_comparison=admitted is not None,
  fixture_only=args.fixture_only,limits=['Admission captures/hashes and explicit metadata checked; this tool does not automatically evaluate screenshot content.','A single capture is not an optimization gain or whole-game guarantee.','No CPU/GPU attribution follows from these present intervals.'])
 require(not(args.fixture_only and admitted),'Fixture-only summaries cannot claim admission')
 write_new(args.out/'summary.json',result);print(json.dumps(dict(output=str((args.out/'summary.json').resolve()),**result),indent=2))
def load_admitted(path):
 s=json.loads(path.read_text());require(s.get('schema')==SCHEMA and s.get('admitted_for_comparison') is True and s.get('fixture_only') is False,'Summary lacks real scene admission')
 raw=Path(s['csv_path']).read_bytes();require(sha(raw)==s['csv_sha256'],'Sealed CSV hash mismatch');m=metrics(raw,s['timestamp_unit']);require(m==s['metrics'],'Stored summary metrics differ from raw CSV')
 a=admission(Path(s['admission_path']),m);return s,a
def compare(args):
 paths=[args.baseline,args.candidate]+([args.return_baseline] if args.return_baseline else [])
 loaded=[load_admitted(p.resolve()) for p in paths];match=loaded[0][1]['match']
 require(all(a['match']==match for _,a in loaded),'Scenario, resolution, weather, time, High features, fallbacks, config or shader differ')
 require(len({s['csv_sha256'] for s,_ in loaded})==len(loaded),'Cannot compare a capture to itself')
 ms=[s['metrics'] for s,_ in loaded];baseline=ms[0];candidate=ms[1];before=baseline['mean_ms'];change=(before-candidate['mean_ms'])/before*100
 verdict='Two captures only; descriptive difference, no repeatability established'
 drift=None
 if len(ms)==3:
  back=ms[2];drift=abs(back['mean_ms']-before)/min(back['mean_ms'],before)
  if drift>.05:verdict='Inconclusive: baseline drift exceeds 5 percent'
  elif candidate['mean_ms']<min(before,back['mean_ms'])*.97 and candidate['p95_ms']<=max(baseline['p95_ms'],back['p95_ms'])*1.05:verdict='Candidate has a repeatable improvement signal in this admitted scenario; broader validation required'
  elif candidate['mean_ms']>max(before,back['mean_ms'])*1.03:verdict='Candidate has a regression signal; do not promote as a gain'
  else:verdict='No substantial repeatable improvement established'
 result=dict(schema=SCHEMA,match=match,inputs=[str(p.resolve()) for p in paths],metrics=ms,mean_interval_reduction_percent=change,baseline_bracket_drift_fraction=drift,verdict=verdict,
  limits=['Application-present comparison only; no displayed FPS, GPU or exclusive CPU-cost attribution.','Acceptance is limited to supplied explicit admission metadata and hash-verified captures.'])
 write_new(args.out,result);print(json.dumps(result,indent=2))
def main():
 p=argparse.ArgumentParser(description=__doc__);sub=p.add_subparsers(dest='command',required=True)
 a=sub.add_parser('summarize');a.add_argument('--csv',type=Path,required=True);a.add_argument('--out',type=Path,required=True);a.add_argument('--timestamp-unit',choices=['seconds','milliseconds'],required=True);a.add_argument('--admission',type=Path);a.add_argument('--fixture-only',action='store_true');a.set_defaults(run=summarize)
 a=sub.add_parser('compare');a.add_argument('--baseline',type=Path,required=True);a.add_argument('--candidate',type=Path,required=True);a.add_argument('--return-baseline',type=Path);a.add_argument('--out',type=Path,required=True);a.set_defaults(run=compare)
 args=p.parse_args();args.run(args)
if __name__=='__main__':main()
