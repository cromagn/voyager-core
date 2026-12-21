/* Headless trace harness for Nonpareil. Compile against its NUT and Voyager sources.
 * No original HP firmware is embedded. */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>
#include "arch.h"
#include "platform.h"
#include "util.h"
#include "display.h"
#include "keyboard.h"
#include "chip.h"
#include "calcdef.h"
#include "proc.h"
#include "proc_int.h"
#include "digit_ops.h"
#include "proc_nut.h"
#include "voyager_lcd.h"
#include "sound.h"
extern processor_dispatch_t nut_processor;
struct chip_t { void *data; const chip_detail_t *detail; chip_t *next; };
static int lcdreg[11][10], lcdbit[11][10];
void *alloc(size_t n) { void *p=calloc(1,n); if(!p) abort(); return p; }
void fatal(int r,char *f,...) { va_list v; va_start(v,f); vfprintf(stderr,f,v); va_end(v); exit(r); }
void warning(char *f,...) { va_list v; va_start(v,f); vfprintf(stderr,f,v); va_end(v); }
chip_t *install_chip(sim_t*s,plugin_module_t*m,const chip_detail_t*d,void*p) {
  chip_t*c=alloc(sizeof *c); c->data=p;c->detail=d;
  if(s->last_chip)s->last_chip->next=c;else s->first_chip=c;s->last_chip=c;return c;
}
void *get_chip_data(chip_t*c){return c->data;}
void remove_chip(chip_t*c){(void)c;}
void chip_event(sim_t*s,chip_t*c,event_id_t e,int a,int b,void*p){
  if(c){if(c->detail->chip_event_fn)c->detail->chip_event_fn(s,c,e,a,b,p);return;}
  for(c=s->first_chip;c;c=c->next)if(c->detail->chip_event_fn)c->detail->chip_event_fn(s,c,e,a,b,p);
}
#define STUBREG(n) bool n(sim_t*s,chip_t*c,void*d,size_t z,uint64_t*p,int a){return false;}
STUBREG(get_digits) STUBREG(set_digits) STUBREG(get_bools) STUBREG(set_bools)
STUBREG(get_reg) STUBREG(set_reg) STUBREG(get_bit_digits) STUBREG(set_bit_digits)
void log_printf(sim_t*s,char*f,...){}
void log_send(sim_t*s){}
void sim_send_display_update_to_gui(sim_t*s){}
bool stop_sound(int i){return true;}
int synth_sound(float f,float a,float d,sample_t*w,uint32_t n){return -1;}
sample_t squarewave_waveform_table[1]; uint32_t squarewave_waveform_table_length=1;
double calcdef_get_clock_frequency(calcdef_t*c){return 215000;}
bool calcdef_get_lcd_segment(calcdef_t*c,int d,int s,uint16_t*r,uint8_t*b){
  if(lcdreg[d][s]<0)return false;*r=lcdreg[d][s];*b=lcdbit[d][s];return true;
}
#include "nut.h"
#include <inttypes.h>
static uint64_t rng=UINT64_C(0xe4d21c8b150c16c);
static uint64_t rnd(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return rng;}
static nut_word word(unsigned base){
  nut_word x=0;for(unsigned i=0;i<14;i++)x|=(rnd()%base)<<(i*4);return x;
}
static void import(nut_reg_t*n,const nut_state*s){
  binary_to_reg(s->a,n->a,14);binary_to_reg(s->b,n->b,14);
  binary_to_reg(s->c,n->c,14);binary_to_reg(s->m,n->m,14);binary_to_reg(s->n,n->n,14);
  n->p=s->p;n->q=s->q;n->q_sel=s->select_q;n->decimal=s->decimal;n->carry=s->carry;
  n->awake=true;n->inst_state=inst_normal;n->pc=0;
#ifdef NUT_BUGS
  n->prev_tef_last=0;
#endif
}
static bool match(nut_reg_t*n,const nut_state*s){
  return s->a==reg_to_binary(n->a,14)&&s->b==reg_to_binary(n->b,14)&&
  s->c==reg_to_binary(n->c,14)&&s->m==reg_to_binary(n->m,14)&&s->n==reg_to_binary(n->n,14)&&
  s->p==n->p&&s->q==n->q&&s->select_q==n->q_sel&&s->decimal==n->decimal&&s->carry==n->carry;
}
static void step(sim_t*sim,nut_reg_t*n,unsigned op){
  rom_word_t w=(rom_word_t)op;n->pc=0;sim->proc->write_rom(sim,0,0,&w);sim->proc->execute_cycle(sim);
}
struct stats {unsigned long tested,rejected,mismatch;};
static void check(sim_t*sim,nut_reg_t*n,nut_state s,unsigned op,struct stats*t){
  import(n,&s);step(sim,n,op);t->tested++;
  if(!nut_alu_opcode(&s,op)){t->rejected++;return;}
  if(!match(n,&s)){
    if(t->mismatch<5)printf("mismatch op=%03x C=%014" PRIx64 " ref=%014" PRIx64 "\n",op,s.c,reg_to_binary(n->c,14));
    t->mismatch++;
  }
}
static void show(const char*label,struct stats t){
  printf("%s: %lu cases; %lu match; %lu rejected; %lu mismatches\n",label,t.tested,t.tested-t.rejected-t.mismatch,t.rejected,t.mismatch);
}
int main(void){
  sim_t sim={0};sim.proc=&nut_processor;sim.platform=PLATFORM_VOYAGER;
  sim.proc->new_processor(&sim);nut_reg_t*n=get_chip_data(sim.first_chip);
  struct stats total={0};
  for(unsigned mode=0;mode<3;mode++){
    struct stats t={0};unsigned base=mode==0?10:16;
    for(unsigned op=0;op<32;op++)for(unsigned f=0;f<8;f++)
    for(unsigned p=0;p<14;p++)for(unsigned q=0;q<14;q++)for(unsigned sel=0;sel<2;sel++)
    for(unsigned rep=0;rep<4;rep++){
      nut_state s={.a=word(base),.b=word(base),.c=word(base),.m=word(16),.n=word(16),
        .p=p,.q=q,.select_q=sel,.decimal=mode!=1,.carry=rep&1};
      if(rep==0)s.a=s.b=s.c=0;
      if(rep==1)s.a=s.b=s.c=base==10?UINT64_C(0x99999999999999):NUT_MASK;
      check(&sim,n,s,(op<<5)|(f<<2)|2,&t);
    }
    show(mode==0?"BCD canonical":mode==1?"HEX":"BCD arbitrary nibbles",t);
    total.tested+=t.tested;total.rejected+=t.rejected;total.mismatch+=t.mismatch;
  }
  struct stats t={0};
  unsigned fixed[]={0x260,0x2a0,0x370,0x3b0,0x03c,0x07c,0x0bc,0x0fc,0x13c,0x17c,0x1bc,0x23c,0x27c,0x2bc,0x2fc,0x33c,0x37c,0x3bc};
  for(unsigned i=0;i<sizeof fixed/sizeof *fixed;i++)for(unsigned j=0;j<10000;j++){
    nut_state s={.a=word(16),.b=word(16),.c=word(16),.m=word(16),.n=word(16),.p=rnd()%14,.q=rnd()%14,.select_q=rnd()&1,.decimal=rnd()&1,.carry=rnd()&1};
    check(&sim,n,s,fixed[i],&t);
  }
  show("SETDEC/SETHEX/AND/OR/RCR",t);
  total.tested+=t.tested;total.rejected+=t.rejected;total.mismatch+=t.mismatch;
  show("TOTAL",total);
  struct stats seq={0};
  unsigned logic_quirks=0;
  for(unsigned i=0;i<10000;i++){
    nut_state s={.a=word(16),.b=word(16),.c=word(16),.m=word(16),.n=word(16),
      .p=rnd()%14,.q=rnd()%14,.select_q=rnd()&1,.decimal=rnd()&1};
    nut_alu_context ctx={0};
#ifdef NUT_BUGS
    ctx.emulate_logic_quirk=true;
#endif
    import(n,&s);
    for(unsigned j=0;j<50;j++){
      unsigned op=(j%3==0)?0x22e:(j%3==1)?(rnd()&1?0x370:0x3b0):((rnd()%256)<<2)|2;
      if(j%10==9)op=fixed[rnd()%(sizeof fixed/sizeof *fixed)];
      if(j==0){s.c=NUT_MASK;s.decimal=false;import(n,&s);}
      if(ctx.emulate_logic_quirk&&s.carry&&ctx.last_field_hi==13&&(op==0x370||op==0x3b0))logic_quirks++;
      step(&sim,n,op);seq.tested++;
      if(!nut_alu_step(&s,&ctx,op))seq.rejected++;
      else if(!match(n,&s))seq.mismatch++;
    }
  }
  show("Consecutive ALU instructions",seq);
  printf("Legacy AND/OR quirk triggers: %u\n",logic_quirks);
  total.tested+=seq.tested;total.rejected+=seq.rejected;total.mismatch+=seq.mismatch;
  show("GRAND TOTAL",total);
  return total.rejected||total.mismatch;
}
char *plugin_module_get_name(plugin_module_t*m){return "(headless)";}
bool sim_read_rom(sim_t*s,bank_t b,addr_t a,rom_word_t*v){return s->proc->read_rom(s,b,a,v);}
bool sim_disassemble_runtime(sim_t*s,uint32_t f,bank_t b,addr_t a,inst_state_t i,bool c,addr_t m,addr_t d,char *buf,int len){if(len)buf[0]=0;return false;}
int buf_printf(char **buf,int *len,const char *fmt,...){va_list v;va_start(v,fmt);int n=vsnprintf(*buf,*len,fmt,v);va_end(v);if(n>=0&&*len>0){int k=n<*len?n:*len-1;*buf+=k;*len-=k;}return n;}
