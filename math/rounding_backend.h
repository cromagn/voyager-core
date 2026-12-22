#ifndef HP_ROUNDING_BACKEND_H
#define HP_ROUNDING_BACKEND_H

#include "decimal_backend.h"

/* Normalization starts with extended magnitude A and metadata C.
 * Rounding uses C for digits, B for metadata and A for the unrounded copy. */

static inline void stage_rounding_metadata(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F02);
    nut_exchange(s, &s->b, &s->c, NUT_W);
}

static inline void save_unrounded_digits(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F03);
    nut_exchange(s, &s->a, &s->c, NUT_W);
    observe_digit(w, 0x0F04);
    nut_set_pt(s, 12);
    observe_digit(w, 0x0F05);
    nut_copy(s, &s->a, s->c, NUT_W);
}

static inline bool guard_at_least_half(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F06);
    nut_add(s, &s->c, s->c, s->c, NUT_X, false);
    return consume_carry(w, 0x0F07);
}

static inline bool increment_mantissa_overflows(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F08);
    nut_add(s, &s->c, s->c, 0, NUT_M, true);
    return consume_carry(w, 0x0F09);
}

static inline void round_to_next_decade(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F0A);
    nut_copy(s, &s->c, s->b, NUT_X);
    observe_digit(w, 0x0F0B);
    nut_add(s, &s->c, s->c, 0, NUT_X, true);
    observe_digit(w, 0x0F0C);
    nut_add(s, &s->c, s->c, 0, NUT_P, true);
}

static inline void restore_result_sign(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F0D);
    nut_copy(s, &s->c, s->b, NUT_S);
    observe_digit(w, 0x0F0E);
    nut_exchange(s, &s->a, &s->b, NUT_W);
}

static inline bool rounded_mantissa_nonzero(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F0F);
    nut_test_zero(s, s->c, NUT_M, true);
    return consume_carry(w, 0x0F10);
}

static inline void canonicalize_zero(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F11);
    nut_copy(s, &s->c, 0, NUT_W);
    observe_digit(w, 0x0F12);
    nut_copy(s, &s->a, 0, NUT_S);
    observe_digit(w, 0x0F13);
    s->carry = false;
}

static inline void retain_exponent(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F14);
    nut_copy(s, &s->c, s->b, NUT_X);
    observe_digit(w, 0x0F15);
    s->carry = false;
}

static inline void save_extended_magnitude(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0EF8);
    nut_exchange(s, &s->a, &s->c, NUT_W);
    observe_digit(w, 0x0EF9);
    nut_copy(s, &s->m, s->c, NUT_W);
}

static inline bool has_extra_leading_digit(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0EFA);
    nut_test_zero(s, s->c, NUT_S, true);
    return consume_carry(w, 0x0EFB);
}

static inline void shift_into_next_decade(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0EFC);
    nut_add(s, &s->a, s->a, 0, NUT_X, true);
    observe_digit(w, 0x0EFD);
    nut_shift(s, &s->c, NUT_W, false);
}

static inline void stage_mantissa(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0EFE);
    nut_exchange(s, &s->a, &s->c, NUT_W);
}

static inline bool has_significant_digits(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0EFF);
    nut_set_pt(s, 12);
    observe_digit(w, 0x0F00);
    nut_test_zero(s, s->a, NUT_WP, true);
    return consume_carry(w, 0x0F01);
}

static inline bool leading_digit_nonzero(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F1B);
    nut_test_zero(s, s->a, NUT_P, true);
    return consume_carry(w, 0x0F1C);
}

static inline void shift_into_previous_decade(decimal_work *w)
{
    nut_state *s = w->s;
    observe_digit(w, 0x0F1D);
    nut_sub(s, &s->c, s->c, 0, NUT_X, true);
    observe_digit(w, 0x0F1E);
    nut_shift(s, &s->a, NUT_WP, true);
    observe_digit(w, 0x0F1F);
    s->carry = false;
}

#endif
