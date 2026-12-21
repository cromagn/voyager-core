#include "sqrt.h"

bool hp_sqrt_digits(nut_state *s,hp_sqrt_observer observer,void *context){
    if(!s||!s->decimal||s->select_q||s->p!=12||
       s->c!=UINT64_C(0x05000000000000)||!nut_is_bcd(s->a)||
       s->a<UINT64_C(0x00500000000000)||s->a>=UINT64_C(0x50000000000000))return false;
#define OBS(pc) do{if(observer)observer(0x##pc,s,context);}while(0)
    for(;;){
        OBS(0FD3);nut_shift(s,&s->c,NUT_WP,false);
        OBS(0FD4);s->carry=false;
        unsigned limit=0;
        for(;;){
            OBS(0FCC);nut_sub(s,&s->a,s->a,s->c,NUT_W,false);
            OBS(0FCD);bool borrow=s->carry;s->carry=false;
            if(borrow)break;
            if(++limit>10)return false;
            OBS(0FCB);nut_add(s,&s->c,s->c,0,NUT_P,true);
        }
        OBS(0FCE);nut_add(s,&s->a,s->a,s->c,NUT_W,false);
        OBS(0FCF);nut_shift(s,&s->a,NUT_W,true);
        OBS(0FD0);s->carry=nut_pt(s)==0;
        OBS(0FD1);bool last=s->carry;s->carry=false;
        if(last){OBS(0FAF);return true;}
        OBS(0FD2);nut_dec_pt(s);
    }
#undef OBS
}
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
hp_sqrt_status hp_sqrt_real(nut_word x,nut_word *out){
    if(!out)return HP_SQRT_INVALID;
    nut_state s;nut_reset(&s);s.decimal=true;s.c=x;
    hp_sqrt_status status=hp_sqrt_rom(&s,0,0,0);
    if(status==HP_SQRT_OK)*out=s.c;
    return status;
}
