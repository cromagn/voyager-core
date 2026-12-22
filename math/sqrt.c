#include "sqrt.h"

#define OBS(pc) do { if (observer) observer(0x##pc, s, context); } while (0)

/* Digit-by-digit square root: subtract successive trial terms, restore the excess, shift the remainder and move the digit pointer. The C loop enters at 0FD3 and ends via 0FAF.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0FCB-0FD4 ---
 * 0FCB: 222      C=C+1 P
 * 0FCC: 1CE      A=A-C W
 * 0FCD: 3F3      JNC 0FCB
 * 0FCE: 14E      A=A+C W
 * 0FCF: 3EE      A SL W
 * 0FD0: 394      ? PT= 0
 * 0FD1: 2F7      JC 0FAF
 * 0FD2: 3D4      DEC PT
 * 0FD3: 3CA      C SR WP
 * 0FD4: 3C3      JNC 0FCC
 * --- 0FAF-0FB0 ---
 * 0FAF: 011 03E  ?NC GOTO 0F04
 */
/* A tracks the scaled remainder. C combines the accepted root prefix
 * and a growing trial term. Only the low field through P moves right.
 * B, M, N, P and Q are unchanged by this single-digit step. */
static bool extract_root_digit(nut_state *s, hp_sqrt_observer observer, void *context)
{
    nut_word *const remainder = &s->a;
    nut_word *const trial = &s->c;
    unsigned accepted = 0;

    OBS(0FD3);
    nut_shift(s, trial, NUT_WP, false);
    OBS(0FD4);
    s->carry = false;

    for (;;) {
        OBS(0FCC);
        nut_sub(s, remainder, *remainder, *trial, NUT_W, false);
        OBS(0FCD);
        const bool overshoot = s->carry;
        s->carry = false;
        if (overshoot) break;
        if (++accepted > 10) return false; /* Original loop safety bound. */

        OBS(0FCB);
        nut_add(s, trial, *trial, 0, NUT_P, true);
    }

    /* Undo the rejected trial, then expose the next decimal position. */
    OBS(0FCE);
    nut_add(s, remainder, *remainder, *trial, NUT_W, false);
    OBS(0FCF);
    nut_shift(s, remainder, NUT_W, true);
    return true;
}

bool hp_sqrt_digits(nut_state *s, hp_sqrt_observer observer, void *context)
{
    if(!s||!s->decimal||s->select_q||s->p!=12||
       s->c!=UINT64_C(0x05000000000000)||!nut_is_bcd(s->a)||
       s->a<UINT64_C(0x00500000000000)||s->a>=UINT64_C(0x50000000000000))return false;
    for (;;) {
        if (!extract_root_digit(s, observer, context)) return false;
        OBS(0FD0);
        s->carry = nut_pt(s) == 0;
        OBS(0FD1);
        const bool last_digit = s->carry;
        s->carry = false;
        if (last_digit) {
            OBS(0FAF);
            return true;
        }
        OBS(0FD2);
        nut_dec_pt(s);
    }
#undef OBS
}
/* Native C adapter/helper (no individual ROM entry). Convenience interface: form 5 times mantissa, call original digit loop, then round at ten digits. Reference preparation/rounding below; this helper is not a full ROM entry.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0FB2-0FB4 ---
 * 0FB2: 1EE      C=C+C W
 * 0FB3: 1EE      C=C+C W
 * 0FB4: 20E      C=A+C W
 * --- 0FC7-0FCA ---
 * 0FC7: 2DC      PT= 13
 * 0FC8: 150      LC 5
 * 0FC9: 3CE      C SR W
 * 0FCA: 04B      JNC 0FD3
 * --- 0F04-0F09 ---
 * 0F04: 35C      PT= 12
 * 0F05: 10E      A=C W
 * 0F06: 1E6      C=C+C X
 * 0F07: 06B      JNC 0F14
 * 0F08: 23A      C=C+1 M
 * 0F09: 05B      JNC 0F14
 */
bool hp_sqrt_normalized(nut_word m,unsigned parity,nut_word *result,nut_word *raw){
    if(!result||parity>1||!nut_is_bcd(m)||m<UINT64_C(0x1000000000)||m>UINT64_C(0x9999999999))return false;
    nut_state s;nut_reset(&s);s.decimal=true;
    /* scale by 5 using BCD addition and decimal shifts, no binary conversion */
    nut_word two=0,four=0,five=0;
    nut_add(&s,&two,m,m,NUT_W,false);
    nut_add(&s,&four,two,two,NUT_W,false);
    nut_add(&s,&five,four,m,NUT_W,false);
    s.a=five<<(parity?12:8);s.c=0;nut_set_pt(&s,13);nut_lc(&s,5);
    nut_shift(&s,&s.c,NUT_W,false);
    if(!hp_sqrt_digits(&s,0,0))return false;
    if(raw)*raw=s.c;
    /* round at 10 significant digits; three low guard digits.
       This is equivalent to half-up rounding, not the full ROM finalizer. */
    if(nut_digit(s.c,2)>=5){
        nut_set_pt(&s,3);
        s.q=13;nut_add(&s,&s.c,s.c,0,NUT_PQ,true);
    }
    *result=s.c>>12;return true;
}

/* SQRT entry: separate mantissa from sign and exponent.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0FA3-0FA5 ---
 * 0FA3: 02E      B=0 W
 * 0FA4: 0FA      BC EX M
 * 0FA5: 0AE      AC EX W
 */
hp_sqrt_status hp_sqrt_rom(nut_state *s,hp_sqrt_observer observer,void *context,unsigned return_pc){
    hp_real_parts parts;
    if(!s||!s->decimal||s->select_q||s->p>13||s->q>13||!hp_real_decode(s->c,&parts))
        return HP_SQRT_INVALID;
#define OBS(pc) do{if(observer)observer(0x##pc,s,context);}while(0)
    /* Input preparation; old A/B may hold nonnumeric scratch. */
    OBS(0FA3);nut_copy(s,&s->b,0,NUT_W);
    OBS(0FA4);nut_exchange(s,&s->b,&s->c,NUT_M);
    OBS(0FA5);nut_exchange(s,&s->a,&s->c,NUT_W);
#undef OBS
    return hp_sqrt_prepared(s,observer,context,return_pc);
}
/* Check negative input, return domain status rather than executing calculator error handler at 1385. Zero shortcut.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0FA6-0FB0 ---
 * 0FA6: 17E      A=A+1 S
 * 0FA7: 023      JNC 0FAB
 * 0FA8: 39C      PT= 0
 * 0FA9: 215 04E  ?NC GOTO 1385
 * 0FAB: 01E      A=0 S
 * 0FAC: 03E      B=0 S
 * 0FAD: 0CE      C=B W
 * 0FAE: 2EE      ? C<>0 W
 * 0FAF: 011 03E  ?NC GOTO 0F04
 */
hp_sqrt_status hp_sqrt_prepared(nut_state *s,hp_sqrt_observer observer,void *context,unsigned return_pc){
#define OBS(pc) do{if(observer)observer(0x##pc,s,context);}while(0)
    OBS(0FA6);nut_add(s,&s->a,s->a,0,NUT_S,true);
    OBS(0FA7);bool negative=s->carry;s->carry=false;
    if(negative){
        OBS(0FA8);nut_set_pt(s,0);
        OBS(0FA9); /* first word records previous carry */
        OBS(0FAA);s->carry=false;
        OBS(1385);return HP_SQRT_DOMAIN;
    }
    OBS(0FAB);nut_copy(s,&s->a,0,NUT_S);
    OBS(0FAC);nut_copy(s,&s->b,0,NUT_S);
    OBS(0FAD);nut_copy(s,&s->c,s->b,NUT_W);
    OBS(0FAE);nut_test_zero(s,s->c,NUT_W,true);
    OBS(0FAF);bool nonzero=s->carry;
    OBS(0FB0);s->carry=false;
    if(nonzero){
        /* Scale by five, calculate half exponent and handle parity, establish trial term.
         * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
         * --- 0FB1-0FCA ---
         * 0FB1: 06E      AB EX W
         * 0FB2: 1EE      C=C+C W
         * 0FB3: 1EE      C=C+C W
         * 0FB4: 20E      C=A+C W
         * 0FB5: 0EE      BC EX W
         * 0FB6: 05A      C=0 M
         * 0FB7: 10E      A=C W
         * 0FB8: 1E6      C=C+C X
         * 0FB9: 02B      JNC 0FBE
         * 0FBA: 0AE      AC EX W
         * 0FBB: 2BA      C=-C-1 M
         * 0FBC: 10E      A=C W
         * 0FBD: 1EE      C=C+C W
         * 0FBE: 1EE      C=C+C W
         * 0FBF: 14E      A=A+C W
         * 0FC0: 39C      PT= 0
         * 0FC1: 342      ? A<>0 P
         * 0FC2: 017      JC 0FC4
         * 0FC3: 3AE      B SR W
         * 0FC4: 38E      A SR W
         * 0FC5: 04E      C=0 W
         * 0FC6: 06E      AB EX W
         * 0FC7: 2DC      PT= 13
         * 0FC8: 150      LC 5
         * 0FC9: 3CE      C SR W
         * 0FCA: 04B      JNC 0FD3
         */
        /* Scale mantissa by 5; exponent halving via 2 and 4 additions. */
        OBS(0FB1);nut_exchange(s,&s->a,&s->b,NUT_W);
        OBS(0FB2);nut_add(s,&s->c,s->c,s->c,NUT_W,false);
        OBS(0FB3);nut_add(s,&s->c,s->c,s->c,NUT_W,false);
        OBS(0FB4);nut_add(s,&s->c,s->a,s->c,NUT_W,false);
        OBS(0FB5);nut_exchange(s,&s->b,&s->c,NUT_W);
        OBS(0FB6);nut_copy(s,&s->c,0,NUT_M);
        OBS(0FB7);nut_copy(s,&s->a,s->c,NUT_W);
        OBS(0FB8);nut_add(s,&s->c,s->c,s->c,NUT_X,false);
        OBS(0FB9);bool negative_exp=s->carry;s->carry=false;
        if(negative_exp){
            OBS(0FBA);nut_exchange(s,&s->a,&s->c,NUT_W);
            OBS(0FBB);nut_sub(s,&s->c,0,s->c,NUT_M,true);
            OBS(0FBC);nut_copy(s,&s->a,s->c,NUT_W);
            OBS(0FBD);nut_add(s,&s->c,s->c,s->c,NUT_W,false);
        }
        OBS(0FBE);nut_add(s,&s->c,s->c,s->c,NUT_W,false);
        OBS(0FBF);nut_add(s,&s->a,s->a,s->c,NUT_W,false);
        OBS(0FC0);nut_set_pt(s,0);
        OBS(0FC1);nut_test_zero(s,s->a,NUT_P,true);
        OBS(0FC2);bool odd=s->carry;s->carry=false;
        if(!odd){OBS(0FC3);nut_shift(s,&s->b,NUT_W,false);}
        OBS(0FC4);nut_shift(s,&s->a,NUT_W,false);
        OBS(0FC5);nut_copy(s,&s->c,0,NUT_W);
        OBS(0FC6);nut_exchange(s,&s->a,&s->b,NUT_W);
        OBS(0FC7);nut_set_pt(s,13);
        OBS(0FC8);nut_lc(s,5);
        OBS(0FC9);nut_shift(s,&s->c,NUT_W,false);
        OBS(0FCA);s->carry=false;
        /* Observer inside digits already emits the return to 0FAF. */
        if(!hp_sqrt_digits(s,observer,context))return HP_SQRT_INVALID;
        OBS(0FB0);s->carry=false;
    }
    /* Shared final rounding: check guard digits, restore sign/exponent and canonicalize zero.
     * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
     * --- 0F04-0F15 ---
     * 0F04: 35C      PT= 12
     * 0F05: 10E      A=C W
     * 0F06: 1E6      C=C+C X
     * 0F07: 06B      JNC 0F14
     * 0F08: 23A      C=C+1 M
     * 0F09: 05B      JNC 0F14
     * 0F0A: 0C6      C=B X
     * 0F0B: 226      C=C+1 X
     * 0F0C: 222      C=C+1 P
     * 0F0D: 0DE      C=B S
     * 0F0E: 06E      AB EX W
     * 0F0F: 2FA      ? C<>0 M
     * 0F10: 360      ? C RTN
     * 0F11: 04E      C=0 W
     * 0F12: 01E      A=0 S
     * 0F13: 3E0      RTN
     * 0F14: 0C6      C=B X
     * 0F15: 3C3      JNC 0F0D
     */
    /* Full ROM rounding and exponent/sign reconstruction. */
    OBS(0F04);nut_set_pt(s,12);
    OBS(0F05);nut_copy(s,&s->a,s->c,NUT_W);
    OBS(0F06);nut_add(s,&s->c,s->c,s->c,NUT_X,false);
    OBS(0F07);bool round=s->carry;s->carry=false;
    bool overflow=false;
    if(round){
        OBS(0F08);nut_add(s,&s->c,s->c,0,NUT_M,true);
        OBS(0F09);overflow=s->carry;s->carry=false;
    }
    if(overflow){
        /* Present in disassembly, not exercised by canonical input range. */
        OBS(0F0A);nut_copy(s,&s->c,s->b,NUT_X);
        OBS(0F0B);nut_add(s,&s->c,s->c,0,NUT_X,true);
        OBS(0F0C);nut_add(s,&s->c,s->c,0,NUT_P,true);
    }else{
        OBS(0F14);nut_copy(s,&s->c,s->b,NUT_X);
        OBS(0F15);s->carry=false;
    }
    OBS(0F0D);nut_copy(s,&s->c,s->b,NUT_S);
    OBS(0F0E);nut_exchange(s,&s->a,&s->b,NUT_W);
    OBS(0F0F);nut_test_zero(s,s->c,NUT_M,true);
    OBS(0F10);bool nz=s->carry;s->carry=false;
    if(!nz){
        OBS(0F11);nut_copy(s,&s->c,0,NUT_W);
        OBS(0F12);nut_copy(s,&s->a,0,NUT_S);
        OBS(0F13);s->carry=false;
    }
    if(observer)observer(return_pc,s,context);
#undef OBS
    return HP_SQRT_OK;
}
/* Native C adapter/helper (no individual ROM entry). Initialize decimal register state and return packed result or error.
 */
hp_sqrt_status hp_sqrt_real(nut_word x,nut_word *out){
    if(!out)return HP_SQRT_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.c=x;
    hp_sqrt_status status=hp_sqrt_rom(&s,0,0,0);
    if(status==HP_SQRT_OK)*out=s.c;
    return status;
}
