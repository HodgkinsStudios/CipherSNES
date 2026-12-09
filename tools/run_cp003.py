#!/usr/bin/env python3
"""CP003 diagnostic rerun driver. Run in a work directory with roms/SNES_TEST_ROMS,
source at src/CipherSNES-main and build/CipherSNES-DiagnosticProbe available.
Never changes a ROM or sets a verdict from an exit status."""
import csv,pathlib,subprocess,concurrent.futures,json,sys,hashlib
from PIL import Image
root=pathlib.Path('roms/SNES_TEST_ROMS').resolve(); rows={r['id']:r for r in csv.DictReader(open('src/CipherSNES-main/docs/baseline/TEST_ROM_BASELINE.csv'))}; out=pathlib.Path('runs').resolve(); probe=pathlib.Path('build/CipherSNES-DiagnosticProbe').resolve()
def run(spec):
 i,n=spec.split(':'); r=rows[i]; p=root/r['path']; assert hashlib.sha256(p.read_bytes()).hexdigest()==r['sha256']; pre=out/(i+'_'+n)
 try:
  q=subprocess.run([str(probe),str(p),n,str(pre)],capture_output=True,text=True,timeout=100); d=dict(id=i,frame_budget=int(n),runtime=(q.stdout+' '+q.stderr).strip(),exit_code=q.returncode)
 except subprocess.TimeoutExpired:d=dict(id=i,frame_budget=int(n),runtime='TIMEOUT',exit_code=124)
 if pre.with_suffix('.ppm').exists():Image.open(pre.with_suffix('.ppm')).save(pre.with_suffix('.png'))
 pre.with_suffix('.json').write_text(json.dumps(d));print(d,flush=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as e:list(e.map(run,sys.argv[1:]))
