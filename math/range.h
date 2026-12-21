#ifndef HP_RANGE_H
#define HP_RANGE_H
#include "muldiv.h"
/* HP-15C calculator-level numeric status, independent of CPU carry.
   Flag 9 is sticky; clear explicitly (e.g. CF 9). Initialize to {0}. */
typedef struct { bool flag9; } hp_calc_flags;
#define HP_CALC_DOMAIN HP_MD_DOMAIN
/* Original range routine. C is a rounded BCD result (possibly exponent
   outside +/-99), P selected. Scratch S0 is separate from persistent flag9.
   Exponents must be unambiguous ten's-complement (-499..499).
   Zero mantissa is canonicalized even with nonzero exponent/sign.
   On invalid arguments no state is modified. */
hp_md_status hp_range_rom(nut_state *s, bool *s0, hp_md_observer observer, void *context);
/* Applies the original result policy and latches flag9 on overflow.
   Overflow and underflow both WRITE the result. Other errors do not. */
hp_md_status hp_range_apply(nut_word raw, hp_calc_flags *flags, nut_word *out);
hp_md_status hp_calc_add(nut_word y,nut_word x,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_sub(nut_word y,nut_word x,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_mul(nut_word y,nut_word x,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_div(nut_word y,nut_word x,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_sqrt(nut_word x,hp_calc_flags *flags,nut_word *out);
void hp_calc_clear_flag9(hp_calc_flags *flags);
#endif
