#ifndef HP_DECIMAL_BACKEND_H
#define HP_DECIMAL_BACKEND_H

#include "muldiv.h"

/* Private binding of decimal operations to packed words and pre-step traces.
 * A is the working remainder or product. B holds a fixed operand. C holds
 * digits, doubling as the live trial term for the square root. */
typedef struct {
    nut_state *s;
    hp_md_observer observer;
    void *context;
    unsigned *steps;
} decimal_work;

static inline void observe_digit(decimal_work *w, unsigned pc)
{
    if (w->observer) w->observer(pc, w->s, w->context);
}

static inline bool consume_carry(decimal_work *w, unsigned pc)
{
    observe_digit(w, pc);
    bool borrowed = w->s->carry;
    w->s->carry = false;
    return borrowed;
}

/* Each family binds its numerical term to its ROM checkpoints. */
typedef enum { DIVISOR, ROOT_TERM, LOG_WEIGHT, ANGLE_WEIGHT } term_kind;
typedef struct {
    unsigned subtract, test, accept, restore, scale;
} trial_trace;

static const trial_trace checkpoints[] = {
    [DIVISOR]      = {0x0F7A, 0x0F7B, 0x0F79, 0x0F7C, 0x0F7D},
    [ROOT_TERM]    = {0x0FCC, 0x0FCD, 0x0FCB, 0x0FCE, 0x0FCF},
    [LOG_WEIGHT]   = {0x11D3, 0x11D4, 0x11D2, 0x11D5, 0},
    [ANGLE_WEIGHT] = {0x06AE, 0x06AF, 0x06AD, 0x06B0, 0}
};

typedef enum { ACCEPTED, OVERSHOOT, STEP_ERROR } trial_result;

/* EXP counts each observed instruction. Trig budgets only arithmetic.
 * DIV and SQRT instead bound the number of successes per digit. */
static inline bool trial_step(decimal_work *w, unsigned pc)
{
    if (w->steps && ++*w->steps > 100000u) return false;
    observe_digit(w, pc);
    return true;
}

/* Re-read C for every root trial. Incrementing the digit changes its value. */
static inline nut_word trial_value(const nut_state *s, term_kind term)
{
    return term == ROOT_TERM ? s->c : s->b;
}

static inline trial_result subtract_trial(decimal_work *w, term_kind term)
{
    nut_state *s = w->s;
    const trial_trace *trace = &checkpoints[term];
    if (!trial_step(w, trace->subtract)) return STEP_ERROR;
    if (term == LOG_WEIGHT || term == ANGLE_WEIGHT) {
        if (!nut_alu(s, NUT_A_SUB_B, NUT_W)) return STEP_ERROR;
    } else {
        nut_sub(s, &s->a, s->a, trial_value(s, term), NUT_W, false);
    }
    if (term != ANGLE_WEIGHT && !trial_step(w, trace->test)) return STEP_ERROR;
    bool borrowed = s->carry;
    s->carry = false;
    return borrowed ? OVERSHOOT : ACCEPTED;
}

static inline bool count_success(decimal_work *w, term_kind term)
{
    nut_state *s = w->s;
    if (!trial_step(w, checkpoints[term].accept)) return false;
    if (term == ANGLE_WEIGHT) return nut_alu(s, NUT_C_INC, NUT_S);
    if (term == LOG_WEIGHT) return nut_alu(s, NUT_C_INC, NUT_P);
    nut_add(s, &s->c, s->c, 0, NUT_P, true);
    return true;
}

static inline bool restore_remainder(decimal_work *w, term_kind term)
{
    nut_state *s = w->s;
    if (!trial_step(w, checkpoints[term].restore)) return false;
    if (term == LOG_WEIGHT || term == ANGLE_WEIGHT)
        return nut_alu(s, NUT_A_ADD_B, NUT_W);
    nut_add(s, &s->a, s->a, trial_value(s, term), NUT_W, false);
    return true;
}

static inline void align_root_term(decimal_work *w)
{
    observe_digit(w, 0x0FD3);
    nut_shift(w->s, &w->s->c, NUT_WP, false);
    consume_carry(w, 0x0FD4);
}

static inline void scale_remainder(decimal_work *w, term_kind term)
{
    observe_digit(w, checkpoints[term].scale);
    nut_shift(w->s, &w->s->a, NUT_W, true);
}

static inline bool next_root_place(decimal_work *w)
{
    observe_digit(w, 0x0FD0);
    w->s->carry = nut_pt(w->s) == 0;
    if (consume_carry(w, 0x0FD1)) {
        observe_digit(w, 0x0FAF);
        return false;
    }
    observe_digit(w, 0x0FD2);
    nut_dec_pt(w->s);
    return true;
}

static inline bool next_quotient_place(decimal_work *w)
{
    observe_digit(w, 0x0F7E);
    nut_dec_pt(w->s);
    observe_digit(w, 0x0F7F);
    w->s->carry = nut_pt(w->s) == 13;
    return !consume_carry(w, 0x0F80);
}

static inline void align_partial_product(decimal_work *w)
{
    observe_digit(w, 0x0EEF);
    nut_inc_pt(w->s);
    observe_digit(w, 0x0EF0);
    nut_shift(w->s, &w->s->a, NUT_W, false);
    consume_carry(w, 0x0EF1);
}

static inline bool consume_multiplier_unit(decimal_work *w)
{
    observe_digit(w, 0x0EF3);
    nut_sub(w->s, &w->s->c, w->s->c, 0, NUT_P, true);
    return !consume_carry(w, 0x0EF4);
}

static inline void add_multiplicand(decimal_work *w)
{
    observe_digit(w, 0x0EF2);
    nut_add(w->s, &w->s->a, w->s->a, w->s->b, NUT_W, false);
}

static inline bool more_multiplier_digits(decimal_work *w)
{
    observe_digit(w, 0x0EF5);
    w->s->carry = nut_pt(w->s) == 12;
    return !consume_carry(w, 0x0EF6);
}
#endif
