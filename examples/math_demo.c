#include "../hp_core.h"
#include <stdio.h>
#include <inttypes.h>

int main(void){
    nut_word y,x,z;
    if(!hp_real_encode((hp_real_parts){1200000000,1,false},&y)||
       !hp_real_encode((hp_real_parts){3400000000,1,false},&x))return 1;
    if(hp_mul_real(y,x,&z)!=HP_MD_OK)return 1;
    printf("12 * 34 = %014" PRIx64 "\n",z);
    if(hp_div_real(y,x,&z)!=HP_MD_OK)return 1;
    printf("12 / 34 = %014" PRIx64 "\n",z);
    if(hp_add_real(y,x,&z)!=HP_MD_OK)return 1;
    printf("12 + 34 = %014" PRIx64 "\n",z);
    if(hp_sub_real(y,x,&z)!=HP_MD_OK)return 1;
    printf("12 - 34 = %014" PRIx64 "\n",z);
    if(hp_sqrt_real(x,&z)!=HP_SQRT_OK)return 1;
    printf("sqrt(34) = %014" PRIx64 "\n",z);
    return 0;
}
