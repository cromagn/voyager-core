"""Differential replay against Nonpareil key traces, using native C arithmetic."""
import csv, ctypes as C, subprocess, sys, random, pathlib, io, collections
ROOT=pathlib.Path(__file__).resolve().parent
class State(C.Structure):
    _fields_=[(x,C.c_uint64) for x in ('a','b','c','m','n')]+[('p',C.c_uint8),('q',C.c_uint8),('select_q',C.c_bool),('decimal',C.c_bool),('carry',C.c_bool)]
CB=C.CFUNCTYPE(None,C.c_uint,C.POINTER(State),C.c_void_p)
lib=C.CDLL(str(ROOT.parents[2]/'libhpcore.so'))
for f in (lib.hp_mul_rom,lib.hp_div_rom):
    f.argtypes=[C.POINTER(State),CB,C.c_void_p];f.restype=C.c_int
def tup(r):
    return tuple(int(r[x],16) for x in ('pc','A','B','C','M','N'))+tuple(int(r[x]) for x in ('p','q','decimal','carry'))
def snap(pc,s):
    return (pc,s.a,s.b,s.c,s.m,s.n,s.p,s.q,int(s.decimal),int(s.carry))
def validate(rows,op):
    entry='0ee1' if op=='17' else '0f5f'
    starts=[i for i,r in enumerate(rows) if r['pc']==entry]
    if not starts:raise AssertionError('no entry')
    i=starts[0];r=rows[i];ret=r['stk0']
    end=next(j for j in range(i+1,len(rows)) if rows[j]['pc']==ret or (op=='12' and rows[j]['pc']=='0fa8'))
    s=State(*[int(r[x],16) for x in ('A','B','C','M','N')],int(r['p']),int(r['q']),False,bool(int(r['decimal'])),bool(int(r['carry'])))
    seen=[]
    @CB
    def obs(pc,p,ctx):seen.append(snap(pc,p.contents))
    status=(lib.hp_mul_rom if op=='17' else lib.hp_div_rom)(C.byref(s),obs,None)
    exp=[tup(r) for r in rows[i:end]]
    if seen!=exp:
        for index,(a,b) in enumerate(zip(seen,exp)):
            if a!=b: raise AssertionError(f'mismatch {index}: C {a!r} ROM {b!r}')
        raise AssertionError(f'length {len(seen)} != {len(exp)}')
    if snap(int(rows[end]['pc'],16),s)!=tup(rows[end]):raise AssertionError('final state differs')
    return len(seen),status,f'{s.c:014x}'
def main():
    np=pathlib.Path(sys.argv[1] if len(sys.argv)>1 else '/tmp/nonpareil')
    exe=ROOT/'trace_nut'
    subprocess.run(['cc','-O2','-I',str(np/'src'),str(ROOT/'muldiv_trace.c'),*[str(np/'src'/f) for f in ('proc_nut.c','digit_ops.c','voyager_lcd.c','dis_nut.c')],'-o',str(exe)],check=True)
    rng=random.Random(15)
    cases=['12E34','2E3','3E2','1E7','7E1','9E9','9999999999E9999999999','1.23456789E9.87654321','12-E34','12E34-','12-E34-','0E7','7E0','0E0','1e20E3e10','1e20-E3e10','1e20E3e10-','1e99E1e99','1e99E1e99-','1e99-E1e99-','1e99E1e99','1e99E1e99']
    for _ in range(100):
        def n():
            return str(rng.randrange(1,10))+'.'+str(rng.randrange(10**9)).zfill(9)+('' if rng.random()<.5 else '-')+'e'+str(rng.randrange(0,40))+('' if rng.random()<.5 else '-')
        cases.append(n()+'E'+n())
    totals=collections.Counter();failures=[]
    with open(ROOT/'validation.csv','w') as f:
        out=csv.writer(f);out.writerow(['keys','operation','compared_instruction_states','status','output_C','result'])
        for case in dict.fromkeys(cases):
            for op in ('17','12'):
                p=subprocess.run([str(exe),str(np/'ncd/15c/15c.rom'),str(np/'ncd/15c/15c.ncd.tmpl'),case,op],capture_output=True,text=True,check=True)
                rows=list(csv.DictReader(io.StringIO(p.stdout)))
                if op=='12' and case in ('7E0','0E0'):
                    route=[r['pc'] for r in rows]
                    expected=['0f4d','0f4e','0f65','0f66','0fa8','0fa9','0faa','1385']
                    idx=route.index('0f4d')
                    if route[idx:idx+len(expected)]==expected and 'Error  0' in p.stderr:
                        totals['division_zero_rom_only']+=1
                        out.writerow([case,op,0,'Error 0','','ROM_ONLY_PASS'])
                    else:
                        failures.append((case,op,'zero error path mismatch'))
                        out.writerow([case,op,0,'','','FAIL zero error path'])
                    continue
                try:
                    count,status,result=validate(rows,op)
                    totals[op+'_cases']+=1;totals[op+'_states']+=count;totals[op+'_status'+str(status)]+=1
                    out.writerow([case,op,count,status,result,'PASS'])
                except AssertionError as e:
                    failures.append((case,op,str(e)));out.writerow([case,op,0,'','','FAIL '+str(e)])
    print(dict(totals)); print('failures',len(failures),*failures[:20],sep='\n')
    return bool(failures)
if __name__=='__main__':sys.exit(main())
