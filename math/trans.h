#ifndef HP_TRANS_H
#define HP_TRANS_H
#include "range.h"
/* Real-only native numeric kernels, statically lifted from HP-15C ROM.
   C is canonical input; P selected; decimal mode. Other registers may
   contain scratch. Numeric result in C; no keyboard/stack/complex path. */
hp_md_status hp_exp_rom(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_ln_rom(nut_state *s,hp_md_observer observer,void *context);
/* Calculator policy (saturation/zero and sticky overflow flag). */
hp_md_status hp_calc_exp(nut_word x,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_ln(nut_word x,hp_calc_flags *flags,nut_word *out);
#endif
