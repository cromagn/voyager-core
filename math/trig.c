#include "trig.h"
#include "finalize.h"
#include "sqrt.h"

/* Real trig: structured decimal algorithm, not a NUT instruction interpreter.
 * Original assembly is reproduced in the comment preceding each stage.
 * The former static lift and wrapper are retained as comments under
 * reference/trig/v0.11-lift.c.txt and v0.11-wrapper.c.txt. */
typedef struct {
    nut_state *s;
    unsigned flags, steps;
    nut_word scratch[4];
} trig_ctx;
enum {
    F_RANGE=0, F_RADIAN=4, F_NONDEG=5, F_NEG_RESULT=6,
    F_NEG_INPUT=7, F_RATIO=10, F_SINCOS=12, F_COMPLEX=13
};
/* Local budget prevents a malformed intermediate from looping indefinitely.
 * Branches consume the ALU carry (borrow for subtraction), as on NUT. */
#define AL(op,f) do { if (++t->steps>100000u || !nut_alu(s,NUT_##op,NUT_##f)) return HP_MD_INVALID; } while(0)
#define CALL(expr) do { s->carry=false; hp_md_status r=(expr); if(r!=HP_MD_OK)return r; } while(0)
#define PT(n) nut_set_pt(s,n)
#define LC(n) nut_lc(s,n)
#define CM() nut_exchange(s,&s->c,&s->m,NUT_W)
#define MC() nut_copy(s,&s->m,s->c,NUT_W)
#define C_M() nut_copy(s,&s->c,s->m,NUT_W)
#define DECPT() nut_dec_pt(s)

static bool branch(nut_state *s){
    bool carry=s->carry;s->carry=false;return carry;
}
static bool flag(trig_ctx *t,unsigned n){
    t->s->carry=false;return (t->flags&(1u<<n))!=0;
}
static void set_flag(trig_ctx *t,unsigned n,bool value){
    t->flags=(t->flags&~(1u<<n))|((unsigned)value<<n);
    t->s->carry=false;
}
static bool at_pt(nut_state *s,unsigned p){
    s->carry=false;return nut_pt(s)==p;
}
static void load_digits(nut_state *s,const char *digits){
    while(*digits)nut_lc(s,(unsigned)(*digits++-'0'));
}
static hp_md_status trig_div_prepared(nut_state *s){
    hp_md_status r=hp_rom_div_prepared(s,0,0);
    return r==HP_MD_DIVZERO?HP_MD_DOMAIN:r;
}
static hp_md_status trig_sqrt_prepared(nut_state *s){
    hp_sqrt_status r=hp_sqrt_prepared(s,0,0,0);
    return r==HP_SQRT_OK?HP_MD_OK:r==HP_SQRT_DOMAIN?HP_MD_DOMAIN:HP_MD_INVALID;
}

/*
 * Original NUT ROM 2818–2828:
 *   2818: 35C      PT= 12
 *   2819: 04E      C=0 W
 *   281A: 1D0      LC 7
 *   281B: 210      LC 8
 *   281C: 150      LC 5
 *   281D: 0D0      LC 3
 *   281E: 250      LC 9
 *   281F: 210      LC 8
 *   2820: 050      LC 1
 *   2821: 190      LC 6
 *   2822: 0D0      LC 3
 *   2823: 0D0      LC 3
 *   2824: 250      LC 9
 *   2825: 1D0      LC 7
 *   2826: 150      LC 5
 *   2827: 35C      PT= 12
 *   2828: 3E0      RTN
 */
static hp_md_status load_pi_over_four(trig_ctx *t){
    nut_state *s=t->s;
    PT(12);AL(C_ZERO,W);load_digits(s,"7853981633975");PT(12);
    return HP_MD_OK;
}

/*
 * Original NUT ROM 2804–280A:
 *   2804: 04E      C=0 W
 *   2805: 1D8      CM EX
 *   2806: 061 0A0  ?NC GOSUB 2818
 *   2808: 1EE      C=C+C W
 *   2809: 3CE      C SR W
 *   280A: 3E0      RTN
 */
static hp_md_status prepare_pi_over_four(trig_ctx *t){
    nut_state *s=t->s;
    AL(C_ZERO,W);CM();CALL(load_pi_over_four(t));
    AL(C_DOUBLE,W);AL(C_SR,W);
    return HP_MD_OK;
}

/*
 * Original NUT ROM 05DF–061B:
 *   05DF: 0EE      BC EX W
 *   05E0: 04E      C=0 W
 *   05E1: 26E      C=C-1 W
 *   05E2: 05E      C=0 S
 *   05E3: 354      ? PT= 12
 *   05E4: 06F      JC 05F1
 *   05E5: 194      ? PT= 11
 *   05E6: 0E7      JC 0602
 *   05E7: 0D4      ? PT= 10
 *   05E8: 11F      JC 060B
 *   05E9: 254      ? PT= 9
 *   05EA: 147      JC 0612
 *   05EB: 114      ? PT= 8
 *   05EC: 15F      JC 0617
 *   05ED: 39C      PT= 0
 *   05EE: 1D0      LC 7
 *   05EF: 29C      PT= 7
 *   05F0: 3E0      RTN
 *   05F1: 0DC      PT= 10
 *   05F2: 190      LC 6
 *   05F3: 190      LC 6
 *   05F4: 210      LC 8
 *   05F5: 190      LC 6
 *   05F6: 150      LC 5
 *   05F7: 090      LC 2
 *   05F8: 110      LC 4
 *   05F9: 250      LC 9
 *   05FA: 130 116  LDI 116
 *   05FC: 35C      PT= 12
 *   05FD: 3E0      RTN
 *   05FE: 190      LC 6
 *   05FF: 394      ? PT= 0
 *   0600: 3F3      JNC 05FE
 *   0601: 36B      JNC 05EE
 *   0602: 11C      PT= 8
 *   0603: 3F9 014  ?NC GOSUB 05FE
 *   0605: 39C      PT= 0
 *   0606: 150      LC 5
 *   0607: 05C      PT= 4
 *   0608: 210      LC 8
 *   0609: 19C      PT= 11
 *   060A: 3E0      RTN
 *   060B: 15C      PT= 6
 *   060C: 3F9 014  ?NC GOSUB 05FE
 *   060E: 39C      PT= 0
 *   060F: 250      LC 9
 *   0610: 0DC      PT= 10
 *   0611: 3E0      RTN
 *   0612: 05C      PT= 4
 *   0613: 3F9 014  ?NC GOSUB 05FE
 *   0615: 25C      PT= 9
 *   0616: 3E0      RTN
 *   0617: 21C      PT= 2
 *   0618: 3F9 014  ?NC GOSUB 05FE
 *   061A: 11C      PT= 8
 *   061B: 3E0      RTN
 */
static hp_md_status load_arctan_weight(trig_ctx *t){
    nut_state *s=t->s;
    AL(BC_EX,W);AL(C_ZERO,W);AL(C_DEC,W);AL(C_ZERO,S);
    unsigned p=nut_pt(s);
    if(p==12){
        PT(10);load_digits(s,"66865249");
        s->c=(s->c&~UINT64_C(0xfff))|0x116;s->carry=false;
        PT(12);return HP_MD_OK;
    }
    if(p>=8&&p<=11){
        PT(2*(p-7));
        do{LC(6);}while(!at_pt(s,0));
        LC(7);PT(7);
        switch(p){
        case 11:PT(0);LC(5);PT(4);LC(8);PT(11);break;
        case 10:PT(0);LC(9);PT(10);break;
        case 9:PT(9);break;
        case 8:PT(8);break;
        }
    }else{
        PT(0);LC(7);PT(7);
    }
    s->carry=false;return HP_MD_OK;
}

/*
 * Original NUT ROM 0F43–0F4C:
 *   0F43: 04E      C=0 W
 *   0F44: 1D8      CM EX
 *   0F45: 04E      C=0 W
 *   0F46: 35C      PT= 12
 *   0F47: 050      LC 1
 *   0F48: 0EE      BC EX W
 *   0F49: 0AE      AC EX W
 *   0F4A: 1D8      CM EX
 *   0F4B: 0AE      AC EX W
 *   0F4C: 0BB      JNC 0F63
 */
static hp_md_status reciprocal(trig_ctx *t){
    nut_state *s=t->s;
    AL(C_ZERO,W);CM();AL(C_ZERO,W);PT(12);LC(1);
    AL(BC_EX,W);AL(AC_EX,W);CM();AL(AC_EX,W);
    return trig_div_prepared(s);
}

/*
 * Original NUT ROM 0F61–0F62:
 *   0F61: 158      M=C
 *   0F62: 046      C=0 X
 */
static hp_md_status divide_prepared_angle(trig_ctx *t){
    nut_state *s=t->s;MC();AL(C_ZERO,X);
    return trig_div_prepared(s);
}

/*
 * Original NUT ROM 061F–0630:
 *   061F: 00E      A=0 W
 *   0620: 0BA      AC EX M
 *   0621: 2FE      ? C<>0 S
 *   0622: 043      JNC 062A
 *   0623: 288      S=1 7
 *   0624: 34C      ? S=1 12
 *   0625: 01B      JNC 0628
 *   0626: 0CC      ? S=1 10
 *   0627: 013      JNC 0629
 *   0628: 148      S=1 6
 *   0629: 05E      C=0 S
 *   062A: 0EE      BC EX W
 *   062B: 0CE      C=B W
 *   062C: 05A      C=0 M
 *   062D: 1F6      C=C+C XS
 *   062E: 013      JNC 0630
 *   062F: 27A      C=C-1 M
 *   0630: 0FA      BC EX M
 */
static hp_md_status prepare_angle(trig_ctx *t){
    nut_state *s=t->s;
    AL(A_ZERO,W);AL(AC_EX,M);AL(C_NONZERO,S);
    if(branch(s)){
        set_flag(t,F_NEG_INPUT,true);
        if(!flag(t,F_SINCOS)||flag(t,F_RATIO))set_flag(t,F_NEG_RESULT,true);
        AL(C_ZERO,S);
    }
    AL(BC_EX,W);AL(C_FROM_B,W);AL(C_ZERO,M);AL(C_DOUBLE,XS);
    if(branch(s)){AL(C_DEC,M);}
    AL(BC_EX,M);
    return HP_MD_OK;
}

/*
 * Original NUT ROM 0631–0645:
 *   0631: 04C      ? S=1 4
 *   0632: 1F7      JC 0670
 *   0633: 08C      ? S=1 5
 *   0634: 02B      JNC 0639
 *   0635: 0AE      AC EX W
 *   0636: 10E      A=C W
 *   0637: 3CE      C SR W
 *   0638: 1CE      A=A-C W
 *   0639: 04E      C=0 W
 *   063A: 35C      PT= 12
 *   063B: 110      LC 4
 *   063C: 150      LC 5
 *   063D: 0EE      BC EX W
 *   063E: 26A      C=C-1 WP
 *   063F: 2FA      ? C<>0 M
 *   0640: 02F      JC 0645
 *   0641: 26A      C=C-1 WP
 *   0642: 01B      JNC 0645
 *   0643: 22A      C=C+1 WP
 *   0644: 38E      A SR W
 *   0645: 0EE      BC EX W
 * Original NUT ROM 0670–0672:
 *   0670: 061 0A0  ?NC GOSUB 2818
 *   0672: 2A3      JNC 0646
 */
static hp_md_status choose_angle_scale(trig_ctx *t){
    nut_state *s=t->s;
    if(flag(t,F_RADIAN))return load_pi_over_four(t);
    if(flag(t,F_NONDEG)){
        AL(AC_EX,W);AL(A_FROM_C,W);AL(C_SR,W);AL(A_SUB_C,W);
    }
    AL(C_ZERO,W);PT(12);LC(4);LC(5);AL(BC_EX,W);
    AL(C_DEC,WP);AL(C_NONZERO,M);
    if(!branch(s)){
        AL(C_DEC,WP);
        if(branch(s)){AL(C_INC,WP);AL(A_SR,W);}
    }
    AL(BC_EX,W);return HP_MD_OK;
}

/*
 * Original NUT ROM 0646–067D:
 *   0646: 158      M=C
 *   0647: 1EE      C=C+C W
 *   0648: 1EE      C=C+C W
 *   0649: 1EE      C=C+C W
 *   064A: 3CE      C SR W
 *   064B: 0EE      BC EX W
 *   064C: 2FA      ? C<>0 M
 *   064D: 09F      JC 0660
 *   064E: 18E      A=A-B W
 *   064F: 3FB      JNC 064E
 *   0650: 12E      A=A+B W
 *   0651: 3EE      A SL W
 *   0652: 266      C=C-1 X
 *   0653: 3DB      JNC 064E
 *   0654: 04E      C=0 W
 *   0655: 0EE      BC EX W
 *   0656: 198      C=M
 *   0657: 1EE      C=C+C W
 *   0658: 04C      ? S=1 4
 *   0659: 01B      JNC 065C
 *   065A: 38E      A SR W
 *   065B: 3CE      C SR W
 *   065C: 0EE      BC EX W
 *   065D: 18E      A=A-B W
 *   065E: 05B      JNC 0669
 *   065F: 12E      A=A+B W
 *   0660: 0EE      BC EX W
 *   0661: 198      C=M
 *   0662: 0EE      BC EX W
 *   0663: 04C      ? S=1 4
 *   0664: 10B      JNC 0685
 *   0665: 2E6      ? C<>0 X
 *   0666: 0F7      JC 0684
 *   0667: 3EE      A SL W
 *   0668: 0EB      JNC 0685
 *   0669: 0CC      ? S=1 10
 *   066A: 05F      JC 0675
 *   066B: 0C8      S=1 10
 *   066C: 14C      ? S=1 6
 *   066D: 037      JC 0673
 *   066E: 148      S=1 6
 *   066F: 373      JNC 065D
 *   0670: 061 0A0  ?NC GOSUB 2818
 *   0672: 2A3      JNC 0646
 *   0673: 144      S=0 6
 *   0674: 34B      JNC 065D
 *   0675: 0C4      S=0 10
 *   0676: 34C      ? S=1 12
 *   0677: 3AB      JNC 066C
 *   0678: 28C      ? S=1 7
 *   0679: 01B      JNC 067C
 *   067A: 284      S=0 7
 *   067B: 313      JNC 065D
 *   067C: 288      S=1 7
 *   067D: 303      JNC 065D
 */
static hp_md_status reduce_quadrants(trig_ctx *t){
    nut_state *s=t->s;
    MC();AL(C_DOUBLE,W);AL(C_DOUBLE,W);AL(C_DOUBLE,W);
    AL(C_SR,W);AL(BC_EX,W);AL(C_NONZERO,M);
    if(!branch(s)){
        /* Long decimal reduction by a scaled full turn. */
        do{
            do{AL(A_SUB_B,W);}while(!branch(s));
            AL(A_ADD_B,W);AL(A_SL,W);AL(C_DEC,X);
        }while(!branch(s));
        AL(C_ZERO,W);AL(BC_EX,W);C_M();AL(C_DOUBLE,W);
        if(flag(t,F_RADIAN)){AL(A_SR,W);AL(C_SR,W);}
        AL(BC_EX,W);
        /* Each passed quadrant flips the ratio; every other one can
         * change the final sign.  S7 retains the input-sign parity. */
        for(;;){
            AL(A_SUB_B,W);
            if(branch(s)){AL(A_ADD_B,W);break;}
            if(flag(t,F_RATIO)){
                set_flag(t,F_RATIO,false);
                if(flag(t,F_SINCOS)){
                    set_flag(t,F_NEG_INPUT,!flag(t,F_NEG_INPUT));
                    continue;
                }
            }else set_flag(t,F_RATIO,true);
            set_flag(t,F_NEG_RESULT,!flag(t,F_NEG_RESULT));
        }
    }
    AL(BC_EX,W);C_M();AL(BC_EX,W);
    return HP_MD_OK;
}

/*
 * Original NUT ROM 0663–0699:
 *   0663: 04C      ? S=1 4
 *   0664: 10B      JNC 0685
 *   0665: 2E6      ? C<>0 X
 *   0666: 0F7      JC 0684
 *   0667: 3EE      A SL W
 *   0668: 0EB      JNC 0685
 *   0669: 0CC      ? S=1 10
 *   066A: 05F      JC 0675
 *   066B: 0C8      S=1 10
 *   066C: 14C      ? S=1 6
 *   066D: 037      JC 0673
 *   066E: 148      S=1 6
 *   066F: 373      JNC 065D
 *   0670: 061 0A0  ?NC GOSUB 2818
 *   0672: 2A3      JNC 0646
 *   0673: 144      S=0 6
 *   0674: 34B      JNC 065D
 *   0675: 0C4      S=0 10
 *   0676: 34C      ? S=1 12
 *   0677: 3AB      JNC 066C
 *   0678: 28C      ? S=1 7
 *   0679: 01B      JNC 067C
 *   067A: 284      S=0 7
 *   067B: 313      JNC 065D
 *   067C: 288      S=1 7
 *   067D: 303      JNC 065D
 *   067E: 06E      AB EX W
 *   067F: 18E      A=A-B W
 *   0680: 000      NOP
 *   0681: 381 08C  ?NC GOSUB 23E0
 *   0683: 03B      JNC 068A
 *   0684: 226      C=C+1 X
 *   0685: 2F6      ? C<>0 XS
 *   0686: 027      JC 068A
 *   0687: 18E      A=A-B W
 *   0688: 3B3      JNC 067E
 *   0689: 12E      A=A+B W
 *   068A: 266      C=C-1 X
 *   068B: 000      NOP
 *   068C: 3FD 038  ?NC GOSUB 0EFF
 *   068E: 04C      ? S=1 4
 *   068F: 05F      JC 069A
 *   0690: 198      C=M
 *   0691: 1EE      C=C+C W
 *   0692: 266      C=C-1 X
 *   0693: 000      NOP
 *   0694: 185 03C  ?NC GOSUB 0F61
 *   0696: 011 0A0  ?NC GOSUB 2804
 *   0698: 395 038  ?NC GOSUB 0EE5
 * Original NUT ROM 067E–0683:
 *   067E: 06E      AB EX W
 *   067F: 18E      A=A-B W
 *   0680: 000      NOP
 *   0681: 381 08C  ?NC GOSUB 23E0
 *   0683: 03B      JNC 068A
 * Original NUT ROM 23E0–23E5:
 *   23E0: 0CC      ? S=1 10
 *   23E1: 01F      JC 23E4
 *   23E2: 0C8      S=1 10
 *   23E3: 3E0      RTN
 *   23E4: 0C4      S=0 10
 *   23E5: 3E0      RTN
 */
static hp_md_status reduce_octant_and_convert(trig_ctx *t){
    nut_state *s=t->s;
    if(flag(t,F_RADIAN)){
        AL(C_NONZERO,X);
        if(branch(s)){AL(C_INC,X);}
        else{AL(A_SL,W);}
    }
    AL(C_NONZERO,XS);
    if(!branch(s)){
        AL(A_SUB_B,W);
        if(!branch(s)){
            AL(AB_EX,W);AL(A_SUB_B,W);
            set_flag(t,F_RATIO,!flag(t,F_RATIO));
        }else{AL(A_ADD_B,W);}
    }
    AL(C_DEC,X);s->carry=false;
    hp_rom_normalize_mantissa(s,0,0);
    if(!flag(t,F_RADIAN)){
        C_M();AL(C_DOUBLE,W);AL(C_DEC,X);
        CALL(divide_prepared_angle(t));
        CALL(prepare_pi_over_four(t));
        CALL(hp_rom_mul_extended(s,0,0));
    }
    return HP_MD_OK;
}

/*
 * Original NUT ROM 069A–06A7:
 *   069A: 1D8      CM EX
 *   069B: 0AE      AC EX W
 *   069C: 10E      A=C W
 *   069D: 226      C=C+1 X
 *   069E: 03B      JNC 06A5
 *   069F: 06E      AB EX W
 *   06A0: 3EE      A SL W
 *   06A1: 03B      JNC 06A8
 *   06A2: 3D4      DEC PT
 *   06A3: 154      ? PT= 6
 *   06A4: 1AF      JC 06D9
 *   06A5: 226      C=C+1 X
 *   06A6: 3E3      JNC 06A2
 *   06A7: 06E      AB EX W
 */
static hp_md_status prepare_residual(trig_ctx *t,bool *tiny){
    nut_state *s=t->s;*tiny=false;
    CM();AL(AC_EX,W);AL(A_FROM_C,W);AL(C_INC,X);
    if(branch(s)){AL(AB_EX,W);AL(A_SL,W);return HP_MD_OK;}
    for(;;){
        AL(C_INC,X);
        if(branch(s)){AL(AB_EX,W);return HP_MD_OK;}
        DECPT();
        if(at_pt(s,6)){*tiny=true;return HP_MD_OK;}
    }
}

/*
 * Original NUT ROM 06A8–06B5:
 *   06A8: 04E      C=0 W
 *   06A9: 37D 014  ?NC GOSUB 05DF
 *   06AB: 0EE      BC EX W
 *   06AC: 013      JNC 06AE
 *   06AD: 23E      C=C+1 S
 *   06AE: 18E      A=A-B W
 *   06AF: 3F3      JNC 06AD
 *   06B0: 12E      A=A+B W
 *   06B1: 3D4      DEC PT
 *   06B2: 3CE      C SR W
 *   06B3: 3EE      A SL W
 *   06B4: 154      ? PT= 6
 *   06B5: 3A3      JNC 06A9
 */
static hp_md_status pseudo_divide(trig_ctx *t){
    nut_state *s=t->s;
    AL(C_ZERO,W);
    do{
        CALL(load_arctan_weight(t));AL(BC_EX,W);
        /* Quotient digit: subtract elementary angle until borrow,
         * restore the residual, and scale by one decimal decade. */
        for(;;){
            AL(A_SUB_B,W);
            if(branch(s))break;
            AL(C_INC,S);
        }
        AL(A_ADD_B,W);DECPT();AL(C_SR,W);AL(A_SL,W);
    }while(!at_pt(s,6));
    return HP_MD_OK;
}

/*
 * Original NUT ROM 06B6–06D8:
 *   06B6: 1D8      CM EX
 *   06B7: 38E      A SR W
 *   06B8: 38E      A SR W
 *   06B9: 04E      C=0 W
 *   06BA: 35C      PT= 12
 *   06BB: 050      LC 1
 *   06BC: 1D8      CM EX
 *   06BD: 39C      PT= 0
 *   06BE: 190      LC 6
 *   06BF: 190      LC 6
 *   06C0: 05B      JNC 06CB
 *   06C1: 38A      A SR WP
 *   06C2: 38A      A SR WP
 *   06C3: 1BE      A=A-1 S
 *   06C4: 3EB      JNC 06C1
 *   06C5: 01E      A=0 S
 *   06C6: 1D8      CM EX
 *   06C7: 0AE      AC EX W
 *   06C8: 24E      C=A-C W
 *   06C9: 12E      A=A+B W
 *   06CA: 1D8      CM EX
 *   06CB: 08E      B=A W
 *   06CC: 11E      A=C S
 *   06CD: 262      C=C-1 P
 *   06CE: 3AB      JNC 06C3
 *   06CF: 0AE      AC EX W
 *   06D0: 3FA      A SL M
 *   06D1: 0AE      AC EX W
 *   06D2: 2FA      ? C<>0 M
 *   06D3: 073      JNC 06E1
 *   06D4: 27E      C=C-1 S
 *   06D5: 266      C=C-1 X
 *   06D6: 01E      A=0 S
 *   06D7: 38E      A SR W
 *   06D8: 39B      JNC 06CB
 */
static hp_md_status pseudo_multiply(trig_ctx *t){
    nut_state *s=t->s;
    CM();AL(A_SR,W);AL(A_SR,W);AL(C_ZERO,W);
    PT(12);LC(1);CM();PT(0);LC(6);LC(6);
    /* Each pseudo-quotient digit selects a count of elementary
     * rotations. A/B/M preserve the original fixed-point scaling. */
    for(;;){
        for(;;){
            AL(B_FROM_A,W);AL(A_FROM_C,S);AL(C_DEC,P);
            if(branch(s))break;
            AL(A_DEC,S);
            while(!branch(s)){
                AL(A_SR,WP);AL(A_SR,WP);AL(A_DEC,S);
            }
            AL(A_ZERO,S);CM();AL(AC_EX,W);
            AL(C_FROM_A_SUB_C,W);AL(A_ADD_B,W);CM();
        }
        AL(AC_EX,W);AL(A_SL,M);AL(AC_EX,W);AL(C_NONZERO,M);
        if(!branch(s))break;
        AL(C_DEC,S);AL(C_DEC,X);AL(A_ZERO,S);AL(A_SR,W);
    }
    return HP_MD_OK;
}

/*
 * Original NUT ROM 101E–1034:
 *   101E: 04E      C=0 W
 *   101F: 270      SEL RAM
 *   1020: 178      C=REG 5
 *   1021: 1A8      REG=C 6
 *   1022: 138      C=REG 4
 *   1023: 168      REG=C 5
 *   1024: 0CE      C=B W
 *   1025: 0BE      AC EX S
 *   1026: 11E      A=C S
 *   1027: 128      REG=C 4
 *   1028: 1F8      C=REG 7
 *   1029: 0BA      AC EX M
 *   102A: 19C      PT= 11
 *   102B: 3EA      A SL WP
 *   102C: 3EA      A SL WP
 *   102D: 3EA      A SL WP
 *   102E: 0BA      AC EX M
 *   102F: 1E8      REG=C 7
 *   1030: 0AA      AC EX WP
 *   1031: 38A      A SR WP
 *   1032: 38A      A SR WP
 *   1033: 38A      A SR WP
 *   1034: 0EB      JNC 1051
 * Original NUT ROM 1051–1052:
 *   1051: 35C      PT= 12
 *   1052: 3E0      RTN
 */
static hp_md_status prepare_square(trig_ctx *t){
    nut_state *s=t->s;
    AL(C_ZERO,W);
    /* RAM stack housekeeping is local scratch, not a machine RAM bus. */
    t->scratch[2]=t->scratch[1];t->scratch[1]=t->scratch[0];
    AL(C_FROM_B,W);AL(AC_EX,S);AL(A_FROM_C,S);
    t->scratch[0]=s->c;nut_copy(s,&s->c,t->scratch[3],NUT_W);
    AL(AC_EX,M);PT(11);
    for(unsigned i=0;i<3;i++){AL(A_SL,WP);}
    AL(AC_EX,M);t->scratch[3]=s->c;AL(AC_EX,WP);
    for(unsigned i=0;i<3;i++){AL(A_SR,WP);}
    PT(12);return HP_MD_OK;
}

/*
 * Original NUT ROM 1159–116F:
 *   1159: 2FA      ? C<>0 M
 *   115A: 017      JC 115C
 *   115B: 04E      C=0 W
 *   115C: 2A0      SET DEC
 *   115D: 35C      PT= 12
 *   115E: 2F6      ? C<>0 XS
 *   115F: 02B      JNC 1164
 *   1160: 286      C=-C X
 *   1161: 2F6      ? C<>0 XS
 *   1162: 01F      JC 1165
 *   1163: 286      C=-C X
 *   1164: 3E0      RTN
 *   1165: 1F6      C=C+C XS
 *   1166: 01F      JC 1169
 *   1167: 04E      C=0 W
 *   1168: 033      JNC 116E
 *   1169: 04A      C=0 WP
 *   116A: 26A      C=C-1 WP
 *   116B: 056      C=0 XS
 *   116C: 388      S=1 0
 *   116D: 3D4      DEC PT
 *   116E: 3D4      DEC PT
 *   116F: 3E0      RTN
 */
static hp_md_status prepare_square_range(trig_ctx *t){
    nut_state *s=t->s;
    AL(C_NONZERO,M);if(!branch(s)){AL(C_ZERO,W);}
    nut_set_decimal(s,true);PT(12);AL(C_NONZERO,XS);
    if(!branch(s))return HP_MD_OK;
    AL(C_NEG,X);AL(C_NONZERO,XS);
    if(!branch(s)){AL(C_NEG,X);s->carry=false;return HP_MD_OK;}
    AL(C_DOUBLE,XS);
    if(branch(s)){
        AL(C_ZERO,WP);AL(C_DEC,WP);AL(C_ZERO,XS);
        set_flag(t,F_RANGE,true);DECPT();
    }else{AL(C_ZERO,W);}
    DECPT();return HP_MD_OK;
}

/*
 * Original NUT ROM 201C–2020:
 *   201C: 0AE      AC EX W
 *   201D: 10E      A=C W
 *   201E: 158      M=C
 *   201F: 0CE      C=B W
 *   2020: 16B      JNC 204D
 * Original NUT ROM 204D–204E:
 *   204D: 395 03A  ?NC GOTO 0EE5
 */
static hp_md_status square_extended(trig_ctx *t){
    nut_state *s=t->s;
    AL(AC_EX,W);AL(A_FROM_C,W);MC();AL(C_FROM_B,W);
    s->carry=false;return hp_rom_mul_extended(s,0,0);
}

/*
 * Original NUT ROM 109E–10A5:
 *   109E: 04E      C=0 W
 *   109F: 023      JNC 10A3
 *   10A0: 01E      A=0 S
 *   10A1: 04E      C=0 W
 *   10A2: 2BE      C=-C-1 S
 *   10A3: 35C      PT= 12
 *   10A4: 050      LC 1
 *   10A5: 0E3      JNC 10C1
 */
static hp_md_status add_one(trig_ctx *t){
    nut_state *s=t->s;
    AL(C_ZERO,W);PT(12);LC(1);
    return hp_rom_add_prepared(s,0,0);
}

/*
 * Original NUT ROM 21FF–2211:
 *   21FF: 0A6      AC EX X
 *   2200: 106      A=C X
 *   2201: 0DA      C=B M
 *   2202: 165 044  ?NC GOSUB 1159
 *   2204: 384      S=0 0
 *   2205: 354      ? PT= 12
 *   2206: 027      JC 220A
 *   2207: 0D4      ? PT= 10
 *   2208: 047      JC 2210
 *   2209: 02E      B=0 W
 *   220A: 071 080  ?NC GOSUB 201C
 *   220C: 279 040  ?NC GOSUB 109E
 *   220E: 299 03E  ?NC GOTO 0FA6
 *   2210: 01E      A=0 S
 *   2211: 3E0      RTN
 */
static hp_md_status sqrt_one_plus_square(trig_ctx *t){
    nut_state *s=t->s;
    AL(AC_EX,X);AL(A_FROM_C,X);AL(C_FROM_B,M);
    CALL(prepare_square_range(t));set_flag(t,F_RANGE,false);
    if(!at_pt(s,12)){
        if(at_pt(s,10)){AL(A_ZERO,S);return HP_MD_OK;}
        AL(B_ZERO,W);
    }
    CALL(square_extended(t));CALL(add_one(t));
    return trig_sqrt_prepared(s);
}

/*
 * Original NUT ROM 06D9–06E0:
 *   06D9: 198      C=M
 *   06DA: 2CC      ? S=1 13
 *   06DB: 0B7      JC 06F1
 *   06DC: 0CC      ? S=1 10
 *   06DD: 0A3      JNC 06F1
 *   06DE: 10D 03C  ?NC GOSUB 0F43
 *   06E0: 08B      JNC 06F1
 * Original NUT ROM 06E1–06F0:
 *   06E1: 05E      C=0 S
 *   06E2: 1D8      CM EX
 *   06E3: 0AE      AC EX W
 *   06E4: 198      C=M
 *   06E5: 1AE      A=A-1 W
 *   06E6: 2CC      ? S=1 13
 *   06E7: 01F      JC 06EA
 *   06E8: 0CC      ? S=1 10
 *   06E9: 01F      JC 06EC
 *   06EA: 286      C=-C X
 *   06EB: 06E      AB EX W
 *   06EC: 2DA      ? B<>0 M
 *   06ED: 173      JNC 071B
 *   06EE: 1D8      CM EX
 *   06EF: 1C1 03C  ?NC GOSUB 0F70
 * Original NUT ROM 071B–0723:
 *   071B: 04E      C=0 W
 *   071C: 35C      PT= 12
 *   071D: 27A      C=C-1 M
 *   071E: 236      C=C+1 XS
 *   071F: 10E      A=C W
 *   0720: 08E      B=A W
 *   0721: 34C      ? S=1 12
 *   0722: 3A0      ? NC RTN
 *   0723: 273      JNC 06F1
 */
static hp_md_status form_ratio(trig_ctx *t,bool tiny,bool *pole){
    nut_state *s=t->s;*pole=false;
    if(tiny){
        C_M();
        if(!flag(t,F_COMPLEX)&&flag(t,F_RATIO))CALL(reciprocal(t));
        return HP_MD_OK;
    }
    AL(C_ZERO,S);CM();AL(AC_EX,W);C_M();AL(A_DEC,W);
    if(flag(t,F_COMPLEX)||!flag(t,F_RATIO)){AL(C_NEG,X);AL(AB_EX,W);}
    AL(B_NONZERO,M);
    if(!branch(s)){
        AL(C_ZERO,W);PT(12);AL(C_DEC,M);AL(C_INC,XS);
        AL(A_FROM_C,W);AL(B_FROM_A,W);
        *pole=true;return HP_MD_OK;
    }
    CM();return hp_rom_div_digits(s,0,0);
}

/*
 * Original NUT ROM 06F1–06FE:
 *   06F1: 34C      ? S=1 12
 *   06F2: 04B      JNC 06FB
 *   06F3: 079 040  ?NC GOSUB 101E
 *   06F5: 3FD 084  ?NC GOSUB 21FF
 *   06F7: 2CC      ? S=1 13
 *   06F8: 03F      JC 06FF
 *   06F9: 10D 03C  ?NC GOSUB 0F43
 *   06FB: 14C      ? S=1 6
 *   06FC: 3A0      ? NC RTN
 *   06FD: 2BE      C=-C-1 S
 *   06FE: 3E0      RTN
 */
static hp_md_status finish_trig(trig_ctx *t,bool pole){
    nut_state *s=t->s;
    if(flag(t,F_SINCOS)){
        CALL(prepare_square(t));CALL(sqrt_one_plus_square(t));
        if(flag(t,F_COMPLEX))return HP_MD_INVALID;
        CALL(reciprocal(t));
    }else if(pole)return HP_MD_OK;
    if(flag(t,F_NEG_RESULT)){AL(C_NEG_MINUS_ONE,S);}
    s->carry=false;return HP_MD_OK;
}

static hp_md_status trig_kernel(trig_ctx *t){
    nut_state *s=t->s;bool tiny,pole;
    CALL(prepare_angle(t));CALL(choose_angle_scale(t));
    CALL(reduce_quadrants(t));CALL(reduce_octant_and_convert(t));
    CALL(prepare_residual(t,&tiny));
    if(!tiny){CALL(pseudo_divide(t));CALL(pseudo_multiply(t));}
    CALL(form_ratio(t,tiny,&pole));
    return finish_trig(t,pole);
}

/* Native input arguments replace keyboard/RAM mode setup.
 * Original entry/setup path (real input):
 *   0FD5: 0C8      S=1 10
 *   0FD6: 348      S=1 12
 *   0FD7: 0A5 0A0  ?NC GOSUB 2829
 *   0FD9: 07D 01A  ?NC GOTO 061F
 *   203E: 27E      C=C-1 S
 *   203F: 2FE      ? C<>0 S
 *   2040: 027      JC 2044
 *   2041: 31C      PT= 1
 *   2042: 215 04E  ?NC GOTO 1385
 *   2044: 23E      C=C+1 S
 *   2045: 3E0      RTN
 *   2829: 1F8      C=REG 7
 *   282A: 144      S=0 6
 *   282B: 284      S=0 7
 *   282C: 260      SET HEX
 *   282D: 1FE      C=C+C S
 *   282E: 1FE      C=C+C S
 *   282F: 02B      JNC 2834
 *   2830: 2FE      ? C<>0 S
 *   2831: 017      JC 2833
 *   2832: 048      S=1 4
 *   2833: 088      S=1 5
 *   2834: 2A0      SET DEC
 *   2835: 35C      PT= 12
 *   2836: 0B0      C=N
 *   2837: 0F9 082  ?NC GOTO 203E
 */
static hp_md_status calculate(nut_word x,hp_angle_mode mode,hp_calc_flags *f,nut_word *out,unsigned flags){
    hp_real_parts p;
    if(!f||!out||!hp_real_decode(x,&p)||mode<HP_ANGLE_DEG||mode>HP_ANGLE_GRAD)return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.p=12;s.c=x;s.n=x;
    if(mode==HP_ANGLE_RAD)flags|=(1u<<F_RADIAN)|(1u<<F_NONDEG);
    if(mode==HP_ANGLE_GRAD)flags|=1u<<F_NONDEG;
    trig_ctx t={&s,flags,0,{0}};
    hp_md_status r=trig_kernel(&t);
    return r==HP_MD_OK?hp_range_apply(s.c,f,out):r;
}
hp_md_status hp_calc_sin(nut_word x,hp_angle_mode mode,hp_calc_flags *f,nut_word *out){return calculate(x,mode,f,out,(1u<<F_RATIO)|(1u<<F_SINCOS));}
hp_md_status hp_calc_cos(nut_word x,hp_angle_mode mode,hp_calc_flags *f,nut_word *out){return calculate(x,mode,f,out,1u<<F_SINCOS);}
hp_md_status hp_calc_tan(nut_word x,hp_angle_mode mode,hp_calc_flags *f,nut_word *out){return calculate(x,mode,f,out,0);}
