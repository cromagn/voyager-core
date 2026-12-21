#include "real.h"
/* Native C adapter/helper (no individual ROM entry). Packed representation: digit 13 sign (0 or 9), digits 12..3 ten-digit normalized mantissa, digits 2..0 exponent in decimal ten-complement. Zero is canonical. No host floating-point.
 */
bool hp_real_encode(hp_real_parts p,nut_word *out){
    if(!out||p.exponent < -99||p.exponent>99)return false;
    if(!p.mantissa){*out=0;return true;}
    if(p.mantissa<UINT64_C(1000000000)||p.mantissa>UINT64_C(9999999999))return false;
    nut_word m,e;
    if(!nut_pack(p.mantissa,&m)||!nut_pack((unsigned)(p.exponent<0?p.exponent+1000:p.exponent),&e))return false;
    *out=(m<<12)|e|(p.negative?UINT64_C(0x90000000000000):0);
    return true;
}
/* Native C adapter/helper (no individual ROM entry). Inverse encoding with strict BCD, exponent range and normalization checks. The ROM range check is at 1159..116F, not this adapter.
 */
bool hp_real_decode(nut_word x,hp_real_parts *out){
    if(!out||!nut_is_bcd(x))return false;
    if(!x){*out=(hp_real_parts){0};return true;}
    unsigned sign=nut_digit(x,13);
    if(sign!=0&&sign!=9)return false;
    uint64_t m,e;
    if(!nut_unpack((x>>12)&UINT64_C(0xffffffffff),&m)||
       !nut_unpack(x&UINT64_C(0xfff),&e)||m<UINT64_C(1000000000))return false;
    if(e>99&&e<901)return false;
    *out=(hp_real_parts){m,e>=901?(int)e-1000:(int)e,sign==9};
    return true;
}
