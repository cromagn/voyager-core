"""Generate real-mode hyperbolic references against Nonpareil HP-15C.
Usage: trace_hyperbolic.py harness ROM NCD output.json
Harness maps F -> f, E -> g, H -> GTO (HYP/HYP^-1), e -> EEX, '-' -> CHS.
See tests/nonpareil/trans_trace.c for the keyboard mapping.
"""
import csv, io, json, random, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ops={'sinh':('F','70','0cbb'),'cosh':('F','c0','0cbc'),'tanh':('F','80','0cba'),
     'asinh':('E','70','0d1e'),'acosh':('E','c0','0cee'),'atanh':('E','80','0cff')}
edge=['0','1','1-','.5','.5-','2','2-','.0000001','.00000001','1e99','1e99-',
      '1-e99','1-e99-','1.000000001','.9999999999','.9999999999-','10','100',
      '230','231','1000','0.00001','1e15','1e50','5e99','9.999999999e99',
      '.9999999998','.9999999998-','1.000000002','1.000000002-','1-e14','9-e14',
      '1-e13','1-e15','9-e99','230.9516564','230.9516565','230.9516566',
      '230.9516565-','229.9999999','0.00000009999999999','0.0000001000000001']
rng=random.Random(151515)
for e in [-99,-50,-15,-14,-13,-9,-8,-7,-6,-3,-1,0,1,2,3,7,10,13,14,15,50,99]:
    for _ in range(5):
        edge.append(f'{rng.randrange(1,10)}.{rng.randrange(10**9):09d}'+
                    ('-' if rng.randrange(2) else '')+
                    ('e'+str(abs(e))+('-' if e<0 else '') if e else ''))
for _ in range(30):
    edge.append('.'+str(rng.randrange(1000000000,10000000000))+('-' if rng.randrange(2) else ''))

def main():
    harness,rom,ncd,dest=sys.argv[1:]
    def run(job):
        op,x,mode=job;prefix,key,entry=ops[op]
        p=subprocess.run([harness,rom,ncd,'E'+str(mode+7)+x+prefix+'H',key],
                         capture_output=True,text=True,check=True)
        rows=list(csv.DictReader(io.StringIO(p.stdout)))
        i=next(i for i,v in enumerate(rows) if v['pc']==entry)
        rec={'op':op,'keys':x,'mode':mode,'x':rows[i]['C']}
        z=next(j for j in range(i,len(rows)) if rows[j]['pc'] in ('1385','1002'))
        if rows[z]['pc']=='1385':
            rec.update(status=5,flag9=False)
        else:
            rec['result']=rows[z]['C']
            rec['flag9']=next(v for v in rows[z:] if v['pc']=='1004')['carry']=='1'
            rec['status']=3 if rec['flag9'] else 4 if any(v['pc']=='1167' for v in rows[i:z]) else 0
        return rec
    # Core cases in DEG; check a common subset in RAD and GRAD as well.
    jobs=[(op,x,0) for op in ops for x in edge]
    jobs += [(op,x,mode) for op in ops for mode in (1,2) for x in edge[:16]]
    with ThreadPoolExecutor(max_workers=8) as pool:
        results=list(pool.map(run,jobs))
    with open(dest,'w') as f:json.dump(results,f,indent=1)
    print(len(results))

if __name__=='__main__':main()
