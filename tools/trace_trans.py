"""Generate real-function trace fixture from headless Nonpareil.
Usage: trace_trans.py trace_nut trace_shift ROM NCD output.zip
trace_shift is trace_nut built with g-shift input 'E' (see tracer source).
"""
import csv,io,sys,subprocess,random,collections,zipfile,json
exe,shift,rom,ncd,out=sys.argv[1:]
rng=random.Random(801515)
cases=['0','1','1-','2','2-','10','10-','.1','.1-','1.000000001','.9999999999','9.999999999','9.999999999-','1e99','1e99-','1-e99','1-e99-','1e2','1-e2','2.3e2','2.3-e2','2.31e2','2.31-e2','2.302585093e2','2.302585093-e2','2.279559242e2','2.279559242-e2','2.325610019e2','2.325610019-e2','1e3','1-e3','9.9e2','9.9-e2','1e10','1-e10','1e10-','1-e10-']
for _ in range(100):
 cases.append(str(rng.randrange(1,10))+'.'+str(rng.randrange(10**9)).zfill(9)+('-' if rng.randrange(2) else '')+'e'+str(rng.choice([0,1,2,3,4,8,9,10,20,50,98,99]))+('-' if rng.randrange(2) else ''))
# Explicit hard regions: near one, min/max exponent, small and large |x|,
# and both sides of the exponential numerical thresholds.
for delta in (1,2,3,5,9,10,11,99,100,999,9999,10000,999999):
 cases.extend([f'1.{delta:09d}',f'.{10**10-delta:010d}'])
for e in range(-99,100):
 if e%3==0:cases.append('1.234567890e'+str(abs(e))+('-' if e<0 else ''))
for _ in range(60):
 v=rng.randrange(1,2350000000)
 a=f'{v//10000000}.{v%10000000:07d}'
 cases.extend([a,a+'-'])
data=[];counts=collections.Counter()
fields=['pc','A','B','C','M','N','p','q','decimal','carry']
for op in ['exp','ln']:
 for k in dict.fromkeys(cases):
  p=subprocess.run([shift if op=='ln' else exe,rom,ncd,k+('E' if op=='ln' else ''),'33'],capture_output=True,text=True,check=True)
  rows=list(csv.DictReader(io.StringIO(p.stdout)))
  entry='1181' if op=='exp' else '12bd'
  i=next(i for i,x in enumerate(rows) if x['pc']==entry)
  ret=rows[i]['stk0']
  end=next(j for j in range(i+1,len(rows)) if rows[j]['pc'] in (ret,'0fa8'))
  status='domain' if rows[end]['pc']=='0fa8' else 'ok'
  record=dict(op=op,keys=k,rows=[{f:r[f] for f in fields} for r in rows[i:end+1]],status=status)
  if status=='ok':
   j=next(j for j in range(end+1,len(rows)) if rows[j]['pc']=='1159' and rows[j]['stk0']=='1002')
   z=next(j for j in range(j+1,len(rows)) if rows[j]['pc']=='1002')
   flag=next(r for r in rows[z:] if r['pc']=='1004')['carry']=='1'
   record['calc_result']=rows[z]['C'];record['flag9']=flag
  data.append(record);counts[op,status]+=1
print(counts)
with zipfile.ZipFile(out,'w',zipfile.ZIP_DEFLATED,compresslevel=6) as z:
 z.writestr('traces.json',json.dumps(data,separators=(',',':')))
