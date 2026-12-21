#include "trans.h"
#include "finalize.h"

/* Real-mode logarithm and exponential, expressed as native C algorithms.
 * ROM addresses annotate micro-operations, not dispatch targets. */
typedef struct {
    nut_state *s;
    hp_md_observer observer;
    void *context;
    unsigned flags, steps;
} trans_ctx;
#define OBS(pc) do { if (++t->steps > 100000u) return HP_MD_INVALID; \
    if (t->observer) t->observer((pc),s,t->context); } while (0)
#define O(pc) OBS(0x##pc)
#define AL(pc,op,f) do { O(pc); if (!nut_alu(s,NUT_##op,NUT_##f)) return HP_MD_INVALID; } while (0)
#define ST(pc,statement) do { O(pc); statement; } while (0)
#define J(pc) ST(pc,s->carry=false)
#define J2(pc,next) do { O(pc); J(next); } while (0)
#define BR(pc,v) O(pc); bool v=s->carry; s->carry=false
#define BR2(pc,next,v) O(pc); bool v=s->carry; O(next); s->carry=false
#define PT(pc,p) ST(pc,nut_set_pt(s,p))
#define LC(pc,d) ST(pc,nut_lc(s,d))
#define TESTPT(pc,p) ST(pc,s->carry=(nut_pt(s)==(p)))
#define FLAG(pc,n,v) ST(pc,t->flags=(t->flags&~(1u<<(n)))|((unsigned)(v)<<(n));s->carry=false)
#define TESTFLAG(pc,n) ST(pc,s->carry=(t->flags&(1u<<(n)))!=0)
#define CM(pc) ST(pc,nut_exchange(s,&s->c,&s->m,NUT_W))
#define MC(pc) ST(pc,nut_copy(s,&s->m,s->c,NUT_W))
#define C_M(pc) ST(pc,nut_copy(s,&s->c,s->m,NUT_W))
#define INCPT(pc) ST(pc,nut_inc_pt(s))
#define DECPT(pc) ST(pc,nut_dec_pt(s))
#define CALL(pc,next,fn) do { J2(pc,next); hp_md_status r=fn(t); if(r!=HP_MD_OK)return r; } while(0)
#define SHARED(fn) fn(s,t->observer,t->context)
#define SHCALL(pc,next,fn) do { J2(pc,next); hp_md_status r=SHARED(fn); if(r!=HP_MD_OK)return r; } while(0)

/* The constants are in the original LC order, not host binary floats. */
/* Native C adapter/helper (no individual ROM entry). Load decimal constants in the original LC order; each caller specifies its own ROM address.
 */
static hp_md_status load_digits(trans_ctx *t,unsigned pc,const char *digits){
    nut_state *s=t->s;
    while (*digits){OBS(pc);nut_lc(s,(unsigned)(*digits++-'0'));++pc;}
    return HP_MD_OK;
}
#define DIGITS(pc,d) do {hp_md_status r=load_digits(t,0x##pc,d);if(r!=HP_MD_OK)return r;}while(0)
#define LDI(pc,next,value) do { O(pc);ST(next,s->c=(s->c&~UINT64_C(0xfff))|(value);s->carry=false); }while(0)
/* Shared constant-loader tail: exchange B/C and return.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1257-1258 ---
 * 1257: 0EE      BC EX W
 * 1258: 3E0      RTN
 */
static hp_md_status weight_done(trans_ctx *t){
    nut_state *s=t->s;
    AL(1257,BC_EX,W);J(1258);return HP_MD_OK;
}
/* Load the original decimal constant ln(10) with guard digits.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1228-1236 ---
 * 1228: 35C      PT= 12
 * 1229: 090      LC 2
 * 122A: 0D0      LC 3
 * 122B: 010      LC 0
 * 122C: 090      LC 2
 * 122D: 150      LC 5
 * 122E: 210      LC 8
 * 122F: 150      LC 5
 * 1230: 010      LC 0
 * 1231: 250      LC 9
 * 1232: 090      LC 2
 * 1233: 250      LC 9
 * 1234: 250      LC 9
 * 1235: 110      LC 4
 * 1236: 10B      JNC 1257
 */
static hp_md_status load_ln10(trans_ctx *t){
    nut_state *s=t->s;
    PT(1228,12);DIGITS(1229,"2302585092994");J(1236);
    return weight_done(t);
}
/* Alternate constant-loader entry, exchanging B and C first.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1227 ---
 * 1227: 0EE      BC EX W
 */
static hp_md_status load_ln10_exchange(trans_ctx *t){
    nut_state *s=t->s;
    AL(1227,BC_EX,W);return load_ln10(t);
}
/* Select a pseudo-division logarithm weight by pointer; original LC and LDI constants retained.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1237-1258 ---
 * 1237: 04E      C=0 W
 * 1238: 354      ? PT= 12
 * 1239: 097      JC 124B
 * 123A: 27A      C=C-1 M
 * 123B: 110      LC 4
 * 123C: 23A      C=C+1 M
 * 123D: 0D4      ? PT= 10
 * 123E: 0DF      JC 1259
 * 123F: 254      ? PT= 9
 * 1240: 137      JC 1266
 * 1241: 114      ? PT= 8
 * 1242: 17F      JC 1271
 * 1243: 294      ? PT= 7
 * 1244: 1BF      JC 127B
 * 1245: 154      ? PT= 6
 * 1246: 1E7      JC 1282
 * 1247: 39C      PT= 0
 * 1248: 0D0      LC 3
 * 1249: 15C      PT= 6
 * 124A: 06B      JNC 1257
 * 124B: 190      LC 6
 * 124C: 250      LC 9
 * 124D: 0D0      LC 3
 * 124E: 050      LC 1
 * 124F: 110      LC 4
 * 1250: 1D0      LC 7
 * 1251: 050      LC 1
 * 1252: 210      LC 8
 * 1253: 010      LC 0
 * 1254: 150      LC 5
 * 1255: 190      LC 6
 * 1256: 35C      PT= 12
 * 1257: 0EE      BC EX W
 * 1258: 3E0      RTN
 * --- 1259-1265 ---
 * 1259: 0D0      LC 3
 * 125A: 050      LC 1
 * 125B: 010      LC 0
 * 125C: 050      LC 1
 * 125D: 1D0      LC 7
 * 125E: 250      LC 9
 * 125F: 210      LC 8
 * 1260: 010      LC 0
 * 1261: 110      LC 4
 * 1262: 0D0      LC 3
 * 1263: 0D0      LC 3
 * 1264: 19C      PT= 11
 * 1265: 393      JNC 1257
 * --- 1266-1270 ---
 * 1266: 11C      PT= 8
 * 1267: 0D0      LC 3
 * 1268: 0D0      LC 3
 * 1269: 010      LC 0
 * 126A: 210      LC 8
 * 126B: 150      LC 5
 * 126C: 0D0      LC 3
 * 126D: 130 168  LDI 168
 * 126F: 0DC      PT= 10
 * 1270: 33B      JNC 1257
 * --- 1271-127A ---
 * 1271: 15C      PT= 6
 * 1272: 0D0      LC 3
 * 1273: 0D0      LC 3
 * 1274: 0D0      LC 3
 * 1275: 010      LC 0
 * 1276: 210      LC 8
 * 1277: 0D0      LC 3
 * 1278: 150      LC 5
 * 1279: 25C      PT= 9
 * 127A: 2EB      JNC 1257
 * --- 127B-1281 ---
 * 127B: 05C      PT= 4
 * 127C: 0D0      LC 3
 * 127D: 0D0      LC 3
 * 127E: 130 331  LDI 331
 * 1280: 11C      PT= 8
 * 1281: 2B3      JNC 1257
 * --- 1282-1285 ---
 * 1282: 130 333  LDI 333
 * 1284: 29C      PT= 7
 * 1285: 293      JNC 1257
 */
static hp_md_status load_weight(trans_ctx *t){
    nut_state *s=t->s;
    AL(1237,C_ZERO,W);TESTPT(1238,12);BR(1239,p12);
    if(p12){DIGITS(124B,"69314718056");PT(1256,12);return weight_done(t);}
    AL(123A,C_DEC,M);LC(123B,4);AL(123C,C_INC,M);
    TESTPT(123D,10);BR(123E,p10);
    if(p10){DIGITS(1259,"31017980433");PT(1264,11);J(1265);return weight_done(t);}
    TESTPT(123F,9);BR(1240,p9);
    if(p9){PT(1266,8);DIGITS(1267,"330853");LDI(126D,126E,0x168);PT(126F,10);J(1270);return weight_done(t);}
    TESTPT(1241,8);BR(1242,p8);
    if(p8){PT(1271,6);DIGITS(1272,"3330835");PT(1279,9);J(127A);return weight_done(t);}
    TESTPT(1243,7);BR(1244,p7);
    if(p7){PT(127B,4);DIGITS(127C,"33");LDI(127E,127F,0x331);PT(1280,8);J(1281);return weight_done(t);}
    TESTPT(1245,6);BR(1246,p6);
    if(p6){LDI(1282,1283,0x333);PT(1284,7);J(1285);return weight_done(t);}
    PT(1247,0);LC(1248,3);PT(1249,6);J(124A);
    return weight_done(t);
}
/* Consume one pseudo-quotient digit and accumulate its BCD weight. */
/* Add the selected logarithm weight once per pseudo-quotient count.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1361-1367 ---
 * 1361: 12E      A=A+B W
 * 1362: 262      C=C-1 P
 * 1363: 3F3      JNC 1361
 * 1364: 042      C=0 P
 * 1365: 226      C=C+1 X
 * 1366: 3DC      INC PT
 * 1367: 3E0      RTN
 */
static hp_md_status accumulate_weight(trans_ctx *t){
    nut_state *s=t->s;
    for(;;){
        AL(1362,C_DEC,P);BR(1363,borrow);
        if(borrow)break;
        AL(1361,A_ADD_B,W);
    }
    AL(1364,C_ZERO,P);AL(1365,C_INC,X);INCPT(1366);J(1367);
    return HP_MD_OK;
}
/* Build 1 and enter the shared addition kernel.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 109E-109F ---
 * 109E: 04E      C=0 W
 * 109F: 023      JNC 10A3
 * --- 10A3-10A5 ---
 * 10A3: 35C      PT= 12
 * 10A4: 050      LC 1
 * 10A5: 0E3      JNC 10C1
 */
static hp_md_status add_one(trans_ctx *t){
    nut_state *s=t->s;
    AL(109E,C_ZERO,W);J(109F);PT(10A3,12);LC(10A4,1);J(10A5);
    return SHARED(hp_rom_add_prepared);
}
/* Construct numerator 1 and enter the shared division path.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0F43-0F4C ---
 * 0F43: 04E      C=0 W
 * 0F44: 1D8      CM EX
 * 0F45: 04E      C=0 W
 * 0F46: 35C      PT= 12
 * 0F47: 050      LC 1
 * 0F48: 0EE      BC EX W
 * 0F49: 0AE      AC EX W
 * 0F4A: 1D8      CM EX
 * 0F4B: 0AE      AC EX W
 * 0F4C: 0BB      JNC 0F63
 */
static hp_md_status reciprocal(trans_ctx *t){
    nut_state *s=t->s;
    AL(0F43,C_ZERO,W);CM(0F44);AL(0F45,C_ZERO,W);PT(0F46,12);LC(0F47,1);
    AL(0F48,BC_EX,W);AL(0F49,AC_EX,W);CM(0F4A);AL(0F4B,AC_EX,W);J(0F4C);
    return SHARED(hp_rom_div_prepared);
}
/* Negative tiny exponential correction. */
/* Small negative argument correction: shift and use division for the residual.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1170-1180 ---
 * 1170: 2BE      C=-C-1 S
 * 1171: 06E      AB EX W
 * 1172: 08E      B=A W
 * 1173: 158      M=C
 * 1174: 38E      A SR W
 * 1175: 34E      ? A<>0 W
 * 1176: 027      JC 117A
 * 1177: 198      C=M
 * 1178: 10E      A=C W
 * 1179: 3E0      RTN
 * 117A: 226      C=C+1 X
 * 117B: 3CB      JNC 1174
 * 117C: 35C      PT= 12
 * 117D: 162      A=A+1 P
 * 117E: 06E      AB EX W
 * 117F: 1C1 03E  ?NC GOTO 0F70
 */
static hp_md_status tiny_negative(trans_ctx *t){
    nut_state *s=t->s;
    AL(1170,C_NEG_MINUS_ONE,S);AL(1171,AB_EX,W);AL(1172,B_FROM_A,W);MC(1173);
    for(;;){
        AL(1174,A_SR,W);AL(1175,A_NONZERO,W);BR(1176,nz);
        if(!nz){C_M(1177);AL(1178,A_FROM_C,W);J(1179);return HP_MD_OK;}
        AL(117A,C_INC,X);BR(117B,carry);
        if(carry)break;
    }
    PT(117C,12);AL(117D,A_INC,P);AL(117E,AB_EX,W);J2(117F,1180);
    return SHARED(hp_rom_div_digits);
}
/* Residual correction: uses the same long-division kernel as DIV. */
/* Residual correction: form scaled register quantities and reuse long division.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1212-1225 ---
 * 1212: 158      M=C
 * 1213: 08E      B=A W
 * 1214: 0EE      BC EX W
 * 1215: 1EE      C=C+C W
 * 1216: 1EE      C=C+C W
 * 1217: 20E      C=A+C W
 * 1218: 06E      AB EX W
 * 1219: 3CE      C SR W
 * 121A: 2EE      ? C<>0 W
 * 121B: 027      JC 121F
 * 121C: 198      C=M
 * 121D: 0AE      AC EX W
 * 121E: 3E0      RTN
 * 121F: 166      A=A+1 X
 * 1220: 3CB      JNC 1219
 * 1221: 28E      C=-C W
 * 1222: 1D8      CM EX
 * 1223: 226      C=C+1 X
 * 1224: 1B1 03E  ?NC GOTO 0F6C
 */
static hp_md_status residual(trans_ctx *t){
    nut_state *s=t->s;
    MC(1212);AL(1213,B_FROM_A,W);AL(1214,BC_EX,W);
    AL(1215,C_DOUBLE,W);AL(1216,C_DOUBLE,W);AL(1217,C_ADD_A,W);AL(1218,AB_EX,W);
    for(;;){
        AL(1219,C_SR,W);AL(121A,C_NONZERO,W);BR(121B,nz);
        if(!nz){C_M(121C);AL(121D,AC_EX,W);J(121E);return HP_MD_OK;}
        AL(121F,A_INC,X);BR(1220,carry);
        if(carry)break;
    }
    AL(1221,C_NEG,W);CM(1222);AL(1223,C_INC,X);J2(1224,1225);
    return SHARED(hp_rom_div_from_0f6c);
}
/* Real exponent result sign and final rounding; complex mode is not exposed here.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 11C4-11C5 ---
 * 11C4: 04C      ? S=1 4
 * 11C5: 03B      JNC 11CC
 * --- 11CC-11D1 ---
 * 11CC: 28C      ? S=1 7
 * 11CD: 01B      JNC 11D0
 * 11CE: 2BE      C=-C-1 S
 * 11CF: 11E      A=C S
 * 11D0: 065 03E  ?NC GOTO 0F19
 * --- 0F19-0F1A ---
 * 0F19: 06E      AB EX W
 * 0F1A: 34B      JNC 0F03
 */
static hp_md_status exp_round(trans_ctx *t,bool test_complex){
    nut_state *s=t->s;
    if(test_complex){
        TESTFLAG(11C4,4);BR(11C5,complex);
        if(complex)return HP_MD_INVALID; /* outside real-mode API */
    }
    TESTFLAG(11CC,7);BR(11CD,neg);
    if(neg){AL(11CE,C_NEG_MINUS_ONE,S);AL(11CF,A_FROM_C,S);}
    J2(11D0,11D1);AL(0F19,AB_EX,W);J(0F1A);
    SHARED(hp_rom_round);
    return HP_MD_OK;
}
/* Build an out-of-range exponent result with appropriate sign for range finalizer.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 11B9-11C3 ---
 * 11B9: 04E      C=0 W
 * 11BA: 35C      PT= 12
 * 11BB: 26A      C=C-1 WP
 * 11BC: 10E      A=C W
 * 11BD: 21C      PT= 2
 * 11BE: 050      LC 1
 * 11BF: 10C      ? S=1 8
 * 11C0: 013      JNC 11C2
 * 11C1: 2A6      C=-C-1 X
 * 11C2: 06E      AB EX W
 * 11C3: 10E      A=C W
 */
static hp_md_status exp_large(trans_ctx *t){
    nut_state *s=t->s;
    AL(11B9,C_ZERO,W);PT(11BA,12);AL(11BB,C_DEC,WP);
    AL(11BC,A_FROM_C,W);PT(11BD,2);LC(11BE,1);TESTFLAG(11BF,8);BR(11C0,neg);
    if(neg){AL(11C1,C_NEG_MINUS_ONE,X);}
    AL(11C2,AB_EX,W);AL(11C3,A_FROM_C,W);
    return exp_round(t,true);
}
/* Handle small residual; add one and round.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 11FE-120A ---
 * 11FE: 06E      AB EX W
 * 11FF: 05A      C=0 M
 * 1200: 05E      C=0 S
 * 1201: 10E      A=C W
 * 1202: 10C      ? S=1 8
 * 1203: 1C1 045  ?C GOSUB 1170
 * 1205: 04C      ? S=1 4
 * 1206: 079 041  ?C GOSUB 101E
 * 1208: 279 040  ?NC GOSUB 109E
 * 120A: 213      JNC 11CC
 */
static hp_md_status exp_tiny(trans_ctx *t){
    nut_state *s=t->s;
    AL(11FE,AB_EX,W);AL(11FF,C_ZERO,M);AL(1200,C_ZERO,S);AL(1201,A_FROM_C,W);
    TESTFLAG(1202,8);BR2(1203,1204,neg);
    if(neg){hp_md_status r=tiny_negative(t);if(r!=HP_MD_OK)return r;}
    TESTFLAG(1205,4);BR2(1206,1207,complex);
    if(complex)return HP_MD_INVALID;
    CALL(1208,1209,add_one);J(120A);
    return exp_round(t,false);
}
/* Reconstruct exponential from pseudo-quotient digits using decimal shift/add elementary factors; reciprocal for negative argument.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 11DF-11FD ---
 * 11DF: 04C      ? S=1 4
 * 11E0: 02B      JNC 11E5
 * 11E1: 049 048  ?NC GOSUB 1212
 * 11E3: 0AE      AC EX W
 * 11E4: 06E      AB EX W
 * 11E5: 2DC      PT= 13
 * 11E6: 190      LC 6
 * 11E7: 09C      PT= 5
 * 11E8: 2FA      ? C<>0 M
 * 11E9: 0AB      JNC 11FE
 * 11EA: 3DC      INC PT
 * 11EB: 2E2      ? C<>0 P
 * 11EC: 02B      JNC 11F1
 * 11ED: 262      C=C-1 P
 * 11EE: 08E      B=A W
 * 11EF: 158      M=C
 * 11F0: 0E3      JNC 120C
 * 11F1: 226      C=C+1 X
 * 11F2: 38E      A SR W
 * 11F3: 27E      C=C-1 S
 * 11F4: 3A3      JNC 11E8
 * 11F5: 046      C=0 X
 * 11F6: 03C      RCR 3
 * 11F7: 162      A=A+1 P
 * 11F8: 06E      AB EX W
 * 11F9: 10E      A=C W
 * 11FA: 10C      ? S=1 8
 * 11FB: 10D 03D  ?C GOSUB 0F43
 * 11FD: 23B      JNC 11C4
 * --- 120B-1211 ---
 * 120B: 3AE      B SR W
 * 120C: 27E      C=C-1 S
 * 120D: 3F3      JNC 120B
 * 120E: 12E      A=A+B W
 * 120F: 17E      A=A+1 S
 * 1210: 198      C=M
 * 1211: 2D3      JNC 11EB
 */
static hp_md_status exp_reconstruct(trans_ctx *t){
    nut_state *s=t->s;
    TESTFLAG(11DF,4);BR(11E0,complex);
    if(complex){CALL(11E1,11E2,residual);AL(11E3,AC_EX,W);AL(11E4,AB_EX,W);}
    PT(11E5,13);LC(11E6,6);PT(11E7,5);
    /* Multiply by each elementary factor using shift/add repetitions. */
    for(;;){
        AL(11E8,C_NONZERO,M);BR(11E9,nz);
        if(!nz)return exp_tiny(t);
        INCPT(11EA);
        for(;;){
            AL(11EB,C_NONZERO,P);BR(11EC,digit);
            if(!digit)break;
            AL(11ED,C_DEC,P);AL(11EE,B_FROM_A,W);MC(11EF);J(11F0);
            for(;;){
                AL(120C,C_DEC,S);BR(120D,borrow);
                if(borrow)break;
                AL(120B,B_SR,W);
            }
            AL(120E,A_ADD_B,W);AL(120F,A_INC,S);C_M(1210);J(1211);
        }
        AL(11F1,C_INC,X);AL(11F2,A_SR,W);AL(11F3,C_DEC,S);BR(11F4,done);
        if(done)break;
    }
    AL(11F5,C_ZERO,X);ST(11F6,nut_rotate_c(s,3));AL(11F7,A_INC,P);
    AL(11F8,AB_EX,W);AL(11F9,A_FROM_C,W);TESTFLAG(11FA,8);BR2(11FB,11FC,neg);
    if(neg){hp_md_status r=reciprocal(t);if(r!=HP_MD_OK)return r;}
    J(11FD);return exp_round(t,true);
}
/* Pseudo-division by logarithm weights: retain the decimal digits. */
/* Extract pseudo-quotient digits by repeated subtraction of logarithm weights, restoring the overshoot.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1199-119B ---
 * 1199: 0DD 048  ?NC GOSUB 1237
 * 119B: 1C3      JNC 11D3
 * --- 11D2-11DD ---
 * 11D2: 222      C=C+1 P
 * 11D3: 18E      A=A-B W
 * 11D4: 3F3      JNC 11D2
 * 11D5: 12E      A=A+B W
 * 11D6: 154      ? PT= 6
 * 11D7: 047      JC 11DF
 * 11D8: 3EE      A SL W
 * 11D9: 266      C=C-1 X
 * 11DA: 3D4      DEC PT
 * 11DB: 0EE      BC EX W
 * 11DC: 265 046  ?NC GOTO 1199
 */
static hp_md_status exp_pseudodivide(trans_ctx *t){
    nut_state *s=t->s;
    for(;;){
        CALL(1199,119A,load_weight);J(119B);
        for(;;){
            AL(11D3,A_SUB_B,W);BR(11D4,borrow);
            if(borrow)break;
            AL(11D2,C_INC,P);
        }
        AL(11D5,A_ADD_B,W);TESTPT(11D6,6);BR(11D7,done);
        if(done)return exp_reconstruct(t);
        AL(11D8,A_SL,W);AL(11D9,C_DEC,X);DECPT(11DA);
        AL(11DB,BC_EX,W);J2(11DC,11DD);
    }
}
/* Reduce the integral decades before the pseudo-division. */
/* Separate powers of ten using ln(10), checking the magnitude before pseudo-division.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 119C-119F ---
 * 119C: 0A1 048  ?NC GOSUB 1228
 * 119E: 15C      PT= 6
 * 119F: 033      JNC 11A5
 * --- 11A4-11B8 ---
 * 11A4: 23A      C=C+1 M
 * 11A5: 18E      A=A-B W
 * 11A6: 3F3      JNC 11A4
 * 11A7: 12E      A=A+B W
 * 11A8: 3EE      A SL W
 * 11A9: 266      C=C-1 X
 * 11AA: 053      JNC 11B4
 * 11AB: 09C      PT= 5
 * 11AC: 2E2      ? C<>0 P
 * 11AD: 02B      JNC 11B2
 * 11AE: 262      C=C-1 P
 * 11AF: 2E2      ? C<>0 P
 * 11B0: 04F      JC 11B9
 * 11B1: 222      C=C+1 P
 * 11B2: 35C      PT= 12
 * 11B3: 143      JNC 11DB
 * 11B4: 0AE      AC EX W
 * 11B5: 3FA      A SL M
 * 11B6: 0AE      AC EX W
 * 11B7: 2E2      ? C<>0 P
 * 11B8: 36B      JNC 11A5
 * --- 11DB-11DD ---
 * 11DB: 0EE      BC EX W
 * 11DC: 265 046  ?NC GOTO 1199
 */
static hp_md_status exp_positive_scale(trans_ctx *t){
    nut_state *s=t->s;
    CALL(119C,119D,load_ln10);PT(119E,6);J(119F);
    for(;;){
        for(;;){
            AL(11A5,A_SUB_B,W);BR(11A6,borrow);
            if(borrow)break;
            AL(11A4,C_INC,M);
        }
        AL(11A7,A_ADD_B,W);AL(11A8,A_SL,W);AL(11A9,C_DEC,X);BR(11AA,exhausted);
        if(exhausted)break;
        AL(11B4,AC_EX,W);AL(11B5,A_SL,M);AL(11B6,AC_EX,W);
        AL(11B7,C_NONZERO,P);BR(11B8,large);
        if(large)return exp_large(t);
    }
    PT(11AB,5);AL(11AC,C_NONZERO,P);BR(11AD,nz);
    if(nz){
        AL(11AE,C_DEC,P);AL(11AF,C_NONZERO,P);BR(11B0,large);
        if(large)return exp_large(t);
        AL(11B1,C_INC,P);
    }
    PT(11B2,12);J(11B3);AL(11DB,BC_EX,W);J2(11DC,11DD);
    return exp_pseudodivide(t);
}
static hp_md_status exp_prepared(trans_ctx *t);
/* EXP input preparation: split mantissa and exponent/sign.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1181-1184 ---
 * 1181: 02E      B=0 W
 * 1182: 0FA      BC EX M
 * 1183: 0AE      AC EX W
 * 1184: 284      S=0 7
 */
static hp_md_status exp_core(trans_ctx *t){
    nut_state *s=t->s;
    AL(1181,B_ZERO,W);AL(1182,BC_EX,M);AL(1183,AC_EX,W);
    FLAG(1184,7,0);return exp_prepared(t);
}
/* Shared EXP entry for extended-precision products (1356 -> 1185). */
/* EXP shared entry: save sign, shift mantissa to working scale and select tiny/normal/large path.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1185-1198 ---
 * 1185: 104      S=0 8
 * 1186: 35E      ? A<>0 S
 * 1187: 013      JNC 1189
 * 1188: 108      S=1 8
 * 1189: 01E      A=0 S
 * 118A: 01A      A=0 M
 * 118B: 06E      AB EX W
 * 118C: 0CE      C=B W
 * 118D: 1E6      C=C+C X
 * 118E: 073      JNC 119C
 * 118F: 0CE      C=B W
 * 1190: 35E      ? A<>0 S
 * 1191: 07F      JC 11A0
 * 1192: 2DC      PT= 13
 * 1193: 3D4      DEC PT
 * 1194: 094      ? PT= 5
 * 1195: 379 047  ?C GOTO 11DE
 * 1197: 226      C=C+1 X
 * 1198: 3DB      JNC 1193
 * --- 11A0-11A3 ---
 * 11A0: 06E      AB EX W
 * 11A1: 166      A=A+1 X
 * 11A2: 3AE      B SR W
 * 11A3: 333      JNC 1189
 * --- 11DE ---
 * 11DE: 0EE      BC EX W
 */
static hp_md_status exp_prepared(trans_ctx *t){
    nut_state *s=t->s;
    FLAG(1185,8,0);AL(1186,A_NONZERO,S);BR(1187,neg);
    if(neg){FLAG(1188,8,1);}
    for(;;){
        AL(1189,A_ZERO,S);AL(118A,A_ZERO,M);AL(118B,AB_EX,W);
        AL(118C,C_FROM_B,W);AL(118D,C_DOUBLE,X);BR(118E,negative_exp);
        if(!negative_exp)return exp_positive_scale(t);
        AL(118F,C_FROM_B,W);AL(1190,A_NONZERO,S);BR(1191,shift);
        if(!shift)break;
        AL(11A0,AB_EX,W);AL(11A1,A_INC,X);AL(11A2,B_SR,W);J(11A3);
    }
    PT(1192,13);
    for(;;){
        DECPT(1193);TESTPT(1194,5);BR2(1195,1196,tiny);
        if(tiny){AL(11DE,BC_EX,W);return exp_reconstruct(t);}
        AL(1197,C_INC,X);BR(1198,ready);
        if(ready)return exp_pseudodivide(t);
    }
}
/* Normalize extended mantissa and select the power continuation when requested.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 134C-134F ---
 * 134C: 3FD 038  ?NC GOSUB 0EFF
 * 134E: 14C      ? S=1 6
 * 134F: 3A0      ? NC RTN
 */
static hp_md_status ln_finish(trans_ctx *t){
    nut_state *s=t->s;
    J2(134C,134D);SHARED(hp_rom_normalize_mantissa);
    TESTFLAG(134E,6);BR(134F,other);
    /* For y^x, the caller continues at 1350 with the extended B/A. */
    (void)other;return HP_MD_OK;
}
/* Adjust the scale and final sign, then normalize.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1343-134B ---
 * 1343: 38E      A SR W
 * 1344: 023      JNC 1348
 * 1345: 35E      ? A<>0 S
 * 1346: 3EF      JC 1343
 * 1347: 266      C=C-1 X
 * 1348: 05E      C=0 S
 * 1349: 10C      ? S=1 8
 * 134A: 3F5 019  ?C GOSUB 06FD
 * --- 06FD-06FE ---
 * 06FD: 2BE      C=-C-1 S
 * 06FE: 3E0      RTN
 */
static hp_md_status ln_adjust(trans_ctx *t){
    nut_state *s=t->s;
    AL(1345,A_NONZERO,S);BR(1346,high);
    if(high){AL(1343,A_SR,W);J(1344);}
    else{AL(1347,C_DEC,X);}
    AL(1348,C_ZERO,S);TESTFLAG(1349,8);BR2(134A,134B,negative);
    if(negative){AL(06FD,C_NEG_MINUS_ONE,S);J(06FE);}
    return ln_finish(t);
}
/* Combine decimal exponent contribution from ln(10) with weighted mantissa digits.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 132C-1340 ---
 * 132C: 02E      B=0 W
 * 132D: 39C      PT= 0
 * 132E: 082      B=A P
 * 132F: 12E      A=A+B W
 * 1330: 38E      A SR W
 * 1331: 09D 048  ?NC GOSUB 1227
 * 1333: 10C      ? S=1 8
 * 1334: 037      JC 133A
 * 1335: 06E      AB EX W
 * 1336: 18E      A=A-B W
 * 1337: 06E      AB EX W
 * 1338: 12E      A=A+B W
 * 1339: 06E      AB EX W
 * 133A: 01C      PT= 3
 * 133B: 189 04C  ?NC GOSUB 1362
 * 133D: 2FA      ? C<>0 M
 * 133E: 03B      JNC 1345
 * 133F: 38E      A SR W
 * 1340: 3DB      JNC 133B
 */
static hp_md_status ln_exponent_weight(trans_ctx *t){
    nut_state *s=t->s;
    AL(132C,B_ZERO,W);PT(132D,0);AL(132E,B_FROM_A,P);
    AL(132F,A_ADD_B,W);AL(1330,A_SR,W);CALL(1331,1332,load_ln10_exchange);
    TESTFLAG(1333,8);BR(1334,negative);
    if(!negative){
        AL(1335,AB_EX,W);AL(1336,A_SUB_B,W);AL(1337,AB_EX,W);
        AL(1338,A_ADD_B,W);AL(1339,AB_EX,W);
    }
    PT(133A,3);
    for(;;){
        CALL(133B,133C,accumulate_weight);
        AL(133D,C_NONZERO,M);BR(133E,nz);
        if(!nz)return ln_adjust(t);
        AL(133F,A_SR,W);J(1340);
    }
}
/* Convert pseudo-quotient digits to weighted logarithm. */
/* Accumulate logarithm weights from pseudo-quotient digits.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1322-132B ---
 * 1322: 38E      A SR W
 * 1323: 0EE      BC EX W
 * 1324: 0DD 048  ?NC GOSUB 1237
 * 1326: 189 04C  ?NC GOSUB 1362
 * 1328: 2FA      ? C<>0 M
 * 1329: 0E3      JNC 1345
 * 132A: 2D4      ? PT= 13
 * 132B: 3BB      JNC 1322
 */
static hp_md_status ln_weights(trans_ctx *t){
    nut_state *s=t->s;
    for(;;){
        CALL(1324,1325,load_weight);CALL(1326,1327,accumulate_weight);
        AL(1328,C_NONZERO,M);BR(1329,nz);
        if(!nz)return ln_adjust(t);
        TESTPT(132A,13);BR(132B,done);
        if(done)return ln_exponent_weight(t);
        AL(1322,A_SR,W);AL(1323,BC_EX,W);
    }
}
/* Calculate residual correction before accumulating weights.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 135C-1360 ---
 * 135C: 049 048  ?NC GOSUB 1212
 * 135E: 06E      AB EX W
 * 135F: 15C      PT= 6
 * 1360: 223      JNC 1324
 */
static hp_md_status ln_residual(trans_ctx *t){
    nut_state *s=t->s;
    CALL(135C,135D,residual);AL(135E,AB_EX,W);PT(135F,6);J(1360);
    return ln_weights(t);
}
/* Rearrange pseudo-quotient and residual; select weight accumulation path.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1316-1323 ---
 * 1316: 0AE      AC EX W
 * 1317: 08E      B=A W
 * 1318: 3EA      A SL WP
 * 1319: 3EA      A SL WP
 * 131A: 3EA      A SL WP
 * 131B: 0AE      AC EX W
 * 131C: 39C      PT= 0
 * 131D: 1D0      LC 7
 * 131E: 286      C=-C X
 * 131F: 2C6      ? B<>0 X
 * 1320: 1DB      JNC 135B
 * 1321: 15C      PT= 6
 * 1322: 38E      A SR W
 * 1323: 0EE      BC EX W
 * --- 135B ---
 * 135B: 38E      A SR W
 */
static hp_md_status ln_after_digits(trans_ctx *t){
    nut_state *s=t->s;
    AL(1316,AC_EX,W);AL(1317,B_FROM_A,W);
    AL(1318,A_SL,WP);AL(1319,A_SL,WP);AL(131A,A_SL,WP);
    AL(131B,AC_EX,W);PT(131C,0);LC(131D,7);AL(131E,C_NEG,X);
    AL(131F,B_NONZERO,X);BR(1320,nz);
    if(!nz){AL(135B,A_SR,W);return ln_residual(t);}
    PT(1321,6);AL(1322,A_SR,W);AL(1323,BC_EX,W);
    return ln_weights(t);
}
/* Pseudo-multiplication by decimal elementary factors. */
/* Pseudo-multiply by decimal elementary factors using shift/add; count accepted steps.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 12D6-12D9 ---
 * 12D6: 222      C=C+1 P
 * 12D7: 08E      B=A W
 * 12D8: 158      M=C
 * 12D9: 18B      JNC 130A
 * --- 1308-1315 ---
 * 1308: 27B      JNC 12D7
 * 1309: 38E      A SR W
 * 130A: 27E      C=C-1 S
 * 130B: 3F3      JNC 1309
 * 130C: 198      C=M
 * 130D: 12E      A=A+B W
 * 130E: 1BE      A=A-1 S
 * 130F: 23B      JNC 12D6
 * 1310: 23E      C=C+1 S
 * 1311: 06E      AB EX W
 * 1312: 3EE      A SL W
 * 1313: 3D4      DEC PT
 * 1314: 094      ? PT= 5
 * 1315: 39B      JNC 1308
 */
static hp_md_status ln_reduce_digits(trans_ctx *t){
    nut_state *s=t->s;
    for(;;){
        for(;;){
            AL(12D7,B_FROM_A,W);MC(12D8);J(12D9);
            for(;;){
                AL(130A,C_DEC,S);BR(130B,borrow);
                if(borrow)break;
                AL(1309,A_SR,W);
            }
            C_M(130C);AL(130D,A_ADD_B,W);AL(130E,A_DEC,S);BR(130F,done);
            if(done)break;
            AL(12D6,C_INC,P);
        }
        AL(1310,C_INC,S);AL(1311,AB_EX,W);AL(1312,A_SL,W);
        DECPT(1313);TESTPT(1314,5);BR(1315,done);
        if(done)return ln_after_digits(t);
        J(1308);
    }
}
/* Near-one reduction: subtract one, scale nonzero residual and invoke division; select residual or pseudo-multiply.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 12DA-12E9 ---
 * 12DA: 35C      PT= 12
 * 12DB: 0CE      C=B W
 * 12DC: 262      C=C-1 P
 * 12DD: 0AE      AC EX W
 * 12DE: 34E      ? A<>0 W
 * 12DF: 131 04E  ?NC GOTO 134C
 * 12E1: 342      ? A<>0 P
 * 12E2: 027      JC 12E6
 * 12E3: 266      C=C-1 X
 * 12E4: 3EE      A SL W
 * 12E5: 3E3      JNC 12E1
 * 12E6: 1D8      CM EX
 * 12E7: 1C1 03C  ?NC GOSUB 0F70
 * 12E9: 08B      JNC 12FA
 * --- 12FA-1308 ---
 * 12FA: 35C      PT= 12
 * 12FB: 04E      C=0 W
 * 12FC: 0A6      AC EX X
 * 12FD: 10E      A=C W
 * 12FE: 06E      AB EX W
 * 12FF: 03B      JNC 1306
 * 1300: 108      S=1 8
 * 1301: 3CB      JNC 12FA
 * 1302: 154      ? PT= 6
 * 1303: 1F7      JC 1341
 * 1304: 3D4      DEC PT
 * 1305: 23E      C=C+1 S
 * 1306: 226      C=C+1 X
 * 1307: 3DB      JNC 1302
 * 1308: 27B      JNC 12D7
 * --- 1341-1342 ---
 * 1341: 0EE      BC EX W
 * 1342: 0D3      JNC 135C
 */
static hp_md_status ln_zero_exponent(trans_ctx *t){
    nut_state *s=t->s;
    PT(12DA,12);AL(12DB,C_FROM_B,W);AL(12DC,C_DEC,P);
    AL(12DD,AC_EX,W);AL(12DE,A_NONZERO,W);BR2(12DF,12E0,nz);
    if(!nz)return ln_finish(t);
    for(;;){
        AL(12E1,A_NONZERO,P);BR(12E2,top);
        if(top)break;
        AL(12E3,C_DEC,X);AL(12E4,A_SL,W);J(12E5);
    }
    CM(12E6);SHCALL(12E7,12E8,hp_rom_div_digits);J(12E9);
    PT(12FA,12);AL(12FB,C_ZERO,W);AL(12FC,AC_EX,X);
    AL(12FD,A_FROM_C,W);AL(12FE,AB_EX,W);J(12FF);
    for(;;){
        AL(1306,C_INC,X);BR(1307,ready);
        if(ready){J(1308);return ln_reduce_digits(t);}
        TESTPT(1302,6);BR(1303,small);
        if(small){AL(1341,BC_EX,W);J(1342);return ln_residual(t);}
        DECPT(1304);AL(1305,C_INC,S);
    }
}
/* Original domain-error transfer, represented here as a C error status.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1294-1295 ---
 * 1294: 2A1 03E  ?NC GOTO 0FA8
 */
static hp_md_status ln_domain(trans_ctx *t){
    nut_state *s=t->s;
    J2(1294,1295);return HP_MD_DOMAIN;
}
static hp_md_status ln_prepared(trans_ctx *t);
/* LN input preparation.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 12BD-12C0 ---
 * 12BD: 02E      B=0 W
 * 12BE: 0FA      BC EX M
 * 12BF: 0AE      AC EX W
 * 12C0: 144      S=0 6
 */
static hp_md_status ln_core(trans_ctx *t){
    nut_state *s=t->s;
    AL(12BD,B_ZERO,W);AL(12BE,BC_EX,M);AL(12BF,AC_EX,W);
    FLAG(12C0,6,0);return ln_prepared(t);
}
/* Reject nonpositive inputs; extract exponent and sign, then start reduction.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 12C1-12D6 ---
 * 12C1: 104      S=0 8
 * 12C2: 03E      B=0 S
 * 12C3: 17E      A=A+1 S
 * 12C4: 287      JC 1294
 * 12C5: 01E      A=0 S
 * 12C6: 2DA      ? B<>0 M
 * 12C7: 26B      JNC 1294
 * 12C8: 0A6      AC EX X
 * 12C9: 106      A=C X
 * 12CA: 2E6      ? C<>0 X
 * 12CB: 07B      JNC 12DA
 * 12CC: 146      A=A+C X
 * 12CD: 01B      JNC 12D0
 * 12CE: 2A6      C=-C-1 X
 * 12CF: 108      S=1 8
 * 12D0: 00E      A=0 W
 * 12D1: 05E      C=0 S
 * 12D2: 05A      C=0 M
 * 12D3: 35C      PT= 12
 * 12D4: 18A      A=A-B WP
 * 12D5: 262      C=C-1 P
 * 12D6: 222      C=C+1 P
 */
static hp_md_status ln_prepared(trans_ctx *t){
    nut_state *s=t->s;
    FLAG(12C1,8,0);
    AL(12C2,B_ZERO,S);AL(12C3,A_INC,S);BR(12C4,negative);
    if(negative)return ln_domain(t);
    AL(12C5,A_ZERO,S);AL(12C6,B_NONZERO,M);BR(12C7,nz);
    if(!nz)return ln_domain(t);
    AL(12C8,AC_EX,X);AL(12C9,A_FROM_C,X);AL(12CA,C_NONZERO,X);BR(12CB,nonzero_exponent);
    if(!nonzero_exponent)return ln_zero_exponent(t);
    AL(12CC,A_ADD_C,X);BR(12CD,negative_exponent);
    if(negative_exponent){AL(12CE,C_NEG_MINUS_ONE,X);FLAG(12CF,8,1);}
    AL(12D0,A_ZERO,W);AL(12D1,C_ZERO,S);AL(12D2,C_ZERO,M);PT(12D3,12);
    AL(12D4,A_SUB_B,WP);AL(12D5,C_DEC,P);AL(12D6,C_INC,P);
    return ln_reduce_digits(t);
}
/* Native C adapter/helper (no individual ROM entry). Common input-state validation and selection of EXP or LN.
 */
static hp_md_status run(nut_state *s,hp_md_observer observer,void *context,bool log){
    hp_real_parts p;
    if(!s||!s->decimal||s->select_q||s->p>13||s->q>13||((s->a|s->b|s->m|s->n)&~NUT_MASK)||!hp_real_decode(s->c,&p))return HP_MD_INVALID;
    trans_ctx t={s,observer,context,0,0};
    return log?ln_core(&t):exp_core(&t);
}
/* Native C adapter/helper (no individual ROM entry). Observer-capable EXP facade; numeric entry is exp_core.
 */
hp_md_status hp_exp_rom(nut_state *s,hp_md_observer o,void *c){return run(s,o,c,false);}
/* Native C adapter/helper (no individual ROM entry). Observer-capable LN facade; numeric entry is ln_core.
 */
hp_md_status hp_ln_rom(nut_state *s,hp_md_observer o,void *c){return run(s,o,c,true);}
/* Native C adapter/helper (no individual ROM entry). Create a fresh decimal state and apply calculator range policy.
 */
static hp_md_status calculate(nut_word x,hp_calc_flags *f,nut_word *out,bool log){
    if(!f||!out)return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.c=x;
    hp_md_status r=run(&s,0,0,log);
    return r==HP_MD_OK?hp_range_apply(s.c,f,out):r;
}
/* Native C adapter/helper (no individual ROM entry). Public real EXP facade.
 */
hp_md_status hp_calc_exp(nut_word x,hp_calc_flags *f,nut_word *out){return calculate(x,f,out,false);}
/* Native C adapter/helper (no individual ROM entry). Public real LN facade.
 */
hp_md_status hp_calc_ln(nut_word x,hp_calc_flags *f,nut_word *out){return calculate(x,f,out,true);}

/* LOG10 at 0F89: divide the extended LN registers A/B by the
 * ROM constant ln(10), not the already rounded output C. */
/* LOG base 10: compute LN, then divide extended result by ln(10).
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0F89-0F90 ---
 * 0F89: 2F5 048  ?NC GOSUB 12BD
 * 0F8B: 04E      C=0 W
 * 0F8C: 158      M=C
 * 0F8D: 0A1 048  ?NC GOSUB 1228
 * 0F8F: 0EE      BC EX W
 * 0F90: 29B      JNC 0F63
 */
static hp_md_status log10_core(trans_ctx *t){
    nut_state *s=t->s;
    CALL(0F89,0F8A,ln_core);
    AL(0F8B,C_ZERO,W);MC(0F8C);
    CALL(0F8D,0F8E,load_ln10);
    AL(0F8F,BC_EX,W);J(0F90);
    return SHARED(hp_rom_div_prepared);
}
/* Multiplication leaves the pre-rounding product in M. The original
 * 1354 tail rescales a high leading digit before entering EXP. */
/* Reuse extended product saved in M; adjust leading digit before EXP.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1354-135A ---
 * 1354: 198      C=M
 * 1355: 2FE      ? C<>0 S
 * 1356: 215 046  ?NC GOTO 1185
 * 1358: 1A6      A=A-1 X
 * 1359: 0EE      BC EX W
 * 135A: 3DB      JNC 1355
 */
static hp_md_status exp_product(trans_ctx *t){
    nut_state *s=t->s;
    C_M(1354);
    for(;;){
        AL(1355,C_NONZERO,S);BR2(1356,1357,high);
        if(!high)return exp_prepared(t);
        AL(1358,A_DEC,X);AL(1359,BC_EX,W);J(135A);
    }
}
/* 10^x: load ln(10), multiply at extended precision and enter EXP product path.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 0EBB-0EC3 ---
 * 0EBB: 00E      A=0 W
 * 0EBC: 0A1 048  ?NC GOSUB 1228
 * 0EBE: 284      S=0 7
 * 0EBF: 0B0      C=N
 * 0EC0: 38D 038  ?NC GOSUB 0EE3
 * 0EC2: 151 04E  ?NC GOTO 1354
 */
static hp_md_status exp10_core(trans_ctx *t){
    nut_state *s=t->s;
    AL(0EBB,A_ZERO,W);CALL(0EBC,0EBD,load_ln10);
    FLAG(0EBE,7,0);ST(0EBF,nut_copy(s,&s->c,s->n,NUT_W));
    SHCALL(0EC0,0EC1,hp_rom_mul_prepared);J2(0EC2,0EC3);
    return exp_product(t);
}
/* Native C adapter/helper (no individual ROM entry). Exact BCD integer/parity test; ROM reference for negative bases, not a literal micro-operation translation.
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1290-12A5 ---
 * 1290: 006      A=0 X
 * 1291: 0BA      AC EX M
 * 1292: 2F6      ? C<>0 XS
 * 1293: 033      JNC 1299
 * 1294: 2A1 03E  ?NC GOTO 0FA8
 * 1296: 2E6      ? C<>0 X
 * 1297: 3EB      JNC 1294
 * 1298: 266      C=C-1 X
 * 1299: 3EE      A SL W
 * 129A: 35A      ? A<>0 M
 * 129B: 3DF      JC 1296
 * 129C: 2E6      ? C<>0 X
 * 129D: 04F      JC 12A6
 * 129E: 0BE      AC EX S
 * 129F: 11E      A=C S
 * 12A0: 1FE      C=C+C S
 * 12A1: 1FE      C=C+C S
 * 12A2: 21E      C=A+C S
 * 12A3: 2FE      ? C<>0 S
 * 12A4: 013      JNC 12A6
 * 12A5: 288      S=1 7
 */
static bool integer_parity(hp_real_parts x, bool *odd){
    /* Exact integer test on the ten stored BCD mantissa digits.
     * Equivalent to 1290..12A5 for the real negative-base case. */
    *odd=false;
    if(!x.mantissa)return true;
    if(x.exponent<0)return false;
    if(x.exponent>9)return true;
    uint64_t m=x.mantissa;
    for(int k=x.exponent;k<9;++k){if(m%10)return false;m/=10;}
    *odd=(m%2)!=0;return true;
}
/* Power: native argument/zero/parity checks replace keyboard/RAM setup (first excerpt, context only). Extended LN and multiplication invoke original numeric entries (subsequent excerpts).
 * ROM reference (address : 10-bit word(s) : decoded NUT mnemonic).
 * --- 1286-12AC ---
 * 1286: 02E      B=0 W
 * 1287: 0FA      BC EX M
 * 1288: 0AE      AC EX W
 * 1289: 079 040  ?NC GOSUB 101E
 * 128B: 284      S=0 7
 * 128C: 0D1 080  ?NC GOSUB 2034
 * 128E: 35E      ? A<>0 S
 * 128F: 0BB      JNC 12A6
 * 1290: 006      A=0 X
 * 1291: 0BA      AC EX M
 * 1292: 2F6      ? C<>0 XS
 * 1293: 033      JNC 1299
 * 1294: 2A1 03E  ?NC GOTO 0FA8
 * 1296: 2E6      ? C<>0 X
 * 1297: 3EB      JNC 1294
 * 1298: 266      C=C-1 X
 * 1299: 3EE      A SL W
 * 129A: 35A      ? A<>0 M
 * 129B: 3DF      JC 1296
 * 129C: 2E6      ? C<>0 X
 * 129D: 04F      JC 12A6
 * 129E: 0BE      AC EX S
 * 129F: 11E      A=C S
 * 12A0: 1FE      C=C+C S
 * 12A1: 1FE      C=C+C S
 * 12A2: 21E      C=A+C S
 * 12A3: 2FE      ? C<>0 S
 * 12A4: 013      JNC 12A6
 * 12A5: 288      S=1 7
 * 12A6: 159 0A4  ?NC GOSUB 2956
 * 12A8: 05E      C=0 S
 * 12A9: 2B5 048  ?NC GOSUB 12AD
 * 12AB: 245 002  ?NC GOTO 0091
 * --- 12AD-12B2 ---
 * 12AD: 02E      B=0 W
 * 12AE: 0FA      BC EX M
 * 12AF: 0AE      AC EX W
 * 12B0: 148      S=1 6
 * 12B1: 2DA      ? B<>0 M
 * 12B2: 07F      JC 12C1
 * --- 1037-1045 ---
 * 1037: 04E      C=0 W
 * 1038: 270      SEL RAM
 * 1039: 0EE      BC EX W
 * 103A: 1D8      CM EX
 * 103B: 1F8      C=REG 7
 * 103C: 11A      A=C M
 * 103D: 09A      B=A M
 * 103E: 3BA      B SR M
 * 103F: 3BA      B SR M
 * 1040: 3BA      B SR M
 * 1041: 11C      PT= 8
 * 1042: 0EA      BC EX WP
 * 1043: 0E6      BC EX X
 * 1044: 1E8      REG=C 7
 * 1045: 138      C=REG 4
 * --- 1352-1353 ---
 * 1352: 395 038  ?NC GOSUB 0EE5
 */
static hp_md_status power_core(trans_ctx *t,nut_word y,nut_word x){
    nut_state *s=t->s;
    hp_real_parts base,exponent;
    if(!hp_real_decode(y,&base)||!hp_real_decode(x,&exponent))return HP_MD_INVALID;
    if(!base.mantissa){
        if(!exponent.mantissa||exponent.negative)return HP_MD_DOMAIN;
        s->c=0;return HP_MD_OK;
    }
    bool odd=false;
    if(base.negative&&!integer_parity(exponent,&odd))return HP_MD_DOMAIN;
    /* Native counterpart of keyboard/RAM setup 1286..12AC.
     * Keep x outside the ROM register file; no RAM/stack emulation. */
    t->flags=odd?1u<<7:0;
    s->a=0;s->c=y&UINT64_C(0x000fffffffffffff);s->n=x;
    AL(12AD,B_ZERO,W);AL(12AE,BC_EX,M);AL(12AF,AC_EX,W);
    FLAG(12B0,6,1);AL(12B1,B_NONZERO,M);BR(12B2,nz);
    if(!nz)return HP_MD_INVALID;
    hp_md_status r=ln_prepared(t);if(r!=HP_MD_OK)return r;
    /* 1037 reads the saved exponent from the RPN stack, placing its
     * mantissa in C and sign/exponent in M. Native argument handoff.
     * A/B retain the extended logarithm exponent and mantissa. */
    s->m=x&UINT64_C(0x00f0000000000fff);
    s->c=x&UINT64_C(0x000ffffffffff000);
    s->carry=false;
    SHCALL(1352,1353,hp_rom_mul_extended);
    return exp_product(t);
}
/* Native C adapter/helper (no individual ROM entry). Validate registers and route LOG10/EXP10.
 */
static hp_md_status run_extended(nut_state *s,hp_md_observer observer,void *context,bool log){
    hp_real_parts p;
    if(!s||!s->decimal||s->select_q||s->p>13||s->q>13||
       ((s->a|s->b|s->m|s->n)&~NUT_MASK)||!hp_real_decode(s->c,&p)||
       (!log&&s->n!=s->c))return HP_MD_INVALID;
    trans_ctx t={s,observer,context,0,0};
    return log?log10_core(&t):exp10_core(&t);
}
/* Native C adapter/helper (no individual ROM entry). Observer-capable LOG10 facade.
 */
hp_md_status hp_log10_rom(nut_state *s,hp_md_observer o,void *c){return run_extended(s,o,c,true);}
/* Native C adapter/helper (no individual ROM entry). Observer-capable EXP10 facade.
 */
hp_md_status hp_exp10_rom(nut_state *s,hp_md_observer o,void *c){return run_extended(s,o,c,false);}
/* Native C adapter/helper (no individual ROM entry). Initialize C/N, dispatch extended operation and perform range finalization.
 */
static hp_md_status calc_extended(nut_word x,hp_calc_flags *f,nut_word *out,bool is_log){
    hp_real_parts p;
    if(!f||!out||!hp_real_decode(x,&p))return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.c=x;s.n=x;
    hp_md_status r=run_extended(&s,0,0,is_log);
    return r==HP_MD_OK?hp_range_apply(s.c,f,out):r;
}
/* Native C adapter/helper (no individual ROM entry). Public LOG10 facade.
 */
hp_md_status hp_calc_log10(nut_word x,hp_calc_flags *f,nut_word *out){return calc_extended(x,f,out,true);}
/* Native C adapter/helper (no individual ROM entry). Public EXP10 facade.
 */
hp_md_status hp_calc_exp10(nut_word x,hp_calc_flags *f,nut_word *out){return calc_extended(x,f,out,false);}
/* Native C adapter/helper (no individual ROM entry). Public y^x facade with independent argument state and final range policy.
 */
hp_md_status hp_calc_pow(nut_word y,nut_word x,hp_calc_flags *f,nut_word *out){
    if(!f||!out)return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;
    trans_ctx t={&s,0,0,0,0};
    hp_md_status r=power_core(&t,y,x);
    return r==HP_MD_OK?hp_range_apply(s.c,f,out):r;
}
