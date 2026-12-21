#ifndef HP_MULDIV_H
#define HP_MULDIV_H
#include "real.h"
typedef void (*hp_md_observer)(unsigned pc,const nut_state *s,void *context);
typedef enum {HP_MD_OK,HP_MD_DIVZERO,HP_MD_INVALID,HP_MD_OVERFLOW,HP_MD_UNDERFLOW,HP_MD_DOMAIN} hp_md_status;
/* Prepared real operands A=Y, C=X. Numeric core only; no RPN stack,
   complex/matrix dispatch, overflow/underflow policy or UI. */
hp_md_status hp_mul_rom(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_div_rom(nut_state *s,hp_md_observer observer,void *context);
/* Packed real API: arguments Y, X (division is Y/X). Output unchanged on
   any error. Range statuses are library policy, not HP display handling. */
hp_md_status hp_mul_real(nut_word y,nut_word x,nut_word *out);
hp_md_status hp_div_real(nut_word y,nut_word x,nut_word *out);
#endif
