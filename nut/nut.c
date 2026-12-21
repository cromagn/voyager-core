#include "nut.h"
#include <assert.h>

void nut_reset(nut_state *s){*s=(nut_state){0};}
unsigned nut_pt(const nut_state *s){return s->select_q?s->q:s->p;}
void nut_set_pt(nut_state *s,unsigned p){
    assert(p<14); if(s->select_q)s->q=(uint8_t)p;else s->p=(uint8_t)p;s->carry=false;
}
void nut_inc_pt(nut_state *s){nut_set_pt(s,(nut_pt(s)+1)%14);}
void nut_dec_pt(nut_state *s){nut_set_pt(s,(nut_pt(s)+13)%14);}
nut_range nut_field_range(const nut_state *s,nut_field f){
    uint8_t pt=(uint8_t)nut_pt(s);assert(pt<14&&s->p<14&&s->q<14);
    switch(f){
    case NUT_P:return(nut_range){pt,pt};
    case NUT_X:return(nut_range){0,2};
    case NUT_WP:return(nut_range){0,pt};
    case NUT_W:return(nut_range){0,13};
    case NUT_PQ:return(nut_range){s->p,s->q>=s->p?s->q:13};
    case NUT_XS:return(nut_range){2,2};
    case NUT_M:return(nut_range){3,12};
    case NUT_S:return(nut_range){13,13};
    }
    assert(0);return(nut_range){0,0};
}
unsigned nut_digit(nut_word x,unsigned i){assert(i<14);return (unsigned)((x>>(4*i))&15);}
nut_word nut_set_digit(nut_word x,unsigned i,unsigned d){
    assert(i<14&&d<16);nut_word mask=UINT64_C(15)<<(4*i);return ((x&~mask)|((nut_word)d<<(4*i)))&NUT_MASK;
}
bool nut_is_bcd(nut_word x){
    if(x&~NUT_MASK)return false;
    for(unsigned i=0;i<14;i++)if(nut_digit(x,i)>9)return false;
    return true;
}
bool nut_pack(uint64_t v,nut_word *out){
    if(!out||v>=UINT64_C(100000000000000))return false;
    nut_word x=0;for(unsigned i=0;i<14;i++){x|=(v%10)<<(4*i);v/=10;}*out=x;return true;
}
bool nut_unpack(nut_word x,uint64_t *out){
    if(!out||!nut_is_bcd(x))return false;
    uint64_t v=0;for(int i=13;i>=0;i--)v=v*10+nut_digit(x,(unsigned)i);*out=v;return true;
}
static nut_word mask(nut_range r){return ((UINT64_C(1)<<(4*(r.hi-r.lo+1)))-1)<<(4*r.lo);}
void nut_copy(nut_state *s,nut_word *dst,nut_word src,nut_field f){
    nut_word m=mask(nut_field_range(s,f));*dst=((*dst&~m)|(src&m))&NUT_MASK;s->carry=false;
}
void nut_exchange(nut_state *s,nut_word *a,nut_word *b,nut_field f){
    nut_word t=(*a^*b)&mask(nut_field_range(s,f));*a=(*a^t)&NUT_MASK;*b=(*b^t)&NUT_MASK;s->carry=false;
}
void nut_shift(nut_state *s,nut_word *dst,nut_field f,bool left){
    nut_word m=mask(nut_field_range(s,f)),x=*dst&m;
    *dst=((*dst&~m)|((left?x<<4:x>>4)&m))&NUT_MASK;s->carry=false;
}
static void arithmetic(nut_state *s,nut_word *dst,nut_word a,nut_word b,nut_field f,bool sub,bool one){
    nut_range r=nut_field_range(s,f);int base=s->decimal?10:16,carry=one;
    nut_word z=*dst&NUT_MASK;
    for(unsigned i=r.lo;i<=r.hi;i++){
        int ai=(int)nut_digit(a,i),bi=(int)nut_digit(b,i);
        assert(ai<base&&bi<base);
        int x=sub?ai-bi-carry:ai+bi+carry;
        carry=sub?x<0:x>=base;if(carry)x+=sub?base:-base;
        z=nut_set_digit(z,i,(unsigned)x);
    }
    *dst=z;s->carry=carry!=0;
}
void nut_add(nut_state *s,nut_word *dst,nut_word a,nut_word b,nut_field f,bool one){arithmetic(s,dst,a,b,f,false,one);}
void nut_sub(nut_state *s,nut_word *dst,nut_word a,nut_word b,nut_field f,bool one){arithmetic(s,dst,a,b,f,true,one);}
void nut_test_zero(nut_state *s,nut_word a,nut_field f,bool nonzero){s->carry=((a&mask(nut_field_range(s,f)))!=0)==nonzero;}
void nut_test_ne(nut_state *s,nut_word a,nut_word b,nut_field f){s->carry=((a^b)&mask(nut_field_range(s,f)))!=0;}
void nut_test_lt(nut_state *s,nut_word a,nut_word b,nut_field f){nut_word m=mask(nut_field_range(s,f));s->carry=(a&m)<(b&m);}
void nut_lc(nut_state *s,unsigned literal){s->c=nut_set_digit(s->c,nut_pt(s),literal);nut_dec_pt(s);}
