#include "trans.h"
/* A bounded native control flow lift, with scratch S bits local to
   the numeric computation (real mode S4=0). No CPU execution loop. */
typedef struct {
    nut_state *s;
    hp_md_observer observer;
    void *context;
    unsigned flags;
    unsigned steps;
} trans_ctx;
#define OBS(pc) do { if(++t->steps>100000u)return HP_MD_INVALID; if(t->observer)t->observer(pc,s,t->context); } while(0)
#define AL(op,f) do { if(!nut_alu(s,NUT_##op,NUT_##f))return HP_MD_INVALID; } while(0)
#include "trans_lift.inc"
/* Logarithm: consume one pseudo-quotient digit at the selected
   pointer and accumulate its BCD logarithm weight B. */
static hp_md_status fn1362(trans_ctx *t){
    nut_state *s=t->s;
    for(;;){
        OBS(0x1362); AL(C_DEC,P);
        OBS(0x1363); bool borrow=s->carry; s->carry=false;
        if(borrow)break;
        OBS(0x1361); AL(A_ADD_B,W);
    }
    OBS(0x1364); nut_copy(s,&s->c,0,NUT_P);
    OBS(0x1365); AL(C_INC,X);
    OBS(0x1366); nut_inc_pt(s);
    OBS(0x1367); s->carry=false;
    return HP_MD_OK;
}
#undef OBS
#undef AL
static hp_md_status run(nut_state *s,hp_md_observer observer,void *context,bool log){
    hp_real_parts p;
    if(!s||!s->decimal||s->select_q||s->p>13||s->q>13||!hp_real_decode(s->c,&p))return HP_MD_INVALID;
    trans_ctx t={s,observer,context,0,0};
    return log?fn12bd(&t):fn1181(&t);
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
