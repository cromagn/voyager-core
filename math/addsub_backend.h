#ifndef HP_ADDSUB_BACKEND_H
#define HP_ADDSUB_BACKEND_H

#include "decimal_backend.h"

/* Packed BCD operations for the signed sum. Before alignment A/C hold
 * the smaller metadata/magnitude pair and B/M the larger pair. Each
 * checkpoint reports the state before its operation, including branches. */

static inline void reverse_x_sign(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10BE);
    nut_alu(s, NUT_C_NEG_MINUS_ONE, NUT_S);
}

static inline void split_y_mantissa(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10BF);
    nut_alu(s, NUT_B_ZERO, NUT_W);
    observe_digit(w, 0x10C0);
    nut_alu(s, NUT_AB_EX, NUT_M);
}

static inline void save_x_and_clear_scale(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10C1);
    nut_copy(s, &s->m, s->c, NUT_W);
    observe_digit(w, 0x10C2);
    nut_alu(s, NUT_C_ZERO, NUT_X);
}

static inline void prepare_exponent_bias(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10C3);
    nut_alu(s, NUT_B_ZERO, NUT_S);
    observe_digit(w, 0x10C4);
    nut_alu(s, NUT_C_ZERO, NUT_S);
    observe_digit(w, 0x10C5);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10C6);
    nut_set_pt(s, 3);
}

static inline void raise_both_scales_by_100(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10C7);
    nut_dec_pt(s);
    observe_digit(w, 0x10C8);
    nut_alu(s, NUT_A_INC, NUT_XS);
    observe_digit(w, 0x10C9);
    nut_alu(s, NUT_C_INC, NUT_XS);
    observe_digit(w, 0x10CA);
    s->carry = nut_pt(s) == 12;
    observe_digit(w, 0x10CB);
    s->carry = false;
}

static inline bool select_nonzero_y(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10CC);
    nut_alu(s, NUT_BC_EX, NUT_W);
    observe_digit(w, 0x10CD);
    nut_alu(s, NUT_C_NONZERO, NUT_W);
    return consume_carry(w, 0x10CE);
}

static inline bool select_nonzero_x(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10CF);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10D0);
    nut_alu(s, NUT_AB_EX, NUT_W);
    observe_digit(w, 0x10D1);
    nut_alu(s, NUT_C_NONZERO, NUT_W);
    return consume_carry(w, 0x10D2);
}

static inline bool first_exponent_is_lower(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10D3);
    nut_alu(s, NUT_A_LT_B, NUT_X);
    return consume_carry(w, 0x10D4);
}

static inline void swap_operand_pairs(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10D5);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10D6);
    nut_alu(s, NUT_AB_EX, NUT_W);
}

static inline bool swapped_exponent_is_lower(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10D7);
    nut_alu(s, NUT_A_LT_B, NUT_X);
    return consume_carry(w, 0x10D8);
}

static inline bool first_mantissa_is_smaller(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10D9);
    nut_alu(s, NUT_AC_EX, NUT_W);
    observe_digit(w, 0x10DA);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10DB);
    nut_alu(s, NUT_A_LT_C, NUT_W);
    return consume_carry(w, 0x10DC);
}

static inline void keep_mantissa_order(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10DD);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10DE);
    nut_alu(s, NUT_AC_EX, NUT_W);
    observe_digit(w, 0x10DF);
    s->carry = false;
}

static inline void reverse_mantissa_order(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10E0);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10E1);
    nut_alu(s, NUT_AC_EX, NUT_W);
    observe_digit(w, 0x10E2);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10E3);
    nut_alu(s, NUT_AB_EX, NUT_W);
}

static inline bool signs_differ(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10E4);
    nut_alu(s, NUT_A_SUB_B, NUT_S);
    observe_digit(w, 0x10E5);
    nut_alu(s, NUT_A_NONZERO, NUT_S);
    return consume_carry(w, 0x10E6);
}

static inline void complement_smaller(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10E7);
    nut_alu(s, NUT_C_NEG, NUT_W);
    observe_digit(w, 0x10E8);
    nut_alu(s, NUT_A_FROM_C, NUT_S);
}

static inline bool scales_differ(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10E9);
    nut_alu(s, NUT_A_LT_B, NUT_X);
    return consume_carry(w, 0x10EA);
}

static inline void reserve_guard_decade(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10EB);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10EC);
    nut_rotate_c(s, 13);
    observe_digit(w, 0x10ED);
    nut_exchange(s, &s->c, &s->m, NUT_W);
    observe_digit(w, 0x10EE);
    nut_alu(s, NUT_AB_EX, NUT_W);
    observe_digit(w, 0x10EF);
    nut_alu(s, NUT_A_DEC, NUT_X);
    observe_digit(w, 0x10F0);
    nut_alu(s, NUT_AB_EX, NUT_W);
}

static inline bool needs_alignment(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10F1);
    nut_alu(s, NUT_A_LT_B, NUT_X);
    return consume_carry(w, 0x10F2);
}

static inline void shift_with_sign_extension(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10F3);
    nut_alu(s, NUT_A_INC, NUT_X);
    observe_digit(w, 0x10F4);
    nut_shift(s, &s->c, NUT_W, false);
    observe_digit(w, 0x10F5);
    nut_alu(s, NUT_AC_EX, NUT_S);
    observe_digit(w, 0x10F6);
    nut_alu(s, NUT_A_FROM_C, NUT_S);
}

static inline bool precision_exhausted(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10F7);
    nut_dec_pt(s);
    observe_digit(w, 0x10F8);
    s->carry = nut_pt(s) == 13;
    return consume_carry(w, 0x10F9);
}

static inline void discard_smaller(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10FA);
    nut_alu(s, NUT_C_ZERO, NUT_W);
}

static inline void add_aligned_magnitudes(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10FB);
    nut_alu(s, NUT_AC_EX, NUT_W);
    observe_digit(w, 0x10FC);
    nut_copy(s, &s->c, s->m, NUT_W);
    observe_digit(w, 0x10FD);
    nut_alu(s, NUT_BC_EX, NUT_W);
    observe_digit(w, 0x10FE);
    nut_alu(s, NUT_A_ADD_B, NUT_W);
}

static inline void remove_exponent_bias(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x10FF);
    nut_alu(s, NUT_C_DEC, NUT_XS);
    observe_digit(w, 0x1100);
    nut_alu(s, NUT_C_DEC, NUT_XS);
    observe_digit(w, 0x1101);
    nut_alu(s, NUT_C_DEC, NUT_XS);
    observe_digit(w, 0x1102);
    nut_alu(s, NUT_C_DEC, NUT_XS);
    observe_digit(w, 0x1103);
    nut_alu(s, NUT_C_DEC, NUT_XS);
    observe_digit(w, 0x1104);
    s->carry = false;
    observe_digit(w, 0x1105);
    observe_digit(w, 0x1106);
    s->carry = false;
}

#endif
