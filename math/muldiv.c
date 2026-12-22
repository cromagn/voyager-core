#include "muldiv.h"
#include "finalize.h"
#define OBS(pc) do { if(observer) observer(0x##pc,s,context); } while(0)
#define XCH(a,b,f) nut_exchange(s,&s->a,&s->b,NUT_##f)
#define COPY(a,b,f) nut_copy(s,&s->a,b,NUT_##f)
#define ADD(d,a,b,f,one) nut_add(s,&s->d,s->a,b,NUT_##f,one)
#define SUB(d,a,b,f,one) nut_sub(s,&s->d,s->a,b,NUT_##f,one)
#define CM_EX() XCH(c,m,W)
/* Native C adapter/helper (no individual ROM entry). Validate numeric register representation and active pointer.
 */
static bool valid(const nut_state *s){
    return s && s->decimal && !s->select_q && s->p<14 && s->q<14
        && nut_is_bcd(s->a) && nut_is_bcd(s->c);
}
/* 0F02..0F15 and normalization at 0F1B..0F1F. */
/* Exchange mantissa and exponent/sign registers before common rounding.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0F02 ---
 * 0F02: 0EE      BC EX W
 */
void hp_rom_finish(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F02);XCH(b,c,W);
    hp_rom_round(s,observer,context);
}
/* Round ten significant BCD digits: double low guard field to detect half, propagate carry and restore sign/exponent; canonicalize zero.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0F03-0F15 ---
 * 0F03: 0AE      AC EX W
 * 0F04: 35C      PT= 12
 * 0F05: 10E      A=C W
 * 0F06: 1E6      C=C+C X
 * 0F07: 06B      JNC 0F14
 * 0F08: 23A      C=C+1 M
 * 0F09: 05B      JNC 0F14
 * 0F0A: 0C6      C=B X
 * 0F0B: 226      C=C+1 X
 * 0F0C: 222      C=C+1 P
 * 0F0D: 0DE      C=B S
 * 0F0E: 06E      AB EX W
 * 0F0F: 2FA      ? C<>0 M
 * 0F10: 360      ? C RTN
 * 0F11: 04E      C=0 W
 * 0F12: 01E      A=0 S
 * 0F13: 3E0      RTN
 * 0F14: 0C6      C=B X
 * 0F15: 3C3      JNC 0F0D
 */
void hp_rom_round(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F03);XCH(a,c,W);
    OBS(0F04);nut_set_pt(s,12);
    OBS(0F05);COPY(a,s->c,W);
    OBS(0F06);ADD(c,c,s->c,X,false);
    OBS(0F07);bool round=s->carry;s->carry=false;
    bool overflow=false;
    if(round){
        OBS(0F08);ADD(c,c,0,M,true);
        OBS(0F09);overflow=s->carry;s->carry=false;
    }
    if(overflow){
        OBS(0F0A);COPY(c,s->b,X);
        OBS(0F0B);ADD(c,c,0,X,true);
        OBS(0F0C);ADD(c,c,0,P,true);
    }else{
        OBS(0F14);COPY(c,s->b,X);
        OBS(0F15);s->carry=false;
    }
    OBS(0F0D);COPY(c,s->b,S);
    OBS(0F0E);XCH(a,b,W);
    OBS(0F0F);nut_test_zero(s,s->c,NUT_M,true);
    OBS(0F10);bool nonzero=s->carry;s->carry=false;
    if(!nonzero){
        OBS(0F11);COPY(c,0,W);
        OBS(0F12);COPY(a,0,S);
        OBS(0F13);s->carry=false;
    }
}
/* Detect a high leading digit, increment exponent and shift right if necessary. Preserve extended product in M.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0EF8-0EFE ---
 * 0EF8: 0AE      AC EX W
 * 0EF9: 158      M=C
 * 0EFA: 2FE      ? C<>0 S
 * 0EFB: 01B      JNC 0EFE
 * 0EFC: 166      A=A+1 X
 * 0EFD: 3CE      C SR W
 * 0EFE: 0AE      AC EX W
 */
void hp_rom_normalize(nut_state *s,hp_md_observer observer,void *context){
    OBS(0EF8);XCH(a,c,W);
    OBS(0EF9);COPY(m,s->c,W);
    OBS(0EFA);nut_test_zero(s,s->c,NUT_S,true);
    OBS(0EFB);bool high=s->carry;s->carry=false;
    if(high){
        OBS(0EFC);ADD(a,a,0,X,true);
        OBS(0EFD);nut_shift(s,&s->c,NUT_W,false);
    }
    OBS(0EFE);XCH(a,c,W);
    hp_rom_normalize_mantissa(s,observer,context);
}
/* Check nonzero mantissa and left-normalize one digit per iteration, decrementing exponent.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0EFF-0F01 ---
 * 0EFF: 35C      PT= 12
 * 0F00: 34A      ? A<>0 WP
 * 0F01: 0D7      JC 0F1B
 * --- 0F1B-0F1F ---
 * 0F1B: 342      ? A<>0 P
 * 0F1C: 337      JC 0F02
 * 0F1D: 266      C=C-1 X
 * 0F1E: 3EA      A SL WP
 * 0F1F: 3E3      JNC 0F1B
 */
void hp_rom_normalize_mantissa(nut_state *s,hp_md_observer observer,void *context){
    OBS(0EFF);nut_set_pt(s,12);
    OBS(0F00);nut_test_zero(s,s->a,NUT_WP,true);
    OBS(0F01);bool nonzero=s->carry;s->carry=false;
    if(nonzero){
        for(;;){
            OBS(0F1B);nut_test_zero(s,s->a,NUT_P,true);
            OBS(0F1C);bool top=s->carry;s->carry=false;
            if(top)break;
            OBS(0F1D);SUB(c,c,0,X,true);
            OBS(0F1E);nut_shift(s,&s->a,NUT_WP,true);
            OBS(0F1F);s->carry=false;
        }
    }
    hp_rom_finish(s,observer,context);
}
/* MUL entry: move the mantissa into B.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0EE1-0EE2 ---
 * 0EE1: 02E      B=0 W
 * 0EE2: 07A      AB EX M
 */
hp_md_status hp_mul_rom(nut_state *s,hp_md_observer observer,void *context){
    if(!valid(s))return HP_MD_INVALID;
    OBS(0EE1);COPY(b,0,W);
    OBS(0EE2);XCH(a,b,M);
    return hp_rom_mul_prepared(s,observer,context);
}
/* Save the second operand in M; isolate its mantissa.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0EE3-0EE4 ---
 * 0EE3: 158      M=C
 * 0EE4: 046      C=0 X
 */
hp_md_status hp_rom_mul_prepared(nut_state *s,hp_md_observer observer,void *context){
    OBS(0EE3);COPY(m,s->c,W);
    OBS(0EE4);COPY(c,0,X);
    return hp_rom_mul_extended(s,observer,context);
}
/* Combine signed decimal exponents and signs; set pointer for digit-product calculation.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0EE5-0EEE ---
 * 0EE5: 03E      B=0 S
 * 0EE6: 05E      C=0 S
 * 0EE7: 1D8      CM EX
 * 0EE8: 206      C=A+C X
 * 0EE9: 25E      C=A-C S
 * 0EEA: 013      JNC 0EEC
 * 0EEB: 29E      C=-C S
 * 0EEC: 00E      A=0 W
 * 0EED: 1D8      CM EX
 * 0EEE: 2DC      PT= 13
 */
static void prepare_product(nut_state *s, hp_md_observer observer, void *context)
{
    OBS(0EE5);COPY(b,0,S);
    OBS(0EE6);COPY(c,0,S);
    OBS(0EE7);CM_EX();
    OBS(0EE8);ADD(c,a,s->c,X,false);
    OBS(0EE9);SUB(c,a,s->c,S,false);
    OBS(0EEA);bool neg=s->carry;s->carry=false;
    if(neg){OBS(0EEB);nut_sub(s,&s->c,0,s->c,NUT_S,false);}
    OBS(0EEC);COPY(a,0,W);
    OBS(0EED);CM_EX();
    OBS(0EEE);nut_set_pt(s,13);
}

/* A <- floor(A / 10) + B * C[P]. The final decrement leaves C[P] = 9.
 * P advances from the least significant digit. M keeps sign and scale. */
static void accumulate_product_digit(nut_state *s, hp_md_observer observer, void *context)
{
    nut_word *const product = &s->a;
    const nut_word multiplicand = s->b;
    nut_word *const multiplier = &s->c;

    OBS(0EEF);
    nut_inc_pt(s);
    OBS(0EF0);
    nut_shift(s, product, NUT_W, false);
    OBS(0EF1);
    s->carry = false;

    for (;;) {
        OBS(0EF3);
        nut_sub(s, multiplier, *multiplier, 0, NUT_P, true);
        OBS(0EF4);
        const bool exhausted = s->carry;
        s->carry = false;
        if (exhausted) break;

        OBS(0EF2);
        nut_add(s, product, *product, multiplicand, NUT_W, false);
    }
    OBS(0EF5);
    s->carry = nut_pt(s) == 12;
    OBS(0EF6);
    s->carry = false;
}

hp_md_status hp_rom_mul_extended(nut_state *s, hp_md_observer observer, void *context)
{
    prepare_product(s, observer, context);
    /* Multiply in base ten: shift accumulator, count each multiplier digit down, repeatedly add B to A.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 0EEF-0EF7 ---
     * 0EEF: 3DC      INC PT
     * 0EF0: 38E      A SR W
     * 0EF1: 013      JNC 0EF3
     * 0EF2: 12E      A=A+B W
     * 0EF3: 262      C=C-1 P
     * 0EF4: 3F3      JNC 0EF2
     * 0EF5: 354      ? PT= 12
     * 0EF6: 3CB      JNC 0EEF
     * 0EF7: 198      C=M
     */
    do {
        accumulate_product_digit(s, observer, context);
    } while (nut_pt(s) != 12);

    OBS(0EF7);COPY(c,s->m,W);
    hp_rom_normalize(s,observer,context);
    return HP_MD_OK;
}
/* DIV entry: split operands and save divisor metadata.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0F5F-0F62 ---
 * 0F5F: 02E      B=0 W
 * 0F60: 07A      AB EX M
 * 0F61: 158      M=C
 * 0F62: 046      C=0 X
 */
hp_md_status hp_div_rom(nut_state *s,hp_md_observer observer,void *context){
    if(!valid(s))return HP_MD_INVALID;
    OBS(0F5F);COPY(b,0,W);
    OBS(0F60);XCH(a,b,M);
    OBS(0F61);COPY(m,s->c,W);
    OBS(0F62);COPY(c,0,X);
    return hp_rom_div_prepared(s,observer,context);
}
/* Zero divisor test, then exponent difference and sign calculation.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0F63-0F6B ---
 * 0F63: 03E      B=0 S
 * 0F64: 2FA      ? C<>0 M
 * 0F65: 2A1 03E  ?NC GOTO 0FA8
 * 0F67: 1D8      CM EX
 * 0F68: 246      C=A-C X
 * 0F69: 25E      C=A-C S
 * 0F6A: 013      JNC 0F6C
 * 0F6B: 29E      C=-C S
 */
hp_md_status hp_rom_div_prepared(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F63);COPY(b,0,S);
    OBS(0F64);nut_test_zero(s,s->c,NUT_M,true);
    OBS(0F65);bool nz=s->carry;
    OBS(0F66);s->carry=false;
    if(!nz)return HP_MD_DIVZERO;
    OBS(0F67);CM_EX();
    OBS(0F68);SUB(c,a,s->c,X,false);
    OBS(0F69);SUB(c,a,s->c,S,false);
    OBS(0F6A);bool neg=s->carry;s->carry=false;
    if(neg){OBS(0F6B);nut_sub(s,&s->c,0,s->c,NUT_S,false);}
    return hp_rom_div_from_0f6c(s,observer,context);
}
/* Rearrange working registers for the shared digit-division kernel.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0F6C-0F6F ---
 * 0F6C: 1D8      CM EX
 * 0F6D: 05E      C=0 S
 * 0F6E: 0AE      AC EX W
 * 0F6F: 06E      AB EX W
 */
hp_md_status hp_rom_div_from_0f6c(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F6C);CM_EX();
    OBS(0F6D);COPY(c,0,S);
    OBS(0F6E);XCH(a,c,W);
    OBS(0F6F);XCH(a,b,W);
    return hp_rom_div_digits(s,observer,context);
}
/* Long decimal division: adjust initial magnitude and initialize quotient pointer.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0F70-0F78 ---
 * 0F70: 32E      ? A<B W
 * 0F71: 02B      JNC 0F76
 * 0F72: 1D8      CM EX
 * 0F73: 3EE      A SL W
 * 0F74: 266      C=C-1 X
 * 0F75: 1D8      CM EX
 * 0F76: 35C      PT= 12
 * 0F77: 04E      C=0 W
 * 0F78: 013      JNC 0F7A
 */
hp_md_status hp_rom_div_digits(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F70);nut_test_lt(s,s->a,s->b,NUT_W);
    OBS(0F71);bool smaller=s->carry;s->carry=false;
    if(smaller){
        OBS(0F72);CM_EX();
        OBS(0F73);nut_shift(s,&s->a,NUT_W,true);
        OBS(0F74);SUB(c,c,0,X,true);
        OBS(0F75);CM_EX();
    }
    return hp_rom_div_from_0f76(s,observer,context);
}

/* A is the partial dividend. B stays fixed. Count accepted subtractions
 * in C[P]. A failed trial must be restored before scaling A for the next digit. */
static bool extract_quotient_digit(nut_state *s, hp_md_observer observer, void *context)
{
    nut_word *const remainder = &s->a;
    const nut_word divisor = s->b;
    nut_word *const quotient = &s->c;
    unsigned accepted = 0;

    for (;;) {
        OBS(0F7A);
        nut_sub(s, remainder, *remainder, divisor, NUT_W, false);
        OBS(0F7B);
        const bool overshoot = s->carry;
        s->carry = false;
        if (overshoot) break;
        if (++accepted > 9) return false;

        OBS(0F79);
        nut_add(s, quotient, *quotient, 0, NUT_P, true);
    }
    OBS(0F7C);
    nut_add(s, remainder, *remainder, divisor, NUT_W, false);
    OBS(0F7D);
    nut_shift(s, remainder, NUT_W, true);
    return true;
}

/* P walks from 12 to 0. M holds the quotient sign and exponent. */
hp_md_status hp_rom_div_from_0f76(nut_state *s, hp_md_observer observer, void *context)
{
    OBS(0F76);nut_set_pt(s,12);
    OBS(0F77);COPY(c,0,W);
    OBS(0F78);s->carry=false;
    /* Repeated subtraction per digit, restore overshoot, shift remainder and proceed to next digit.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 0F79-0F80 ---
     * 0F79: 222      C=C+1 P
     * 0F7A: 18E      A=A-B W
     * 0F7B: 3F3      JNC 0F79
     * 0F7C: 12E      A=A+B W
     * 0F7D: 3EE      A SL W
     * 0F7E: 3D4      DEC PT
     * 0F7F: 2D4      ? PT= 13
     * 0F80: 3D3      JNC 0F7A
     */
    do {
        if (!extract_quotient_digit(s, observer, context)) return HP_MD_INVALID;
        OBS(0F7E);nut_dec_pt(s);
        OBS(0F7F);s->carry=nut_pt(s)==13;
        OBS(0F80);s->carry=false;
    }while(nut_pt(s)!=13);
    /* Restore metadata and hand off to rounding.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 0F81-0F84 ---
     * 0F81: 0AE      AC EX W
     * 0F82: 198      C=M
     * 0F83: 009 03E  ?NC GOTO 0F02
     */
    OBS(0F81);XCH(a,c,W);
    OBS(0F82);COPY(c,s->m,W);
    OBS(0F83);s->carry=false;
    OBS(0F84);s->carry=false;
    hp_rom_finish(s,observer,context);
    return HP_MD_OK;
}

/* Canonical public interface, without changing the reconstructed ROM path.
   The ROM numeric kernel may return an exponent outside the user range;
   return a status rather than silently saturating or implementing UI flags. */
/* Native C adapter/helper (no individual ROM entry). Canonical real MUL/DIV interface. The ROM range policy is separate.
 */
static hp_md_status real_op(nut_word y,nut_word x,nut_word *out,bool divide){
    hp_real_parts a,b,result;
    if(!out||!hp_real_decode(y,&a)||!hp_real_decode(x,&b))
        return HP_MD_INVALID;
    if(divide&&!b.mantissa)return HP_MD_DIVZERO;
    nut_state s;nut_reset(&s);s.decimal=true;s.a=y;s.c=x;
    hp_md_status status=divide?hp_div_rom(&s,0,0):hp_mul_rom(&s,0,0);
    if(status!=HP_MD_OK)return status;
    if(!hp_real_decode(s.c,&result)){
        uint64_t e;
        if(!nut_unpack(s.c&UINT64_C(0xfff),&e))return HP_MD_INVALID;
        int exponent=e>=500?(int)e-1000:(int)e;
        if(exponent>99)return HP_MD_OVERFLOW;
        if(exponent< -99)return HP_MD_UNDERFLOW;
        return HP_MD_INVALID;
    }
    *out=s.c;return HP_MD_OK;
}
/* Native C adapter/helper (no individual ROM entry). Multiply two packed real numbers.
 */
hp_md_status hp_mul_real(nut_word y,nut_word x,nut_word *out){
    return real_op(y,x,out,false);
}
/* Native C adapter/helper (no individual ROM entry). Divide two packed real numbers; return DIVZERO status if appropriate.
 */
hp_md_status hp_div_real(nut_word y,nut_word x,nut_word *out){
    return real_op(y,x,out,true);
}
