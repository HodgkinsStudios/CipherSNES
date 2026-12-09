#!/usr/bin/env python3
"""Execute selected baseline probes, with raw ROM hash verification and saved evidence.
Usage: run_cp004.py --ledger CSV --rom-root extracted/SNES_TEST_ROMS --probe path --out path ID:FRAMES ...
Requires Pillow. No emulation modifications; each invocation uses an isolated save prefix.
"""
import argparse, csv, pathlib, concurrent.futures, subprocess, json, hashlib
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('--ledger',type=pathlib.Path,required=True);p.add_argument('--rom-root',type=pathlib.Path,required=True);p.add_argument('--probe',type=pathlib.Path,required=True);p.add_argument('--out',type=pathlib.Path,required=True);p.add_argument('specs',nargs='+');a=p.parse_args()
rows={x['id']:x for x in csv.DictReader(a.ledger.open())};a.out.mkdir(parents=True,exist_ok=True)
def run(spec):
 i,n=spec.split(':');r=rows[i];rom=a.rom_root/r['path'];assert hashlib.sha256(rom.read_bytes()).hexdigest()==r['sha256'];prefix=a.out/(i+'_'+n)
 assert not prefix.with_suffix('.save.srm').exists(), 'Use a fresh output prefix to avoid stale SRAM'
 try:
  q=subprocess.run([str(a.probe.resolve()),str(rom.resolve()),n,str(prefix.resolve())],capture_output=True,text=True,timeout=60);d={'id':i,'frames':int(n),'exit_code':q.returncode,'runtime':q.stdout+q.stderr}
 except subprocess.TimeoutExpired:d={'id':i,'frames':int(n),'exit_code':124,'runtime':'TIMEOUT'}
 if prefix.with_suffix('.ppm').exists():Image.open(prefix.with_suffix('.ppm')).save(prefix.with_suffix('.png'))
 prefix.with_suffix('.json').write_text(json.dumps(d));print(d,flush=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:list(ex.map(run,a.specs))
