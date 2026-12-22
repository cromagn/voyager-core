#include "addsub.h"
#include "finalize.h"
#include "addsub_backend.h"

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
    decimal_work work = {s, observer, context, NULL};
    if (subtract) reverse_x_sign(&work);
    split_y_mantissa(&work);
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
    decimal_work work = {s, observer, context, NULL};
    save_x_and_clear_scale(&work);
    return hp_rom_add_from_10c3(s,observer,context);
}

/* A.X and C.X gain 500 modulo 1000, making signed exponents sortable. */
static void bias_exponents(decimal_work *work)
{
    prepare_exponent_bias(work);
    for (unsigned hundreds = 0; hundreds < 5; ++hundreds)
        raise_both_scales_by_100(work);
}

/* On a zero shortcut B already selects the surviving metadata. Always finish the sum. */
static bool prepare_nonzero_pair(decimal_work *work)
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
    return select_nonzero_y(work) && select_nonzero_x(work);
}

/* Keep the smaller pair in A (metadata) and C (magnitude), the larger in B and M. */
static void order_by_magnitude(decimal_work *work)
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
    while (!first_exponent_is_lower(work)) {
        swap_operand_pairs(work);
        if (swapped_exponent_is_lower(work)) continue;

        /* Equal scales. Keep the larger magnitude's sign for subtraction. */
        if (first_mantissa_is_smaller(work))
            keep_mantissa_order(work);
        else
            reverse_mantissa_order(work);
        break;
    }
}

/* For unlike signs C becomes a ten's complement. A.S supplies its sign extension. */
static void complement_if_subtracting(decimal_work *work)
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
    if (!signs_differ(work)) return;
    complement_smaller(work);
    /* Preserve an extra digit when cancellation crosses a decade. */
    if (scales_differ(work)) reserve_guard_decade(work);
}

/* Raise A.X toward B.X while shifting C. Discard C once all working digits expire. */
static void align_smaller_mantissa(decimal_work *work)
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
    while (needs_alignment(work)) {
        shift_with_sign_extension(work);
        if (precision_exhausted(work)) {
            discard_smaller(work);
            break;
        }
    }
}

/* A receives the signed sum, C the original scale and sign of the larger operand. */
static void sum_and_unbias(decimal_work *work)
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
    add_aligned_magnitudes(work);
    remove_exponent_bias(work);
}

/* ADD and SUB share this path. Entry: A/M hold metadata, B/C magnitudes.
 * Exit: C holds the rounded result. A, B, M, P and carry are scratch. */
hp_md_status hp_rom_add_from_10c3(nut_state *s, hp_md_observer observer, void *context)
{
    decimal_work work = {s, observer, context, NULL};
    bias_exponents(&work);
    if (prepare_nonzero_pair(&work)) {
        order_by_magnitude(&work);
        complement_if_subtracting(&work);
        align_smaller_mantissa(&work);
    }
    sum_and_unbias(&work);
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
