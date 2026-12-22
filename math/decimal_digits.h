#ifndef HP_DECIMAL_DIGITS_H
#define HP_DECIMAL_DIGITS_H

#include "decimal_backend.h"

/* Count terms that fit in the residual. Each success advances the digit.
 * For a root, that same digit also increases the next trial term.
 * Always undo exactly one rejected subtraction, including for digit zero.
 * A zero limit delegates termination protection to the caller's step budget. */
static inline bool count_fitting_terms(decimal_work *work, term_kind term,
                                       unsigned limit)
{
    unsigned accepted = 0;
    for (;;) {
        trial_result result = subtract_trial(work, term);
        if (result == STEP_ERROR) return false;
        if (result == OVERSHOOT) return restore_remainder(work, term);
        if (limit && ++accepted > limit) return false;
        if (!count_success(work, term)) return false;
    }
}
#endif
