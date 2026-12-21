"""Independent integer oracle for all native ALU opcodes."""
from test_core import State, S, setup, ranges, word, val, encoded
import ctypes as C
import random

alu = setup('nut_alu', [S, C.c_int, C.c_int], C.c_bool)
opcode = setup('nut_alu_opcode', [S, C.c_uint], C.c_bool)
MASK = (1 << 56)-1
rng = random.Random(1603)

def check(s, op, f):
    lo, hi = ranges(s.p,s.q,s.select_q)[f]
    shift = lo*4
    bits = 4*(hi-lo+1)
    mask = ((1<<bits)-1)<<shift
    base = 10 if s.decimal else 16
    mod = base**(hi-lo+1)
    original = [s.a,s.b,s.c]
    a,b,c = [val((x & mask)>>shift,base) for x in original]
    exp = [a,b,c]
    carry = False
    if op <= 2: exp[op] = 0
    elif op == 3: exp[:2] = [b,a]
    elif op == 4: exp[1] = a
    elif op == 5: exp[0],exp[2] = c,a
    elif op == 6: exp[2] = b
    elif op == 7: exp[1],exp[2] = c,b
    elif op == 8: exp[0] = c
    elif 9 <= op <= 21:
        result = [a+b,a+c,a+1,a-b,a-1,a-c,2*c,a+c,c+1,a-c,c-1,-c,-c-1][op-9]
        exp[0 if op < 15 else 2] = result % mod
        carry = not 0 <= result < mod
    elif 22 <= op <= 27:
        carry = [b!=0,c!=0,a<c,a<b,a!=0,a!=c][op-22]
    elif op <= 30: exp[op-28] //= base
    else: exp[0] = a*base % mod
    expected = [(x&~mask)|(encoded(v,base)<<shift) for x,v in zip(original,exp)]
    metadata = (s.m,s.n,s.p,s.q,s.select_q,s.decimal)
    s2 = State.from_buffer_copy(s)
    assert opcode(C.byref(s), (op<<5)|(f<<2)|2)
    assert [s.a,s.b,s.c]==expected and s.carry==carry,(op,f,base,original,expected,s.a,s.b,s.c,s.carry)
    assert metadata == (s.m,s.n,s.p,s.q,s.select_q,s.decimal)
    assert alu(C.byref(s2), op, f)
    assert bytes(s2)==bytes(s)

def native_tests():
    cases=0
    for base in (10,16):
        for op in range(32):
            for f in range(8):
                for _ in range(256):
                    s = State(a=word(base),b=word(base),c=word(base),m=word(16),n=word(16),p=rng.randrange(14),q=rng.randrange(14),select_q=bool(rng.randrange(2)),decimal=base==10,carry=bool(rng.randrange(2)))
                    check(s,op,f)
                    cases+=1
        # Exhaustive pairs for single digit, all operations, including overflow and borrow.
        for a in range(base):
            for b in range(base):
                for op in range(32):
                    check(State(a=a,b=b,c=b,p=0,decimal=base==10,carry=True),op,0)
                    cases+=1
    print(f'ALU: all 256 class-2 encodings in both bases; {cases} independent oracle cases, PASS')

def misc_tests():
    rot_map=[3,4,5,10,8,6,11,-1,2,9,7,13,1,12,0,-1]
    cases=0
    for _ in range(1000):
        a,b,c=word(16),word(16),word(16)
        for code,expected in [(0x370,c|a),(0x3b0,c&a)]:
            s=State(a=a,b=b,c=c,decimal=bool(rng.randrange(2)),carry=True)
            assert opcode(C.byref(s),code) and s.c==expected and s.a==a and s.b==b and not s.carry
            cases+=1
        for enc,n in enumerate(rot_map):
            s=State(a=a,b=b,c=c,carry=True)
            before=bytes(s)
            if n<0:
                assert not opcode(C.byref(s),0x3c+64*enc) and bytes(s)==before
            else:
                h=f'{c:014x}'
                expected=int(h[-n:]+h[:-n],16) if n else c
                assert opcode(C.byref(s),0x3c+64*enc) and s.c==expected and not s.carry
            cases+=1
        s=State(a=a,b=b,c=c,carry=True)
        for code,dec in ((0x2a0,True),(0x260,False)):
            assert opcode(C.byref(s),code) and (s.a,s.b,s.c)==(a,b,c) and s.decimal==dec and not s.carry
            cases+=1
    print(f'Logical/rotate/mode: {cases} cases, PASS')

def rejection_tests():
    s=State(a=0x9,b=0xa,c=0xff,decimal=True,carry=True)
    for code in (0x400,0x270,0x000,0x12e,0x1ce,0x22e,0x30e):
        before=bytes(s)
        assert not opcode(C.byref(s),code) and bytes(s)==before
    assert not alu(C.byref(s),32,0) and not alu(C.byref(s),0,8)
    # Decimal mode does not forbid packed nonnumeric data outside selected fields.
    s=State(a=0xabcdef9,c=0xdeadbe0,p=0,decimal=True)
    assert alu(C.byref(s),10,0) and s.a==0xabcdef9
    s=State(p=14)
    assert not opcode(C.byref(s),0x00e)
    print('Invalid encoding/state/decimal data rejection; untouched outside fields, PASS')

if __name__=='__main__':
    native_tests()
    misc_tests()
    rejection_tests()
