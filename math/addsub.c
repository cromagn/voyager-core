#include "addsub.h"
#include "finalize.h"
#define OBS(pc) do { if(observer) observer(0x##pc,s,context); } while(0)
#define AL(pc,op,f) do { OBS(pc); nut_alu(s,NUT_##op,NUT_##f); }while(0)
#define BR(pc,v) OBS(pc); bool v=s->carry;s->carry=false
#define CM(pc) do {OBS(pc);nut_exchange(s,&s->c,&s->m,NUT_W);}while(0)
#define PTR(pc,p) do {OBS(pc);nut_set_pt(s,p);}while(0)
hp_as_status hp_addsub_rom(nut_state *s,bool subtract,hp_md_observer observer,void *context){
    hp_real_parts a,b;
    if(!s||!s->decimal||s->select_q||s->p>13||s->q>13||
       !hp_real_decode(s->a,&a)||!hp_real_decode(s->c,&b))return HP_MD_INVALID;
    if(subtract){AL(10BE,C_NEG_MINUS_ONE,S);}
    AL(10BF,B_ZERO,W);
    AL(10C0,AB_EX,M);
    return hp_rom_add_prepared(s,observer,context);
}
hp_md_status hp_rom_add_prepared(nut_state *s,hp_md_observer observer,void *context){
    OBS(10C1);nut_copy(s,&s->m,s->c,NUT_W);
    AL(10C2,C_ZERO,X);
    AL(10C3,B_ZERO,S);
    AL(10C4,C_ZERO,S);
    CM(10C5);
    PTR(10C6,3);
    /* Bias each exponent by 500 using five increments of digit 2. */
    do{
        OBS(10C7);nut_dec_pt(s);
        AL(10C8,A_INC,XS);
        AL(10C9,C_INC,XS);
        OBS(10CA);s->carry=nut_pt(s)==12;
        OBS(10CB);s->carry=false;
    }while(nut_pt(s)!=12);
    AL(10CC,BC_EX,W);
    AL(10CD,C_NONZERO,W);
    BR(10CE,y_nonzero);
    if(y_nonzero){
        CM(10CF);
        AL(10D0,AB_EX,W);
        AL(10D1,C_NONZERO,W);
        BR(10D2,x_nonzero);
        if(x_nonzero){
            /* Select the larger exponent. If equal, larger mantissa. */
            for(;;){
                AL(10D3,A_LT_B,X);
                BR(10D4,a_smaller);
                if(a_smaller)break;
                CM(10D5);
                AL(10D6,AB_EX,W);
                AL(10D7,A_LT_B,X);
                BR(10D8,b_smaller);
                if(b_smaller)continue;
                AL(10D9,AC_EX,W);
                CM(10DA);
                AL(10DB,A_LT_C,W);
                BR(10DC,smaller_mantissa);
                if(smaller_mantissa){
                    CM(10DD);AL(10DE,AC_EX,W);
                    OBS(10DF);s->carry=false;
                }else{
                    CM(10E0);AL(10E1,AC_EX,W);CM(10E2);
                    AL(10E3,AB_EX,W);
                }
                break;
            }
            AL(10E4,A_SUB_B,S);
            AL(10E5,A_NONZERO,S);
            BR(10E6,opposite);
            if(opposite){
                AL(10E7,C_NEG,W);
                AL(10E8,A_FROM_C,S);
                AL(10E9,A_LT_B,X);
                BR(10EA,different_exp);
                if(different_exp){
                    /* Opposite signs and unequal exponents: extra decade
                       in larger operand, decrement its exponent. */
                    CM(10EB);
                    OBS(10EC);nut_rotate_c(s,13);
                    CM(10ED);
                    AL(10EE,AB_EX,W);
                    AL(10EF,A_DEC,X);
                    AL(10F0,AB_EX,W);
                }
            }
            /* Align smaller mantissa in C, extending its complement sign. */
            for(;;){
                AL(10F1,A_LT_B,X);
                BR(10F2,shift);
                if(!shift)break;
                AL(10F3,A_INC,X);
                OBS(10F4);nut_shift(s,&s->c,NUT_W,false);
                AL(10F5,AC_EX,S);
                AL(10F6,A_FROM_C,S);
                OBS(10F7);nut_dec_pt(s);
                OBS(10F8);s->carry=nut_pt(s)==13;
                BR(10F9,limit);
                if(limit){AL(10FA,C_ZERO,W);break;}
            }
        }
    }
    AL(10FB,AC_EX,W);
    OBS(10FC);nut_copy(s,&s->c,s->m,NUT_W);
    AL(10FD,BC_EX,W);
    AL(10FE,A_ADD_B,W);
    AL(10FF,C_DEC,XS);
    AL(1100,C_DEC,XS);
    AL(1101,C_DEC,XS);
    AL(1102,C_DEC,XS);
    AL(1103,C_DEC,XS);
    OBS(1104);s->carry=false;
    OBS(1105);OBS(1106);s->carry=false;
    hp_rom_normalize(s,observer,context);
    return HP_MD_OK;
}
static hp_as_status real_op(nut_word y,nut_word x,nut_word *out,bool subtract){
    hp_real_parts a,b,r;
    if(!out||!hp_real_decode(y,&a)||!hp_real_decode(x,&b))return HP_MD_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.a=y;s.c=x;
    hp_as_status status=hp_addsub_rom(&s,subtract,0,0);
    if(status!=HP_MD_OK)return status;
    if(!hp_real_decode(s.c,&r)){
        uint64_t e;
        if(!nut_unpack(s.c&UINT64_C(0xfff),&e))return HP_MD_INVALID;
        int exponent=e>=500?(int)e-1000:(int)e;
        if(exponent>99)return HP_MD_OVERFLOW;
        if(exponent< -99)return HP_MD_UNDERFLOW;
        return HP_MD_INVALID;
    }
    *out=s.c;return HP_MD_OK;
}
hp_as_status hp_add_real(nut_word y,nut_word x,nut_word *out){return real_op(y,x,out,false);}
hp_as_status hp_sub_real(nut_word y,nut_word x,nut_word *out){return real_op(y,x,out,true);}
