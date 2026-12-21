#ifndef HP_TRIG_H
#define HP_TRIG_H
#include "range.h"
/* Real angle mode, canonical packed BCD input. Range/flag9 policy as in range.h. */
typedef enum { HP_ANGLE_DEG, HP_ANGLE_RAD, HP_ANGLE_GRAD } hp_angle_mode;
hp_md_status hp_calc_sin(nut_word x,hp_angle_mode mode,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_cos(nut_word x,hp_angle_mode mode,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_tan(nut_word x,hp_angle_mode mode,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_atan(nut_word x,hp_angle_mode mode,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_asin(nut_word x,hp_angle_mode mode,hp_calc_flags *flags,nut_word *out);
hp_md_status hp_calc_acos(nut_word x,hp_angle_mode mode,hp_calc_flags *flags,nut_word *out);
#endif
