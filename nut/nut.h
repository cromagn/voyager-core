#ifndef HP_NUT_H
#define HP_NUT_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define NUT_MASK UINT64_C(0x00ffffffffffffff)
typedef uint64_t nut_word; /* 14 nibbles, least significant digit = 0 */
typedef enum { NUT_P, NUT_X, NUT_WP, NUT_W, NUT_PQ, NUT_XS, NUT_M, NUT_S } nut_field;
typedef struct { uint8_t lo, hi; } nut_range;
typedef struct {
    nut_word a,b,c,m,n;
    uint8_t p,q;
    bool select_q,decimal,carry;
} nut_state;
void nut_reset(nut_state *s);
nut_range nut_field_range(const nut_state *s,nut_field f);
unsigned nut_pt(const nut_state *s);
void nut_set_pt(nut_state *s,unsigned p);
void nut_inc_pt(nut_state *s);
void nut_dec_pt(nut_state *s);
unsigned nut_digit(nut_word x,unsigned i);
nut_word nut_set_digit(nut_word x,unsigned i,unsigned d);
bool nut_is_bcd(nut_word x);
bool nut_pack(uint64_t value,nut_word *out);
bool nut_unpack(nut_word word,uint64_t *out);
void nut_copy(nut_state *s,nut_word *dst,nut_word src,nut_field f);
void nut_exchange(nut_state *s,nut_word *a,nut_word *b,nut_field f);
void nut_shift(nut_state *s,nut_word *dst,nut_field f,bool left);
/* Valid BCD digits required in selected decimal fields. Hex accepts all nibbles.
   Carry set on addition overflow or subtraction borrow; input carry ignored.
   Operands passed by value, so dst may alias either operand. */
void nut_add(nut_state *s,nut_word *dst,nut_word a,nut_word b,nut_field f,bool plus_one);
void nut_sub(nut_state *s,nut_word *dst,nut_word a,nut_word b,nut_field f,bool minus_one);
void nut_test_zero(nut_state *s,nut_word a,nut_field f,bool nonzero);
void nut_test_lt(nut_state *s,nut_word a,nut_word b,nut_field f);
void nut_test_ne(nut_state *s,nut_word a,nut_word b,nut_field f);
void nut_lc(nut_state *s,unsigned literal);
#endif
