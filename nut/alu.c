/* Native ALU semantics, independent of instruction fetching and CPU timing. */
#include "nut.h"

/* Native C adapter/helper (no individual ROM entry). Validate all packed register bounds and pointers.
 */
static bool valid_state(const nut_state *s)
{
    return s && s->p < 14 && s->q < 14 &&
           !((s->a | s->b | s->c | s->m | s->n) & ~NUT_MASK);
}

/* NUT arithmetic instruction family: word = (operation << 5) | (field << 2) | 2. Operation enum order follows ISA. Field selection and carry are delegated to native primitives. Examples only, not a single ROM routine.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0FCB-0FCC ---
 * 0FCB: 222      C=C+1 P
 * 0FCC: 1CE      A=A-C W
 * --- 0FCE-0FCF ---
 * 0FCE: 14E      A=A+C W
 * 0FCF: 3EE      A SL W
 */
bool nut_alu(nut_state *s, nut_op op, nut_field f)
{
    if (!valid_state(s) || (unsigned)op > 31 || (unsigned)f > 7)
        return false;

    /* Same primitives used by the structured C mathematics library. */
    switch (op) {
    case NUT_A_ZERO: nut_copy(s,&s->a,0,f); break;
    case NUT_B_ZERO: nut_copy(s,&s->b,0,f); break;
    case NUT_C_ZERO: nut_copy(s,&s->c,0,f); break;
    case NUT_AB_EX: nut_exchange(s,&s->a,&s->b,f); break;
    case NUT_B_FROM_A: nut_copy(s,&s->b,s->a,f); break;
    case NUT_AC_EX: nut_exchange(s,&s->a,&s->c,f); break;
    case NUT_C_FROM_B: nut_copy(s,&s->c,s->b,f); break;
    case NUT_BC_EX: nut_exchange(s,&s->b,&s->c,f); break;
    case NUT_A_FROM_C: nut_copy(s,&s->a,s->c,f); break;
    case NUT_A_ADD_B: nut_add(s,&s->a,s->a,s->b,f,false); break;
    case NUT_A_ADD_C: nut_add(s,&s->a,s->a,s->c,f,false); break;
    case NUT_A_INC: nut_add(s,&s->a,s->a,0,f,true); break;
    case NUT_A_SUB_B: nut_sub(s,&s->a,s->a,s->b,f,false); break;
    case NUT_A_DEC: nut_sub(s,&s->a,s->a,0,f,true); break;
    case NUT_A_SUB_C: nut_sub(s,&s->a,s->a,s->c,f,false); break;
    case NUT_C_DOUBLE: nut_add(s,&s->c,s->c,s->c,f,false); break;
    case NUT_C_ADD_A: nut_add(s,&s->c,s->a,s->c,f,false); break;
    case NUT_C_INC: nut_add(s,&s->c,s->c,0,f,true); break;
    case NUT_C_FROM_A_SUB_C: nut_sub(s,&s->c,s->a,s->c,f,false); break;
    case NUT_C_DEC: nut_sub(s,&s->c,s->c,0,f,true); break;
    case NUT_C_NEG: nut_sub(s,&s->c,0,s->c,f,false); break;
    case NUT_C_NEG_MINUS_ONE: nut_sub(s,&s->c,0,s->c,f,true); break;
    case NUT_B_NONZERO: nut_test_zero(s,s->b,f,true); break;
    case NUT_C_NONZERO: nut_test_zero(s,s->c,f,true); break;
    case NUT_A_LT_C: nut_test_lt(s,s->a,s->c,f); break;
    case NUT_A_LT_B: nut_test_lt(s,s->a,s->b,f); break;
    case NUT_A_NONZERO: nut_test_zero(s,s->a,f,true); break;
    case NUT_A_NE_C: nut_test_ne(s,s->a,s->c,f); break;
    case NUT_A_SR: nut_shift(s,&s->a,f,false); break;
    case NUT_B_SR: nut_shift(s,&s->b,f,false); break;
    case NUT_C_SR: nut_shift(s,&s->c,f,false); break;
    case NUT_A_SL: nut_shift(s,&s->a,f,true); break;
    }
    return true;
}

/* ISA primitive 3B0: C=C&A, bitwise over the 56-bit word. Example.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 09F8 ---
 * 09F8: 3B0      C=C&A
 */
void nut_and(nut_state *s) { s->c = (s->c & s->a) & NUT_MASK; s->carry = false; }
/* ISA primitive 370: C=C|A, bitwise over the 56-bit word. Example.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1688 ---
 * 1688: 370      C=C|A
 */
void nut_or(nut_state *s) { s->c = (s->c | s->a) & NUT_MASK; s->carry = false; }
/* ISA RCR family: rotate packed C right by a number of nibbles; original instruction example.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 11F6 ---
 * 11F6: 03C      RCR 3
 */
void nut_rotate_c(nut_state *s,unsigned digits)
{
    unsigned bits = (digits % 14) * 4;
    nut_word c = s->c & NUT_MASK;
    s->c = bits ? ((c >> bits) | (c << (56-bits))) & NUT_MASK : c;
    s->carry = false;
}
/* ISA SET DEC / SET HEX change arithmetic radix, not representation. Examples.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 115C ---
 * 115C: 2A0      SET DEC
 * --- 07D2 ---
 * 07D2: 260      SET HEX
 */
void nut_set_decimal(nut_state *s,bool decimal)
{
    s->decimal = decimal;
    s->carry = false;
}

/* ISA compatibility interface: decode the 10-bit ALU opcode and selected fixed instructions. Native mathematical functions do not need instruction fetch.
 */
bool nut_alu_opcode(nut_state *s,unsigned opcode)
{
    if (!valid_state(s) || opcode > 0x3ff) return false;
    if ((opcode & 3) == 2)
        return nut_alu(s,(nut_op)(opcode >> 5),(nut_field)((opcode >> 2)&7));
    switch (opcode) {
    case 0x260: nut_set_decimal(s,false); return true;
    case 0x2a0: nut_set_decimal(s,true); return true;
    case 0x370: nut_or(s); return true;
    case 0x3b0: nut_and(s); return true;
    default: break;
    }
    if ((opcode & 0x3f) == 0x3c) {
        static const int map[16] = {3,4,5,10,8,6,11,-1,2,9,7,13,1,12,0,-1};
        int n = map[opcode >> 6];
        if (n >= 0) { nut_rotate_c(s,(unsigned)n); return true; }
    }
    return false;
}

/* Native C adapter/helper (no individual ROM entry). Optional logical-operation quirk for differential compatibility with the earlier Nonpareil validation; not a firmware subroutine.
 */
bool nut_alu_step(nut_state *s,nut_alu_context *ctx,unsigned opcode)
{
    if (!ctx || !valid_state(s)) return false;
    bool quirk = ctx->emulate_logic_quirk && s->carry &&
                 ctx->last_field_hi == 13 && (opcode == 0x370 || opcode == 0x3b0);
    if (!nut_alu_opcode(s,opcode)) return false;
    if ((opcode & 3) == 2)
        ctx->last_field_hi = nut_field_range(s,(nut_field)((opcode>>2)&7)).hi;
    if (quirk) {
        unsigned low = nut_digit(s->c,0);
        s->a = nut_set_digit(s->a,13,low);
        s->c = nut_set_digit(s->c,13,low);
    }
    return true;
}
