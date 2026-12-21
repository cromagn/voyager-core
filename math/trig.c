#include "trig.h"
#include "finalize.h"
#include "sqrt.h"
static hp_md_status trig_div_prepared(nut_state *s){
    hp_md_status r=hp_rom_div_prepared(s,0,0);
    return r==HP_MD_DIVZERO?HP_MD_DOMAIN:r;
}
static hp_md_status trig_sqrt_prepared(nut_state *s){
    hp_sqrt_status r=hp_sqrt_prepared(s,0,0,0);
    return r==HP_SQRT_OK?HP_MD_OK:r==HP_SQRT_DOMAIN?HP_MD_DOMAIN:HP_MD_INVALID;
}
typedef struct {
    nut_state *s;
    unsigned flags,steps;
    nut_word scratch[4];
} trans_ctx;
#define OBS(pc) do { if (++t->steps>100000u) return HP_MD_INVALID; } while(0)
#define AL(op,f) do { if(!nut_alu(s,NUT_##op,NUT_##f))return HP_MD_INVALID; } while(0)
#include "trig_lift.inc"
static hp_md_status calculate(nut_word x,hp_angle_mode mode,hp_calc_flags *f,nut_word *out,unsigned flags){
    hp_real_parts p;
    if(!f||!out||!hp_real_decode(x,&p)||mode<HP_ANGLE_DEG||mode>HP_ANGLE_GRAD)return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.p=12;s.c=x;s.n=x;
    if(mode==HP_ANGLE_RAD)flags|=(1u<<4)|(1u<<5);
    if(mode==HP_ANGLE_GRAD)flags|=1u<<5;
    trans_ctx t={&s,flags,0,{0}};
    hp_md_status r=fn061f(&t);
    return r==HP_MD_OK?hp_range_apply(s.c,f,out):r;
}
hp_md_status hp_calc_sin(nut_word x,hp_angle_mode mode,hp_calc_flags *f,nut_word *out){return calculate(x,mode,f,out,(1u<<10)|(1u<<12));}
hp_md_status hp_calc_cos(nut_word x,hp_angle_mode mode,hp_calc_flags *f,nut_word *out){return calculate(x,mode,f,out,1u<<12);}
hp_md_status hp_calc_tan(nut_word x,hp_angle_mode mode,hp_calc_flags *f,nut_word *out){return calculate(x,mode,f,out,0);}
