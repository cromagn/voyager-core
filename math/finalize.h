#ifndef HP_FINALIZE_H
#define HP_FINALIZE_H
#include "muldiv.h"
/* Private shared normalization / rounding paths 0EF8 and 0F02. */
void hp_rom_finish(nut_state *s,hp_md_observer observer,void *context);
void hp_rom_normalize(nut_state *s,hp_md_observer observer,void *context);
#endif
