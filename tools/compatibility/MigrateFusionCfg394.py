"""Create a NEW modern FusionFix test cfg from its official description and a legacy INI.
Never edits the input or overwrites an existing output. Stock game settings are
not read or changed; verify them separately in the actual Graphics menu.
"""
from pathlib import Path
import argparse,configparser,hashlib,json,math

def prepare(legacy,description,aa,current_cfg=None):
    old=configparser.ConfigParser(interpolation=None,inline_comment_prefixes=('//',';'))
    old.read_string(legacy.decode('utf-8-sig'))
    values={(s+'.'+k).lower():v for s in old.sections() for k,v in old.items(s)}
    cfg_keys=set()
    if current_cfg is not None:
        current=configparser.ConfigParser(interpolation=None,inline_comment_prefixes=(';','#'))
        current.read_string(current_cfg.decode('utf-8-sig'))
        overrides_from_cfg={(s+'.'+k).lower():v for s in current.sections() for k,v in current.items(s)}
        values.update(overrides_from_cfg);cfg_keys=set(overrides_from_cfg)
        # The legacy Borderless flag only applies while Windowed is enabled.
        if 'main.windowmode' not in values and 'main.windowed' in values:
            windowed=int(values['main.windowed']);borderless=int(values.get('main.borderlesswindowed','0'))
            assert windowed in (0,1) and borderless in (0,1)
            values['main.windowmode']=str(0 if not windowed else (2 if borderless else 1))
            cfg_keys.add('main.windowmode')
    specification=json.loads(description)
    sections={};origins=[];consumed=set()
    override={'MAIN.GraphicsAPI':1,'MISC.Antialiasing':{'off':0,'taa':3,'dlaa':4}[aa],
              'FRAMELIMIT.FpsLimitPreset':0,'MAIN.SkipMenu':0}
    for row in specification['settings']:
        if 'default' not in row:continue
        identity=row['id'];section,key=identity.split('.',1)
        value=row['default'];origin='upstream_default'
        aliases=[identity,*row.get('aliases',[])]
        for alias in aliases:
            if alias.lower() not in values:continue
            candidate=values[alias.lower()];kind=row['type']
            try:
                if kind in ('bool','choice','int','key'):candidate=int(candidate,0)
                elif kind=='float':candidate=float(candidate)
                if isinstance(candidate,float) and not math.isfinite(candidate):raise ValueError('nonfinite')
                if 'min' in row and candidate<row['min']:raise ValueError('below range')
                if 'max' in row and candidate>row['max']:raise ValueError('above range')
                if kind=='choice' and candidate not in [c['value'] for c in row['choices']]:raise ValueError('unknown choice')
                if kind=='bool' and candidate not in (0,1):raise ValueError('invalid bool')
                value=candidate;origin='existing_cfg' if alias.lower() in cfg_keys else 'legacy_ini';consumed.add(alias.lower())
            except (ValueError,TypeError):origin='legacy_invalid_used_upstream_default'
            break
        if identity in override:value=override[identity];origin='explicit_test_override'
        if isinstance(value,bool):value=int(value)
        rendered=str(value)
        if isinstance(value,str):rendered='"'+value.replace('\\','\\\\').replace('"','\\"')+'"'
        sections.setdefault(section,[]).append(key+' = '+rendered)
        origins.append(dict(id=identity,origin=origin))
    assert set(override)<=set(r['id'] for r in origins),'Description lacks required test controls'
    content='; Independent modern FusionFix control; native AA='+aa+'; Vulkan; uncapped.\n'
    content+='; Legacy values migrated only when valid in the pinned official description.\n'
    content+='\n'.join('\n['+s+']\n'+'\n'.join(rows)+'\n' for s,rows in sections.items())
    return content,dict(settings=origins,unmapped_legacy_keys=sorted(set(values)-consumed),
        overrides=override,stock_game_settings_changed=False,
        limits=['New independent test configuration; no universal legacy migration claim.','Stock game resolution, traffic and graphics require actual menu verification.'])

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--legacy-ini',type=Path,required=True);p.add_argument('--description',type=Path,required=True)
    p.add_argument('--legacy-cfg',type=Path,help='Existing cfg values take precedence over the legacy INI')
    p.add_argument('--out',type=Path,required=True);p.add_argument('--report',type=Path,required=True)
    p.add_argument('--aa',choices=['off','taa','dlaa'],default='off');a=p.parse_args()
    assert a.out.resolve()!=a.report.resolve() and not a.out.exists() and not a.report.exists(),'Outputs must be distinct NEW files'
    legacy=a.legacy_ini.read_bytes();description=a.description.read_bytes();existing=a.legacy_cfg.read_bytes() if a.legacy_cfg else None
    content,report=prepare(legacy,description,a.aa,existing)
    raw=content.encode('utf-8');report.update(schema=1,legacy_sha256=hashlib.sha256(legacy).hexdigest(),
        description_sha256=hashlib.sha256(description).hexdigest(),cfg_sha256=hashlib.sha256(raw).hexdigest())
    if existing is not None:report['existing_cfg_sha256']=hashlib.sha256(existing).hexdigest()
    with a.out.open('xb') as stream:stream.write(raw)
    with a.report.open('x',encoding='utf-8') as stream:json.dump(report,stream,indent=2)
    print(json.dumps(dict(cfg=str(a.out),cfg_sha256=report['cfg_sha256'],settings=len(report['settings']),unmapped=len(report['unmapped_legacy_keys']))))
if __name__=='__main__':main()
