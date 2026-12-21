#ifndef HP_REAL_H
#define HP_REAL_H
#include "../nut/nut.h"
/* HP normalized real: sign digit 13 (0/9), mantissa digits 12:3,
   exponent digits 2:0 in decimal ten's complement. Zero is all-zero.
   Value = (-1)^negative * mantissa * 10^(exponent-9).
   The integer mantissa is a transport/API value, not the arithmetic core. */
typedef struct {
    uint64_t mantissa;
    int exponent;
    bool negative;
} hp_real_parts;
bool hp_real_encode(hp_real_parts parts, nut_word *out);
bool hp_real_decode(nut_word x, hp_real_parts *out);
#endif
