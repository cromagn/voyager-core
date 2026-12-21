/* Generated static C from the audited real numeric ROM regions. */
static hp_md_status fn06fd(trans_ctx *t);
static hp_md_status fn0eff(trans_ctx *t);
static hp_md_status fn0f43(trans_ctx *t);
static hp_md_status fn0f70(trans_ctx *t);
static hp_md_status fn109e(trans_ctx *t);
static hp_md_status fn1170(trans_ctx *t);
static hp_md_status fn1181(trans_ctx *t);
static hp_md_status fn1212(trans_ctx *t);
static hp_md_status fn1227(trans_ctx *t);
static hp_md_status fn1228(trans_ctx *t);
static hp_md_status fn1237(trans_ctx *t);
static hp_md_status fn12bd(trans_ctx *t);
static hp_md_status fn1362(trans_ctx *t);
static hp_md_status fn06fd(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L06fd;
L06fd: /* C=-C-1 S */
    OBS(0x06fd);
    AL(C_NEG_MINUS_ONE, S);
    goto L06fe;
L06fe: /* RTN */
    OBS(0x06fe);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn0eff(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L0eff;
L0eff: /* PT= 12 */
    OBS(0x0eff);
    nut_set_pt(s,12);
    goto L0f00;
L0f00: /* ? A<>0 WP */
    OBS(0x0f00);
    AL(A_NONZERO, WP);
    goto L0f01;
L0f01: /* JC 0F1B */
    OBS(0x0f01);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0f1b; }
    goto L0f02;
L0f02: /* BC EX W */
    OBS(0x0f02);
    AL(BC_EX, W);
    goto L0f03;
L0f03: /* AC EX W */
    OBS(0x0f03);
    AL(AC_EX, W);
    goto L0f04;
L0f04: /* PT= 12 */
    OBS(0x0f04);
    nut_set_pt(s,12);
    goto L0f05;
L0f05: /* A=C W */
    OBS(0x0f05);
    AL(A_FROM_C, W);
    goto L0f06;
L0f06: /* C=C+C X */
    OBS(0x0f06);
    AL(C_DOUBLE, X);
    goto L0f07;
L0f07: /* JNC 0F14 */
    OBS(0x0f07);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f08;
L0f08: /* C=C+1 M */
    OBS(0x0f08);
    AL(C_INC, M);
    goto L0f09;
L0f09: /* JNC 0F14 */
    OBS(0x0f09);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f0a;
L0f0a: /* C=B X */
    OBS(0x0f0a);
    AL(C_FROM_B, X);
    goto L0f0b;
L0f0b: /* C=C+1 X */
    OBS(0x0f0b);
    AL(C_INC, X);
    goto L0f0c;
L0f0c: /* C=C+1 P */
    OBS(0x0f0c);
    AL(C_INC, P);
    goto L0f0d;
L0f0d: /* C=B S */
    OBS(0x0f0d);
    AL(C_FROM_B, S);
    goto L0f0e;
L0f0e: /* AB EX W */
    OBS(0x0f0e);
    AL(AB_EX, W);
    goto L0f0f;
L0f0f: /* ? C<>0 M */
    OBS(0x0f0f);
    AL(C_NONZERO, M);
    goto L0f10;
L0f10: /* ? C RTN */
    OBS(0x0f10);
    take=s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L0f11;
L0f11: /* C=0 W */
    OBS(0x0f11);
    AL(C_ZERO, W);
    goto L0f12;
L0f12: /* A=0 S */
    OBS(0x0f12);
    AL(A_ZERO, S);
    goto L0f13;
L0f13: /* RTN */
    OBS(0x0f13);
    s->carry=false; return HP_MD_OK;
L0f14: /* C=B X */
    OBS(0x0f14);
    AL(C_FROM_B, X);
    goto L0f15;
L0f15: /* JNC 0F0D */
    OBS(0x0f15);
    s->carry=false;
    goto L0f0d;
L0f1b: /* ? A<>0 P */
    OBS(0x0f1b);
    AL(A_NONZERO, P);
    goto L0f1c;
L0f1c: /* JC 0F02 */
    OBS(0x0f1c);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0f02; }
    goto L0f1d;
L0f1d: /* C=C-1 X */
    OBS(0x0f1d);
    AL(C_DEC, X);
    goto L0f1e;
L0f1e: /* A SL WP */
    OBS(0x0f1e);
    AL(A_SL, WP);
    goto L0f1f;
L0f1f: /* JNC 0F1B */
    OBS(0x0f1f);
    s->carry=false;
    goto L0f1b;
}
static hp_md_status fn0f43(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L0f43;
L0f02: /* BC EX W */
    OBS(0x0f02);
    AL(BC_EX, W);
    goto L0f03;
L0f03: /* AC EX W */
    OBS(0x0f03);
    AL(AC_EX, W);
    goto L0f04;
L0f04: /* PT= 12 */
    OBS(0x0f04);
    nut_set_pt(s,12);
    goto L0f05;
L0f05: /* A=C W */
    OBS(0x0f05);
    AL(A_FROM_C, W);
    goto L0f06;
L0f06: /* C=C+C X */
    OBS(0x0f06);
    AL(C_DOUBLE, X);
    goto L0f07;
L0f07: /* JNC 0F14 */
    OBS(0x0f07);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f08;
L0f08: /* C=C+1 M */
    OBS(0x0f08);
    AL(C_INC, M);
    goto L0f09;
L0f09: /* JNC 0F14 */
    OBS(0x0f09);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f0a;
L0f0a: /* C=B X */
    OBS(0x0f0a);
    AL(C_FROM_B, X);
    goto L0f0b;
L0f0b: /* C=C+1 X */
    OBS(0x0f0b);
    AL(C_INC, X);
    goto L0f0c;
L0f0c: /* C=C+1 P */
    OBS(0x0f0c);
    AL(C_INC, P);
    goto L0f0d;
L0f0d: /* C=B S */
    OBS(0x0f0d);
    AL(C_FROM_B, S);
    goto L0f0e;
L0f0e: /* AB EX W */
    OBS(0x0f0e);
    AL(AB_EX, W);
    goto L0f0f;
L0f0f: /* ? C<>0 M */
    OBS(0x0f0f);
    AL(C_NONZERO, M);
    goto L0f10;
L0f10: /* ? C RTN */
    OBS(0x0f10);
    take=s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L0f11;
L0f11: /* C=0 W */
    OBS(0x0f11);
    AL(C_ZERO, W);
    goto L0f12;
L0f12: /* A=0 S */
    OBS(0x0f12);
    AL(A_ZERO, S);
    goto L0f13;
L0f13: /* RTN */
    OBS(0x0f13);
    s->carry=false; return HP_MD_OK;
L0f14: /* C=B X */
    OBS(0x0f14);
    AL(C_FROM_B, X);
    goto L0f15;
L0f15: /* JNC 0F0D */
    OBS(0x0f15);
    s->carry=false;
    goto L0f0d;
L0f43: /* C=0 W */
    OBS(0x0f43);
    AL(C_ZERO, W);
    goto L0f44;
L0f44: /* CM EX */
    OBS(0x0f44);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f45;
L0f45: /* C=0 W */
    OBS(0x0f45);
    AL(C_ZERO, W);
    goto L0f46;
L0f46: /* PT= 12 */
    OBS(0x0f46);
    nut_set_pt(s,12);
    goto L0f47;
L0f47: /* LC 1 */
    OBS(0x0f47);
    nut_lc(s,1);
    goto L0f48;
L0f48: /* BC EX W */
    OBS(0x0f48);
    AL(BC_EX, W);
    goto L0f49;
L0f49: /* AC EX W */
    OBS(0x0f49);
    AL(AC_EX, W);
    goto L0f4a;
L0f4a: /* CM EX */
    OBS(0x0f4a);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f4b;
L0f4b: /* AC EX W */
    OBS(0x0f4b);
    AL(AC_EX, W);
    goto L0f4c;
L0f4c: /* JNC 0F63 */
    OBS(0x0f4c);
    s->carry=false;
    goto L0f63;
L0f63: /* B=0 S */
    OBS(0x0f63);
    AL(B_ZERO, S);
    goto L0f64;
L0f64: /* ? C<>0 M */
    OBS(0x0f64);
    AL(C_NONZERO, M);
    goto L0f65;
L0f65: /* ?NC GOTO 0FA8 */
    OBS(0x0f65);
    take=!s->carry;
    OBS(0x0f66);
    s->carry=false;
    if(take) { return HP_MD_DOMAIN; }
    goto L0f67;
L0f67: /* CM EX */
    OBS(0x0f67);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f68;
L0f68: /* C=A-C X */
    OBS(0x0f68);
    AL(C_FROM_A_SUB_C, X);
    goto L0f69;
L0f69: /* C=A-C S */
    OBS(0x0f69);
    AL(C_FROM_A_SUB_C, S);
    goto L0f6a;
L0f6a: /* JNC 0F6C */
    OBS(0x0f6a);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f6c; }
    goto L0f6b;
L0f6b: /* C=-C S */
    OBS(0x0f6b);
    AL(C_NEG, S);
    goto L0f6c;
L0f6c: /* CM EX */
    OBS(0x0f6c);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f6d;
L0f6d: /* C=0 S */
    OBS(0x0f6d);
    AL(C_ZERO, S);
    goto L0f6e;
L0f6e: /* AC EX W */
    OBS(0x0f6e);
    AL(AC_EX, W);
    goto L0f6f;
L0f6f: /* AB EX W */
    OBS(0x0f6f);
    AL(AB_EX, W);
    goto L0f70;
L0f70: /* ? A<B W */
    OBS(0x0f70);
    AL(A_LT_B, W);
    goto L0f71;
L0f71: /* JNC 0F76 */
    OBS(0x0f71);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f76; }
    goto L0f72;
L0f72: /* CM EX */
    OBS(0x0f72);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f73;
L0f73: /* A SL W */
    OBS(0x0f73);
    AL(A_SL, W);
    goto L0f74;
L0f74: /* C=C-1 X */
    OBS(0x0f74);
    AL(C_DEC, X);
    goto L0f75;
L0f75: /* CM EX */
    OBS(0x0f75);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f76;
L0f76: /* PT= 12 */
    OBS(0x0f76);
    nut_set_pt(s,12);
    goto L0f77;
L0f77: /* C=0 W */
    OBS(0x0f77);
    AL(C_ZERO, W);
    goto L0f78;
L0f78: /* JNC 0F7A */
    OBS(0x0f78);
    s->carry=false;
    goto L0f7a;
L0f79: /* C=C+1 P */
    OBS(0x0f79);
    AL(C_INC, P);
    goto L0f7a;
L0f7a: /* A=A-B W */
    OBS(0x0f7a);
    AL(A_SUB_B, W);
    goto L0f7b;
L0f7b: /* JNC 0F79 */
    OBS(0x0f7b);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f79; }
    goto L0f7c;
L0f7c: /* A=A+B W */
    OBS(0x0f7c);
    AL(A_ADD_B, W);
    goto L0f7d;
L0f7d: /* A SL W */
    OBS(0x0f7d);
    AL(A_SL, W);
    goto L0f7e;
L0f7e: /* DEC PT */
    OBS(0x0f7e);
    nut_dec_pt(s);
    goto L0f7f;
L0f7f: /* ? PT= 13 */
    OBS(0x0f7f);
    s->carry=nut_pt(s)==13;
    goto L0f80;
L0f80: /* JNC 0F7A */
    OBS(0x0f80);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f7a; }
    goto L0f81;
L0f81: /* AC EX W */
    OBS(0x0f81);
    AL(AC_EX, W);
    goto L0f82;
L0f82: /* C=M */
    OBS(0x0f82);
    s->c=s->m; s->carry=false;
    goto L0f83;
L0f83: /* ?NC GOTO 0F02 */
    OBS(0x0f83);
    OBS(0x0f84);
    s->carry=false;
    goto L0f02;
}
static hp_md_status fn0f70(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L0f70;
L0f02: /* BC EX W */
    OBS(0x0f02);
    AL(BC_EX, W);
    goto L0f03;
L0f03: /* AC EX W */
    OBS(0x0f03);
    AL(AC_EX, W);
    goto L0f04;
L0f04: /* PT= 12 */
    OBS(0x0f04);
    nut_set_pt(s,12);
    goto L0f05;
L0f05: /* A=C W */
    OBS(0x0f05);
    AL(A_FROM_C, W);
    goto L0f06;
L0f06: /* C=C+C X */
    OBS(0x0f06);
    AL(C_DOUBLE, X);
    goto L0f07;
L0f07: /* JNC 0F14 */
    OBS(0x0f07);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f08;
L0f08: /* C=C+1 M */
    OBS(0x0f08);
    AL(C_INC, M);
    goto L0f09;
L0f09: /* JNC 0F14 */
    OBS(0x0f09);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f0a;
L0f0a: /* C=B X */
    OBS(0x0f0a);
    AL(C_FROM_B, X);
    goto L0f0b;
L0f0b: /* C=C+1 X */
    OBS(0x0f0b);
    AL(C_INC, X);
    goto L0f0c;
L0f0c: /* C=C+1 P */
    OBS(0x0f0c);
    AL(C_INC, P);
    goto L0f0d;
L0f0d: /* C=B S */
    OBS(0x0f0d);
    AL(C_FROM_B, S);
    goto L0f0e;
L0f0e: /* AB EX W */
    OBS(0x0f0e);
    AL(AB_EX, W);
    goto L0f0f;
L0f0f: /* ? C<>0 M */
    OBS(0x0f0f);
    AL(C_NONZERO, M);
    goto L0f10;
L0f10: /* ? C RTN */
    OBS(0x0f10);
    take=s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L0f11;
L0f11: /* C=0 W */
    OBS(0x0f11);
    AL(C_ZERO, W);
    goto L0f12;
L0f12: /* A=0 S */
    OBS(0x0f12);
    AL(A_ZERO, S);
    goto L0f13;
L0f13: /* RTN */
    OBS(0x0f13);
    s->carry=false; return HP_MD_OK;
L0f14: /* C=B X */
    OBS(0x0f14);
    AL(C_FROM_B, X);
    goto L0f15;
L0f15: /* JNC 0F0D */
    OBS(0x0f15);
    s->carry=false;
    goto L0f0d;
L0f70: /* ? A<B W */
    OBS(0x0f70);
    AL(A_LT_B, W);
    goto L0f71;
L0f71: /* JNC 0F76 */
    OBS(0x0f71);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f76; }
    goto L0f72;
L0f72: /* CM EX */
    OBS(0x0f72);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f73;
L0f73: /* A SL W */
    OBS(0x0f73);
    AL(A_SL, W);
    goto L0f74;
L0f74: /* C=C-1 X */
    OBS(0x0f74);
    AL(C_DEC, X);
    goto L0f75;
L0f75: /* CM EX */
    OBS(0x0f75);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f76;
L0f76: /* PT= 12 */
    OBS(0x0f76);
    nut_set_pt(s,12);
    goto L0f77;
L0f77: /* C=0 W */
    OBS(0x0f77);
    AL(C_ZERO, W);
    goto L0f78;
L0f78: /* JNC 0F7A */
    OBS(0x0f78);
    s->carry=false;
    goto L0f7a;
L0f79: /* C=C+1 P */
    OBS(0x0f79);
    AL(C_INC, P);
    goto L0f7a;
L0f7a: /* A=A-B W */
    OBS(0x0f7a);
    AL(A_SUB_B, W);
    goto L0f7b;
L0f7b: /* JNC 0F79 */
    OBS(0x0f7b);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f79; }
    goto L0f7c;
L0f7c: /* A=A+B W */
    OBS(0x0f7c);
    AL(A_ADD_B, W);
    goto L0f7d;
L0f7d: /* A SL W */
    OBS(0x0f7d);
    AL(A_SL, W);
    goto L0f7e;
L0f7e: /* DEC PT */
    OBS(0x0f7e);
    nut_dec_pt(s);
    goto L0f7f;
L0f7f: /* ? PT= 13 */
    OBS(0x0f7f);
    s->carry=nut_pt(s)==13;
    goto L0f80;
L0f80: /* JNC 0F7A */
    OBS(0x0f80);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f7a; }
    goto L0f81;
L0f81: /* AC EX W */
    OBS(0x0f81);
    AL(AC_EX, W);
    goto L0f82;
L0f82: /* C=M */
    OBS(0x0f82);
    s->c=s->m; s->carry=false;
    goto L0f83;
L0f83: /* ?NC GOTO 0F02 */
    OBS(0x0f83);
    OBS(0x0f84);
    s->carry=false;
    goto L0f02;
}
static hp_md_status fn109e(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L109e;
L0ef8: /* AC EX W */
    OBS(0x0ef8);
    AL(AC_EX, W);
    goto L0ef9;
L0ef9: /* M=C */
    OBS(0x0ef9);
    s->m=s->c; s->carry=false;
    goto L0efa;
L0efa: /* ? C<>0 S */
    OBS(0x0efa);
    AL(C_NONZERO, S);
    goto L0efb;
L0efb: /* JNC 0EFE */
    OBS(0x0efb);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0efe; }
    goto L0efc;
L0efc: /* A=A+1 X */
    OBS(0x0efc);
    AL(A_INC, X);
    goto L0efd;
L0efd: /* C SR W */
    OBS(0x0efd);
    AL(C_SR, W);
    goto L0efe;
L0efe: /* AC EX W */
    OBS(0x0efe);
    AL(AC_EX, W);
    goto L0eff;
L0eff: /* PT= 12 */
    OBS(0x0eff);
    nut_set_pt(s,12);
    goto L0f00;
L0f00: /* ? A<>0 WP */
    OBS(0x0f00);
    AL(A_NONZERO, WP);
    goto L0f01;
L0f01: /* JC 0F1B */
    OBS(0x0f01);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0f1b; }
    goto L0f02;
L0f02: /* BC EX W */
    OBS(0x0f02);
    AL(BC_EX, W);
    goto L0f03;
L0f03: /* AC EX W */
    OBS(0x0f03);
    AL(AC_EX, W);
    goto L0f04;
L0f04: /* PT= 12 */
    OBS(0x0f04);
    nut_set_pt(s,12);
    goto L0f05;
L0f05: /* A=C W */
    OBS(0x0f05);
    AL(A_FROM_C, W);
    goto L0f06;
L0f06: /* C=C+C X */
    OBS(0x0f06);
    AL(C_DOUBLE, X);
    goto L0f07;
L0f07: /* JNC 0F14 */
    OBS(0x0f07);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f08;
L0f08: /* C=C+1 M */
    OBS(0x0f08);
    AL(C_INC, M);
    goto L0f09;
L0f09: /* JNC 0F14 */
    OBS(0x0f09);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f0a;
L0f0a: /* C=B X */
    OBS(0x0f0a);
    AL(C_FROM_B, X);
    goto L0f0b;
L0f0b: /* C=C+1 X */
    OBS(0x0f0b);
    AL(C_INC, X);
    goto L0f0c;
L0f0c: /* C=C+1 P */
    OBS(0x0f0c);
    AL(C_INC, P);
    goto L0f0d;
L0f0d: /* C=B S */
    OBS(0x0f0d);
    AL(C_FROM_B, S);
    goto L0f0e;
L0f0e: /* AB EX W */
    OBS(0x0f0e);
    AL(AB_EX, W);
    goto L0f0f;
L0f0f: /* ? C<>0 M */
    OBS(0x0f0f);
    AL(C_NONZERO, M);
    goto L0f10;
L0f10: /* ? C RTN */
    OBS(0x0f10);
    take=s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L0f11;
L0f11: /* C=0 W */
    OBS(0x0f11);
    AL(C_ZERO, W);
    goto L0f12;
L0f12: /* A=0 S */
    OBS(0x0f12);
    AL(A_ZERO, S);
    goto L0f13;
L0f13: /* RTN */
    OBS(0x0f13);
    s->carry=false; return HP_MD_OK;
L0f14: /* C=B X */
    OBS(0x0f14);
    AL(C_FROM_B, X);
    goto L0f15;
L0f15: /* JNC 0F0D */
    OBS(0x0f15);
    s->carry=false;
    goto L0f0d;
L0f1b: /* ? A<>0 P */
    OBS(0x0f1b);
    AL(A_NONZERO, P);
    goto L0f1c;
L0f1c: /* JC 0F02 */
    OBS(0x0f1c);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0f02; }
    goto L0f1d;
L0f1d: /* C=C-1 X */
    OBS(0x0f1d);
    AL(C_DEC, X);
    goto L0f1e;
L0f1e: /* A SL WP */
    OBS(0x0f1e);
    AL(A_SL, WP);
    goto L0f1f;
L0f1f: /* JNC 0F1B */
    OBS(0x0f1f);
    s->carry=false;
    goto L0f1b;
L109e: /* C=0 W */
    OBS(0x109e);
    AL(C_ZERO, W);
    goto L109f;
L109f: /* JNC 10A3 */
    OBS(0x109f);
    s->carry=false;
    goto L10a3;
L10a3: /* PT= 12 */
    OBS(0x10a3);
    nut_set_pt(s,12);
    goto L10a4;
L10a4: /* LC 1 */
    OBS(0x10a4);
    nut_lc(s,1);
    goto L10a5;
L10a5: /* JNC 10C1 */
    OBS(0x10a5);
    s->carry=false;
    goto L10c1;
L10c1: /* M=C */
    OBS(0x10c1);
    s->m=s->c; s->carry=false;
    goto L10c2;
L10c2: /* C=0 X */
    OBS(0x10c2);
    AL(C_ZERO, X);
    goto L10c3;
L10c3: /* B=0 S */
    OBS(0x10c3);
    AL(B_ZERO, S);
    goto L10c4;
L10c4: /* C=0 S */
    OBS(0x10c4);
    AL(C_ZERO, S);
    goto L10c5;
L10c5: /* CM EX */
    OBS(0x10c5);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10c6;
L10c6: /* PT= 3 */
    OBS(0x10c6);
    nut_set_pt(s,3);
    goto L10c7;
L10c7: /* DEC PT */
    OBS(0x10c7);
    nut_dec_pt(s);
    goto L10c8;
L10c8: /* A=A+1 XS */
    OBS(0x10c8);
    AL(A_INC, XS);
    goto L10c9;
L10c9: /* C=C+1 XS */
    OBS(0x10c9);
    AL(C_INC, XS);
    goto L10ca;
L10ca: /* ? PT= 12 */
    OBS(0x10ca);
    s->carry=nut_pt(s)==12;
    goto L10cb;
L10cb: /* JNC 10C7 */
    OBS(0x10cb);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L10c7; }
    goto L10cc;
L10cc: /* BC EX W */
    OBS(0x10cc);
    AL(BC_EX, W);
    goto L10cd;
L10cd: /* ? C<>0 W */
    OBS(0x10cd);
    AL(C_NONZERO, W);
    goto L10ce;
L10ce: /* JNC 10FB */
    OBS(0x10ce);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L10fb; }
    goto L10cf;
L10cf: /* CM EX */
    OBS(0x10cf);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10d0;
L10d0: /* AB EX W */
    OBS(0x10d0);
    AL(AB_EX, W);
    goto L10d1;
L10d1: /* ? C<>0 W */
    OBS(0x10d1);
    AL(C_NONZERO, W);
    goto L10d2;
L10d2: /* JNC 10FB */
    OBS(0x10d2);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L10fb; }
    goto L10d3;
L10d3: /* ? A<B X */
    OBS(0x10d3);
    AL(A_LT_B, X);
    goto L10d4;
L10d4: /* JC 10E4 */
    OBS(0x10d4);
    take=s->carry;
    s->carry=false;
    if(take) { goto L10e4; }
    goto L10d5;
L10d5: /* CM EX */
    OBS(0x10d5);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10d6;
L10d6: /* AB EX W */
    OBS(0x10d6);
    AL(AB_EX, W);
    goto L10d7;
L10d7: /* ? A<B X */
    OBS(0x10d7);
    AL(A_LT_B, X);
    goto L10d8;
L10d8: /* JC 10D3 */
    OBS(0x10d8);
    take=s->carry;
    s->carry=false;
    if(take) { goto L10d3; }
    goto L10d9;
L10d9: /* AC EX W */
    OBS(0x10d9);
    AL(AC_EX, W);
    goto L10da;
L10da: /* CM EX */
    OBS(0x10da);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10db;
L10db: /* ? A<C W */
    OBS(0x10db);
    AL(A_LT_C, W);
    goto L10dc;
L10dc: /* JNC 10E0 */
    OBS(0x10dc);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L10e0; }
    goto L10dd;
L10dd: /* CM EX */
    OBS(0x10dd);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10de;
L10de: /* AC EX W */
    OBS(0x10de);
    AL(AC_EX, W);
    goto L10df;
L10df: /* JNC 10E4 */
    OBS(0x10df);
    s->carry=false;
    goto L10e4;
L10e0: /* CM EX */
    OBS(0x10e0);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10e1;
L10e1: /* AC EX W */
    OBS(0x10e1);
    AL(AC_EX, W);
    goto L10e2;
L10e2: /* CM EX */
    OBS(0x10e2);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10e3;
L10e3: /* AB EX W */
    OBS(0x10e3);
    AL(AB_EX, W);
    goto L10e4;
L10e4: /* A=A-B S */
    OBS(0x10e4);
    AL(A_SUB_B, S);
    goto L10e5;
L10e5: /* ? A<>0 S */
    OBS(0x10e5);
    AL(A_NONZERO, S);
    goto L10e6;
L10e6: /* JNC 10F1 */
    OBS(0x10e6);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L10f1; }
    goto L10e7;
L10e7: /* C=-C W */
    OBS(0x10e7);
    AL(C_NEG, W);
    goto L10e8;
L10e8: /* A=C S */
    OBS(0x10e8);
    AL(A_FROM_C, S);
    goto L10e9;
L10e9: /* ? A<B X */
    OBS(0x10e9);
    AL(A_LT_B, X);
    goto L10ea;
L10ea: /* JNC 10F1 */
    OBS(0x10ea);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L10f1; }
    goto L10eb;
L10eb: /* CM EX */
    OBS(0x10eb);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10ec;
L10ec: /* RCR 13 */
    OBS(0x10ec);
    nut_rotate_c(s,13);
    goto L10ed;
L10ed: /* CM EX */
    OBS(0x10ed);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L10ee;
L10ee: /* AB EX W */
    OBS(0x10ee);
    AL(AB_EX, W);
    goto L10ef;
L10ef: /* A=A-1 X */
    OBS(0x10ef);
    AL(A_DEC, X);
    goto L10f0;
L10f0: /* AB EX W */
    OBS(0x10f0);
    AL(AB_EX, W);
    goto L10f1;
L10f1: /* ? A<B X */
    OBS(0x10f1);
    AL(A_LT_B, X);
    goto L10f2;
L10f2: /* JNC 10FB */
    OBS(0x10f2);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L10fb; }
    goto L10f3;
L10f3: /* A=A+1 X */
    OBS(0x10f3);
    AL(A_INC, X);
    goto L10f4;
L10f4: /* C SR W */
    OBS(0x10f4);
    AL(C_SR, W);
    goto L10f5;
L10f5: /* AC EX S */
    OBS(0x10f5);
    AL(AC_EX, S);
    goto L10f6;
L10f6: /* A=C S */
    OBS(0x10f6);
    AL(A_FROM_C, S);
    goto L10f7;
L10f7: /* DEC PT */
    OBS(0x10f7);
    nut_dec_pt(s);
    goto L10f8;
L10f8: /* ? PT= 13 */
    OBS(0x10f8);
    s->carry=nut_pt(s)==13;
    goto L10f9;
L10f9: /* JNC 10F1 */
    OBS(0x10f9);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L10f1; }
    goto L10fa;
L10fa: /* C=0 W */
    OBS(0x10fa);
    AL(C_ZERO, W);
    goto L10fb;
L10fb: /* AC EX W */
    OBS(0x10fb);
    AL(AC_EX, W);
    goto L10fc;
L10fc: /* C=M */
    OBS(0x10fc);
    s->c=s->m; s->carry=false;
    goto L10fd;
L10fd: /* BC EX W */
    OBS(0x10fd);
    AL(BC_EX, W);
    goto L10fe;
L10fe: /* A=A+B W */
    OBS(0x10fe);
    AL(A_ADD_B, W);
    goto L10ff;
L10ff: /* C=C-1 XS */
    OBS(0x10ff);
    AL(C_DEC, XS);
    goto L1100;
L1100: /* C=C-1 XS */
    OBS(0x1100);
    AL(C_DEC, XS);
    goto L1101;
L1101: /* C=C-1 XS */
    OBS(0x1101);
    AL(C_DEC, XS);
    goto L1102;
L1102: /* C=C-1 XS */
    OBS(0x1102);
    AL(C_DEC, XS);
    goto L1103;
L1103: /* C=C-1 XS */
    OBS(0x1103);
    AL(C_DEC, XS);
    goto L1104;
L1104: /* NOP */
    OBS(0x1104);
    s->carry=false;
    goto L1105;
L1105: /* ?NC GOTO 0EF8 */
    OBS(0x1105);
    OBS(0x1106);
    s->carry=false;
    goto L0ef8;
}
static hp_md_status fn1170(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L1170;
L0f02: /* BC EX W */
    OBS(0x0f02);
    AL(BC_EX, W);
    goto L0f03;
L0f03: /* AC EX W */
    OBS(0x0f03);
    AL(AC_EX, W);
    goto L0f04;
L0f04: /* PT= 12 */
    OBS(0x0f04);
    nut_set_pt(s,12);
    goto L0f05;
L0f05: /* A=C W */
    OBS(0x0f05);
    AL(A_FROM_C, W);
    goto L0f06;
L0f06: /* C=C+C X */
    OBS(0x0f06);
    AL(C_DOUBLE, X);
    goto L0f07;
L0f07: /* JNC 0F14 */
    OBS(0x0f07);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f08;
L0f08: /* C=C+1 M */
    OBS(0x0f08);
    AL(C_INC, M);
    goto L0f09;
L0f09: /* JNC 0F14 */
    OBS(0x0f09);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f0a;
L0f0a: /* C=B X */
    OBS(0x0f0a);
    AL(C_FROM_B, X);
    goto L0f0b;
L0f0b: /* C=C+1 X */
    OBS(0x0f0b);
    AL(C_INC, X);
    goto L0f0c;
L0f0c: /* C=C+1 P */
    OBS(0x0f0c);
    AL(C_INC, P);
    goto L0f0d;
L0f0d: /* C=B S */
    OBS(0x0f0d);
    AL(C_FROM_B, S);
    goto L0f0e;
L0f0e: /* AB EX W */
    OBS(0x0f0e);
    AL(AB_EX, W);
    goto L0f0f;
L0f0f: /* ? C<>0 M */
    OBS(0x0f0f);
    AL(C_NONZERO, M);
    goto L0f10;
L0f10: /* ? C RTN */
    OBS(0x0f10);
    take=s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L0f11;
L0f11: /* C=0 W */
    OBS(0x0f11);
    AL(C_ZERO, W);
    goto L0f12;
L0f12: /* A=0 S */
    OBS(0x0f12);
    AL(A_ZERO, S);
    goto L0f13;
L0f13: /* RTN */
    OBS(0x0f13);
    s->carry=false; return HP_MD_OK;
L0f14: /* C=B X */
    OBS(0x0f14);
    AL(C_FROM_B, X);
    goto L0f15;
L0f15: /* JNC 0F0D */
    OBS(0x0f15);
    s->carry=false;
    goto L0f0d;
L0f70: /* ? A<B W */
    OBS(0x0f70);
    AL(A_LT_B, W);
    goto L0f71;
L0f71: /* JNC 0F76 */
    OBS(0x0f71);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f76; }
    goto L0f72;
L0f72: /* CM EX */
    OBS(0x0f72);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f73;
L0f73: /* A SL W */
    OBS(0x0f73);
    AL(A_SL, W);
    goto L0f74;
L0f74: /* C=C-1 X */
    OBS(0x0f74);
    AL(C_DEC, X);
    goto L0f75;
L0f75: /* CM EX */
    OBS(0x0f75);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f76;
L0f76: /* PT= 12 */
    OBS(0x0f76);
    nut_set_pt(s,12);
    goto L0f77;
L0f77: /* C=0 W */
    OBS(0x0f77);
    AL(C_ZERO, W);
    goto L0f78;
L0f78: /* JNC 0F7A */
    OBS(0x0f78);
    s->carry=false;
    goto L0f7a;
L0f79: /* C=C+1 P */
    OBS(0x0f79);
    AL(C_INC, P);
    goto L0f7a;
L0f7a: /* A=A-B W */
    OBS(0x0f7a);
    AL(A_SUB_B, W);
    goto L0f7b;
L0f7b: /* JNC 0F79 */
    OBS(0x0f7b);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f79; }
    goto L0f7c;
L0f7c: /* A=A+B W */
    OBS(0x0f7c);
    AL(A_ADD_B, W);
    goto L0f7d;
L0f7d: /* A SL W */
    OBS(0x0f7d);
    AL(A_SL, W);
    goto L0f7e;
L0f7e: /* DEC PT */
    OBS(0x0f7e);
    nut_dec_pt(s);
    goto L0f7f;
L0f7f: /* ? PT= 13 */
    OBS(0x0f7f);
    s->carry=nut_pt(s)==13;
    goto L0f80;
L0f80: /* JNC 0F7A */
    OBS(0x0f80);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f7a; }
    goto L0f81;
L0f81: /* AC EX W */
    OBS(0x0f81);
    AL(AC_EX, W);
    goto L0f82;
L0f82: /* C=M */
    OBS(0x0f82);
    s->c=s->m; s->carry=false;
    goto L0f83;
L0f83: /* ?NC GOTO 0F02 */
    OBS(0x0f83);
    OBS(0x0f84);
    s->carry=false;
    goto L0f02;
L1170: /* C=-C-1 S */
    OBS(0x1170);
    AL(C_NEG_MINUS_ONE, S);
    goto L1171;
L1171: /* AB EX W */
    OBS(0x1171);
    AL(AB_EX, W);
    goto L1172;
L1172: /* B=A W */
    OBS(0x1172);
    AL(B_FROM_A, W);
    goto L1173;
L1173: /* M=C */
    OBS(0x1173);
    s->m=s->c; s->carry=false;
    goto L1174;
L1174: /* A SR W */
    OBS(0x1174);
    AL(A_SR, W);
    goto L1175;
L1175: /* ? A<>0 W */
    OBS(0x1175);
    AL(A_NONZERO, W);
    goto L1176;
L1176: /* JC 117A */
    OBS(0x1176);
    take=s->carry;
    s->carry=false;
    if(take) { goto L117a; }
    goto L1177;
L1177: /* C=M */
    OBS(0x1177);
    s->c=s->m; s->carry=false;
    goto L1178;
L1178: /* A=C W */
    OBS(0x1178);
    AL(A_FROM_C, W);
    goto L1179;
L1179: /* RTN */
    OBS(0x1179);
    s->carry=false; return HP_MD_OK;
L117a: /* C=C+1 X */
    OBS(0x117a);
    AL(C_INC, X);
    goto L117b;
L117b: /* JNC 1174 */
    OBS(0x117b);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1174; }
    goto L117c;
L117c: /* PT= 12 */
    OBS(0x117c);
    nut_set_pt(s,12);
    goto L117d;
L117d: /* A=A+1 P */
    OBS(0x117d);
    AL(A_INC, P);
    goto L117e;
L117e: /* AB EX W */
    OBS(0x117e);
    AL(AB_EX, W);
    goto L117f;
L117f: /* ?NC GOTO 0F70 */
    OBS(0x117f);
    OBS(0x1180);
    s->carry=false;
    goto L0f70;
}
static hp_md_status fn1181(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L1181;
L0f03: /* AC EX W */
    OBS(0x0f03);
    AL(AC_EX, W);
    goto L0f04;
L0f04: /* PT= 12 */
    OBS(0x0f04);
    nut_set_pt(s,12);
    goto L0f05;
L0f05: /* A=C W */
    OBS(0x0f05);
    AL(A_FROM_C, W);
    goto L0f06;
L0f06: /* C=C+C X */
    OBS(0x0f06);
    AL(C_DOUBLE, X);
    goto L0f07;
L0f07: /* JNC 0F14 */
    OBS(0x0f07);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f08;
L0f08: /* C=C+1 M */
    OBS(0x0f08);
    AL(C_INC, M);
    goto L0f09;
L0f09: /* JNC 0F14 */
    OBS(0x0f09);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f0a;
L0f0a: /* C=B X */
    OBS(0x0f0a);
    AL(C_FROM_B, X);
    goto L0f0b;
L0f0b: /* C=C+1 X */
    OBS(0x0f0b);
    AL(C_INC, X);
    goto L0f0c;
L0f0c: /* C=C+1 P */
    OBS(0x0f0c);
    AL(C_INC, P);
    goto L0f0d;
L0f0d: /* C=B S */
    OBS(0x0f0d);
    AL(C_FROM_B, S);
    goto L0f0e;
L0f0e: /* AB EX W */
    OBS(0x0f0e);
    AL(AB_EX, W);
    goto L0f0f;
L0f0f: /* ? C<>0 M */
    OBS(0x0f0f);
    AL(C_NONZERO, M);
    goto L0f10;
L0f10: /* ? C RTN */
    OBS(0x0f10);
    take=s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L0f11;
L0f11: /* C=0 W */
    OBS(0x0f11);
    AL(C_ZERO, W);
    goto L0f12;
L0f12: /* A=0 S */
    OBS(0x0f12);
    AL(A_ZERO, S);
    goto L0f13;
L0f13: /* RTN */
    OBS(0x0f13);
    s->carry=false; return HP_MD_OK;
L0f14: /* C=B X */
    OBS(0x0f14);
    AL(C_FROM_B, X);
    goto L0f15;
L0f15: /* JNC 0F0D */
    OBS(0x0f15);
    s->carry=false;
    goto L0f0d;
L0f19: /* AB EX W */
    OBS(0x0f19);
    AL(AB_EX, W);
    goto L0f1a;
L0f1a: /* JNC 0F03 */
    OBS(0x0f1a);
    s->carry=false;
    goto L0f03;
L1181: /* B=0 W */
    OBS(0x1181);
    AL(B_ZERO, W);
    goto L1182;
L1182: /* BC EX M */
    OBS(0x1182);
    AL(BC_EX, M);
    goto L1183;
L1183: /* AC EX W */
    OBS(0x1183);
    AL(AC_EX, W);
    goto L1184;
L1184: /* S=0 7 */
    OBS(0x1184);
    t->flags &= ~(1u<<7); s->carry=false;
    goto L1185;
L1185: /* S=0 8 */
    OBS(0x1185);
    t->flags &= ~(1u<<8); s->carry=false;
    goto L1186;
L1186: /* ? A<>0 S */
    OBS(0x1186);
    AL(A_NONZERO, S);
    goto L1187;
L1187: /* JNC 1189 */
    OBS(0x1187);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1189; }
    goto L1188;
L1188: /* S=1 8 */
    OBS(0x1188);
    t->flags |= 1u<<8; s->carry=false;
    goto L1189;
L1189: /* A=0 S */
    OBS(0x1189);
    AL(A_ZERO, S);
    goto L118a;
L118a: /* A=0 M */
    OBS(0x118a);
    AL(A_ZERO, M);
    goto L118b;
L118b: /* AB EX W */
    OBS(0x118b);
    AL(AB_EX, W);
    goto L118c;
L118c: /* C=B W */
    OBS(0x118c);
    AL(C_FROM_B, W);
    goto L118d;
L118d: /* C=C+C X */
    OBS(0x118d);
    AL(C_DOUBLE, X);
    goto L118e;
L118e: /* JNC 119C */
    OBS(0x118e);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L119c; }
    goto L118f;
L118f: /* C=B W */
    OBS(0x118f);
    AL(C_FROM_B, W);
    goto L1190;
L1190: /* ? A<>0 S */
    OBS(0x1190);
    AL(A_NONZERO, S);
    goto L1191;
L1191: /* JC 11A0 */
    OBS(0x1191);
    take=s->carry;
    s->carry=false;
    if(take) { goto L11a0; }
    goto L1192;
L1192: /* PT= 13 */
    OBS(0x1192);
    nut_set_pt(s,13);
    goto L1193;
L1193: /* DEC PT */
    OBS(0x1193);
    nut_dec_pt(s);
    goto L1194;
L1194: /* ? PT= 5 */
    OBS(0x1194);
    s->carry=nut_pt(s)==5;
    goto L1195;
L1195: /* ?C GOTO 11DE */
    OBS(0x1195);
    take=s->carry;
    OBS(0x1196);
    s->carry=false;
    if(take) { goto L11de; }
    goto L1197;
L1197: /* C=C+1 X */
    OBS(0x1197);
    AL(C_INC, X);
    goto L1198;
L1198: /* JNC 1193 */
    OBS(0x1198);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1193; }
    goto L1199;
L1199: /* ?NC GOSUB 1237 */
    OBS(0x1199);
    OBS(0x119a);
    s->carry=false;
    rc=fn1237(t); if(rc!=HP_MD_OK)return rc;
    goto L119b;
L119b: /* JNC 11D3 */
    OBS(0x119b);
    s->carry=false;
    goto L11d3;
L119c: /* ?NC GOSUB 1228 */
    OBS(0x119c);
    OBS(0x119d);
    s->carry=false;
    rc=fn1228(t); if(rc!=HP_MD_OK)return rc;
    goto L119e;
L119e: /* PT= 6 */
    OBS(0x119e);
    nut_set_pt(s,6);
    goto L119f;
L119f: /* JNC 11A5 */
    OBS(0x119f);
    s->carry=false;
    goto L11a5;
L11a0: /* AB EX W */
    OBS(0x11a0);
    AL(AB_EX, W);
    goto L11a1;
L11a1: /* A=A+1 X */
    OBS(0x11a1);
    AL(A_INC, X);
    goto L11a2;
L11a2: /* B SR W */
    OBS(0x11a2);
    AL(B_SR, W);
    goto L11a3;
L11a3: /* JNC 1189 */
    OBS(0x11a3);
    s->carry=false;
    goto L1189;
L11a4: /* C=C+1 M */
    OBS(0x11a4);
    AL(C_INC, M);
    goto L11a5;
L11a5: /* A=A-B W */
    OBS(0x11a5);
    AL(A_SUB_B, W);
    goto L11a6;
L11a6: /* JNC 11A4 */
    OBS(0x11a6);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11a4; }
    goto L11a7;
L11a7: /* A=A+B W */
    OBS(0x11a7);
    AL(A_ADD_B, W);
    goto L11a8;
L11a8: /* A SL W */
    OBS(0x11a8);
    AL(A_SL, W);
    goto L11a9;
L11a9: /* C=C-1 X */
    OBS(0x11a9);
    AL(C_DEC, X);
    goto L11aa;
L11aa: /* JNC 11B4 */
    OBS(0x11aa);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11b4; }
    goto L11ab;
L11ab: /* PT= 5 */
    OBS(0x11ab);
    nut_set_pt(s,5);
    goto L11ac;
L11ac: /* ? C<>0 P */
    OBS(0x11ac);
    AL(C_NONZERO, P);
    goto L11ad;
L11ad: /* JNC 11B2 */
    OBS(0x11ad);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11b2; }
    goto L11ae;
L11ae: /* C=C-1 P */
    OBS(0x11ae);
    AL(C_DEC, P);
    goto L11af;
L11af: /* ? C<>0 P */
    OBS(0x11af);
    AL(C_NONZERO, P);
    goto L11b0;
L11b0: /* JC 11B9 */
    OBS(0x11b0);
    take=s->carry;
    s->carry=false;
    if(take) { goto L11b9; }
    goto L11b1;
L11b1: /* C=C+1 P */
    OBS(0x11b1);
    AL(C_INC, P);
    goto L11b2;
L11b2: /* PT= 12 */
    OBS(0x11b2);
    nut_set_pt(s,12);
    goto L11b3;
L11b3: /* JNC 11DB */
    OBS(0x11b3);
    s->carry=false;
    goto L11db;
L11b4: /* AC EX W */
    OBS(0x11b4);
    AL(AC_EX, W);
    goto L11b5;
L11b5: /* A SL M */
    OBS(0x11b5);
    AL(A_SL, M);
    goto L11b6;
L11b6: /* AC EX W */
    OBS(0x11b6);
    AL(AC_EX, W);
    goto L11b7;
L11b7: /* ? C<>0 P */
    OBS(0x11b7);
    AL(C_NONZERO, P);
    goto L11b8;
L11b8: /* JNC 11A5 */
    OBS(0x11b8);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11a5; }
    goto L11b9;
L11b9: /* C=0 W */
    OBS(0x11b9);
    AL(C_ZERO, W);
    goto L11ba;
L11ba: /* PT= 12 */
    OBS(0x11ba);
    nut_set_pt(s,12);
    goto L11bb;
L11bb: /* C=C-1 WP */
    OBS(0x11bb);
    AL(C_DEC, WP);
    goto L11bc;
L11bc: /* A=C W */
    OBS(0x11bc);
    AL(A_FROM_C, W);
    goto L11bd;
L11bd: /* PT= 2 */
    OBS(0x11bd);
    nut_set_pt(s,2);
    goto L11be;
L11be: /* LC 1 */
    OBS(0x11be);
    nut_lc(s,1);
    goto L11bf;
L11bf: /* ? S=1 8 */
    OBS(0x11bf);
    s->carry=(t->flags & (1u<<8))!=0;
    goto L11c0;
L11c0: /* JNC 11C2 */
    OBS(0x11c0);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11c2; }
    goto L11c1;
L11c1: /* C=-C-1 X */
    OBS(0x11c1);
    AL(C_NEG_MINUS_ONE, X);
    goto L11c2;
L11c2: /* AB EX W */
    OBS(0x11c2);
    AL(AB_EX, W);
    goto L11c3;
L11c3: /* A=C W */
    OBS(0x11c3);
    AL(A_FROM_C, W);
    goto L11c4;
L11c4: /* ? S=1 4 */
    OBS(0x11c4);
    s->carry=(t->flags & (1u<<4))!=0;
    goto L11c5;
L11c5: /* JNC 11CC */
    OBS(0x11c5);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11cc; }
    goto L11c6;
L11c6: /* ?NC GOSUB 101E */
    OBS(0x11c6);
    OBS(0x11c7);
    s->carry=false;
    return HP_MD_INVALID; /* unsupported mode */
L11cc: /* ? S=1 7 */
    OBS(0x11cc);
    s->carry=(t->flags & (1u<<7))!=0;
    goto L11cd;
L11cd: /* JNC 11D0 */
    OBS(0x11cd);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11d0; }
    goto L11ce;
L11ce: /* C=-C-1 S */
    OBS(0x11ce);
    AL(C_NEG_MINUS_ONE, S);
    goto L11cf;
L11cf: /* A=C S */
    OBS(0x11cf);
    AL(A_FROM_C, S);
    goto L11d0;
L11d0: /* ?NC GOTO 0F19 */
    OBS(0x11d0);
    OBS(0x11d1);
    s->carry=false;
    goto L0f19;
L11d2: /* C=C+1 P */
    OBS(0x11d2);
    AL(C_INC, P);
    goto L11d3;
L11d3: /* A=A-B W */
    OBS(0x11d3);
    AL(A_SUB_B, W);
    goto L11d4;
L11d4: /* JNC 11D2 */
    OBS(0x11d4);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11d2; }
    goto L11d5;
L11d5: /* A=A+B W */
    OBS(0x11d5);
    AL(A_ADD_B, W);
    goto L11d6;
L11d6: /* ? PT= 6 */
    OBS(0x11d6);
    s->carry=nut_pt(s)==6;
    goto L11d7;
L11d7: /* JC 11DF */
    OBS(0x11d7);
    take=s->carry;
    s->carry=false;
    if(take) { goto L11df; }
    goto L11d8;
L11d8: /* A SL W */
    OBS(0x11d8);
    AL(A_SL, W);
    goto L11d9;
L11d9: /* C=C-1 X */
    OBS(0x11d9);
    AL(C_DEC, X);
    goto L11da;
L11da: /* DEC PT */
    OBS(0x11da);
    nut_dec_pt(s);
    goto L11db;
L11db: /* BC EX W */
    OBS(0x11db);
    AL(BC_EX, W);
    goto L11dc;
L11dc: /* ?NC GOTO 1199 */
    OBS(0x11dc);
    OBS(0x11dd);
    s->carry=false;
    goto L1199;
L11de: /* BC EX W */
    OBS(0x11de);
    AL(BC_EX, W);
    goto L11df;
L11df: /* ? S=1 4 */
    OBS(0x11df);
    s->carry=(t->flags & (1u<<4))!=0;
    goto L11e0;
L11e0: /* JNC 11E5 */
    OBS(0x11e0);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11e5; }
    goto L11e1;
L11e1: /* ?NC GOSUB 1212 */
    OBS(0x11e1);
    OBS(0x11e2);
    s->carry=false;
    rc=fn1212(t); if(rc!=HP_MD_OK)return rc;
    goto L11e3;
L11e3: /* AC EX W */
    OBS(0x11e3);
    AL(AC_EX, W);
    goto L11e4;
L11e4: /* AB EX W */
    OBS(0x11e4);
    AL(AB_EX, W);
    goto L11e5;
L11e5: /* PT= 13 */
    OBS(0x11e5);
    nut_set_pt(s,13);
    goto L11e6;
L11e6: /* LC 6 */
    OBS(0x11e6);
    nut_lc(s,6);
    goto L11e7;
L11e7: /* PT= 5 */
    OBS(0x11e7);
    nut_set_pt(s,5);
    goto L11e8;
L11e8: /* ? C<>0 M */
    OBS(0x11e8);
    AL(C_NONZERO, M);
    goto L11e9;
L11e9: /* JNC 11FE */
    OBS(0x11e9);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11fe; }
    goto L11ea;
L11ea: /* INC PT */
    OBS(0x11ea);
    nut_inc_pt(s);
    goto L11eb;
L11eb: /* ? C<>0 P */
    OBS(0x11eb);
    AL(C_NONZERO, P);
    goto L11ec;
L11ec: /* JNC 11F1 */
    OBS(0x11ec);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11f1; }
    goto L11ed;
L11ed: /* C=C-1 P */
    OBS(0x11ed);
    AL(C_DEC, P);
    goto L11ee;
L11ee: /* B=A W */
    OBS(0x11ee);
    AL(B_FROM_A, W);
    goto L11ef;
L11ef: /* M=C */
    OBS(0x11ef);
    s->m=s->c; s->carry=false;
    goto L11f0;
L11f0: /* JNC 120C */
    OBS(0x11f0);
    s->carry=false;
    goto L120c;
L11f1: /* C=C+1 X */
    OBS(0x11f1);
    AL(C_INC, X);
    goto L11f2;
L11f2: /* A SR W */
    OBS(0x11f2);
    AL(A_SR, W);
    goto L11f3;
L11f3: /* C=C-1 S */
    OBS(0x11f3);
    AL(C_DEC, S);
    goto L11f4;
L11f4: /* JNC 11E8 */
    OBS(0x11f4);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L11e8; }
    goto L11f5;
L11f5: /* C=0 X */
    OBS(0x11f5);
    AL(C_ZERO, X);
    goto L11f6;
L11f6: /* RCR 3 */
    OBS(0x11f6);
    nut_rotate_c(s,3);
    goto L11f7;
L11f7: /* A=A+1 P */
    OBS(0x11f7);
    AL(A_INC, P);
    goto L11f8;
L11f8: /* AB EX W */
    OBS(0x11f8);
    AL(AB_EX, W);
    goto L11f9;
L11f9: /* A=C W */
    OBS(0x11f9);
    AL(A_FROM_C, W);
    goto L11fa;
L11fa: /* ? S=1 8 */
    OBS(0x11fa);
    s->carry=(t->flags & (1u<<8))!=0;
    goto L11fb;
L11fb: /* ?C GOSUB 0F43 */
    OBS(0x11fb);
    take=s->carry;
    OBS(0x11fc);
    s->carry=false;
    if(take) { rc=fn0f43(t); if(rc!=HP_MD_OK)return rc; }
    goto L11fd;
L11fd: /* JNC 11C4 */
    OBS(0x11fd);
    s->carry=false;
    goto L11c4;
L11fe: /* AB EX W */
    OBS(0x11fe);
    AL(AB_EX, W);
    goto L11ff;
L11ff: /* C=0 M */
    OBS(0x11ff);
    AL(C_ZERO, M);
    goto L1200;
L1200: /* C=0 S */
    OBS(0x1200);
    AL(C_ZERO, S);
    goto L1201;
L1201: /* A=C W */
    OBS(0x1201);
    AL(A_FROM_C, W);
    goto L1202;
L1202: /* ? S=1 8 */
    OBS(0x1202);
    s->carry=(t->flags & (1u<<8))!=0;
    goto L1203;
L1203: /* ?C GOSUB 1170 */
    OBS(0x1203);
    take=s->carry;
    OBS(0x1204);
    s->carry=false;
    if(take) { rc=fn1170(t); if(rc!=HP_MD_OK)return rc; }
    goto L1205;
L1205: /* ? S=1 4 */
    OBS(0x1205);
    s->carry=(t->flags & (1u<<4))!=0;
    goto L1206;
L1206: /* ?C GOSUB 101E */
    OBS(0x1206);
    take=s->carry;
    OBS(0x1207);
    s->carry=false;
    if(take) { return HP_MD_INVALID; /* unsupported mode */ }
    goto L1208;
L1208: /* ?NC GOSUB 109E */
    OBS(0x1208);
    OBS(0x1209);
    s->carry=false;
    rc=fn109e(t); if(rc!=HP_MD_OK)return rc;
    goto L120a;
L120a: /* JNC 11CC */
    OBS(0x120a);
    s->carry=false;
    goto L11cc;
L120b: /* B SR W */
    OBS(0x120b);
    AL(B_SR, W);
    goto L120c;
L120c: /* C=C-1 S */
    OBS(0x120c);
    AL(C_DEC, S);
    goto L120d;
L120d: /* JNC 120B */
    OBS(0x120d);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L120b; }
    goto L120e;
L120e: /* A=A+B W */
    OBS(0x120e);
    AL(A_ADD_B, W);
    goto L120f;
L120f: /* A=A+1 S */
    OBS(0x120f);
    AL(A_INC, S);
    goto L1210;
L1210: /* C=M */
    OBS(0x1210);
    s->c=s->m; s->carry=false;
    goto L1211;
L1211: /* JNC 11EB */
    OBS(0x1211);
    s->carry=false;
    goto L11eb;
}
static hp_md_status fn1212(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L1212;
L0f02: /* BC EX W */
    OBS(0x0f02);
    AL(BC_EX, W);
    goto L0f03;
L0f03: /* AC EX W */
    OBS(0x0f03);
    AL(AC_EX, W);
    goto L0f04;
L0f04: /* PT= 12 */
    OBS(0x0f04);
    nut_set_pt(s,12);
    goto L0f05;
L0f05: /* A=C W */
    OBS(0x0f05);
    AL(A_FROM_C, W);
    goto L0f06;
L0f06: /* C=C+C X */
    OBS(0x0f06);
    AL(C_DOUBLE, X);
    goto L0f07;
L0f07: /* JNC 0F14 */
    OBS(0x0f07);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f08;
L0f08: /* C=C+1 M */
    OBS(0x0f08);
    AL(C_INC, M);
    goto L0f09;
L0f09: /* JNC 0F14 */
    OBS(0x0f09);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f14; }
    goto L0f0a;
L0f0a: /* C=B X */
    OBS(0x0f0a);
    AL(C_FROM_B, X);
    goto L0f0b;
L0f0b: /* C=C+1 X */
    OBS(0x0f0b);
    AL(C_INC, X);
    goto L0f0c;
L0f0c: /* C=C+1 P */
    OBS(0x0f0c);
    AL(C_INC, P);
    goto L0f0d;
L0f0d: /* C=B S */
    OBS(0x0f0d);
    AL(C_FROM_B, S);
    goto L0f0e;
L0f0e: /* AB EX W */
    OBS(0x0f0e);
    AL(AB_EX, W);
    goto L0f0f;
L0f0f: /* ? C<>0 M */
    OBS(0x0f0f);
    AL(C_NONZERO, M);
    goto L0f10;
L0f10: /* ? C RTN */
    OBS(0x0f10);
    take=s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L0f11;
L0f11: /* C=0 W */
    OBS(0x0f11);
    AL(C_ZERO, W);
    goto L0f12;
L0f12: /* A=0 S */
    OBS(0x0f12);
    AL(A_ZERO, S);
    goto L0f13;
L0f13: /* RTN */
    OBS(0x0f13);
    s->carry=false; return HP_MD_OK;
L0f14: /* C=B X */
    OBS(0x0f14);
    AL(C_FROM_B, X);
    goto L0f15;
L0f15: /* JNC 0F0D */
    OBS(0x0f15);
    s->carry=false;
    goto L0f0d;
L0f6c: /* CM EX */
    OBS(0x0f6c);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f6d;
L0f6d: /* C=0 S */
    OBS(0x0f6d);
    AL(C_ZERO, S);
    goto L0f6e;
L0f6e: /* AC EX W */
    OBS(0x0f6e);
    AL(AC_EX, W);
    goto L0f6f;
L0f6f: /* AB EX W */
    OBS(0x0f6f);
    AL(AB_EX, W);
    goto L0f70;
L0f70: /* ? A<B W */
    OBS(0x0f70);
    AL(A_LT_B, W);
    goto L0f71;
L0f71: /* JNC 0F76 */
    OBS(0x0f71);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f76; }
    goto L0f72;
L0f72: /* CM EX */
    OBS(0x0f72);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f73;
L0f73: /* A SL W */
    OBS(0x0f73);
    AL(A_SL, W);
    goto L0f74;
L0f74: /* C=C-1 X */
    OBS(0x0f74);
    AL(C_DEC, X);
    goto L0f75;
L0f75: /* CM EX */
    OBS(0x0f75);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L0f76;
L0f76: /* PT= 12 */
    OBS(0x0f76);
    nut_set_pt(s,12);
    goto L0f77;
L0f77: /* C=0 W */
    OBS(0x0f77);
    AL(C_ZERO, W);
    goto L0f78;
L0f78: /* JNC 0F7A */
    OBS(0x0f78);
    s->carry=false;
    goto L0f7a;
L0f79: /* C=C+1 P */
    OBS(0x0f79);
    AL(C_INC, P);
    goto L0f7a;
L0f7a: /* A=A-B W */
    OBS(0x0f7a);
    AL(A_SUB_B, W);
    goto L0f7b;
L0f7b: /* JNC 0F79 */
    OBS(0x0f7b);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f79; }
    goto L0f7c;
L0f7c: /* A=A+B W */
    OBS(0x0f7c);
    AL(A_ADD_B, W);
    goto L0f7d;
L0f7d: /* A SL W */
    OBS(0x0f7d);
    AL(A_SL, W);
    goto L0f7e;
L0f7e: /* DEC PT */
    OBS(0x0f7e);
    nut_dec_pt(s);
    goto L0f7f;
L0f7f: /* ? PT= 13 */
    OBS(0x0f7f);
    s->carry=nut_pt(s)==13;
    goto L0f80;
L0f80: /* JNC 0F7A */
    OBS(0x0f80);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0f7a; }
    goto L0f81;
L0f81: /* AC EX W */
    OBS(0x0f81);
    AL(AC_EX, W);
    goto L0f82;
L0f82: /* C=M */
    OBS(0x0f82);
    s->c=s->m; s->carry=false;
    goto L0f83;
L0f83: /* ?NC GOTO 0F02 */
    OBS(0x0f83);
    OBS(0x0f84);
    s->carry=false;
    goto L0f02;
L1212: /* M=C */
    OBS(0x1212);
    s->m=s->c; s->carry=false;
    goto L1213;
L1213: /* B=A W */
    OBS(0x1213);
    AL(B_FROM_A, W);
    goto L1214;
L1214: /* BC EX W */
    OBS(0x1214);
    AL(BC_EX, W);
    goto L1215;
L1215: /* C=C+C W */
    OBS(0x1215);
    AL(C_DOUBLE, W);
    goto L1216;
L1216: /* C=C+C W */
    OBS(0x1216);
    AL(C_DOUBLE, W);
    goto L1217;
L1217: /* C=A+C W */
    OBS(0x1217);
    AL(C_ADD_A, W);
    goto L1218;
L1218: /* AB EX W */
    OBS(0x1218);
    AL(AB_EX, W);
    goto L1219;
L1219: /* C SR W */
    OBS(0x1219);
    AL(C_SR, W);
    goto L121a;
L121a: /* ? C<>0 W */
    OBS(0x121a);
    AL(C_NONZERO, W);
    goto L121b;
L121b: /* JC 121F */
    OBS(0x121b);
    take=s->carry;
    s->carry=false;
    if(take) { goto L121f; }
    goto L121c;
L121c: /* C=M */
    OBS(0x121c);
    s->c=s->m; s->carry=false;
    goto L121d;
L121d: /* AC EX W */
    OBS(0x121d);
    AL(AC_EX, W);
    goto L121e;
L121e: /* RTN */
    OBS(0x121e);
    s->carry=false; return HP_MD_OK;
L121f: /* A=A+1 X */
    OBS(0x121f);
    AL(A_INC, X);
    goto L1220;
L1220: /* JNC 1219 */
    OBS(0x1220);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1219; }
    goto L1221;
L1221: /* C=-C W */
    OBS(0x1221);
    AL(C_NEG, W);
    goto L1222;
L1222: /* CM EX */
    OBS(0x1222);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L1223;
L1223: /* C=C+1 X */
    OBS(0x1223);
    AL(C_INC, X);
    goto L1224;
L1224: /* ?NC GOTO 0F6C */
    OBS(0x1224);
    take=!s->carry;
    OBS(0x1225);
    s->carry=false;
    if(take) { goto L0f6c; }
    goto L1226;
L1226: /* A=0 W */
    OBS(0x1226);
    AL(A_ZERO, W);
    goto L1227;
L1227: /* BC EX W */
    OBS(0x1227);
    AL(BC_EX, W);
    goto L1228;
L1228: /* PT= 12 */
    OBS(0x1228);
    nut_set_pt(s,12);
    goto L1229;
L1229: /* LC 2 */
    OBS(0x1229);
    nut_lc(s,2);
    goto L122a;
L122a: /* LC 3 */
    OBS(0x122a);
    nut_lc(s,3);
    goto L122b;
L122b: /* LC 0 */
    OBS(0x122b);
    nut_lc(s,0);
    goto L122c;
L122c: /* LC 2 */
    OBS(0x122c);
    nut_lc(s,2);
    goto L122d;
L122d: /* LC 5 */
    OBS(0x122d);
    nut_lc(s,5);
    goto L122e;
L122e: /* LC 8 */
    OBS(0x122e);
    nut_lc(s,8);
    goto L122f;
L122f: /* LC 5 */
    OBS(0x122f);
    nut_lc(s,5);
    goto L1230;
L1230: /* LC 0 */
    OBS(0x1230);
    nut_lc(s,0);
    goto L1231;
L1231: /* LC 9 */
    OBS(0x1231);
    nut_lc(s,9);
    goto L1232;
L1232: /* LC 2 */
    OBS(0x1232);
    nut_lc(s,2);
    goto L1233;
L1233: /* LC 9 */
    OBS(0x1233);
    nut_lc(s,9);
    goto L1234;
L1234: /* LC 9 */
    OBS(0x1234);
    nut_lc(s,9);
    goto L1235;
L1235: /* LC 4 */
    OBS(0x1235);
    nut_lc(s,4);
    goto L1236;
L1236: /* JNC 1257 */
    OBS(0x1236);
    s->carry=false;
    goto L1257;
L1257: /* BC EX W */
    OBS(0x1257);
    AL(BC_EX, W);
    goto L1258;
L1258: /* RTN */
    OBS(0x1258);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn1227(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L1227;
L1227: /* BC EX W */
    OBS(0x1227);
    AL(BC_EX, W);
    goto L1228;
L1228: /* PT= 12 */
    OBS(0x1228);
    nut_set_pt(s,12);
    goto L1229;
L1229: /* LC 2 */
    OBS(0x1229);
    nut_lc(s,2);
    goto L122a;
L122a: /* LC 3 */
    OBS(0x122a);
    nut_lc(s,3);
    goto L122b;
L122b: /* LC 0 */
    OBS(0x122b);
    nut_lc(s,0);
    goto L122c;
L122c: /* LC 2 */
    OBS(0x122c);
    nut_lc(s,2);
    goto L122d;
L122d: /* LC 5 */
    OBS(0x122d);
    nut_lc(s,5);
    goto L122e;
L122e: /* LC 8 */
    OBS(0x122e);
    nut_lc(s,8);
    goto L122f;
L122f: /* LC 5 */
    OBS(0x122f);
    nut_lc(s,5);
    goto L1230;
L1230: /* LC 0 */
    OBS(0x1230);
    nut_lc(s,0);
    goto L1231;
L1231: /* LC 9 */
    OBS(0x1231);
    nut_lc(s,9);
    goto L1232;
L1232: /* LC 2 */
    OBS(0x1232);
    nut_lc(s,2);
    goto L1233;
L1233: /* LC 9 */
    OBS(0x1233);
    nut_lc(s,9);
    goto L1234;
L1234: /* LC 9 */
    OBS(0x1234);
    nut_lc(s,9);
    goto L1235;
L1235: /* LC 4 */
    OBS(0x1235);
    nut_lc(s,4);
    goto L1236;
L1236: /* JNC 1257 */
    OBS(0x1236);
    s->carry=false;
    goto L1257;
L1257: /* BC EX W */
    OBS(0x1257);
    AL(BC_EX, W);
    goto L1258;
L1258: /* RTN */
    OBS(0x1258);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn1228(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L1228;
L1228: /* PT= 12 */
    OBS(0x1228);
    nut_set_pt(s,12);
    goto L1229;
L1229: /* LC 2 */
    OBS(0x1229);
    nut_lc(s,2);
    goto L122a;
L122a: /* LC 3 */
    OBS(0x122a);
    nut_lc(s,3);
    goto L122b;
L122b: /* LC 0 */
    OBS(0x122b);
    nut_lc(s,0);
    goto L122c;
L122c: /* LC 2 */
    OBS(0x122c);
    nut_lc(s,2);
    goto L122d;
L122d: /* LC 5 */
    OBS(0x122d);
    nut_lc(s,5);
    goto L122e;
L122e: /* LC 8 */
    OBS(0x122e);
    nut_lc(s,8);
    goto L122f;
L122f: /* LC 5 */
    OBS(0x122f);
    nut_lc(s,5);
    goto L1230;
L1230: /* LC 0 */
    OBS(0x1230);
    nut_lc(s,0);
    goto L1231;
L1231: /* LC 9 */
    OBS(0x1231);
    nut_lc(s,9);
    goto L1232;
L1232: /* LC 2 */
    OBS(0x1232);
    nut_lc(s,2);
    goto L1233;
L1233: /* LC 9 */
    OBS(0x1233);
    nut_lc(s,9);
    goto L1234;
L1234: /* LC 9 */
    OBS(0x1234);
    nut_lc(s,9);
    goto L1235;
L1235: /* LC 4 */
    OBS(0x1235);
    nut_lc(s,4);
    goto L1236;
L1236: /* JNC 1257 */
    OBS(0x1236);
    s->carry=false;
    goto L1257;
L1257: /* BC EX W */
    OBS(0x1257);
    AL(BC_EX, W);
    goto L1258;
L1258: /* RTN */
    OBS(0x1258);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn1237(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L1237;
L1237: /* C=0 W */
    OBS(0x1237);
    AL(C_ZERO, W);
    goto L1238;
L1238: /* ? PT= 12 */
    OBS(0x1238);
    s->carry=nut_pt(s)==12;
    goto L1239;
L1239: /* JC 124B */
    OBS(0x1239);
    take=s->carry;
    s->carry=false;
    if(take) { goto L124b; }
    goto L123a;
L123a: /* C=C-1 M */
    OBS(0x123a);
    AL(C_DEC, M);
    goto L123b;
L123b: /* LC 4 */
    OBS(0x123b);
    nut_lc(s,4);
    goto L123c;
L123c: /* C=C+1 M */
    OBS(0x123c);
    AL(C_INC, M);
    goto L123d;
L123d: /* ? PT= 10 */
    OBS(0x123d);
    s->carry=nut_pt(s)==10;
    goto L123e;
L123e: /* JC 1259 */
    OBS(0x123e);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1259; }
    goto L123f;
L123f: /* ? PT= 9 */
    OBS(0x123f);
    s->carry=nut_pt(s)==9;
    goto L1240;
L1240: /* JC 1266 */
    OBS(0x1240);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1266; }
    goto L1241;
L1241: /* ? PT= 8 */
    OBS(0x1241);
    s->carry=nut_pt(s)==8;
    goto L1242;
L1242: /* JC 1271 */
    OBS(0x1242);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1271; }
    goto L1243;
L1243: /* ? PT= 7 */
    OBS(0x1243);
    s->carry=nut_pt(s)==7;
    goto L1244;
L1244: /* JC 127B */
    OBS(0x1244);
    take=s->carry;
    s->carry=false;
    if(take) { goto L127b; }
    goto L1245;
L1245: /* ? PT= 6 */
    OBS(0x1245);
    s->carry=nut_pt(s)==6;
    goto L1246;
L1246: /* JC 1282 */
    OBS(0x1246);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1282; }
    goto L1247;
L1247: /* PT= 0 */
    OBS(0x1247);
    nut_set_pt(s,0);
    goto L1248;
L1248: /* LC 3 */
    OBS(0x1248);
    nut_lc(s,3);
    goto L1249;
L1249: /* PT= 6 */
    OBS(0x1249);
    nut_set_pt(s,6);
    goto L124a;
L124a: /* JNC 1257 */
    OBS(0x124a);
    s->carry=false;
    goto L1257;
L124b: /* LC 6 */
    OBS(0x124b);
    nut_lc(s,6);
    goto L124c;
L124c: /* LC 9 */
    OBS(0x124c);
    nut_lc(s,9);
    goto L124d;
L124d: /* LC 3 */
    OBS(0x124d);
    nut_lc(s,3);
    goto L124e;
L124e: /* LC 1 */
    OBS(0x124e);
    nut_lc(s,1);
    goto L124f;
L124f: /* LC 4 */
    OBS(0x124f);
    nut_lc(s,4);
    goto L1250;
L1250: /* LC 7 */
    OBS(0x1250);
    nut_lc(s,7);
    goto L1251;
L1251: /* LC 1 */
    OBS(0x1251);
    nut_lc(s,1);
    goto L1252;
L1252: /* LC 8 */
    OBS(0x1252);
    nut_lc(s,8);
    goto L1253;
L1253: /* LC 0 */
    OBS(0x1253);
    nut_lc(s,0);
    goto L1254;
L1254: /* LC 5 */
    OBS(0x1254);
    nut_lc(s,5);
    goto L1255;
L1255: /* LC 6 */
    OBS(0x1255);
    nut_lc(s,6);
    goto L1256;
L1256: /* PT= 12 */
    OBS(0x1256);
    nut_set_pt(s,12);
    goto L1257;
L1257: /* BC EX W */
    OBS(0x1257);
    AL(BC_EX, W);
    goto L1258;
L1258: /* RTN */
    OBS(0x1258);
    s->carry=false; return HP_MD_OK;
L1259: /* LC 3 */
    OBS(0x1259);
    nut_lc(s,3);
    goto L125a;
L125a: /* LC 1 */
    OBS(0x125a);
    nut_lc(s,1);
    goto L125b;
L125b: /* LC 0 */
    OBS(0x125b);
    nut_lc(s,0);
    goto L125c;
L125c: /* LC 1 */
    OBS(0x125c);
    nut_lc(s,1);
    goto L125d;
L125d: /* LC 7 */
    OBS(0x125d);
    nut_lc(s,7);
    goto L125e;
L125e: /* LC 9 */
    OBS(0x125e);
    nut_lc(s,9);
    goto L125f;
L125f: /* LC 8 */
    OBS(0x125f);
    nut_lc(s,8);
    goto L1260;
L1260: /* LC 0 */
    OBS(0x1260);
    nut_lc(s,0);
    goto L1261;
L1261: /* LC 4 */
    OBS(0x1261);
    nut_lc(s,4);
    goto L1262;
L1262: /* LC 3 */
    OBS(0x1262);
    nut_lc(s,3);
    goto L1263;
L1263: /* LC 3 */
    OBS(0x1263);
    nut_lc(s,3);
    goto L1264;
L1264: /* PT= 11 */
    OBS(0x1264);
    nut_set_pt(s,11);
    goto L1265;
L1265: /* JNC 1257 */
    OBS(0x1265);
    s->carry=false;
    goto L1257;
L1266: /* PT= 8 */
    OBS(0x1266);
    nut_set_pt(s,8);
    goto L1267;
L1267: /* LC 3 */
    OBS(0x1267);
    nut_lc(s,3);
    goto L1268;
L1268: /* LC 3 */
    OBS(0x1268);
    nut_lc(s,3);
    goto L1269;
L1269: /* LC 0 */
    OBS(0x1269);
    nut_lc(s,0);
    goto L126a;
L126a: /* LC 8 */
    OBS(0x126a);
    nut_lc(s,8);
    goto L126b;
L126b: /* LC 5 */
    OBS(0x126b);
    nut_lc(s,5);
    goto L126c;
L126c: /* LC 3 */
    OBS(0x126c);
    nut_lc(s,3);
    goto L126d;
L126d: /* LDI 168 */
    OBS(0x126d);
    OBS(0x126e); s->c=(s->c & ~UINT64_C(0xfff)) | 0x168; s->carry=false;
    goto L126f;
L126f: /* PT= 10 */
    OBS(0x126f);
    nut_set_pt(s,10);
    goto L1270;
L1270: /* JNC 1257 */
    OBS(0x1270);
    s->carry=false;
    goto L1257;
L1271: /* PT= 6 */
    OBS(0x1271);
    nut_set_pt(s,6);
    goto L1272;
L1272: /* LC 3 */
    OBS(0x1272);
    nut_lc(s,3);
    goto L1273;
L1273: /* LC 3 */
    OBS(0x1273);
    nut_lc(s,3);
    goto L1274;
L1274: /* LC 3 */
    OBS(0x1274);
    nut_lc(s,3);
    goto L1275;
L1275: /* LC 0 */
    OBS(0x1275);
    nut_lc(s,0);
    goto L1276;
L1276: /* LC 8 */
    OBS(0x1276);
    nut_lc(s,8);
    goto L1277;
L1277: /* LC 3 */
    OBS(0x1277);
    nut_lc(s,3);
    goto L1278;
L1278: /* LC 5 */
    OBS(0x1278);
    nut_lc(s,5);
    goto L1279;
L1279: /* PT= 9 */
    OBS(0x1279);
    nut_set_pt(s,9);
    goto L127a;
L127a: /* JNC 1257 */
    OBS(0x127a);
    s->carry=false;
    goto L1257;
L127b: /* PT= 4 */
    OBS(0x127b);
    nut_set_pt(s,4);
    goto L127c;
L127c: /* LC 3 */
    OBS(0x127c);
    nut_lc(s,3);
    goto L127d;
L127d: /* LC 3 */
    OBS(0x127d);
    nut_lc(s,3);
    goto L127e;
L127e: /* LDI 331 */
    OBS(0x127e);
    OBS(0x127f); s->c=(s->c & ~UINT64_C(0xfff)) | 0x331; s->carry=false;
    goto L1280;
L1280: /* PT= 8 */
    OBS(0x1280);
    nut_set_pt(s,8);
    goto L1281;
L1281: /* JNC 1257 */
    OBS(0x1281);
    s->carry=false;
    goto L1257;
L1282: /* LDI 333 */
    OBS(0x1282);
    OBS(0x1283); s->c=(s->c & ~UINT64_C(0xfff)) | 0x333; s->carry=false;
    goto L1284;
L1284: /* PT= 7 */
    OBS(0x1284);
    nut_set_pt(s,7);
    goto L1285;
L1285: /* JNC 1257 */
    OBS(0x1285);
    s->carry=false;
    goto L1257;
}
static hp_md_status fn12bd(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L12bd;
L1294: /* ?NC GOTO 0FA8 */
    OBS(0x1294);
    OBS(0x1295);
    s->carry=false;
    return HP_MD_DOMAIN;
L12bd: /* B=0 W */
    OBS(0x12bd);
    AL(B_ZERO, W);
    goto L12be;
L12be: /* BC EX M */
    OBS(0x12be);
    AL(BC_EX, M);
    goto L12bf;
L12bf: /* AC EX W */
    OBS(0x12bf);
    AL(AC_EX, W);
    goto L12c0;
L12c0: /* S=0 6 */
    OBS(0x12c0);
    t->flags &= ~(1u<<6); s->carry=false;
    goto L12c1;
L12c1: /* S=0 8 */
    OBS(0x12c1);
    t->flags &= ~(1u<<8); s->carry=false;
    goto L12c2;
L12c2: /* B=0 S */
    OBS(0x12c2);
    AL(B_ZERO, S);
    goto L12c3;
L12c3: /* A=A+1 S */
    OBS(0x12c3);
    AL(A_INC, S);
    goto L12c4;
L12c4: /* JC 1294 */
    OBS(0x12c4);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1294; }
    goto L12c5;
L12c5: /* A=0 S */
    OBS(0x12c5);
    AL(A_ZERO, S);
    goto L12c6;
L12c6: /* ? B<>0 M */
    OBS(0x12c6);
    AL(B_NONZERO, M);
    goto L12c7;
L12c7: /* JNC 1294 */
    OBS(0x12c7);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1294; }
    goto L12c8;
L12c8: /* AC EX X */
    OBS(0x12c8);
    AL(AC_EX, X);
    goto L12c9;
L12c9: /* A=C X */
    OBS(0x12c9);
    AL(A_FROM_C, X);
    goto L12ca;
L12ca: /* ? C<>0 X */
    OBS(0x12ca);
    AL(C_NONZERO, X);
    goto L12cb;
L12cb: /* JNC 12DA */
    OBS(0x12cb);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L12da; }
    goto L12cc;
L12cc: /* A=A+C X */
    OBS(0x12cc);
    AL(A_ADD_C, X);
    goto L12cd;
L12cd: /* JNC 12D0 */
    OBS(0x12cd);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L12d0; }
    goto L12ce;
L12ce: /* C=-C-1 X */
    OBS(0x12ce);
    AL(C_NEG_MINUS_ONE, X);
    goto L12cf;
L12cf: /* S=1 8 */
    OBS(0x12cf);
    t->flags |= 1u<<8; s->carry=false;
    goto L12d0;
L12d0: /* A=0 W */
    OBS(0x12d0);
    AL(A_ZERO, W);
    goto L12d1;
L12d1: /* C=0 S */
    OBS(0x12d1);
    AL(C_ZERO, S);
    goto L12d2;
L12d2: /* C=0 M */
    OBS(0x12d2);
    AL(C_ZERO, M);
    goto L12d3;
L12d3: /* PT= 12 */
    OBS(0x12d3);
    nut_set_pt(s,12);
    goto L12d4;
L12d4: /* A=A-B WP */
    OBS(0x12d4);
    AL(A_SUB_B, WP);
    goto L12d5;
L12d5: /* C=C-1 P */
    OBS(0x12d5);
    AL(C_DEC, P);
    goto L12d6;
L12d6: /* C=C+1 P */
    OBS(0x12d6);
    AL(C_INC, P);
    goto L12d7;
L12d7: /* B=A W */
    OBS(0x12d7);
    AL(B_FROM_A, W);
    goto L12d8;
L12d8: /* M=C */
    OBS(0x12d8);
    s->m=s->c; s->carry=false;
    goto L12d9;
L12d9: /* JNC 130A */
    OBS(0x12d9);
    s->carry=false;
    goto L130a;
L12da: /* PT= 12 */
    OBS(0x12da);
    nut_set_pt(s,12);
    goto L12db;
L12db: /* C=B W */
    OBS(0x12db);
    AL(C_FROM_B, W);
    goto L12dc;
L12dc: /* C=C-1 P */
    OBS(0x12dc);
    AL(C_DEC, P);
    goto L12dd;
L12dd: /* AC EX W */
    OBS(0x12dd);
    AL(AC_EX, W);
    goto L12de;
L12de: /* ? A<>0 W */
    OBS(0x12de);
    AL(A_NONZERO, W);
    goto L12df;
L12df: /* ?NC GOTO 134C */
    OBS(0x12df);
    take=!s->carry;
    OBS(0x12e0);
    s->carry=false;
    if(take) { goto L134c; }
    goto L12e1;
L12e1: /* ? A<>0 P */
    OBS(0x12e1);
    AL(A_NONZERO, P);
    goto L12e2;
L12e2: /* JC 12E6 */
    OBS(0x12e2);
    take=s->carry;
    s->carry=false;
    if(take) { goto L12e6; }
    goto L12e3;
L12e3: /* C=C-1 X */
    OBS(0x12e3);
    AL(C_DEC, X);
    goto L12e4;
L12e4: /* A SL W */
    OBS(0x12e4);
    AL(A_SL, W);
    goto L12e5;
L12e5: /* JNC 12E1 */
    OBS(0x12e5);
    s->carry=false;
    goto L12e1;
L12e6: /* CM EX */
    OBS(0x12e6);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L12e7;
L12e7: /* ?NC GOSUB 0F70 */
    OBS(0x12e7);
    OBS(0x12e8);
    s->carry=false;
    rc=fn0f70(t); if(rc!=HP_MD_OK)return rc;
    goto L12e9;
L12e9: /* JNC 12FA */
    OBS(0x12e9);
    s->carry=false;
    goto L12fa;
L12fa: /* PT= 12 */
    OBS(0x12fa);
    nut_set_pt(s,12);
    goto L12fb;
L12fb: /* C=0 W */
    OBS(0x12fb);
    AL(C_ZERO, W);
    goto L12fc;
L12fc: /* AC EX X */
    OBS(0x12fc);
    AL(AC_EX, X);
    goto L12fd;
L12fd: /* A=C W */
    OBS(0x12fd);
    AL(A_FROM_C, W);
    goto L12fe;
L12fe: /* AB EX W */
    OBS(0x12fe);
    AL(AB_EX, W);
    goto L12ff;
L12ff: /* JNC 1306 */
    OBS(0x12ff);
    s->carry=false;
    goto L1306;
L1302: /* ? PT= 6 */
    OBS(0x1302);
    s->carry=nut_pt(s)==6;
    goto L1303;
L1303: /* JC 1341 */
    OBS(0x1303);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1341; }
    goto L1304;
L1304: /* DEC PT */
    OBS(0x1304);
    nut_dec_pt(s);
    goto L1305;
L1305: /* C=C+1 S */
    OBS(0x1305);
    AL(C_INC, S);
    goto L1306;
L1306: /* C=C+1 X */
    OBS(0x1306);
    AL(C_INC, X);
    goto L1307;
L1307: /* JNC 1302 */
    OBS(0x1307);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1302; }
    goto L1308;
L1308: /* JNC 12D7 */
    OBS(0x1308);
    s->carry=false;
    goto L12d7;
L1309: /* A SR W */
    OBS(0x1309);
    AL(A_SR, W);
    goto L130a;
L130a: /* C=C-1 S */
    OBS(0x130a);
    AL(C_DEC, S);
    goto L130b;
L130b: /* JNC 1309 */
    OBS(0x130b);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1309; }
    goto L130c;
L130c: /* C=M */
    OBS(0x130c);
    s->c=s->m; s->carry=false;
    goto L130d;
L130d: /* A=A+B W */
    OBS(0x130d);
    AL(A_ADD_B, W);
    goto L130e;
L130e: /* A=A-1 S */
    OBS(0x130e);
    AL(A_DEC, S);
    goto L130f;
L130f: /* JNC 12D6 */
    OBS(0x130f);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L12d6; }
    goto L1310;
L1310: /* C=C+1 S */
    OBS(0x1310);
    AL(C_INC, S);
    goto L1311;
L1311: /* AB EX W */
    OBS(0x1311);
    AL(AB_EX, W);
    goto L1312;
L1312: /* A SL W */
    OBS(0x1312);
    AL(A_SL, W);
    goto L1313;
L1313: /* DEC PT */
    OBS(0x1313);
    nut_dec_pt(s);
    goto L1314;
L1314: /* ? PT= 5 */
    OBS(0x1314);
    s->carry=nut_pt(s)==5;
    goto L1315;
L1315: /* JNC 1308 */
    OBS(0x1315);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1308; }
    goto L1316;
L1316: /* AC EX W */
    OBS(0x1316);
    AL(AC_EX, W);
    goto L1317;
L1317: /* B=A W */
    OBS(0x1317);
    AL(B_FROM_A, W);
    goto L1318;
L1318: /* A SL WP */
    OBS(0x1318);
    AL(A_SL, WP);
    goto L1319;
L1319: /* A SL WP */
    OBS(0x1319);
    AL(A_SL, WP);
    goto L131a;
L131a: /* A SL WP */
    OBS(0x131a);
    AL(A_SL, WP);
    goto L131b;
L131b: /* AC EX W */
    OBS(0x131b);
    AL(AC_EX, W);
    goto L131c;
L131c: /* PT= 0 */
    OBS(0x131c);
    nut_set_pt(s,0);
    goto L131d;
L131d: /* LC 7 */
    OBS(0x131d);
    nut_lc(s,7);
    goto L131e;
L131e: /* C=-C X */
    OBS(0x131e);
    AL(C_NEG, X);
    goto L131f;
L131f: /* ? B<>0 X */
    OBS(0x131f);
    AL(B_NONZERO, X);
    goto L1320;
L1320: /* JNC 135B */
    OBS(0x1320);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L135b; }
    goto L1321;
L1321: /* PT= 6 */
    OBS(0x1321);
    nut_set_pt(s,6);
    goto L1322;
L1322: /* A SR W */
    OBS(0x1322);
    AL(A_SR, W);
    goto L1323;
L1323: /* BC EX W */
    OBS(0x1323);
    AL(BC_EX, W);
    goto L1324;
L1324: /* ?NC GOSUB 1237 */
    OBS(0x1324);
    OBS(0x1325);
    s->carry=false;
    rc=fn1237(t); if(rc!=HP_MD_OK)return rc;
    goto L1326;
L1326: /* ?NC GOSUB 1362 */
    OBS(0x1326);
    OBS(0x1327);
    s->carry=false;
    rc=fn1362(t); if(rc!=HP_MD_OK)return rc;
    goto L1328;
L1328: /* ? C<>0 M */
    OBS(0x1328);
    AL(C_NONZERO, M);
    goto L1329;
L1329: /* JNC 1345 */
    OBS(0x1329);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1345; }
    goto L132a;
L132a: /* ? PT= 13 */
    OBS(0x132a);
    s->carry=nut_pt(s)==13;
    goto L132b;
L132b: /* JNC 1322 */
    OBS(0x132b);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1322; }
    goto L132c;
L132c: /* B=0 W */
    OBS(0x132c);
    AL(B_ZERO, W);
    goto L132d;
L132d: /* PT= 0 */
    OBS(0x132d);
    nut_set_pt(s,0);
    goto L132e;
L132e: /* B=A P */
    OBS(0x132e);
    AL(B_FROM_A, P);
    goto L132f;
L132f: /* A=A+B W */
    OBS(0x132f);
    AL(A_ADD_B, W);
    goto L1330;
L1330: /* A SR W */
    OBS(0x1330);
    AL(A_SR, W);
    goto L1331;
L1331: /* ?NC GOSUB 1227 */
    OBS(0x1331);
    OBS(0x1332);
    s->carry=false;
    rc=fn1227(t); if(rc!=HP_MD_OK)return rc;
    goto L1333;
L1333: /* ? S=1 8 */
    OBS(0x1333);
    s->carry=(t->flags & (1u<<8))!=0;
    goto L1334;
L1334: /* JC 133A */
    OBS(0x1334);
    take=s->carry;
    s->carry=false;
    if(take) { goto L133a; }
    goto L1335;
L1335: /* AB EX W */
    OBS(0x1335);
    AL(AB_EX, W);
    goto L1336;
L1336: /* A=A-B W */
    OBS(0x1336);
    AL(A_SUB_B, W);
    goto L1337;
L1337: /* AB EX W */
    OBS(0x1337);
    AL(AB_EX, W);
    goto L1338;
L1338: /* A=A+B W */
    OBS(0x1338);
    AL(A_ADD_B, W);
    goto L1339;
L1339: /* AB EX W */
    OBS(0x1339);
    AL(AB_EX, W);
    goto L133a;
L133a: /* PT= 3 */
    OBS(0x133a);
    nut_set_pt(s,3);
    goto L133b;
L133b: /* ?NC GOSUB 1362 */
    OBS(0x133b);
    OBS(0x133c);
    s->carry=false;
    rc=fn1362(t); if(rc!=HP_MD_OK)return rc;
    goto L133d;
L133d: /* ? C<>0 M */
    OBS(0x133d);
    AL(C_NONZERO, M);
    goto L133e;
L133e: /* JNC 1345 */
    OBS(0x133e);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1345; }
    goto L133f;
L133f: /* A SR W */
    OBS(0x133f);
    AL(A_SR, W);
    goto L1340;
L1340: /* JNC 133B */
    OBS(0x1340);
    s->carry=false;
    goto L133b;
L1341: /* BC EX W */
    OBS(0x1341);
    AL(BC_EX, W);
    goto L1342;
L1342: /* JNC 135C */
    OBS(0x1342);
    s->carry=false;
    goto L135c;
L1343: /* A SR W */
    OBS(0x1343);
    AL(A_SR, W);
    goto L1344;
L1344: /* JNC 1348 */
    OBS(0x1344);
    s->carry=false;
    goto L1348;
L1345: /* ? A<>0 S */
    OBS(0x1345);
    AL(A_NONZERO, S);
    goto L1346;
L1346: /* JC 1343 */
    OBS(0x1346);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1343; }
    goto L1347;
L1347: /* C=C-1 X */
    OBS(0x1347);
    AL(C_DEC, X);
    goto L1348;
L1348: /* C=0 S */
    OBS(0x1348);
    AL(C_ZERO, S);
    goto L1349;
L1349: /* ? S=1 8 */
    OBS(0x1349);
    s->carry=(t->flags & (1u<<8))!=0;
    goto L134a;
L134a: /* ?C GOSUB 06FD */
    OBS(0x134a);
    take=s->carry;
    OBS(0x134b);
    s->carry=false;
    if(take) { rc=fn06fd(t); if(rc!=HP_MD_OK)return rc; }
    goto L134c;
L134c: /* ?NC GOSUB 0EFF */
    OBS(0x134c);
    OBS(0x134d);
    s->carry=false;
    rc=fn0eff(t); if(rc!=HP_MD_OK)return rc;
    goto L134e;
L134e: /* ? S=1 6 */
    OBS(0x134e);
    s->carry=(t->flags & (1u<<6))!=0;
    goto L134f;
L134f: /* ? NC RTN */
    OBS(0x134f);
    take=!s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L1350;
L1350: /* ?NC GOSUB 1037 */
    OBS(0x1350);
    OBS(0x1351);
    s->carry=false;
    return HP_MD_INVALID; /* unsupported mode */
L135b: /* A SR W */
    OBS(0x135b);
    AL(A_SR, W);
    goto L135c;
L135c: /* ?NC GOSUB 1212 */
    OBS(0x135c);
    OBS(0x135d);
    s->carry=false;
    rc=fn1212(t); if(rc!=HP_MD_OK)return rc;
    goto L135e;
L135e: /* AB EX W */
    OBS(0x135e);
    AL(AB_EX, W);
    goto L135f;
L135f: /* PT= 6 */
    OBS(0x135f);
    nut_set_pt(s,6);
    goto L1360;
L1360: /* JNC 1324 */
    OBS(0x1360);
    s->carry=false;
    goto L1324;
}
