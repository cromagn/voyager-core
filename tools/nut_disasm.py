#!/usr/bin/env python3
"""NUT ROM disassembler, v0.3. Python 3.10+, standard library only.

Input: ASCII address:word file (hexadecimal). No ROM is distributed here.
Addresses are word addresses; sparse gaps are preserved.
Reference: https://kerouanton.github.io/hp-voyager-internals/hp15c/instruction-set.html
and Eric Smith's Nonpareil NUT architecture documentation.
Historical cross-checks: ZENROM manual (1984), class 1/2 tables;
HP-41CX Programmer's Handbook, HP-IL; Systemyde NEWT manual, ENROM.
HP-41 peripherals are not assumed to be installed in Voyager hardware.
Nonpareil source cross-check: https://github.com/brouhaha/nonpareil/blob/main/src/proc_nut.c
https://github.com/brouhaha/nonpareil/blob/main/src/dis_nut.c
This is a static decoder, not a CPU emulator or a decompiler.
"""
from __future__ import annotations
import argparse
from collections import defaultdict, deque, Counter
from dataclasses import dataclass, asdict
import json
from pathlib import Path
import re
import sys
import csv

FIELDS = ("P", "X", "WP", "W", "PQ", "XS", "M", "S")
ARITH = (
    "A=0", "B=0", "C=0", "AB EX", "B=A", "AC EX", "C=B", "BC EX",
    "A=C", "A=A+B", "A=A+C", "A=A+1", "A=A-B", "A=A-1", "A=A-C", "C=C+C",
    "C=A+C", "C=C+1", "C=A-C", "C=C-1", "C=-C", "C=-C-1",
    "? B<>0", "? C<>0", "? A<C", "? A<B", "? A<>0", "? A<>C",
    "A SR", "B SR", "C SR", "A SL",
)
TMAP = (3, 4, 5, 10, 8, 6, 11, None, 2, 9, 7, 13, 1, 12, 0, None)
FIXED = {
    0x000:"NOP", 0x020:"POP STK", 0x060:"POWOFF", 0x0A0:"SEL P",
    0x0E0:"SEL Q", 0x120:"? P=Q", 0x160:"LLD", 0x1A0:"CLR ABC",
    0x1E0:"GOTO C", 0x220:"C=KEYS", 0x260:"SET HEX", 0x2A0:"SET DEC",
    0x2E0:"DISP OFF", 0x320:"DISP TOGGLE", 0x360:"? C RTN",
    0x3A0:"? NC RTN", 0x3E0:"RTN", 0x030:"DISP BLINK", 0x070:"N=C",
    0x0B0:"C=N", 0x0F0:"CN EX", 0x170:"STK=C", 0x1B0:"C=STK",
    0x230:"GOTO KEYS", 0x270:"SEL RAM", 0x2F0:"DATA=C", 0x330:"CXISA",
    0x370:"C=C|A", 0x3B0:"C=C&A", 0x3F0:"SEL PFAD",
    0x038:"C=DATA", 0x3C4:"CLR S", 0x3C8:"CLR KB", 0x3CC:"? KB",
    0x3D4:"DEC PT", 0x3DC:"INC PT", 0x058:"G=C", 0x098:"C=G",
    0x0D8:"CG EX", 0x158:"M=C", 0x198:"C=M", 0x1D8:"CM EX",
    0x258:"F=SB", 0x298:"SB=F", 0x2D8:"F<>SB", 0x358:"S=C",
    0x398:"C=S", 0x3D8:"CS EX", 0x3FC:"DISP COMPENSATION",
}
# HP-15C physical keycodes, only used in optional table annotations.
KEYS = {
    0x13:"SQRT", 0x33:"EXP", 0x73:"10^X", 0xC3:"Y^X", 0x83:"1/X",
    0x82:"CHS", 0xC2:"7", 0x72:"8", 0x32:"9", 0x12:"DIV",
    0x10:"SST", 0x30:"GTO", 0x70:"SIN", 0xC0:"COS", 0x80:"TAN",
    0x87:"EEX", 0xC7:"4", 0x77:"5", 0x37:"6", 0x17:"MUL",
    0x11:"R/S", 0x31:"GSB", 0x71:"RDN", 0xC1:"X<>Y", 0x81:"BACK",
    0x84:"ENTER", 0xC4:"1", 0x74:"2", 0x34:"3", 0x14:"SUB",
    0x18:"ON", 0x38:"F", 0x78:"G", 0xC8:"STO", 0x88:"RCL",
    0xC5:"0", 0x75:"DOT", 0x35:"SIGMA+", 0x15:"ADD",
}
# Generic NUT/HP-41 encodings; do not infer Voyager peripheral semantics.
EXTENSIONS = {0x100:"ENBANK1",0x180:"ENBANK2",0x140:"ENBANK3",
              0x1C0:"ENBANK4",0x2B0:"CLR REGS",0x040:"WRROM",0x1F0:"WPTOG"}
EXTENSIONS.update({0x200+0x40*n:f"HPIL=C {n}" for n in range(8)})


@dataclass(frozen=True)
class Insn:
    addr: int
    words: tuple[int, ...]
    mnemonic: str
    kind: str = "normal"
    target: int | None = None
    condition: str | None = None

    @property
    def next(self) -> int:
        return (self.addr + len(self.words)) & 0xFFFF

    def line(self) -> str:
        raw = " ".join(f"{w:03X}" for w in self.words)
        return f"{self.addr:04X}: {raw:7s}  {self.mnemonic}"

def parse_rom(text: str) -> dict[int, int]:
    rom = {}
    for lineno, line in enumerate(text.splitlines(), 1):
        line = line.split("#", 1)[0].split(";", 1)[0].strip()
        if not line:
            continue
        m = re.fullmatch(r"([0-9a-fA-F]{1,4})\s*:\s*([0-9a-fA-F]{1,3})", line)
        if not m:
            raise ValueError(f"line {lineno}: expected hexadecimal address:word")
        a, w = (int(s, 16) for s in m.groups())
        if w > 0x3FF:
            raise ValueError(f"line {lineno}: word exceeds 10 bits")
        if a in rom:
            raise ValueError(f"line {lineno}: duplicate address {a:04X}")
        rom[a] = w
    if not rom:
        raise ValueError("empty ROM")
    return rom

def decode(rom: dict[int, int], a: int) -> Insn:
    w = rom[a]
    def make(s, kind="normal", target=None, cond=None, words=(w,)):
        return Insn(a, words, s, kind, target, cond)
    category = w & 3
    if category == 2:
        return make(f"{ARITH[w >> 5]} {FIELDS[(w >> 2) & 7]}")
    if category == 3:
        offset = w >> 3
        if offset & 0x40:
            offset -= 0x80
        t = (a + offset) & 0xFFFF
        c = "C" if w & 4 else "NC"
        return make(f"J{c} {t:04X}", "branch", t, c)
    if category == 1 or w == 0x130:
        following = (a + 1) & 0xFFFF
        if following not in rom:
            return make(f".WORD {w:03X} ; missing second word", "truncated")
        v = rom[following]
        if w == 0x130:
            return make(f"LDI {v:03X}", words=(w, v))
        t = (w >> 2) | ((v & 0x3FC) << 6)
        c = "C" if v & 1 else "NC"
        k = "jump" if v & 2 else "call"
        return make(f"?{c} {'GOTO' if k == 'jump' else 'GOSUB'} {t:04X}",
                    k, t, c, (w, v))
    if w in FIXED:
        if w == 0x3E0:
            return make(FIXED[w], "return")
        if w in (0x360, 0x3A0):
            return make(FIXED[w], "cond_return", cond="C" if w == 0x360 else "NC")
        if w in (0x1E0, 0x230):
            return make(FIXED[w], "indirect")
        if w == 0x060:
            return make(FIXED[w], "stop")
        return make(FIXED[w])
    if w in EXTENSIONS:
        return make(EXTENSIONS[w] + " ; model-dependent", "extension")
    n, low = w >> 6, w & 0x3F
    if low == 0x10:
        return make(f"LC {n:X}")
    if low == 0x28:
        return make(f"REG=C {n:X}")
    if low == 0x38:
        return make(f"C=REG {n:X}")
    if low == 0x24:
        return make(f"SELPF {n:X}", "peripheral")
    k = TMAP[n]
    family = {0x04:"S=0", 0x08:"S=1", 0x0C:"? S=1",
              0x14:"? PT=", 0x1C:"PT=", 0x2C:"? EXT", 0x3C:"RCR"}
    if low in family and k is not None:
        return make(f"{family[low]} {k}")
    return make(f".WORD {w:03X} ; no generic NUT handler", "unknown")

def successors(ins: Insn) -> list[tuple[int, str]]:
    # Conservative: never assume carry value, do not resolve computed PC.
    if ins.kind in ("branch", "jump", "call"):
        return [(ins.target, f"{ins.kind}:{ins.condition}"),
                (ins.next, "continuation" if ins.kind == "call" else "not taken")]
    if ins.kind in ("return", "stop", "indirect", "unknown", "peripheral", "extension", "truncated"):
        return []
    return [(ins.next, "fallthrough")]

def carry_after(ins):
    """Conservative output carry domain: {0}, {1}, or {0,1}."""
    w=ins.words[0]
    if w & 3 == 2:
        op=w>>5
        return {0} if op<=8 or op>=28 else {0,1}
    if ins.kind=="normal":
        # Known non-testing instructions clear carry. Keep external effects
        # and pointer/status tests conservative.
        if (ins.mnemonic.startswith("?") or w in (0x160,0x220,0x330)
                or w==0x3FC):
            return {0,1}
        return {0}
    return {0,1}

def trace_static(rom, entries, *, prune=False, data=frozenset()):
    # Carry is a small abstract domain. A new incoming carry value causes
    # another visit, avoiding loss of paths at joins. Return-stack behavior
    # is intentionally approximated by a call continuation with unknown carry.
    pending=deque((a,c) for a in entries for c in (0,1))
    seen=set()
    decoded, edges, missing = {}, set(), set()
    while pending:
        a,c=pending.popleft()
        if (a,c) in seen: continue
        seen.add((a,c))
        if a not in rom or a in data:
            missing.add(a)
            continue
        ins=decoded[a]=decode(rom,a)
        if len(ins.words)==2 and ((a+1)&0xFFFF) in data:
            decoded[a]=Insn(a,(ins.words[0],),f".WORD {ins.words[0]:03X} ; operand marked data","truncated")
            continue
        for t,k in successors(ins):
            if prune and ins.condition:
                wanted=int(ins.condition=="C")
                if ins.kind in ("branch","jump","call") and k.startswith(ins.kind+":") and c!=wanted:
                    continue
                if k=="not taken" and c==wanted: continue
                if ins.kind=="cond_return" and c==wanted: continue
            edges.add((a,t,k))
            if k=="continuation":
                next_c={0,1}
            elif ins.kind in ("branch","jump","call","cond_return"):
                next_c={0}
            else:
                next_c=carry_after(ins) if prune else {0,1}
            for nc in next_c: pending.append((t,nc))
    return decoded, sorted(edges), missing

# Partial abstract interpreter. Only C[6:3] and the return stack are
# tracked, not the numerical registers. None means unknown, not zero.
def c_address_after(ins, ca, mode):
    w=ins.words[0]
    if w&3==2:
        op,field=w>>5,(w>>2)&7
        writes_c={2,5,6,7,15,16,17,18,19,20,21,30}
        if op not in writes_c or field in (1,5,7): return ca
        if op==2 and field in (3,6): return 0
        if ca is not None and mode=="HEX" and field in (3,6) and op in (17,19):
            # For W, arithmetic can propagate from the unknown exponent;
            # only M begins at nibble 3, so only M is exact.
            if field==6: return (ca+(1 if op==17 else -1))&0xFFFF
        return None
    if w in (0x1A0,): return 0
    if w in (0x098,0x0D8,0x198,0x1D8,0x0B0,0x0F0,0x220,0x370,0x3B0):
        return None
    if (w&0x3F) in (0x38,0x10,0x3C) and w!=0x3FC:
        return None
    # CXISA/LDI modify C.x only; status writes likewise do not touch C[6:3].
    return ca

def hp15c_dispatch(rom):
    seq=[0x04E,0x220,0x330,0x05A,0x1BC,0x170,0x2E0,0x3E0]
    return all(rom.get(0x89+j)==w for j,w in enumerate(seq))

def contextual(rom, entries, *, data=frozenset(), limit=200000, hp=False):
    """Bounded call/return-aware exploration; numerical registers abstract.
    Unknown indirect targets are explicit stops; not an execution trace."""
    q=deque((a,c,(None,)*4,None,None) for a in entries for c in (0,1))
    seen=set(); decoded={}; es=set(); missing=set(); reads=set(); stops=set()
    dispatch=hp and hp15c_dispatch(rom)
    while q and len(seen)<limit:
        a,c,st,ca,mode=q.popleft()
        state=(a,c,st,ca,mode)
        if state in seen: continue
        seen.add(state)
        if a not in rom or a in data:
            missing.add(a);continue
        i=decoded[a]=decode(rom,a)
        w=i.words[0]
        if len(i.words)==2 and ((i.next-1)&0xFFFF) in data:
            stops.add((a,"operand excluded"));continue
        def add(t,k,cs=(0,),ss=st,cc=ca,mm=mode,origin=a):
            es.add((origin,t,k))
            for z in cs: q.append((t,z,ss,cc,mm))
        if dispatch and a==0x89:
            # Exact recognized instruction sequence: key code is placed in
            # C[4:3], CXISA reads ROM[key], C.m cleared and C rotated. STK=C
            # followed by RTN transfers to the table target while retaining
            # the first three previous return addresses; the fourth is discarded.
            # The physical key set is model-specific.
            for j in range(0x89,0x91):
                decoded[j]=decode(rom,j)
                if j<0x90: es.add((j,j+1,"dispatch sequence"))
            for k in KEYS:
                if k not in rom: continue
                target=rom[k]
                reads.add((0x8B,k,"key dispatch table"))
                # After the rotation C[6:3] contains target; RTN preserves C.
                add(target,"key dispatch",ss=st[:3]+(0,),cc=target,origin=0x90)
            continue
        if i.kind in ("branch","jump","call"):
            if c != int(i.condition=="C"):
                add(i.next,"not taken")
            elif i.kind=="call":
                # Nonpareil long-call handler returns immediately if the
                # first word at the target is zero (including unmapped ROM).
                if rom.get(i.target,0)==0:
                    add(i.next,"zero-target call returns")
                else:
                    add(i.target,"call",ss=(i.next,)+st[:3])
            else: add(i.target,i.kind)
            continue
        if i.kind in ("return","cond_return"):
            if i.kind=="cond_return" and c!=int(i.condition=="C"):
                add(i.next,"not taken");continue
            if st[0] is None: stops.add((a,"return with unknown stack"))
            else: add(st[0],"return",ss=st[1:]+(0,))
            continue
        if w==0x020:
            add(i.next,"pop stack",ss=st[1:]+(0,));continue
        if w==0x1B0:
            add(i.next,"C=STK",ss=st[1:]+(0,),cc=st[0]);continue
        if w==0x170:
            add(i.next,"STK=C",ss=(ca,)+st[:3]);continue
        if w==0x1E0:
            if ca is None: stops.add((a,"unknown C target"))
            else: add(ca,"GOTO C")
            continue
        if w==0x230:
            if hp:
                for k in KEYS: add((i.next&0xFF00)|k,"GOTO KEYS")
            else: stops.add((a,"unknown keyboard target"))
            continue
        if w==0x330:
            if ca is not None: reads.add((a,ca,"CXISA abstract address"))
            else: stops.add((a,"unresolved CXISA address"))
        if i.kind in ("stop","unknown","extension","peripheral","truncated"):
            stops.add((a,i.kind));continue
        mm="HEX" if w==0x260 else ("DEC" if w==0x2A0 else mode)
        add(i.next,"fallthrough",carry_after(i),cc=c_address_after(i,ca,mode),mm=mm)
    return decoded,sorted(es),missing,{"states":len(seen),"pending_states":len(q),
          "reads":sorted(reads),"stops":sorted(stops),"limit":limit}

def table_notes(rom):
    notes=defaultdict(list)
    if hp15c_dispatch(rom):
        for k,name in KEYS.items():
            if k in rom: notes[k].append(f"key dispatch word: {name} -> {rom[k]:04X}")
    # Documented diagnostic key sequence. Check exact set and length, not
    # just the shape of the data. A ROM word can have more than one role.
    seq=[rom.get(a) for a in range(0x2DA,0x302)]
    if Counter(seq)==Counter(list(KEYS)+[0x84]):
        for a,k in zip(range(0x2DA,0x302),seq):
            notes[a].append("diagnostic keycode table: "+KEYS[k])
    return notes

def subroutine_rows(decoded, edges, labels):
    calls=defaultdict(set)
    for a,b,k in edges:
        if k=="call" or k.startswith("call:"): calls[b].add(a)
    for t in sorted(calls):
        yield (f"{t:04X}"," | ".join(labels.get(t,[])) or f"SUB_{t:04X}",
               len(calls[t])," ".join(f"{a:04X}" for a in sorted(calls[t])),
               "decoded" if t in decoded else "not decoded")

def address_range(value):
    parts=value.split("-")
    if len(parts)>2: raise argparse.ArgumentTypeError("expected HEX or HEX-HEX")
    try:
        lo=int(parts[0],16); hi=int(parts[-1],16)
        if not 0<=lo<=hi<=0xFFFF: raise ValueError()
    except ValueError as exc:
        raise argparse.ArgumentTypeError("invalid address range") from exc
    return range(lo,hi+1)

def key_labels(rom):
    labels=defaultdict(list)
    for k,name in sorted(KEYS.items()):
        if k in rom and rom[k] in rom:
            labels[rom[k]].append("KEY_"+name)
    return dict(labels)

def opcode_inventory():
    for w in range(1024):
        # Long instructions have an arbitrary second word here, not a real target.
        ins=decode({0:w,1:0},0)
        if w&3==1: desc="LONG BRANCH/CALL (requires operand)"
        elif w==0x130: desc="LDI (requires operand)"
        elif w&3==3: desc=f"J{ins.condition} {((w>>3)-128 if w&0x200 else w>>3):+d}"
        else: desc=ins.mnemonic
        print(f"{w:03X}  {ins.kind:12s}  {desc}")

def linear(rom, start=0, end=0xFFFF):
    decoded, consumed = {}, set()
    for a in sorted(rom):
        if not start <= a <= end or a in consumed:
            continue
        ins = decoded[a] = decode(rom, a)
        if len(ins.words) == 2:
            consumed.add((a+1)&0xFFFF)
    return decoded

def checksum(rom, start, end):
    if any(a not in rom for a in range(start, end+1)):
        return None
    s = 0xC00
    for a in range(start, end+1):
        t = s + rom[a]
        s = t & 0xFFF
        if t > 0xFFF:
            s = (s + 0xC01) & 0xFFF
    return s

def write_dot(path, decoded, edges, entries):
    with open(path, "w", encoding="utf-8") as f:
        f.write("digraph NUT {\n  node [shape=box,fontname=monospace];\n")
        for a, ins in sorted(decoded.items()):
            label = json.dumps(ins.line())
            attr = ",style=filled,fillcolor=lightblue" if a in entries else ""
            f.write(f'  n{a:04X} [label={label}{attr}];\n')
        for s,t,k in edges:
            if t not in decoded:
                f.write(f'  n{t:04X} [label="{t:04X} unmapped",style=dashed];\n')
            if k == "fallthrough":
                f.write(f'  n{s:04X} -> n{t:04X};\n')
            else:
                f.write(f'  n{s:04X} -> n{t:04X} [label="{k}"];\n')
        f.write("}\n")

def selftest():
    # Selected independent fragments transcribed from the user-supplied dump.
    rom = parse_rom("""
0000:1cf
0001:04e
0002:270
0003:238
0004:2ee
0005:10f
0006:041
0007:0a0
0008:121
0009:00c
0013:179
0175:166
0176:166
0177:166
0178:166
0179:1f8
017a:0fc
017b:194
017c:11f
017d:2d4
017e:137
017f:254
0180:127
0181:294
0182:117
0183:154
0184:11f
0185:314
0186:10f
0187:214
0188:033
0189:2f6
018a:0d3
018b:2d0
018c:116
018d:0d3
018e:2f6
018f:067
0190:2cc
0191:063
0192:3e6
0193:016
0194:176
0195:176
0196:386
0197:048
0198:084
0199:25c
019a:053
019b:2cc
019c:3b3
019d:25c
019e:023
019f:0cc
01a0:03f
01a1:11c
01a2:085
01a3:0a8
01a4:2c4
01a5:071
01a6:006
01a7:21c
01a8:3e3
0351:130
0352:004
2a21:044
2a22:3e6
2a23:016
2a24:386
2a25:04b
2a26:089
2a27:0a8
2a28:088
2a29:3e0
""")
    cases = {
        0x0000: ("JC 0039", 0x0039),
        0x0006: ("?NC GOSUB 2810", 0x2810),
        0x0008: ("?NC GOSUB 0348", 0x0348),
        0x0175: ("A=A+1 X", None),
        0x0179: ("C=REG 7", None),
        0x017A: ("RCR 10", None),
        0x017B: ("? PT= 11", None),
        0x017C: ("JC 019F", 0x019F),
        0x017E: ("JC 01A4", 0x01A4),
        0x0188: ("JNC 018E", 0x018E),
        0x01A2: ("?NC GOSUB 2A21", 0x2A21),
        0x0351: ("LDI 004", None),
    }
    for a, (s,t) in cases.items():
        i = decode(rom,a)
        assert (i.mnemonic,i.target)==(s,t), (a,i,s,t)
    assert decode({0x10:0x3FB},0x10).target==0xF
    assert decode({0xFFFF:0x00B},0xFFFF).target==0
    assert decode({0x10:0x130},0x10).kind=="truncated"
    assert checksum({0:1},0,0)==0xC01
    assert checksum({0:0x3FF,1:1},0,1)==0xC01
    assert checksum({0:1},0,1) is None
    assert 0x0352 not in linear(rom,0x0351,0x0352)
    decoded,edges,missing = trace_static(rom,[0x0179])
    assert 0x019F in decoded and 0x2A21 in decoded
    assert (0x017C,0x019F,"branch:C") in edges
    for invalid in ("0010:400","0010:001\n0010:002","bad"):
        try: parse_rom(invalid)
        except ValueError: pass
        else: raise AssertionError(invalid)
    # Carry pruning: clear C unconditionally, then JC is impossible.
    tiny={0:0x04E,1:0x017,2:0x3E0,3:0x3E0}
    d,e,m=trace_static(tiny,[0],prune=True)
    assert 3 not in d and 2 in d
    assert 3 in trace_static(tiny,[0])[0]
    assert 2 not in trace_static(tiny,[0],data={2})[0]
    assert decode({0:0x140},0).kind=="extension"
    assert key_labels(rom)[0x179]==["KEY_SQRT"]
    mini={0:0x04E,1:0x029,2:0,3:0x3E0,10:0x1B0,11:0x330,12:0x170,13:0x3E0}
    d,e,m,info=contextual(mini,[0])
    assert (11,3,"CXISA abstract address") in info["reads"]
    assert (13,3,"return") in e
    assert decode({0:0x174},0).kind=="unknown"
    assert decode({0:0x040},0).kind=="extension"
    # Exhaustive encoding coverage: every word accepted or explicitly flagged.
    counts=defaultdict(int)
    for w in range(1024):
        counts[decode({0:w,1:0},0).kind]+=1
    print("SELFTEST OK — 12 reference decodes, branch boundaries, checksum,")
    print("parser errors, operand handling, static flow, carry pruning, data exclusion, stack-aware calls, ROM reads, all 1024 first words.")
    print("Encoding categories:",dict(sorted(counts.items())))
    print("\nSample from the supplied ROM:")
    for a in range(0x0175,0x017F):
        print(decode(rom,a).line())

def main():
    p=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("rom",nargs="?",type=Path)
    p.add_argument("--entry",action="append",type=lambda s:int(s,16),default=[],
                   help="hexadecimal starting PC; repeat for multiple entry points")
    p.add_argument("--start",type=lambda s:int(s,16),default=0,help="linear start (hex)")
    p.add_argument("--end",type=lambda s:int(s,16),default=0xFFFF,help="linear end (hex)")
    p.add_argument("--checksum",action="store_true",help="verify two HP-15C ROM areas")
    p.add_argument("--keys",action="store_true",help="print selected HP-15C key dispatch entries")
    p.add_argument("--dot",type=Path,help="export instruction-level static graph (requires --entry)")
    p.add_argument("--json",type=Path,help="export decoded instructions, edges and xrefs")
    p.add_argument("--selftest",action="store_true")
    p.add_argument("--hp15c",action="store_true",help="seed static traversal with reset and known key entries")
    p.add_argument("--prune-carry",action="store_true",help="prune provably impossible carry branches; experimental")
    p.add_argument("--data",action="append",type=address_range,default=[],help="exclude user-confirmed data range HEX-HEX; repeatable")
    p.add_argument("--all-words",action="store_true",help="show unvisited raw words separately")
    p.add_argument("--context",action="store_true",help="bounded stack-aware traversal with partial indirect resolution")
    p.add_argument("--state-limit",type=int,default=200000)
    p.add_argument("--compare-static",action="store_true",help="also show carry-pruned static-only code, clearly marked")
    p.add_argument("--tables",type=Path,help="export recognized ROM table/read annotations as CSV")
    p.add_argument("--subroutines",type=Path,help="export observed call targets and cross-references as CSV")
    p.add_argument("--opcode-map",action="store_true",help="print all 1024 first-word encodings")
    args=p.parse_args()
    if args.opcode_map:
        opcode_inventory()
        return
    if args.selftest:
        selftest()
        if args.rom is None: return
    if args.rom is None: p.error("specify ROM file or --selftest")
    if args.dot and not (args.entry or args.hp15c): p.error("--dot requires --entry or --hp15c")
    if (args.data or args.all_words or args.prune_carry or args.context) and not (args.entry or args.hp15c): p.error("static options require --entry or --hp15c")
    try:
        rom=parse_rom(args.rom.read_text(encoding="utf-8-sig"))
    except (OSError,ValueError) as e:
        p.error(str(e))
    print(f"; {len(rom)} words loaded; {min(rom):04X}..{max(rom):04X}")
    if args.checksum:
        for lo,hi in [(0,0x17FF),(0x2000,0x37FF)]:
            s=checksum(rom,lo,hi)
            print(f"; {lo:04X}..{hi:04X} checksum: "+
                  ("incomplete" if s is None else f"{s:03X} ({'PASS' if s==0xC01 else 'FAIL'})"))
    if args.keys:
        for k,name in sorted(KEYS.items()):
            if k in rom: print(f"; KEY {name:<6} {k:04X} -> {rom[k]:04X} (table word)")
    labels=key_labels(rom) if args.hp15c or args.keys else {}
    if args.hp15c:
        args.entry=list(dict.fromkeys(args.entry+[0]+list(labels)))
    excluded={a for r in args.data for a in r}
    info=None
    context_addresses=set()
    if args.compare_static and not args.context: p.error("--compare-static requires --context")
    if args.state_limit < 1: p.error("--state-limit must be positive")
    if args.context:
        decoded,edges,missing,info=contextual(rom,args.entry,data=excluded,limit=args.state_limit,hp=args.hp15c)
        context_addresses=set(decoded)
        print(f"; Context states: {info['states']}; pending at limit: {info['pending_states']}")
        print(f"; Context instruction count: {len(context_addresses)}")
        if args.compare_static:
            other,oe,om=trace_static(rom,args.entry,prune=True,data=excluded)
            print(f"; Static-only instruction count: {len(other.keys()-context_addresses)}")
            print("; [CTX] = context-explored; [STATIC] = static-only candidate, not confirmed.")
            decoded={**other,**decoded}
            edges=sorted(set(edges)|set(oe)); missing|=om
    elif args.entry:
        decoded,edges,missing=trace_static(rom,args.entry,prune=args.prune_carry,data=excluded)
    else:
        print("; Linear listing: tables may be misidentified as instructions.")
        decoded=linear(rom,args.start,args.end)
        edges=[(a,t,k) for a,i in decoded.items() for t,k in successors(i)]
        missing=set()
    notes=table_notes(rom) if args.hp15c or args.keys else {}
    if info:
        for reader,a,k in info["reads"]:
            if a in rom and k!="key dispatch table": notes.setdefault(a,[]).append(f"ROM read from {reader:04X}")
    if args.tables:
        with args.tables.open("w",newline="",encoding="utf-8") as f:
            writer=csv.writer(f);writer.writerow(["address","word","annotation"])
            for a,items in sorted(notes.items()):
                for note in items: writer.writerow([f"{a:04X}",f"{rom[a]:03X}",note])
    subrows=list(subroutine_rows(decoded,edges,labels))
    sym={int(row[0],16):row[1] for row in subrows}
    if args.subroutines:
        with args.subroutines.open("w",newline="",encoding="utf-8") as f:
            writer=csv.writer(f);writer.writerow(["address","label","caller_count","callers","status"]);writer.writerows(subrows)
    refs=defaultdict(list)
    for a,i in decoded.items():
        if i.target is not None: refs[i.target].append(a)
    for a,i in sorted(decoded.items()):
        if a in labels:
            print("; "+" | ".join(labels[a]))
        elif a in sym:
            print(sym[a]+":")
        text=i.line()
        if args.compare_static: text+=" ; [CTX]" if a in context_addresses else " ; [STATIC]"
        if a in refs:
            text+=" ; xref "+",".join(f"{x:04X}" for x in refs[a])
        if a in notes: text+=" ; "+", ".join(notes[a])
        if i.target in sym: text+=" ; "+sym[i.target]
        print(text)
    if info:
        print(f"; Context stop/unknown sites: {len(info['stops'])}; ROM read references: {len(info['reads'])}")
        for a,k in info["stops"]: print(f"; {a:04X}: {k}")
    if missing: print("; Missing or excluded targets: "+", ".join(f"{x:04X}" for x in sorted(missing)))
    occupied={((a+j)&0xFFFF) for a,i in decoded.items() for j in range(len(i.words))}
    if args.all_words:
        print("; UNVISITED WORDS: not proven data or code")
        for a,w in sorted(rom.items()):
            if a not in occupied:
                note="user-declared data" if a in excluded else (f"key table {KEYS[a]}" if a in KEYS and (args.hp15c or args.keys) else "unvisited")
                print(f"{a:04X}: {w:03X}      .WORD {w:03X} ; {note}"+(" ; "+", ".join(notes[a]) if a in notes else ""))
    print(f"; Coverage: {len(occupied & rom.keys())}/{len(rom)} words considered as code/operands.")
    counts=Counter(i.words[0] for i in decoded.values() if i.kind=="unknown")
    if counts: print("; Unknown opcodes reached: "+", ".join(f"{w:03X} x{n}" for w,n in counts.most_common()))
    if args.entry:
        # Warn when distinct paths interpret an address as both opcode and operand.
        overlaps={((a+1)&0xFFFF) for a,i in decoded.items() if len(i.words)==2} & decoded.keys()
        if overlaps: print("; Ambiguous instruction/operand addresses: "+
                           ", ".join(f"{x:04X}" for x in sorted(overlaps)))
    print(f"; Instructions: {len(decoded)}; unresolved/unknown: "+
          str(sum(i.kind in ("unknown","peripheral","extension","indirect","truncated") for i in decoded.values())))
    if args.dot: write_dot(args.dot,decoded,edges,args.entry)
    if args.json:
        payload={"mode":"static" if args.entry else "linear","entries":args.entry,
                 "instructions":[asdict(i) for _,i in sorted(decoded.items())],
                 "edges":edges,"xrefs":dict(refs),"unmapped_or_excluded":sorted(missing),
                 "unvisited":sorted(rom.keys()-occupied),"key_labels":labels,"carry_pruning":args.prune_carry or args.context,"context":info,"context_addresses":sorted(context_addresses),"table_notes":notes,"subroutines":subrows}
        args.json.write_text(json.dumps(payload,indent=2),encoding="utf-8")
if __name__=="__main__":
    main()
