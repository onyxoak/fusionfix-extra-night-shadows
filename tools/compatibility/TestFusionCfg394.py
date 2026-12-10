from pathlib import Path
import configparser,json,subprocess,sys,tempfile,unittest
from MigrateFusionCfg394 import prepare

ROWS=[dict(id='MAIN.GraphicsAPI',type='choice',default=0,choices=[dict(value=n) for n in range(3)]),
 dict(id='MISC.Antialiasing',type='choice',default=2,choices=[dict(value=n) for n in range(6)]),
 dict(id='FRAMELIMIT.FpsLimitPreset',type='int',default=0),dict(id='MAIN.SkipMenu',type='bool',default=1),
 dict(id='MAIN.WindowMode',type='choice',default=0,choices=[dict(value=n) for n in range(3)]),
 dict(id='FOG.VolumetricFog',type='bool',default=0),dict(id='MISC.ToneMapping',type='bool',default=0)]
DESCRIPTION=json.dumps(dict(settings=ROWS)).encode()

def cfg(text):
    result=configparser.ConfigParser(interpolation=None);result.read_string(text);return result

class Migration(unittest.TestCase):
    def test_existing_cfg_precedes_ini(self):
        old=b'[FOG]\nVolumetricFog=0 // old default\n[MISC]\nToneMapping=0\n'
        current=b'[FOG]\nVolumetricFog=1\n[MISC]\nToneMapping=1\n'
        text,report=prepare(old,DESCRIPTION,'off',current);parsed=cfg(text)
        self.assertEqual(parsed['FOG']['VolumetricFog'],'1');self.assertEqual(parsed['MISC']['ToneMapping'],'1')
        self.assertEqual(parsed['MAIN']['GraphicsAPI'],'1');self.assertEqual(parsed['MISC']['Antialiasing'],'0')
        self.assertFalse(report['stock_game_settings_changed'])
    def test_legacy_window_mode_semantics(self):
        for windowed,borderless,expected in [(0,0,0),(0,1,0),(1,0,1),(1,1,2)]:
            text,_=prepare(b'',DESCRIPTION,'taa',f'[MAIN]\nWindowed={windowed}\nBorderlessWindowed={borderless}\n'.encode())
            self.assertEqual(cfg(text)['MAIN']['WindowMode'],str(expected));self.assertEqual(cfg(text)['MISC']['Antialiasing'],'3')
    def test_invalid_and_unknown_keys_are_reported(self):
        text,report=prepare(b'[FOG]\nVolumetricFog=8\n[PRIVATE]\nUnknown=1\n',DESCRIPTION,'dlaa')
        self.assertEqual(cfg(text)['FOG']['VolumetricFog'],'0');self.assertNotIn('PRIVATE',cfg(text))
        self.assertIn('private.unknown',report['unmapped_legacy_keys'])
        self.assertTrue(any(r['id']=='FOG.VolumetricFog' and r['origin']=='legacy_invalid_used_upstream_default' for r in report['settings']))
    def test_existing_output_is_never_overwritten(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);old=root/'old.ini';spec=root/'description.json';out=root/'existing.cfg'
            old.write_bytes(b'[FOG]\nVolumetricFog=1\n');spec.write_bytes(DESCRIPTION);out.write_bytes(b'preserve')
            p=subprocess.run([sys.executable,'-B',str(Path(__file__).with_name('MigrateFusionCfg394.py')),'--legacy-ini',str(old),'--description',str(spec),'--out',str(out),'--report',str(root/'report.json')],capture_output=True)
            self.assertNotEqual(p.returncode,0);self.assertEqual(out.read_bytes(),b'preserve');self.assertEqual(old.read_bytes(),b'[FOG]\nVolumetricFog=1\n')
            self.assertFalse((root/'report.json').exists())
if __name__=='__main__':unittest.main()
