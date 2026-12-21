/* Tracer keyboard mapping: E=g, F=f, H=GTO/HYP, e=EEX; ROM untouched. */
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
static void loadmap(const char*path){
  FILE*f=fopen(path,"r");if(!f)fatal(1,"cannot read ncd\n");
  memset(lcdreg,-1,sizeof lcdreg);char line[512];int d=-1,r,b;char s;
  while(fgets(line,sizeof line,f)){
    int x;
    if(sscanf(line," <digit digit=\"%d\">",&x)==1)d=x;
    if(d>=0&&d<11&&sscanf(line," <segment segment=\"%c\" reg=\"%d\" bit=\"%d\"",&s,&r,&b)==3&&s>='a'&&s<='j'){lcdreg[d][s-'a']=r;lcdbit[d][s-'a']=b;}
  }fclose(f);
}
static void regs(FILE*f,const digit_t*r){for(int i=13;i>=0;i--)fprintf(f,"%x",r[i]);}
static void snapshot(sim_t*s,nut_reg_t*n){
  static const int bits[]={0x3f,6,0x5b,0x4f,0x66,0x6d,0x7d,7,0x7f,0x6f};
  fprintf(stderr,"display: ");
  for(int i=0;i<11;i++){int b=s->display_segments[i]&127;char c=b==0?' ':b==64?'-':'?';
    for(int j=0;j<10;j++)if(b==bits[j])c='0'+j;
    if(c=='?'){if(b==0x79)c='E';else if(b==0x50)c='r';else if(b==0x5c)c='o';else if(b==0x73)c='P';}
    fputc(c,stderr);if(s->display_segments[i]&256)fputc(',',stderr);else if(s->display_segments[i]&128)fputc('.',stderr);}
  fprintf(stderr," | cycles=%llu PC=%04x\n",(unsigned long long)s->cycle_count,n->pc);
  for(int i=0;i<8;i++){fprintf(stderr," R%d=",i);regs(stderr,n->ram[i]);}fputc('\n',stderr);
}
static void run(sim_t*s,nut_reg_t*n,int max,bool trace){
  for(int i=0;i<max&&n->awake;i++){
    unsigned p=n->pc, address=n->inst_state==inst_nut_cxisa?n->cxisa_addr:p, op=0;
    rom_word_t w=0;s->proc->read_rom(s,0,address,&w);op=w;
    int state=n->inst_state,carry=n->carry,decimal=n->decimal,ram=n->ram_addr;
    if(trace){printf("%llu,%04x,%04x,%03x,%d,%d,%d,%03x,%d,%d,",(unsigned long long)s->cycle_count,p,address,op,state,carry,decimal,ram,n->p,n->q);
      regs(stdout,n->a);putchar(',');regs(stdout,n->b);putchar(',');regs(stdout,n->c);putchar(',');regs(stdout,n->m);putchar(',');regs(stdout,n->n);
      for(int j=0;j<4;j++)printf(",%04x",n->stack[j]);}
    s->proc->execute_cycle(s);
    if(trace){printf(",%04x,%d,",n->pc,n->carry);regs(stdout,n->c);putchar('\n');}
  }
}
static void key(sim_t*s,nut_reg_t*n,int k,bool trace){
  chip_event(s,s->first_chip,event_key,k,1,NULL);run(s,n,250,trace);chip_event(s,s->first_chip,event_key,k,0,NULL);run(s,n,100000,trace);
  if(n->awake)fprintf(stderr,"warning: CPU still awake after key %02x\n",k);
  snapshot(s,n);
}
int main(int argc,char**argv){
  if(argc<4){fprintf(stderr,"usage: %s ROM NCD inputdigits [hex keycode (default sqrt 13)]\n",argv[0]);return 2;}
  sim_t s={0};s.proc=&nut_processor;s.platform=PLATFORM_VOYAGER;
  loadmap(argv[2]);s.proc->new_processor(&s);
  nut_reg_t*n=get_chip_data(s.first_chip);
  s.proc->create_ram(&s,0,8);s.proc->create_ram(&s,0x10,8);
  s.proc->create_ram(&s,0xc0,0x40);
  voyager_r2d2_install(&s,NULL,CHIP_VOYAGER_R2D2,0,0);
  voyager_r2d2_install(&s,NULL,CHIP_VOYAGER_R2D2,1,0);
  FILE*f=fopen(argv[1],"r");if(!f)fatal(1,"cannot read ROM\n");char line[128];unsigned a,v;
  while(fgets(line,sizeof line,f))if(sscanf(line,"%x:%x",&a,&v)==2){rom_word_t w=v;s.proc->write_rom(&s,0,a,&w);}fclose(f);
  chip_event(&s,NULL,event_reset,0,0,NULL);
  run(&s,n,100000,false);snapshot(&s,n);
  if(!n->display_enable){key(&s,n,0x18,false);key(&s,n,0x81,false);}
  const int keys[]={0xc5,0xc4,0x74,0x34,0xc7,0x77,0x37,0xc2,0x72,0x32};
  for(char*p=argv[3];*p;p++){int k=*p>='0'&&*p<='9'?keys[*p-'0']:*p=='.'?0x75:*p=='-'?0x82:*p=='E'?0x78:*p=='F'?0x38:*p=='H'?0x30:*p=='e'?0x87:0;if(k)key(&s,n,k,false);}
  puts("cycle,pc,fetch,opcode,state,carry,decimal,ram,p,q,A,B,C,M,N,stk0,stk1,stk2,stk3,next_pc,next_carry,next_C");
  key(&s,n,argc>4?strtol(argv[4],NULL,16):0x13,true);
}
char *plugin_module_get_name(plugin_module_t*m){return "(headless)";}
bool sim_read_rom(sim_t*s,bank_t b,addr_t a,rom_word_t*v){return s->proc->read_rom(s,b,a,v);}
bool sim_disassemble_runtime(sim_t*s,uint32_t f,bank_t b,addr_t a,inst_state_t i,bool c,addr_t m,addr_t d,char *buf,int len){if(len)buf[0]=0;return false;}
int buf_printf(char **buf,int *len,const char *fmt,...){va_list v;va_start(v,fmt);int n=vsnprintf(*buf,*len,fmt,v);va_end(v);if(n>=0&&*len>0){int k=n<*len?n:*len-1;*buf+=k;*len-=k;}return n;}
