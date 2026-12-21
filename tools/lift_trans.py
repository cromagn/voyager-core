"""Static lift of the real EXP/LN numeric ROM region, with explicit C control flow.
Only recognized ALU/status/pointer instructions in approved numeric ranges.
Unsupported edges fail closed. No ROM image, PC dispatch or interpreter at runtime.
"""
import sys
from pathlib import Path
from nut_disasm import parse_rom,decode,TMAP,carry_after
rom=parse_rom(Path(sys.argv[1]).read_text())
ranges=[(0x06fd,0x06fe),(0x0ef8,0x0f15),(0x0f19,0x0f1f),(0x0f43,0x0f4c),(0x0f63,0x0f84),(0x109e,0x10a5),(0x10c1,0x1106),(0x1170,0x1285),(0x1294,0x1295),(0x12bd,0x1367)]
def allowed(a):return any(lo<=a<=hi for lo,hi in ranges)
domain=0x0fa8
ops='A_ZERO B_ZERO C_ZERO AB_EX B_FROM_A AC_EX C_FROM_B BC_EX A_FROM_C A_ADD_B A_ADD_C A_INC A_SUB_B A_DEC A_SUB_C C_DOUBLE C_ADD_A C_INC C_FROM_A_SUB_C C_DEC C_NEG C_NEG_MINUS_ONE B_NONZERO C_NONZERO A_LT_C A_LT_B A_NONZERO A_NE_C A_SR B_SR C_SR A_SL'.split()
fields='P X WP W PQ XS M S'.split()
def action(i):
 w=i.words[0]; n=w>>6; k=TMAP[n] if n<16 else None; lo=w&63
 if w&3==2:return f'AL({ops[w>>5]}, {fields[(w>>2)&7]});'
 if w==0x130:return f'OBS(0x{i.addr+1:04x}); s->c=(s->c & ~UINT64_C(0xfff)) | 0x{i.words[1]:03x}; s->carry=false;'
 if w in {0x158,0x198,0x1d8}:return {0x158:'s->m=s->c;',0x198:'s->c=s->m;',0x1d8:'nut_exchange(s,&s->c,&s->m,NUT_W);'}[w]+' s->carry=false;'
 if w==0x000:return 's->carry=false;'
 if w==0x3d4:return 'nut_dec_pt(s);'
 if w==0x3dc:return 'nut_inc_pt(s);'
 if lo==0x10:return f'nut_lc(s,{n});'
 if k is None:return
 if lo==0x1c:return f'nut_set_pt(s,{k});'
 if lo==0x14:return f's->carry=nut_pt(s)=={k};'
 if lo==0x04:return f't->flags &= ~(1u<<{k}); s->carry=false;'
 if lo==0x08:return f't->flags |= 1u<<{k}; s->carry=false;'
 if lo==0x0c:return f's->carry=(t->flags & (1u<<{k}))!=0;'
 if lo==0x3c:return f'nut_rotate_c(s,{k});'
def traverse(entry):
 nodes={}; calls=set(); todo=[(entry,0),(entry,1)]; visited=set(); incoming={}
 while todo:
  a,c=todo.pop()
  if (a,c) in visited or not allowed(a):continue
  visited.add((a,c))
  i=decode(rom,a)
  if i.kind=='normal' and action(i) is None:continue
  if i.kind not in ('normal','branch','jump','call','return','cond_return'):continue
  nodes[a]=i
  incoming.setdefault(a,set()).add(c)
  takes=(c==(i.condition=='C')) if i.condition else None
  if i.kind in ('branch','jump'):
   todo.append((i.target if takes else i.next,0))
  elif i.kind=='call':
   if takes and allowed(i.target):calls.add(i.target)
   if not takes or allowed(i.target):todo.append((i.next,0))
  elif i.kind=='cond_return':
   if not takes:todo.append((i.next,0))
  elif i.kind!='return':
   todo.extend((i.next,n) for n in carry_after(i))
 return nodes,calls,incoming
entries={0x1181,0x12bd};graphs={};ins={}
while entries-set(graphs):
 e=min(entries-set(graphs));g,c,inc=traverse(e);graphs[e]=g;ins[e]=inc;entries|=c
def emit(e,g):
 def jump(a):
  if a==domain:return 'return HP_MD_DOMAIN;'
  if a not in g:return 'return HP_MD_INVALID; /* outside real numeric region */'
  return f'goto L{a:04x};'
 out=[f'static hp_md_status fn{e:04x}(trans_ctx *t) {{','    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;',f'    goto L{e:04x};']
 for a,i in sorted(g.items()):
  out.append(f'L{a:04x}: /* {i.mnemonic} */')
  out.append(f'    OBS(0x{a:04x});')
  if i.kind=='normal':
   out.append('    '+action(i))
   out.append('    '+jump(i.next))
  elif i.kind=='return':out.append('    s->carry=false; return HP_MD_OK;')
  else:
   poss=ins[e][a]
   can_take=int(i.condition=='C') in poss
   can_skip=int(i.condition!='C') in poss
   if can_take and can_skip:out.append('    take='+('s->carry;' if i.condition=='C' else '!s->carry;'))
   if len(i.words)==2:out.append(f'    OBS(0x{a+1:04x});')
   out.append('    s->carry=false;')
   if i.kind=='cond_return':taken='return HP_MD_OK;'
   elif i.kind=='call':
    if i.target in entries:taken=f'rc=fn{i.target:04x}(t); if(rc!=HP_MD_OK)return rc;'
    else:taken='return HP_MD_INVALID; /* unsupported mode */'
   else:taken=jump(i.target)
   if can_take:
    out.append('    '+('if(take) { '+taken+' }' if can_skip else taken))
   if can_skip or (i.kind=='call' and can_take and i.target in entries):
    out.append('    '+jump(i.next))
 out.append('}')
 return '\n'.join(out)
print('/* Generated static C from the audited real numeric ROM regions. */')
for e in sorted(entries):print(f'static hp_md_status fn{e:04x}(trans_ctx *t);')
for e,g in sorted(graphs.items()):
 if e != 0x1362:print(emit(e,g)) # hand-structured accumulator in trans.c
