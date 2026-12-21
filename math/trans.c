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
static hp_md_status load_digits(trans_ctx *t,unsigned pc,const char *digits){
    nut_state *s=t->s;
    while (*digits){OBS(pc);nut_lc(s,(unsigned)(*digits++-'0'));++pc;}
    return HP_MD_OK;
}
#define DIGITS(pc,d) do {hp_md_status r=load_digits(t,0x##pc,d);if(r!=HP_MD_OK)return r;}while(0)
#define LDI(pc,next,value) do { O(pc);ST(next,s->c=(s->c&~UINT64_C(0xfff))|(value);s->carry=false); }while(0)
static hp_md_status weight_done(trans_ctx *t){
    nut_state *s=t->s;
    AL(1257,BC_EX,W);J(1258);return HP_MD_OK;
}
static hp_md_status load_ln10(trans_ctx *t){
    nut_state *s=t->s;
    PT(1228,12);DIGITS(1229,"2302585092994");J(1236);
    return weight_done(t);
}
static hp_md_status load_ln10_exchange(trans_ctx *t){
    nut_state *s=t->s;
    AL(1227,BC_EX,W);return load_ln10(t);
}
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
static hp_md_status add_one(trans_ctx *t){
    nut_state *s=t->s;
    AL(109E,C_ZERO,W);J(109F);PT(10A3,12);LC(10A4,1);J(10A5);
    return SHARED(hp_rom_add_prepared);
}
static hp_md_status reciprocal(trans_ctx *t){
    nut_state *s=t->s;
    AL(0F43,C_ZERO,W);CM(0F44);AL(0F45,C_ZERO,W);PT(0F46,12);LC(0F47,1);
    AL(0F48,BC_EX,W);AL(0F49,AC_EX,W);CM(0F4A);AL(0F4B,AC_EX,W);J(0F4C);
    return SHARED(hp_rom_div_prepared);
}
/* Negative tiny exponential correction. */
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
static hp_md_status exp_large(trans_ctx *t){
    nut_state *s=t->s;
    AL(11B9,C_ZERO,W);PT(11BA,12);AL(11BB,C_DEC,WP);
    AL(11BC,A_FROM_C,W);PT(11BD,2);LC(11BE,1);TESTFLAG(11BF,8);BR(11C0,neg);
    if(neg){AL(11C1,C_NEG_MINUS_ONE,X);}
    AL(11C2,AB_EX,W);AL(11C3,A_FROM_C,W);
    return exp_round(t,true);
}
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
static hp_md_status exp_core(trans_ctx *t){
    nut_state *s=t->s;
    AL(1181,B_ZERO,W);AL(1182,BC_EX,M);AL(1183,AC_EX,W);
    FLAG(1184,7,0);return exp_prepared(t);
}
/* Shared EXP entry for extended-precision products (1356 -> 1185). */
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
static hp_md_status ln_finish(trans_ctx *t){
    nut_state *s=t->s;
    J2(134C,134D);SHARED(hp_rom_normalize_mantissa);
    TESTFLAG(134E,6);BR(134F,other);
    /* For y^x, the caller continues at 1350 with the extended B/A. */
    (void)other;return HP_MD_OK;
}
static hp_md_status ln_adjust(trans_ctx *t){
    nut_state *s=t->s;
    AL(1345,A_NONZERO,S);BR(1346,high);
    if(high){AL(1343,A_SR,W);J(1344);}
    else{AL(1347,C_DEC,X);}
    AL(1348,C_ZERO,S);TESTFLAG(1349,8);BR2(134A,134B,negative);
    if(negative){AL(06FD,C_NEG_MINUS_ONE,S);J(06FE);}
    return ln_finish(t);
}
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
static hp_md_status ln_residual(trans_ctx *t){
    nut_state *s=t->s;
    CALL(135C,135D,residual);AL(135E,AB_EX,W);PT(135F,6);J(1360);
    return ln_weights(t);
}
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
static hp_md_status ln_domain(trans_ctx *t){
    nut_state *s=t->s;
    J2(1294,1295);return HP_MD_DOMAIN;
}
static hp_md_status ln_prepared(trans_ctx *t);
static hp_md_status ln_core(trans_ctx *t){
    nut_state *s=t->s;
    AL(12BD,B_ZERO,W);AL(12BE,BC_EX,M);AL(12BF,AC_EX,W);
    FLAG(12C0,6,0);return ln_prepared(t);
}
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
static hp_md_status run(nut_state *s,hp_md_observer observer,void *context,bool log){
    hp_real_parts p;
    if(!s||!s->decimal||s->select_q||s->p>13||s->q>13||((s->a|s->b|s->m|s->n)&~NUT_MASK)||!hp_real_decode(s->c,&p))return HP_MD_INVALID;
    trans_ctx t={s,observer,context,0,0};
    return log?ln_core(&t):exp_core(&t);
}
hp_md_status hp_exp_rom(nut_state *s,hp_md_observer o,void *c){return run(s,o,c,false);}
hp_md_status hp_ln_rom(nut_state *s,hp_md_observer o,void *c){return run(s,o,c,true);}
static hp_md_status calculate(nut_word x,hp_calc_flags *f,nut_word *out,bool log){
    if(!f||!out)return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.c=x;
    hp_md_status r=run(&s,0,0,log);
    return r==HP_MD_OK?hp_range_apply(s.c,f,out):r;
}
hp_md_status hp_calc_exp(nut_word x,hp_calc_flags *f,nut_word *out){return calculate(x,f,out,false);}
hp_md_status hp_calc_ln(nut_word x,hp_calc_flags *f,nut_word *out){return calculate(x,f,out,true);}

/* LOG10 at 0F89: divide the extended LN registers A/B by the
 * ROM constant ln(10), not the already rounded output C. */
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
static hp_md_status exp_product(trans_ctx *t){
    nut_state *s=t->s;
    C_M(1354);
    for(;;){
        AL(1355,C_NONZERO,S);BR2(1356,1357,high);
        if(!high)return exp_prepared(t);
        AL(1358,A_DEC,X);AL(1359,BC_EX,W);J(135A);
    }
}
static hp_md_status exp10_core(trans_ctx *t){
    nut_state *s=t->s;
    AL(0EBB,A_ZERO,W);CALL(0EBC,0EBD,load_ln10);
    FLAG(0EBE,7,0);ST(0EBF,nut_copy(s,&s->c,s->n,NUT_W));
    SHCALL(0EC0,0EC1,hp_rom_mul_prepared);J2(0EC2,0EC3);
    return exp_product(t);
}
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
static hp_md_status run_extended(nut_state *s,hp_md_observer observer,void *context,bool log){
    hp_real_parts p;
    if(!s||!s->decimal||s->select_q||s->p>13||s->q>13||
       ((s->a|s->b|s->m|s->n)&~NUT_MASK)||!hp_real_decode(s->c,&p)||
       (!log&&s->n!=s->c))return HP_MD_INVALID;
    trans_ctx t={s,observer,context,0,0};
    return log?log10_core(&t):exp10_core(&t);
}
hp_md_status hp_log10_rom(nut_state *s,hp_md_observer o,void *c){return run_extended(s,o,c,true);}
hp_md_status hp_exp10_rom(nut_state *s,hp_md_observer o,void *c){return run_extended(s,o,c,false);}
static hp_md_status calc_extended(nut_word x,hp_calc_flags *f,nut_word *out,bool is_log){
    hp_real_parts p;
    if(!f||!out||!hp_real_decode(x,&p))return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.c=x;s.n=x;
    hp_md_status r=run_extended(&s,0,0,is_log);
    return r==HP_MD_OK?hp_range_apply(s.c,f,out):r;
}
hp_md_status hp_calc_log10(nut_word x,hp_calc_flags *f,nut_word *out){return calc_extended(x,f,out,true);}
hp_md_status hp_calc_exp10(nut_word x,hp_calc_flags *f,nut_word *out){return calc_extended(x,f,out,false);}
hp_md_status hp_calc_pow(nut_word y,nut_word x,hp_calc_flags *f,nut_word *out){
    if(!f||!out)return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;
    trans_ctx t={&s,0,0,0,0};
    hp_md_status r=power_core(&t,y,x);
    return r==HP_MD_OK?hp_range_apply(s.c,f,out):r;
}
