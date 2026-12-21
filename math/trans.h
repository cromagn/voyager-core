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
/* Raw LOG10: C=input. Raw EXP10: C=N=input, as at ROM 0EBB. */
hp_md_status hp_log10_rom(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_exp10_rom(nut_state *s,hp_md_observer observer,void *context);
/* Real LOG, 10^x and y^x, preserving the extended ROM intermediates. */
hp_md_status hp_calc_log10(nut_word x,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_exp10(nut_word x,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_pow(nut_word y,nut_word x,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_sinh(nut_word x,hp_calc_flags *f,nut_word *o);
hp_md_status hp_calc_cosh(nut_word x,hp_calc_flags *f,nut_word *o);
hp_md_status hp_calc_tanh(nut_word x,hp_calc_flags *f,nut_word *o);
hp_md_status hp_calc_asinh(nut_word x,hp_calc_flags *f,nut_word *o);
hp_md_status hp_calc_acosh(nut_word x,hp_calc_flags *f,nut_word *o);
hp_md_status hp_calc_atanh(nut_word x,hp_calc_flags *f,nut_word *o);
#endif
