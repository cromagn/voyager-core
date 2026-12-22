#include "addsub.h"
#include "finalize.h"
#define OBS(pc) do { if(observer) observer(0x##pc,s,context); } while(0)
#define AL(pc,op,f) do { OBS(pc); nut_alu(s,NUT_##op,NUT_##f); }while(0)
#define BR(pc,v) OBS(pc); bool v=s->carry;s->carry=false
#define CM(pc) do {OBS(pc);nut_exchange(s,&s->c,&s->m,NUT_W);}while(0)
#define PTR(pc,p) do {OBS(pc);nut_set_pt(s,p);}while(0)
/* ADD/SUB entry: SUB complements the sign; split mantissa from sign/exponent.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 10BE-10C0 ---
 * 10BE: 2BE      C=-C-1 S
 * 10BF: 02E      B=0 W
 * 10C0: 07A      AB EX M
 */
hp_as_status hp_addsub_rom(nut_state *s,bool subtract,hp_md_observer observer,void *context){
    hp_real_parts a,b;
    if(!s||!s->decimal||s->select_q||s->p>13||s->q>13||
       !hp_real_decode(s->a,&a)||!hp_real_decode(s->c,&b))return HP_MD_INVALID;
    if(subtract){AL(10BE,C_NEG_MINUS_ONE,S);}
    AL(10BF,B_ZERO,W);
    AL(10C0,AB_EX,M);
    return hp_rom_add_prepared(s,observer,context);
}
/* Common arithmetic entry. Save operand and bias exponents to compare unsigned BCD.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 10C1-10CB ---
 * 10C1: 158      M=C
 * 10C2: 046      C=0 X
 * 10C3: 03E      B=0 S
 * 10C4: 05E      C=0 S
 * 10C5: 1D8      CM EX
 * 10C6: 01C      PT= 3
 * 10C7: 3D4      DEC PT
 * 10C8: 176      A=A+1 XS
 * 10C9: 236      C=C+1 XS
 * 10CA: 354      ? PT= 12
 * 10CB: 3E3      JNC 10C7
 */
hp_md_status hp_rom_add_prepared(nut_state *s,hp_md_observer observer,void *context){
    OBS(10C1);
    nut_copy(s,&s->m,s->c,NUT_W);
    AL(10C2,C_ZERO,X);
    return hp_rom_add_from_10c3(s,observer,context);
}

/* A.X and C.X gain 500 modulo 1000, making signed exponents sortable. */
static void bias_exponents(nut_state *s, hp_md_observer observer, void *context)
{
    AL(10C3,B_ZERO,S);
    AL(10C4,C_ZERO,S);
    CM(10C5);
    PTR(10C6,3);
    /* Bias each exponent by 500 using five increments of digit 2. */
    do{
        OBS(10C7);
        nut_dec_pt(s);
        AL(10C8,A_INC,XS);
        AL(10C9,C_INC,XS);
        OBS(10CA);
        s->carry=nut_pt(s)==12;
        OBS(10CB);
        s->carry=false;
    }while(nut_pt(s)!=12);
}

/* On a zero shortcut B already selects the surviving metadata. Always finish the sum. */
static bool prepare_nonzero_pair(nut_state *s, hp_md_observer observer, void *context)
{
    /* Zero shortcuts and register arrangement before comparing magnitudes.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 10CC-10D2 ---
     * 10CC: 0EE      BC EX W
     * 10CD: 2EE      ? C<>0 W
     * 10CE: 16B      JNC 10FB
     * 10CF: 1D8      CM EX
     * 10D0: 06E      AB EX W
     * 10D1: 2EE      ? C<>0 W
     * 10D2: 14B      JNC 10FB
     */
    AL(10CC,BC_EX,W);
    AL(10CD,C_NONZERO,W);
    BR(10CE,y_nonzero);
    if (!y_nonzero) return false;

    CM(10CF);
    AL(10D0,AB_EX,W);
    AL(10D1,C_NONZERO,W);
    BR(10D2,x_nonzero);
    return x_nonzero;
}

/* Keep the smaller pair in A (metadata) and C (magnitude), the larger in B and M. */
static void order_by_magnitude(nut_state *s, hp_md_observer observer, void *context)
{
    /* Order by exponent, then by mantissa if equal.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 10D3-10E3 ---
     * 10D3: 326      ? A<B X
     * 10D4: 087      JC 10E4
     * 10D5: 1D8      CM EX
     * 10D6: 06E      AB EX W
     * 10D7: 326      ? A<B X
     * 10D8: 3DF      JC 10D3
     * 10D9: 0AE      AC EX W
     * 10DA: 1D8      CM EX
     * 10DB: 30E      ? A<C W
     * 10DC: 023      JNC 10E0
     * 10DD: 1D8      CM EX
     * 10DE: 0AE      AC EX W
     * 10DF: 02B      JNC 10E4
     * 10E0: 1D8      CM EX
     * 10E1: 0AE      AC EX W
     * 10E2: 1D8      CM EX
     * 10E3: 06E      AB EX W
     */
    /* Select the larger exponent. If equal, larger mantissa. */
    for(;;){
        AL(10D3,A_LT_B,X);
        BR(10D4,a_smaller);
        if(a_smaller)break;
        CM(10D5);
        AL(10D6,AB_EX,W);
        AL(10D7,A_LT_B,X);
        BR(10D8,b_smaller);
        if(b_smaller)continue;
        AL(10D9,AC_EX,W);
        CM(10DA);
        AL(10DB,A_LT_C,W);
        BR(10DC,smaller_mantissa);
        if(smaller_mantissa){
            CM(10DD);
            AL(10DE,AC_EX,W);
            OBS(10DF);
            s->carry=false;
        }else{
            CM(10E0);
            AL(10E1,AC_EX,W);
            CM(10E2);
            AL(10E3,AB_EX,W);
        }
        break;
    }
}

/* For unlike signs C becomes a ten's complement. A.S supplies its sign extension. */
static void complement_if_subtracting(nut_state *s, hp_md_observer observer, void *context)
{
    /* Opposite signs: decimal complement; ensure a guard decade when exponents differ.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 10E4-10F0 ---
     * 10E4: 19E      A=A-B S
     * 10E5: 35E      ? A<>0 S
     * 10E6: 05B      JNC 10F1
     * 10E7: 28E      C=-C W
     * 10E8: 11E      A=C S
     * 10E9: 326      ? A<B X
     * 10EA: 03B      JNC 10F1
     * 10EB: 1D8      CM EX
     * 10EC: 2FC      RCR 13
     * 10ED: 1D8      CM EX
     * 10EE: 06E      AB EX W
     * 10EF: 1A6      A=A-1 X
     * 10F0: 06E      AB EX W
     */
    AL(10E4,A_SUB_B,S);
    AL(10E5,A_NONZERO,S);
    BR(10E6,opposite);
    if(opposite){
        AL(10E7,C_NEG,W);
        AL(10E8,A_FROM_C,S);
        AL(10E9,A_LT_B,X);
        BR(10EA,different_exp);
        if(different_exp){
            /* Opposite signs and unequal exponents: extra decade
               in larger operand, decrement its exponent. */
            CM(10EB);
            OBS(10EC);
            nut_rotate_c(s,13);
            CM(10ED);
            AL(10EE,AB_EX,W);
            AL(10EF,A_DEC,X);
            AL(10F0,AB_EX,W);
        }
    }
}

/* Raise A.X toward B.X while shifting C. Discard C once all working digits expire. */
static void align_smaller_mantissa(nut_state *s, hp_md_observer observer, void *context)
{
    /* Shift the smaller operand one decade at a time; sign extension preserves its complement.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 10F1-10FA ---
     * 10F1: 326      ? A<B X
     * 10F2: 04B      JNC 10FB
     * 10F3: 166      A=A+1 X
     * 10F4: 3CE      C SR W
     * 10F5: 0BE      AC EX S
     * 10F6: 11E      A=C S
     * 10F7: 3D4      DEC PT
     * 10F8: 2D4      ? PT= 13
     * 10F9: 3C3      JNC 10F1
     * 10FA: 04E      C=0 W
     */
    /* Align smaller mantissa in C, extending its complement sign. */
    for(;;){
        AL(10F1,A_LT_B,X);
        BR(10F2,shift);
        if(!shift)break;
        AL(10F3,A_INC,X);
        OBS(10F4);
        nut_shift(s,&s->c,NUT_W,false);
        AL(10F5,AC_EX,S);
        AL(10F6,A_FROM_C,S);
        OBS(10F7);
        nut_dec_pt(s);
        OBS(10F8);
        s->carry=nut_pt(s)==13;
        BR(10F9,limit);
        if(limit){AL(10FA,C_ZERO,W);break;}
    }
}

/* A receives the signed sum, C the original scale and sign of the larger operand. */
static void sum_and_unbias(nut_state *s, hp_md_observer observer, void *context)
{
    /* Add aligned quantities, remove the exponent bias; transfer to shared normalization.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 10FB-1106 ---
     * 10FB: 0AE      AC EX W
     * 10FC: 198      C=M
     * 10FD: 0EE      BC EX W
     * 10FE: 12E      A=A+B W
     * 10FF: 276      C=C-1 XS
     * 1100: 276      C=C-1 XS
     * 1101: 276      C=C-1 XS
     * 1102: 276      C=C-1 XS
     * 1103: 276      C=C-1 XS
     * 1104: 000      NOP
     * 1105: 3E1 03A  ?NC GOTO 0EF8
     */
    AL(10FB,AC_EX,W);
    OBS(10FC);
    nut_copy(s,&s->c,s->m,NUT_W);
    AL(10FD,BC_EX,W);
    AL(10FE,A_ADD_B,W);
    AL(10FF,C_DEC,XS);
    AL(1100,C_DEC,XS);
    AL(1101,C_DEC,XS);
    AL(1102,C_DEC,XS);
    AL(1103,C_DEC,XS);
    OBS(1104);
    s->carry=false;
    OBS(1105);
    OBS(1106);
    s->carry=false;
}

/* ADD and SUB share this path. Entry: A/M hold metadata, B/C magnitudes.
 * Exit: C holds the rounded result. A, B, M, P and carry are scratch. */
hp_md_status hp_rom_add_from_10c3(nut_state *s, hp_md_observer observer, void *context)
{
    bias_exponents(s, observer, context);
    if (prepare_nonzero_pair(s, observer, context)) {
        order_by_magnitude(s, observer, context);
        complement_if_subtracting(s, observer, context);
        align_smaller_mantissa(s, observer, context);
    }
    sum_and_unbias(s, observer, context);
    hp_rom_normalize(s, observer, context);
    return HP_MD_OK;
}
/* Native C adapter/helper (no individual ROM entry). Validate packed real arguments and report out-of-range exponent without UI saturation.
 */
static hp_as_status real_op(nut_word y,nut_word x,nut_word *out,bool subtract){
    hp_real_parts a,b,r;
    if(!out||!hp_real_decode(y,&a)||!hp_real_decode(x,&b))return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.a=y;s.c=x;
    hp_as_status status=hp_addsub_rom(&s,subtract,0,0);
    if(status!=HP_MD_OK)return status;
    if(!hp_real_decode(s.c,&r)){
        uint64_t e;
        if(!nut_unpack(s.c&UINT64_C(0xfff),&e))return HP_MD_INVALID;
        int exponent=e>=500?(int)e-1000:(int)e;
        if(exponent>99)return HP_MD_OVERFLOW;
        if(exponent< -99)return HP_MD_UNDERFLOW;
        return HP_MD_INVALID;
    }
    *out=s.c;return HP_MD_OK;
}
/* Native C adapter/helper (no individual ROM entry). ADD facade: calls real_op with positive operation.
 */
hp_as_status hp_add_real(nut_word y,nut_word x,nut_word *out){return real_op(y,x,out,false);}
/* Native C adapter/helper (no individual ROM entry). SUB facade: reverses the second operand sign through real_op.
 */
hp_as_status hp_sub_real(nut_word y,nut_word x,nut_word *out){return real_op(y,x,out,true);}
