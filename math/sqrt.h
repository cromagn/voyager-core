#ifndef HP_SQRT_H
#define HP_SQRT_H
#include "../nut/nut.h"
typedef void (*hp_sqrt_observer)(unsigned pc,const nut_state *s,void *context);
/* Native structured digit loop; enters at logical 0FD3, P selected,
   decimal mode, P=12, C=0x05000000000000. A scaled as in ROM.
   Returns with A,C,P,carry at entry 0FAF (before finalization). */
bool hp_sqrt_digits(nut_state *s,hp_sqrt_observer observer,void *context);
/* Normalized x = m * 10^(parity-9), 10-digit m, parity 0 or 1.
   Result rounded to 10 digits and packed (scale 10^-9).
   No full exponent / sign / calculator errors yet. */
bool hp_sqrt_normalized(nut_word mantissa,unsigned parity,nut_word *result,nut_word *raw);
#endif
