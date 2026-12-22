#include "range.h"
#include "addsub.h"
#include "sqrt.h"

#define OBS(pc) do {if(observer)observer(0x##pc,s,context);} while(0)
#define AL(pc,op,f) do {OBS(pc);nut_alu(s,NUT_##op,NUT_##f);} while(0)
#define BR(pc,v) OBS(pc);bool v=s->carry;s->carry=false

/* ROM numeric range finalizer: canonical zero; test exponent in both signs.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1159-1164 ---
 * 1159: 2FA      ? C<>0 M
 * 115A: 017      JC 115C
 * 115B: 04E      C=0 W
 * 115C: 2A0      SET DEC
 * 115D: 35C      PT= 12
 * 115E: 2F6      ? C<>0 XS
 * 115F: 02B      JNC 1164
 * 1160: 286      C=-C X
 * 1161: 2F6      ? C<>0 XS
 * 1162: 01F      JC 1165
 * 1163: 286      C=-C X
 * 1164: 3E0      RTN
 */
hp_md_status hp_range_rom(nut_state *s,bool *s0,hp_md_observer observer,void *context){
    if(!s||!s0||s->select_q||s->p>13||s->q>13||
       ((s->a|s->b|s->m|s->n)&~NUT_MASK)||!nut_is_bcd(s->c)||
       (nut_digit(s->c,13)!=0&&nut_digit(s->c,13)!=9)||
       (s->c&0xfff)==0x500||
       ((s->c&UINT64_C(0x0ffffffffff000))&&!nut_digit(s->c,12)))
        return HP_MD_INVALID;
    AL(1159,C_NONZERO,M);
    BR(115A,nz);
    if(!nz){AL(115B,C_ZERO,W);}
    OBS(115C);nut_set_decimal(s,true);
    OBS(115D);nut_set_pt(s,12);
    AL(115E,C_NONZERO,XS);
    BR(115F,nonzero_hundreds);
    if(!nonzero_hundreds){OBS(1164);s->carry=false;return HP_MD_OK;}
    AL(1160,C_NEG,X);
    AL(1161,C_NONZERO,XS);
    BR(1162,outside);
    if(!outside){
        AL(1163,C_NEG,X);
        OBS(1164);s->carry=false;return HP_MD_OK;
    }
    /* On overflow saturate magnitude to maximum and set S0; underflow yields zero.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 1165-116F ---
     * 1165: 1F6      C=C+C XS
     * 1166: 01F      JC 1169
     * 1167: 04E      C=0 W
     * 1168: 033      JNC 116E
     * 1169: 04A      C=0 WP
     * 116A: 26A      C=C-1 WP
     * 116B: 056      C=0 XS
     * 116C: 388      S=1 0
     * 116D: 3D4      DEC PT
     * 116E: 3D4      DEC PT
     * 116F: 3E0      RTN
     */
    AL(1165,C_DOUBLE,XS);
    BR(1166,positive_overflow);
    if(!positive_overflow){
        AL(1167,C_ZERO,W);
        OBS(1168);s->carry=false;
    }else{
        /* WP covers digits 0..12, preserving original sign in digit 13. */
        AL(1169,C_ZERO,WP);
        AL(116A,C_DEC,WP);
        AL(116B,C_ZERO,XS);
        OBS(116C);*s0=true;s->carry=false;
        OBS(116D);nut_dec_pt(s);
    }
    OBS(116E);nut_dec_pt(s);
    OBS(116F);s->carry=false;
    return positive_overflow?HP_MD_OVERFLOW:HP_MD_UNDERFLOW;
}
#undef OBS
#undef BR
#undef AL

/* Native C adapter/helper (no individual ROM entry). Bridge ROM S0 to sticky calculator flag 9.
 */
hp_md_status hp_range_apply(nut_word raw,hp_calc_flags *flags,nut_word *out){
    if(!flags||!out)return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.c=raw;
    bool s0=false;
    hp_md_status r=hp_range_rom(&s,&s0,0,0);
    if(r==HP_MD_INVALID)return r;
    if(s0)flags->flag9=true;
    *out=s.c;
    return r;
}
/* Native C adapter/helper (no individual ROM entry). Route public arithmetic requests to specific kernels and range handling.
 */
typedef enum { ADD, SUBTRACT, MULTIPLY, DIVIDE } binary_operation;

/* The caller owns X and Y. Only local working registers are modified.
 * C is committed to the caller after a successful arithmetic step. */
static hp_md_status calculate(nut_word y, nut_word x, hp_calc_flags *flags,
                              nut_word *out, binary_operation op)
{
    hp_real_parts left, right;
    if (!flags || !out || !hp_real_decode(y, &left) || !hp_real_decode(x, &right))
        return HP_MD_INVALID;
    if (op == DIVIDE && !right.mantissa) return HP_MD_DIVZERO;

    nut_state work = { .a = y, .c = x, .decimal = true };
    hp_md_status status;
    switch (op) {
    case ADD:
    case SUBTRACT:
        status = hp_addsub_rom(&work, op == SUBTRACT, NULL, NULL);
        break;
    case MULTIPLY:
        status = hp_mul_rom(&work, NULL, NULL);
        break;
    case DIVIDE:
        status = hp_div_rom(&work, NULL, NULL);
        break;
    default:
        return HP_MD_INVALID;
    }
    if (status != HP_MD_OK) return status;
    return hp_range_apply(work.c, flags, out);
}

hp_md_status hp_calc_add(nut_word y, nut_word x, hp_calc_flags *flags, nut_word *out)
{
    return calculate(y, x, flags, out, ADD);
}

hp_md_status hp_calc_sub(nut_word y, nut_word x, hp_calc_flags *flags, nut_word *out)
{
    return calculate(y, x, flags, out, SUBTRACT);
}

hp_md_status hp_calc_mul(nut_word y, nut_word x, hp_calc_flags *flags, nut_word *out)
{
    return calculate(y, x, flags, out, MULTIPLY);
}

hp_md_status hp_calc_div(nut_word y, nut_word x, hp_calc_flags *flags, nut_word *out)
{
    return calculate(y, x, flags, out, DIVIDE);
}

/* Native C adapter/helper (no individual ROM entry). SQRT with calculator range policy and domain mapping.
 */
hp_md_status hp_calc_sqrt(nut_word x,hp_calc_flags *f,nut_word *o){
    if(!f||!o)return HP_MD_INVALID;
    nut_word raw;
    hp_sqrt_status r=hp_sqrt_real(x,&raw);
    if(r==HP_SQRT_DOMAIN)return HP_MD_DOMAIN;
    return r==HP_SQRT_OK?hp_range_apply(raw,f,o):HP_MD_INVALID;
}
/* Native C adapter/helper (no individual ROM entry). Clear the persistent overflow flag in the public C state.
 */
void hp_calc_clear_flag9(hp_calc_flags *flags){if(flags)flags->flag9=false;}
