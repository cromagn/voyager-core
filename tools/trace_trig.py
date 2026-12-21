"""Generate real-mode trig reference against Nonpareil HP-15C.
Usage: trace_trig.py gshift_harness ROM NCD output.json
Harness maps E -> g key (0x78), e -> EEX, '-' -> CHS."""
import csv, io, json, random, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
shift,rom,ncd,dest=sys.argv[1:]
rng=random.Random(151511)
edge=['0','1','1-','30','30-','45','45-','60','89.99999999','90','90-','90.00000001','100','180','180-','200','270','360','400','450','720','1.570796327','1.570796326','3.141592654','6.283185307','.000000001','1e99','9.999999999e99','1e99-','1-e99','1-e99-','1e50','1e10','1e9','1e8','1e7','1e6','1e5','1e4','1e3','1e2','1e1','1e5-','1e10-','1e50-','9.999999999e99-']
for _ in range(65):
 e=rng.choice([-99,-50,-15,-9,-3,-1,0,1,2,3,7,10,50,99])
 edge.append(f'{rng.randrange(1,10)}.{rng.randrange(10**9):09d}'+('-' if rng.randrange(2) else '')+('e'+str(abs(e))+('-' if e<0 else '') if e else ''))
jobs=[(op,key,mode,x) for op,key in [('sin','70'),('cos','c0'),('tan','80')] for mode in range(3) for x in edge]
def run(job):
 op,key,mode,x=job
 p=subprocess.run([shift,rom,ncd,'E'+str(mode+7)+x,key],capture_output=True,text=True,check=True)
 rows=list(csv.DictReader(io.StringIO(p.stdout)))
 i=next(i for i,r in enumerate(rows) if r['pc']=='061f')
 r=rows[i]
 rec={'op':op,'mode':mode,'keys':x,'x':r['C']}
 if any(r['pc']=='0fa8' for r in rows[i:]):
    rec.update(status=5, flag9=False)
 else:
    j=next(j for j in range(i+1,len(rows)) if rows[j]['pc']=='1159' and rows[j]['stk0']=='1002')
    z=next(j for j in range(j+1,len(rows)) if rows[j]['pc']=='1002')
    rec['result']=rows[z]['C']
    rec['raw']=rows[j]['C']
    rec['flag9']=next(r for r in rows[z:] if r['pc']=='1004')['carry']=='1'
    rec['status']=3 if rec['flag9'] else 4 if any(r['pc']=='1167' for r in rows[j:z]) else 0
 return rec
with ThreadPoolExecutor(max_workers=8) as pool:
 results=list(pool.map(run,jobs))
json.dump(results,open(dest,'w'),indent=1)
print(len(results))
