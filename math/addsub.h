#ifndef HP_ADDSUB_H
#define HP_ADDSUB_H
#include "muldiv.h"
typedef hp_md_status hp_as_status;
/* Prepared A=Y, C=X. When subtracting, flips sign at ROM 10BE.
   Canonical nonnegative zero only. The raw core may return an exponent
   outside the calculator range. Observer sees original numeric addresses. */
hp_as_status hp_addsub_rom(nut_state *s,bool subtract,hp_md_observer observer,void *context);
/* Same status values and public range policy as MUL/DIV. */
hp_as_status hp_add_real(nut_word y,nut_word x,nut_word *out);
hp_as_status hp_sub_real(nut_word y,nut_word x,nut_word *out);
#endif
