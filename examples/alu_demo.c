#include <stdio.h>
#include <inttypes.h>
#include "nut.h"

static void print(const nut_state *s)
{
    printf("C=%014" PRIX64 " carry=%d\n", s->c, (int)s->carry);
}

int main(void)
{
    nut_state s;
    nut_reset(&s);
    s.c = 0x99;
    if (!nut_alu_opcode(&s, 0x2a0) ||
        !nut_alu(&s, NUT_C_INC, NUT_W)) return 1;
    printf("BCD 99 + 1: "); print(&s);

    s.c = 0x99;
    if (!nut_alu_opcode(&s, 0x260) ||
        !nut_alu_opcode(&s, 0x22e)) return 1;
    printf("HEX 99 + 1: "); print(&s);

    s.c = 0x12345678901239;
    s.p = 0;
    if (!nut_alu_opcode(&s, 0x2a0) ||
        !nut_alu_opcode(&s, 0x222)) return 1;
    printf("BCD increment nibble 0: "); print(&s);
    return 0;
}
