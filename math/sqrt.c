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
