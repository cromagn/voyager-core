"""Static lift of the real SIN/COS/TAN numeric ROM region, with explicit C control flow.
Only recognized ALU/status/pointer instructions in approved numeric ranges.
Unsupported edges fail closed. No ROM image, PC dispatch or interpreter at runtime.
"""
import sys
from pathlib import Path
from nut_disasm import parse_rom,decode,TMAP,carry_after
rom=parse_rom(Path(sys.argv[1]).read_text())
ranges=[(0x05df,0x06ff),(0x071b,0x0723),(0x0ee5,0x0f15),(0x0f19,0x0f1f),(0x0f43,0x0f4c),(0x0f61,0x0f84),(0x0fa6,0x0fd4),(0x101e,0x1034),(0x1051,0x1052),(0x109e,0x10a5),(0x10c1,0x1106),(0x1159,0x116f),(0x201c,0x2020),(0x204d,0x204e),(0x21ff,0x2211),(0x23e0,0x23e5),(0x2804,0x280a),(0x2818,0x2828)]
def allowed(a):return any(lo<=a<=hi for lo,hi in ranges)
domain=0x0fa8
shared={
 0x0ee5:'hp_rom_mul_extended(t->s,0,0)',
 0x0eff:'(hp_rom_normalize_mantissa(t->s,0,0), HP_MD_OK)',
 0x0f63:'trig_div_prepared(t->s)',
 0x0f70:'hp_rom_div_digits(t->s,0,0)',
 0x10c1:'hp_rom_add_prepared(t->s,0,0)',
 0x0fa6:'trig_sqrt_prepared(t->s)',
}
ops='A_ZERO B_ZERO C_ZERO AB_EX B_FROM_A AC_EX C_FROM_B BC_EX A_FROM_C A_ADD_B A_ADD_C A_INC A_SUB_B A_DEC A_SUB_C C_DOUBLE C_ADD_A C_INC C_FROM_A_SUB_C C_DEC C_NEG C_NEG_MINUS_ONE B_NONZERO C_NONZERO A_LT_C A_LT_B A_NONZERO A_NE_C A_SR B_SR C_SR A_SL'.split()
fields='P X WP W PQ XS M S'.split()
def action(i):
 w=i.words[0]; n=w>>6; k=TMAP[n] if n<16 else None; lo=w&63
 if w&3==2:return f'AL({ops[w>>5]}, {fields[(w>>2)&7]});'
 if w==0x130:return f'OBS(0x{i.addr+1:04x}); s->c=(s->c & ~UINT64_C(0xfff)) | 0x{i.words[1]:03x}; s->carry=false;'
 if w in {0x158,0x198,0x1d8}:return {0x158:'s->m=s->c;',0x198:'s->c=s->m;',0x1d8:'nut_exchange(s,&s->c,&s->m,NUT_W);'}[w]+' s->carry=false;'
 if w==0x2a0:return 'nut_set_decimal(s,true);'
 if w==0x260:return 'nut_set_decimal(s,false);'
 if w==0x270:return 's->carry=false;' # local scratch bank, no address bus
 if w in (0x138,0x178,0x1b8,0x1f8):return f's->c=t->scratch[{(w>>6)-4}]; s->carry=false;'
 if w in (0x128,0x168,0x1a8,0x1e8):return f't->scratch[{(w>>6)-4}]=s->c; s->carry=false;'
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
  if (a,c) in visited or not allowed(a) or a==0x0fa8 or a in shared:continue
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
   if takes and allowed(i.target) and i.target not in shared:calls.add(i.target)
   if not takes or allowed(i.target):todo.append((i.next,0))
  elif i.kind=='cond_return':
   if not takes:todo.append((i.next,0))
  elif i.kind!='return':
   todo.extend((i.next,n) for n in carry_after(i))
 return nodes,calls,incoming
entries={0x061f};graphs={};ins={}
while entries-set(graphs):
 e=min(entries-set(graphs));g,c,inc=traverse(e);graphs[e]=g;ins[e]=inc;entries|=c
def emit(e,g):
 def jump(a):
  if a in shared:return f"return {shared[a]};"
  if a==0x0fa8:return 'return HP_MD_DOMAIN;'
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
    if i.target in shared:taken=f'rc={shared[i.target]}; if(rc!=HP_MD_OK)return rc;'
    elif i.target in entries:taken=f'rc=fn{i.target:04x}(t); if(rc!=HP_MD_OK)return rc;'
    else:taken='return HP_MD_INVALID; /* unsupported mode */'
   else:taken=jump(i.target)
   if can_take:
    out.append('    '+('if(take) { '+taken+' }' if can_skip else taken))
   if can_skip or (i.kind=='call' and can_take and (i.target in entries or i.target in shared)):
    out.append('    '+jump(i.next))
 out.append('}')
 return '\n'.join(out)
print('/* Generated static C from the audited real numeric ROM regions. */')
for e in sorted(entries):print(f'static hp_md_status fn{e:04x}(trans_ctx *t);')
for e,g in sorted(graphs.items()):
 print(emit(e,g))
