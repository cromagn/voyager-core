#ifndef HP_SQRT_H
#define HP_SQRT_H
#include "../nut/nut.h"
#include "real.h"
typedef void (*hp_sqrt_observer)(unsigned pc,const nut_state *s,void *context);
/* Native structured digit loop; enters at logical 0FD3, P selected,
   decimal mode, P=12, C=0x05000000000000. A scaled as in ROM.
   Returns with A,C,P,carry at entry 0FAF (before finalization). */
bool hp_sqrt_digits(nut_state *s,hp_sqrt_observer observer,void *context);
/* Normalized x = m * 10^(parity-9), 10-digit m, parity 0 or 1.
   Result rounded to 10 digits and packed (scale 10^-9).
   No full exponent / sign / calculator errors yet. */
bool hp_sqrt_normalized(nut_word mantissa,unsigned parity,nut_word *result,nut_word *raw);
typedef enum { HP_SQRT_OK, HP_SQRT_DOMAIN, HP_SQRT_INVALID } hp_sqrt_status;
/* Native full numeric routine from 0FA3 through 0F13/0F10 (or exits
   at 1385 on negative real). Caller supplies decimal mode, P selected,
   and valid canonical HP real in C. Other register state is preserved
   where original routine preserves it. return_pc is an observer label,
   not a native stack address. */
hp_sqrt_status hp_sqrt_rom(nut_state *s,hp_sqrt_observer observer,void *context,unsigned return_pc);
/* Internal prepared entry 0FA6: A sign/exponent, B mantissa. */
hp_sqrt_status hp_sqrt_prepared(nut_state *s,hp_sqrt_observer observer,void *context,unsigned return_pc);
/* Pure real interface, independent of calculator/UI state. On failure
   leaves output unchanged; HP_SQRT_DOMAIN corresponds to Error 0. */
hp_sqrt_status hp_sqrt_real(nut_word x,nut_word *out);
#endif
