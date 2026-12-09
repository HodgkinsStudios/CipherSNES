#!/usr/bin/env python3
"""Run every cartridge archive entry, preserving exact file identity. No verdict inference from boot."""
import argparse, concurrent.futures, csv, hashlib, json, pathlib, subprocess, time
p=argparse.ArgumentParser(); p.add_argument('rom_root',type=pathlib.Path); p.add_argument('probe',type=pathlib.Path); p.add_argument('output',type=pathlib.Path); p.add_argument('--frames',type=int,default=60); p.add_argument('--workers',type=int,default=4); p.add_argument('--timeout',type=int,default=30); a=p.parse_args()
root=a.rom_root.resolve(); out=a.output.resolve(); out.mkdir(parents=True,exist_ok=True); probe=a.probe.resolve()
paths=sorted(x for x in root.rglob('*') if x.is_file() and x.suffix.lower() in {'.sfc','.smc','.fig','.swc'})
def run(item):
 i,path=item; h=hashlib.sha256(path.read_bytes()).hexdigest(); prefix=out/f'{i:03d}'; start=time.monotonic()
 try:
  q=subprocess.run([str(probe),str(path),str(a.frames),str(prefix)],capture_output=True,text=True,timeout=a.timeout); runtime=q.stdout.strip()+' '+q.stderr.strip(); code=q.returncode
 except subprocess.TimeoutExpired: runtime='TIMEOUT'; code=124
 row={'id':f'{i:03d}','name':path.name,'path':str(path.relative_to(root)),'sha256':h,'bytes':path.stat().st_size,'status':'UNVERIFIED','runtime':runtime.strip(),'exit_code':code,'frame_budget':a.frames,'seconds':round(time.monotonic()-start,3),'oracle':'Not yet adjudicated'}
 (out/f'{i:03d}.json').write_text(json.dumps(row,indent=2)+'\n'); return row
with concurrent.futures.ThreadPoolExecutor(max_workers=a.workers) as ex:
 rows=list(ex.map(run,enumerate(paths,1)))
with (out/'baseline.csv').open('w',newline='') as f:
 w=csv.DictWriter(f,fieldnames=list(rows[0])); w.writeheader(); w.writerows(rows)
print(f'{len(rows)} entries, {len({r["sha256"] for r in rows})} unique raw SHA-256 hashes')
