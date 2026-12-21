"""Generate LOG, 10^x, y^x reference from original HP-15C in Nonpareil.
Usage: trace_power.py trace_enter trace_gshift ROM NCD output.zip
The enter harness sends ENTER for E; gshift harness sends g for E.
"""
import csv, io, json, random, subprocess, sys, zipfile, collections
enter, shift, rom, ncd, dest = sys.argv[1:]
rng = random.Random(101515)
def randnum(exps):
    return f'{rng.randrange(1,10)}.{rng.randrange(10**9):09d}'+('-' if rng.randrange(2) else '')+('e'+str(abs(e))+('-' if e<0 else '') if (e:=rng.choice(exps)) else '')
edge=['0','1','1-','2','2-','10','10-','.1','.1-','1.000000001','1.000000002','9.999999999e1-','9.999999998e1-','9.999999999','9.999999999-','1e99','1-e99','1e99-','1-e99-','99','99-','100','100-','99.99999999','100.0000001','99.99999999-','100.0000001-','99.99999998','99.99999998-']
unary = edge+[randnum([-99,-10,-3,-1,0,1,2,3,10,99]) for _ in range(120)]
pairs = [(y,x) for y in edge[:19] for x in ['0','1','2','3','2-','3-','.5','.5-','1e99','1e99-','1e2','1e1','1.234567890','9.999999999e9','1e10']]
pairs += [(randnum([-99,-8,-1,0,1,8,99]),randnum([-99,-8,-1,0,1,2,8,99])) for _ in range(200)]
pairs += [(y,x) for y in ['1.000000001','9.999999999e1-','1.000000002','9.999999998e1-'] for x in ['1e8','1e9','1e10','1-e8','1-e9','1-e10','1e99','1-e99']]
fields=['pc','A','B','C','M','N','p','q','decimal','carry']
results=[];counts=collections.Counter()
for op,inputs in [('log10',[(None,x) for x in unary]),('exp10',[(None,x) for x in unary]),('pow',pairs)]:
 for y,x in dict.fromkeys(inputs):
    keys=(y+'E' if y is not None else '')+x+('E' if op=='log10' else '')
    p=subprocess.run([shift if op=='log10' else enter,rom,ncd,keys,'c3' if y is not None else '73'],capture_output=True,text=True,check=True)
    rows=list(csv.DictReader(io.StringIO(p.stdout)))
    entry={'log10':'0f89','exp10':'0ebb','pow':'1286'}[op]
    i=next(i for i,r in enumerate(rows) if r['pc']==entry)
    r=rows[i]
    rec={'op':op,'keys':keys,'x':r['C']}
    if y is not None: rec['y']=next(r['A'] for r in rows[i:] if r['pc']=='128e')
    if any(r['pc']=='0fa8' for r in rows[i:]):
        rec['status']=5;rec['flag9']=False
    else:
        j=next(j for j in range(i+1,len(rows)) if rows[j]['pc']=='1159' and rows[j]['stk0']=='1002')
        z=next(j for j in range(j+1,len(rows)) if rows[j]['pc']=='1002')
        rec['result']=rows[z]['C']
        rec['raw']=rows[j]['C']
        rec['flag9']=next(r for r in rows[z:] if r['pc']=='1004')['carry']=='1'
        rec['status']=3 if rec['flag9'] else 4 if any(r['pc']=='1167' for r in rows[j:z]) else 0
    if op!='pow':
        end=next(j for j in range(i+1,len(rows)) if rows[j]['pc'] in (rows[i]['stk0'],'0fa8'))
        rec['rows']=[{f:r[f] for f in fields} for r in rows[i:end+1]]
    results.append(rec);counts[op,rec['status']]+=1
print(dict(counts))
with zipfile.ZipFile(dest,'w',zipfile.ZIP_DEFLATED,compresslevel=6) as z:
 z.writestr('traces.json',json.dumps(results,separators=(',',':')))
