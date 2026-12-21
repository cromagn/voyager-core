#include "muldiv.h"
#include "finalize.h"
#define OBS(pc) do { if(observer) observer(0x##pc,s,context); } while(0)
#define XCH(a,b,f) nut_exchange(s,&s->a,&s->b,NUT_##f)
#define COPY(a,b,f) nut_copy(s,&s->a,b,NUT_##f)
#define ADD(d,a,b,f,one) nut_add(s,&s->d,s->a,b,NUT_##f,one)
#define SUB(d,a,b,f,one) nut_sub(s,&s->d,s->a,b,NUT_##f,one)
#define CM_EX() XCH(c,m,W)
static bool valid(const nut_state *s){
    return s && s->decimal && !s->select_q && s->p<14 && s->q<14
        && nut_is_bcd(s->a) && nut_is_bcd(s->c);
}
/* 0F02..0F15 and normalization at 0F1B..0F1F. */
void hp_rom_finish(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F02);XCH(b,c,W);
    hp_rom_round(s,observer,context);
}
void hp_rom_round(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F03);XCH(a,c,W);
    OBS(0F04);nut_set_pt(s,12);
    OBS(0F05);COPY(a,s->c,W);
    OBS(0F06);ADD(c,c,s->c,X,false);
    OBS(0F07);bool round=s->carry;s->carry=false;
    bool overflow=false;
    if(round){
        OBS(0F08);ADD(c,c,0,M,true);
        OBS(0F09);overflow=s->carry;s->carry=false;
    }
    if(overflow){
        OBS(0F0A);COPY(c,s->b,X);
        OBS(0F0B);ADD(c,c,0,X,true);
        OBS(0F0C);ADD(c,c,0,P,true);
    }else{
        OBS(0F14);COPY(c,s->b,X);
        OBS(0F15);s->carry=false;
    }
    OBS(0F0D);COPY(c,s->b,S);
    OBS(0F0E);XCH(a,b,W);
    OBS(0F0F);nut_test_zero(s,s->c,NUT_M,true);
    OBS(0F10);bool nonzero=s->carry;s->carry=false;
    if(!nonzero){
        OBS(0F11);COPY(c,0,W);
        OBS(0F12);COPY(a,0,S);
        OBS(0F13);s->carry=false;
    }
}
void hp_rom_normalize(nut_state *s,hp_md_observer observer,void *context){
    OBS(0EF8);XCH(a,c,W);
    OBS(0EF9);COPY(m,s->c,W);
    OBS(0EFA);nut_test_zero(s,s->c,NUT_S,true);
    OBS(0EFB);bool high=s->carry;s->carry=false;
    if(high){
        OBS(0EFC);ADD(a,a,0,X,true);
        OBS(0EFD);nut_shift(s,&s->c,NUT_W,false);
    }
    OBS(0EFE);XCH(a,c,W);
    hp_rom_normalize_mantissa(s,observer,context);
}
void hp_rom_normalize_mantissa(nut_state *s,hp_md_observer observer,void *context){
    OBS(0EFF);nut_set_pt(s,12);
    OBS(0F00);nut_test_zero(s,s->a,NUT_WP,true);
    OBS(0F01);bool nonzero=s->carry;s->carry=false;
    if(nonzero){
        for(;;){
            OBS(0F1B);nut_test_zero(s,s->a,NUT_P,true);
            OBS(0F1C);bool top=s->carry;s->carry=false;
            if(top)break;
            OBS(0F1D);SUB(c,c,0,X,true);
            OBS(0F1E);nut_shift(s,&s->a,NUT_WP,true);
            OBS(0F1F);s->carry=false;
        }
    }
    hp_rom_finish(s,observer,context);
}
hp_md_status hp_mul_rom(nut_state *s,hp_md_observer observer,void *context){
    if(!valid(s))return HP_MD_INVALID;
    OBS(0EE1);COPY(b,0,W);
    OBS(0EE2);XCH(a,b,M);
    return hp_rom_mul_prepared(s,observer,context);
}
hp_md_status hp_rom_mul_prepared(nut_state *s,hp_md_observer observer,void *context){
    OBS(0EE3);COPY(m,s->c,W);
    OBS(0EE4);COPY(c,0,X);
    return hp_rom_mul_extended(s,observer,context);
}
hp_md_status hp_rom_mul_extended(nut_state *s,hp_md_observer observer,void *context){
    OBS(0EE5);COPY(b,0,S);
    OBS(0EE6);COPY(c,0,S);
    OBS(0EE7);CM_EX();
    OBS(0EE8);ADD(c,a,s->c,X,false);
    OBS(0EE9);SUB(c,a,s->c,S,false);
    OBS(0EEA);bool neg=s->carry;s->carry=false;
    if(neg){OBS(0EEB);nut_sub(s,&s->c,0,s->c,NUT_S,false);}
    OBS(0EEC);COPY(a,0,W);
    OBS(0EED);CM_EX();
    OBS(0EEE);nut_set_pt(s,13);
    /* Little-endian multiplier digits, including three zero digits. */
    do {
        OBS(0EEF);nut_inc_pt(s);
        OBS(0EF0);nut_shift(s,&s->a,NUT_W,false);
        OBS(0EF1);s->carry=false;
        for(;;){
            OBS(0EF3);SUB(c,c,0,P,true);
            OBS(0EF4);bool borrow=s->carry;s->carry=false;
            if(borrow)break;
            OBS(0EF2);ADD(a,a,s->b,W,false);
        }
        OBS(0EF5);s->carry=nut_pt(s)==12;
        OBS(0EF6);s->carry=false;
    }while(nut_pt(s)!=12);
    OBS(0EF7);COPY(c,s->m,W);
    hp_rom_normalize(s,observer,context);
    return HP_MD_OK;
}
hp_md_status hp_div_rom(nut_state *s,hp_md_observer observer,void *context){
    if(!valid(s))return HP_MD_INVALID;
    OBS(0F5F);COPY(b,0,W);
    OBS(0F60);XCH(a,b,M);
    OBS(0F61);COPY(m,s->c,W);
    OBS(0F62);COPY(c,0,X);
    return hp_rom_div_prepared(s,observer,context);
}
hp_md_status hp_rom_div_prepared(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F63);COPY(b,0,S);
    OBS(0F64);nut_test_zero(s,s->c,NUT_M,true);
    OBS(0F65);bool nz=s->carry;
    OBS(0F66);s->carry=false;
    if(!nz)return HP_MD_DIVZERO;
    OBS(0F67);CM_EX();
    OBS(0F68);SUB(c,a,s->c,X,false);
    OBS(0F69);SUB(c,a,s->c,S,false);
    OBS(0F6A);bool neg=s->carry;s->carry=false;
    if(neg){OBS(0F6B);nut_sub(s,&s->c,0,s->c,NUT_S,false);}
    return hp_rom_div_from_0f6c(s,observer,context);
}
hp_md_status hp_rom_div_from_0f6c(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F6C);CM_EX();
    OBS(0F6D);COPY(c,0,S);
    OBS(0F6E);XCH(a,c,W);
    OBS(0F6F);XCH(a,b,W);
    return hp_rom_div_digits(s,observer,context);
}
hp_md_status hp_rom_div_digits(nut_state *s,hp_md_observer observer,void *context){
    OBS(0F70);nut_test_lt(s,s->a,s->b,NUT_W);
    OBS(0F71);bool smaller=s->carry;s->carry=false;
    if(smaller){
        OBS(0F72);CM_EX();
        OBS(0F73);nut_shift(s,&s->a,NUT_W,true);
        OBS(0F74);SUB(c,c,0,X,true);
        OBS(0F75);CM_EX();
    }
    OBS(0F76);nut_set_pt(s,12);
    OBS(0F77);COPY(c,0,W);
    OBS(0F78);s->carry=false;
    do{
        unsigned digit=0;
        for(;;){
            OBS(0F7A);SUB(a,a,s->b,W,false);
            OBS(0F7B);bool borrow=s->carry;s->carry=false;
            if(borrow)break;
            if(++digit>9)return HP_MD_INVALID;
            OBS(0F79);ADD(c,c,0,P,true);
        }
        OBS(0F7C);ADD(a,a,s->b,W,false);
        OBS(0F7D);nut_shift(s,&s->a,NUT_W,true);
        OBS(0F7E);nut_dec_pt(s);
        OBS(0F7F);s->carry=nut_pt(s)==13;
        OBS(0F80);s->carry=false;
    }while(nut_pt(s)!=13);
    OBS(0F81);XCH(a,c,W);
    OBS(0F82);COPY(c,s->m,W);
    OBS(0F83);s->carry=false;
    OBS(0F84);s->carry=false;
    hp_rom_finish(s,observer,context);
    return HP_MD_OK;
}

/* Canonical public interface, without changing the reconstructed ROM path.
   The ROM numeric kernel may return an exponent outside the user range;
   return a status rather than silently saturating or implementing UI flags. */
static hp_md_status real_op(nut_word y,nut_word x,nut_word *out,bool divide){
    hp_real_parts a,b,result;
    if(!out||!hp_real_decode(y,&a)||!hp_real_decode(x,&b))
        return HP_MD_INVALID;
    if(divide&&!b.mantissa)return HP_MD_DIVZERO;
    nut_state s;nut_reset(&s);s.decimal=true;s.a=y;s.c=x;
    hp_md_status status=divide?hp_div_rom(&s,0,0):hp_mul_rom(&s,0,0);
    if(status!=HP_MD_OK)return status;
    if(!hp_real_decode(s.c,&result)){
        uint64_t e;
        if(!nut_unpack(s.c&UINT64_C(0xfff),&e))return HP_MD_INVALID;
        int exponent=e>=500?(int)e-1000:(int)e;
        if(exponent>99)return HP_MD_OVERFLOW;
        if(exponent< -99)return HP_MD_UNDERFLOW;
        return HP_MD_INVALID;
    }
    *out=s.c;return HP_MD_OK;
}
hp_md_status hp_mul_real(nut_word y,nut_word x,nut_word *out){
    return real_op(y,x,out,false);
}
hp_md_status hp_div_real(nut_word y,nut_word x,nut_word *out){
    return real_op(y,x,out,true);
}
