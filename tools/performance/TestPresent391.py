import csv,io,unittest
import SummarizePresent313 as p
class OfficialColumns(unittest.TestCase):
 def fixture(self):
  return [dict(Application='GTAIV.exe',ProcessID='7',SwapChainAddress='0x1234',Runtime='DXGI',TimeInSeconds=str(i*.02),msBetweenPresents='20',msUntilDisplayed='1') for i in range(5)]
 def encode(self,rows):
  out=io.StringIO();w=csv.DictWriter(out,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows);return out.getvalue().encode()
 def test_official_v1_schema_and_seconds(self):
  m=p.metrics(self.encode(self.fixture()),'seconds');self.assertEqual(m['average_present_fps'],50);self.assertEqual(m['endpoint_span_seconds'],.08)
 def test_ambiguous_schema_refused(self):
  rows=self.fixture()
  for r in rows:r['PresentRuntime']='D3D9'
  with self.assertRaisesRegex(ValueError,'Mixed PresentMon'):p.metrics(self.encode(rows),'seconds')
 def test_multiple_swapchains_refused(self):
  rows=self.fixture();rows[2]['SwapChainAddress']='0x5678'
  with self.assertRaisesRegex(ValueError,'swapchain'):p.metrics(self.encode(rows),'seconds')
 def test_missing_interval_column_refused(self):
  rows=self.fixture()
  for r in rows:del r['msBetweenPresents']
  with self.assertRaises(ValueError):p.metrics(self.encode(rows),'seconds')
if __name__=='__main__':unittest.main()
