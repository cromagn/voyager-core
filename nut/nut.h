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
/* All nibble patterns accepted; decimal A-F follow the tested NUT correction rules.
   Carry set on addition overflow or subtraction borrow; input carry ignored.
   Operands passed by value, so dst may alias either operand. */
void nut_add(nut_state *s,nut_word *dst,nut_word a,nut_word b,nut_field f,bool plus_one);
void nut_sub(nut_state *s,nut_word *dst,nut_word a,nut_word b,nut_field f,bool minus_one);
void nut_test_zero(nut_state *s,nut_word a,nut_field f,bool nonzero);
void nut_test_lt(nut_state *s,nut_word a,nut_word b,nut_field f);
void nut_test_ne(nut_state *s,nut_word a,nut_word b,nut_field f);
void nut_lc(nut_state *s,unsigned literal);
/* Native class-2 operation selector (bits 9..5). */
typedef enum {
    NUT_A_ZERO, NUT_B_ZERO, NUT_C_ZERO, NUT_AB_EX, NUT_B_FROM_A,
    NUT_AC_EX, NUT_C_FROM_B, NUT_BC_EX, NUT_A_FROM_C,
    NUT_A_ADD_B, NUT_A_ADD_C, NUT_A_INC, NUT_A_SUB_B, NUT_A_DEC,
    NUT_A_SUB_C, NUT_C_DOUBLE, NUT_C_ADD_A, NUT_C_INC,
    NUT_C_FROM_A_SUB_C, NUT_C_DEC, NUT_C_NEG, NUT_C_NEG_MINUS_ONE,
    NUT_B_NONZERO, NUT_C_NONZERO, NUT_A_LT_C, NUT_A_LT_B,
    NUT_A_NONZERO, NUT_A_NE_C, NUT_A_SR, NUT_B_SR, NUT_C_SR, NUT_A_SL
} nut_op;
/* Executes just one ALU operation, not a CPU fetch/execute cycle.
   Returns false without modifying state on invalid op, field, pointer
   or an out-of-range register value. */
bool nut_alu(nut_state *s, nut_op op, nut_field field);
/* Accepts only 10-bit class-2 opcodes, plus logical, rotate and mode ops. */
bool nut_alu_opcode(nut_state *s, unsigned opcode);
void nut_and(nut_state *s);
void nut_or(nut_state *s);
void nut_rotate_c(nut_state *s,unsigned digits);
void nut_set_decimal(nut_state *s,bool decimal);
/* Optional legacy logical-operation quirk model, as in Nonpareil NUT_BUGS.
   Initialize with {0}. Keep context across consecutive ALU instructions.
   Not a full CPU pipeline; non-ALU instructions are not executed here. */
typedef struct {
    bool emulate_logic_quirk;
    uint8_t last_field_hi;
} nut_alu_context;
bool nut_alu_step(nut_state *s,nut_alu_context *ctx,unsigned opcode);
#endif
