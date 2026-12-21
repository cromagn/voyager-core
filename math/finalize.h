#ifndef HP_FINALIZE_H
#define HP_FINALIZE_H
#include "muldiv.h"
/* Private shared normalization / rounding paths 0EF8 and 0F02. */
void hp_rom_finish(nut_state *s,hp_md_observer observer,void *context);
void hp_rom_normalize(nut_state *s,hp_md_observer observer,void *context);
/* Shared internal entry points: caller supplies ROM-prepared registers. */
void hp_rom_round(nut_state *s,hp_md_observer observer,void *context);
void hp_rom_normalize_mantissa(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_rom_div_prepared(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_rom_div_from_0f6c(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_rom_div_from_0f76(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_rom_div_digits(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_rom_add_from_10c3(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_rom_add_prepared(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_rom_mul_prepared(nut_state *s,hp_md_observer observer,void *context);
hp_md_status hp_rom_mul_extended(nut_state *s,hp_md_observer observer,void *context);
#endif
