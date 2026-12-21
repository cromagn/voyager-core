/* Generated static C from the audited real numeric ROM regions. */
static hp_md_status fn05df(trans_ctx *t);
static hp_md_status fn05fe(trans_ctx *t);
static hp_md_status fn061f(trans_ctx *t);
static hp_md_status fn0f43(trans_ctx *t);
static hp_md_status fn0f61(trans_ctx *t);
static hp_md_status fn101e(trans_ctx *t);
static hp_md_status fn109e(trans_ctx *t);
static hp_md_status fn1159(trans_ctx *t);
static hp_md_status fn201c(trans_ctx *t);
static hp_md_status fn21ff(trans_ctx *t);
static hp_md_status fn23e0(trans_ctx *t);
static hp_md_status fn2804(trans_ctx *t);
static hp_md_status fn2818(trans_ctx *t);
static hp_md_status fn05df(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L05df;
L05df: /* BC EX W */
    OBS(0x05df);
    AL(BC_EX, W);
    goto L05e0;
L05e0: /* C=0 W */
    OBS(0x05e0);
    AL(C_ZERO, W);
    goto L05e1;
L05e1: /* C=C-1 W */
    OBS(0x05e1);
    AL(C_DEC, W);
    goto L05e2;
L05e2: /* C=0 S */
    OBS(0x05e2);
    AL(C_ZERO, S);
    goto L05e3;
L05e3: /* ? PT= 12 */
    OBS(0x05e3);
    s->carry=nut_pt(s)==12;
    goto L05e4;
L05e4: /* JC 05F1 */
    OBS(0x05e4);
    take=s->carry;
    s->carry=false;
    if(take) { goto L05f1; }
    goto L05e5;
L05e5: /* ? PT= 11 */
    OBS(0x05e5);
    s->carry=nut_pt(s)==11;
    goto L05e6;
L05e6: /* JC 0602 */
    OBS(0x05e6);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0602; }
    goto L05e7;
L05e7: /* ? PT= 10 */
    OBS(0x05e7);
    s->carry=nut_pt(s)==10;
    goto L05e8;
L05e8: /* JC 060B */
    OBS(0x05e8);
    take=s->carry;
    s->carry=false;
    if(take) { goto L060b; }
    goto L05e9;
L05e9: /* ? PT= 9 */
    OBS(0x05e9);
    s->carry=nut_pt(s)==9;
    goto L05ea;
L05ea: /* JC 0612 */
    OBS(0x05ea);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0612; }
    goto L05eb;
L05eb: /* ? PT= 8 */
    OBS(0x05eb);
    s->carry=nut_pt(s)==8;
    goto L05ec;
L05ec: /* JC 0617 */
    OBS(0x05ec);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0617; }
    goto L05ed;
L05ed: /* PT= 0 */
    OBS(0x05ed);
    nut_set_pt(s,0);
    goto L05ee;
L05ee: /* LC 7 */
    OBS(0x05ee);
    nut_lc(s,7);
    goto L05ef;
L05ef: /* PT= 7 */
    OBS(0x05ef);
    nut_set_pt(s,7);
    goto L05f0;
L05f0: /* RTN */
    OBS(0x05f0);
    s->carry=false; return HP_MD_OK;
L05f1: /* PT= 10 */
    OBS(0x05f1);
    nut_set_pt(s,10);
    goto L05f2;
L05f2: /* LC 6 */
    OBS(0x05f2);
    nut_lc(s,6);
    goto L05f3;
L05f3: /* LC 6 */
    OBS(0x05f3);
    nut_lc(s,6);
    goto L05f4;
L05f4: /* LC 8 */
    OBS(0x05f4);
    nut_lc(s,8);
    goto L05f5;
L05f5: /* LC 6 */
    OBS(0x05f5);
    nut_lc(s,6);
    goto L05f6;
L05f6: /* LC 5 */
    OBS(0x05f6);
    nut_lc(s,5);
    goto L05f7;
L05f7: /* LC 2 */
    OBS(0x05f7);
    nut_lc(s,2);
    goto L05f8;
L05f8: /* LC 4 */
    OBS(0x05f8);
    nut_lc(s,4);
    goto L05f9;
L05f9: /* LC 9 */
    OBS(0x05f9);
    nut_lc(s,9);
    goto L05fa;
L05fa: /* LDI 116 */
    OBS(0x05fa);
    OBS(0x05fb); s->c=(s->c & ~UINT64_C(0xfff)) | 0x116; s->carry=false;
    goto L05fc;
L05fc: /* PT= 12 */
    OBS(0x05fc);
    nut_set_pt(s,12);
    goto L05fd;
L05fd: /* RTN */
    OBS(0x05fd);
    s->carry=false; return HP_MD_OK;
L0602: /* PT= 8 */
    OBS(0x0602);
    nut_set_pt(s,8);
    goto L0603;
L0603: /* ?NC GOSUB 05FE */
    OBS(0x0603);
    OBS(0x0604);
    s->carry=false;
    rc=fn05fe(t); if(rc!=HP_MD_OK)return rc;
    goto L0605;
L0605: /* PT= 0 */
    OBS(0x0605);
    nut_set_pt(s,0);
    goto L0606;
L0606: /* LC 5 */
    OBS(0x0606);
    nut_lc(s,5);
    goto L0607;
L0607: /* PT= 4 */
    OBS(0x0607);
    nut_set_pt(s,4);
    goto L0608;
L0608: /* LC 8 */
    OBS(0x0608);
    nut_lc(s,8);
    goto L0609;
L0609: /* PT= 11 */
    OBS(0x0609);
    nut_set_pt(s,11);
    goto L060a;
L060a: /* RTN */
    OBS(0x060a);
    s->carry=false; return HP_MD_OK;
L060b: /* PT= 6 */
    OBS(0x060b);
    nut_set_pt(s,6);
    goto L060c;
L060c: /* ?NC GOSUB 05FE */
    OBS(0x060c);
    OBS(0x060d);
    s->carry=false;
    rc=fn05fe(t); if(rc!=HP_MD_OK)return rc;
    goto L060e;
L060e: /* PT= 0 */
    OBS(0x060e);
    nut_set_pt(s,0);
    goto L060f;
L060f: /* LC 9 */
    OBS(0x060f);
    nut_lc(s,9);
    goto L0610;
L0610: /* PT= 10 */
    OBS(0x0610);
    nut_set_pt(s,10);
    goto L0611;
L0611: /* RTN */
    OBS(0x0611);
    s->carry=false; return HP_MD_OK;
L0612: /* PT= 4 */
    OBS(0x0612);
    nut_set_pt(s,4);
    goto L0613;
L0613: /* ?NC GOSUB 05FE */
    OBS(0x0613);
    OBS(0x0614);
    s->carry=false;
    rc=fn05fe(t); if(rc!=HP_MD_OK)return rc;
    goto L0615;
L0615: /* PT= 9 */
    OBS(0x0615);
    nut_set_pt(s,9);
    goto L0616;
L0616: /* RTN */
    OBS(0x0616);
    s->carry=false; return HP_MD_OK;
L0617: /* PT= 2 */
    OBS(0x0617);
    nut_set_pt(s,2);
    goto L0618;
L0618: /* ?NC GOSUB 05FE */
    OBS(0x0618);
    OBS(0x0619);
    s->carry=false;
    rc=fn05fe(t); if(rc!=HP_MD_OK)return rc;
    goto L061a;
L061a: /* PT= 8 */
    OBS(0x061a);
    nut_set_pt(s,8);
    goto L061b;
L061b: /* RTN */
    OBS(0x061b);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn05fe(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L05fe;
L05ee: /* LC 7 */
    OBS(0x05ee);
    nut_lc(s,7);
    goto L05ef;
L05ef: /* PT= 7 */
    OBS(0x05ef);
    nut_set_pt(s,7);
    goto L05f0;
L05f0: /* RTN */
    OBS(0x05f0);
    s->carry=false; return HP_MD_OK;
L05fe: /* LC 6 */
    OBS(0x05fe);
    nut_lc(s,6);
    goto L05ff;
L05ff: /* ? PT= 0 */
    OBS(0x05ff);
    s->carry=nut_pt(s)==0;
    goto L0600;
L0600: /* JNC 05FE */
    OBS(0x0600);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L05fe; }
    goto L0601;
L0601: /* JNC 05EE */
    OBS(0x0601);
    s->carry=false;
    goto L05ee;
}
static hp_md_status fn061f(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L061f;
L061f: /* A=0 W */
    OBS(0x061f);
    AL(A_ZERO, W);
    goto L0620;
L0620: /* AC EX M */
    OBS(0x0620);
    AL(AC_EX, M);
    goto L0621;
L0621: /* ? C<>0 S */
    OBS(0x0621);
    AL(C_NONZERO, S);
    goto L0622;
L0622: /* JNC 062A */
    OBS(0x0622);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L062a; }
    goto L0623;
L0623: /* S=1 7 */
    OBS(0x0623);
    t->flags |= 1u<<7; s->carry=false;
    goto L0624;
L0624: /* ? S=1 12 */
    OBS(0x0624);
    s->carry=(t->flags & (1u<<12))!=0;
    goto L0625;
L0625: /* JNC 0628 */
    OBS(0x0625);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0628; }
    goto L0626;
L0626: /* ? S=1 10 */
    OBS(0x0626);
    s->carry=(t->flags & (1u<<10))!=0;
    goto L0627;
L0627: /* JNC 0629 */
    OBS(0x0627);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0629; }
    goto L0628;
L0628: /* S=1 6 */
    OBS(0x0628);
    t->flags |= 1u<<6; s->carry=false;
    goto L0629;
L0629: /* C=0 S */
    OBS(0x0629);
    AL(C_ZERO, S);
    goto L062a;
L062a: /* BC EX W */
    OBS(0x062a);
    AL(BC_EX, W);
    goto L062b;
L062b: /* C=B W */
    OBS(0x062b);
    AL(C_FROM_B, W);
    goto L062c;
L062c: /* C=0 M */
    OBS(0x062c);
    AL(C_ZERO, M);
    goto L062d;
L062d: /* C=C+C XS */
    OBS(0x062d);
    AL(C_DOUBLE, XS);
    goto L062e;
L062e: /* JNC 0630 */
    OBS(0x062e);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0630; }
    goto L062f;
L062f: /* C=C-1 M */
    OBS(0x062f);
    AL(C_DEC, M);
    goto L0630;
L0630: /* BC EX M */
    OBS(0x0630);
    AL(BC_EX, M);
    goto L0631;
L0631: /* ? S=1 4 */
    OBS(0x0631);
    s->carry=(t->flags & (1u<<4))!=0;
    goto L0632;
L0632: /* JC 0670 */
    OBS(0x0632);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0670; }
    goto L0633;
L0633: /* ? S=1 5 */
    OBS(0x0633);
    s->carry=(t->flags & (1u<<5))!=0;
    goto L0634;
L0634: /* JNC 0639 */
    OBS(0x0634);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0639; }
    goto L0635;
L0635: /* AC EX W */
    OBS(0x0635);
    AL(AC_EX, W);
    goto L0636;
L0636: /* A=C W */
    OBS(0x0636);
    AL(A_FROM_C, W);
    goto L0637;
L0637: /* C SR W */
    OBS(0x0637);
    AL(C_SR, W);
    goto L0638;
L0638: /* A=A-C W */
    OBS(0x0638);
    AL(A_SUB_C, W);
    goto L0639;
L0639: /* C=0 W */
    OBS(0x0639);
    AL(C_ZERO, W);
    goto L063a;
L063a: /* PT= 12 */
    OBS(0x063a);
    nut_set_pt(s,12);
    goto L063b;
L063b: /* LC 4 */
    OBS(0x063b);
    nut_lc(s,4);
    goto L063c;
L063c: /* LC 5 */
    OBS(0x063c);
    nut_lc(s,5);
    goto L063d;
L063d: /* BC EX W */
    OBS(0x063d);
    AL(BC_EX, W);
    goto L063e;
L063e: /* C=C-1 WP */
    OBS(0x063e);
    AL(C_DEC, WP);
    goto L063f;
L063f: /* ? C<>0 M */
    OBS(0x063f);
    AL(C_NONZERO, M);
    goto L0640;
L0640: /* JC 0645 */
    OBS(0x0640);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0645; }
    goto L0641;
L0641: /* C=C-1 WP */
    OBS(0x0641);
    AL(C_DEC, WP);
    goto L0642;
L0642: /* JNC 0645 */
    OBS(0x0642);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0645; }
    goto L0643;
L0643: /* C=C+1 WP */
    OBS(0x0643);
    AL(C_INC, WP);
    goto L0644;
L0644: /* A SR W */
    OBS(0x0644);
    AL(A_SR, W);
    goto L0645;
L0645: /* BC EX W */
    OBS(0x0645);
    AL(BC_EX, W);
    goto L0646;
L0646: /* M=C */
    OBS(0x0646);
    s->m=s->c; s->carry=false;
    goto L0647;
L0647: /* C=C+C W */
    OBS(0x0647);
    AL(C_DOUBLE, W);
    goto L0648;
L0648: /* C=C+C W */
    OBS(0x0648);
    AL(C_DOUBLE, W);
    goto L0649;
L0649: /* C=C+C W */
    OBS(0x0649);
    AL(C_DOUBLE, W);
    goto L064a;
L064a: /* C SR W */
    OBS(0x064a);
    AL(C_SR, W);
    goto L064b;
L064b: /* BC EX W */
    OBS(0x064b);
    AL(BC_EX, W);
    goto L064c;
L064c: /* ? C<>0 M */
    OBS(0x064c);
    AL(C_NONZERO, M);
    goto L064d;
L064d: /* JC 0660 */
    OBS(0x064d);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0660; }
    goto L064e;
L064e: /* A=A-B W */
    OBS(0x064e);
    AL(A_SUB_B, W);
    goto L064f;
L064f: /* JNC 064E */
    OBS(0x064f);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L064e; }
    goto L0650;
L0650: /* A=A+B W */
    OBS(0x0650);
    AL(A_ADD_B, W);
    goto L0651;
L0651: /* A SL W */
    OBS(0x0651);
    AL(A_SL, W);
    goto L0652;
L0652: /* C=C-1 X */
    OBS(0x0652);
    AL(C_DEC, X);
    goto L0653;
L0653: /* JNC 064E */
    OBS(0x0653);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L064e; }
    goto L0654;
L0654: /* C=0 W */
    OBS(0x0654);
    AL(C_ZERO, W);
    goto L0655;
L0655: /* BC EX W */
    OBS(0x0655);
    AL(BC_EX, W);
    goto L0656;
L0656: /* C=M */
    OBS(0x0656);
    s->c=s->m; s->carry=false;
    goto L0657;
L0657: /* C=C+C W */
    OBS(0x0657);
    AL(C_DOUBLE, W);
    goto L0658;
L0658: /* ? S=1 4 */
    OBS(0x0658);
    s->carry=(t->flags & (1u<<4))!=0;
    goto L0659;
L0659: /* JNC 065C */
    OBS(0x0659);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L065c; }
    goto L065a;
L065a: /* A SR W */
    OBS(0x065a);
    AL(A_SR, W);
    goto L065b;
L065b: /* C SR W */
    OBS(0x065b);
    AL(C_SR, W);
    goto L065c;
L065c: /* BC EX W */
    OBS(0x065c);
    AL(BC_EX, W);
    goto L065d;
L065d: /* A=A-B W */
    OBS(0x065d);
    AL(A_SUB_B, W);
    goto L065e;
L065e: /* JNC 0669 */
    OBS(0x065e);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0669; }
    goto L065f;
L065f: /* A=A+B W */
    OBS(0x065f);
    AL(A_ADD_B, W);
    goto L0660;
L0660: /* BC EX W */
    OBS(0x0660);
    AL(BC_EX, W);
    goto L0661;
L0661: /* C=M */
    OBS(0x0661);
    s->c=s->m; s->carry=false;
    goto L0662;
L0662: /* BC EX W */
    OBS(0x0662);
    AL(BC_EX, W);
    goto L0663;
L0663: /* ? S=1 4 */
    OBS(0x0663);
    s->carry=(t->flags & (1u<<4))!=0;
    goto L0664;
L0664: /* JNC 0685 */
    OBS(0x0664);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L0685; }
    goto L0665;
L0665: /* ? C<>0 X */
    OBS(0x0665);
    AL(C_NONZERO, X);
    goto L0666;
L0666: /* JC 0684 */
    OBS(0x0666);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0684; }
    goto L0667;
L0667: /* A SL W */
    OBS(0x0667);
    AL(A_SL, W);
    goto L0668;
L0668: /* JNC 0685 */
    OBS(0x0668);
    s->carry=false;
    goto L0685;
L0669: /* ? S=1 10 */
    OBS(0x0669);
    s->carry=(t->flags & (1u<<10))!=0;
    goto L066a;
L066a: /* JC 0675 */
    OBS(0x066a);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0675; }
    goto L066b;
L066b: /* S=1 10 */
    OBS(0x066b);
    t->flags |= 1u<<10; s->carry=false;
    goto L066c;
L066c: /* ? S=1 6 */
    OBS(0x066c);
    s->carry=(t->flags & (1u<<6))!=0;
    goto L066d;
L066d: /* JC 0673 */
    OBS(0x066d);
    take=s->carry;
    s->carry=false;
    if(take) { goto L0673; }
    goto L066e;
L066e: /* S=1 6 */
    OBS(0x066e);
    t->flags |= 1u<<6; s->carry=false;
    goto L066f;
L066f: /* JNC 065D */
    OBS(0x066f);
    s->carry=false;
    goto L065d;
L0670: /* ?NC GOSUB 2818 */
    OBS(0x0670);
    OBS(0x0671);
    s->carry=false;
    rc=fn2818(t); if(rc!=HP_MD_OK)return rc;
    goto L0672;
L0672: /* JNC 0646 */
    OBS(0x0672);
    s->carry=false;
    goto L0646;
L0673: /* S=0 6 */
    OBS(0x0673);
    t->flags &= ~(1u<<6); s->carry=false;
    goto L0674;
L0674: /* JNC 065D */
    OBS(0x0674);
    s->carry=false;
    goto L065d;
L0675: /* S=0 10 */
    OBS(0x0675);
    t->flags &= ~(1u<<10); s->carry=false;
    goto L0676;
L0676: /* ? S=1 12 */
    OBS(0x0676);
    s->carry=(t->flags & (1u<<12))!=0;
    goto L0677;
L0677: /* JNC 066C */
    OBS(0x0677);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L066c; }
    goto L0678;
L0678: /* ? S=1 7 */
    OBS(0x0678);
    s->carry=(t->flags & (1u<<7))!=0;
    goto L0679;
L0679: /* JNC 067C */
    OBS(0x0679);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L067c; }
    goto L067a;
L067a: /* S=0 7 */
    OBS(0x067a);
    t->flags &= ~(1u<<7); s->carry=false;
    goto L067b;
L067b: /* JNC 065D */
    OBS(0x067b);
    s->carry=false;
    goto L065d;
L067c: /* S=1 7 */
    OBS(0x067c);
    t->flags |= 1u<<7; s->carry=false;
    goto L067d;
L067d: /* JNC 065D */
    OBS(0x067d);
    s->carry=false;
    goto L065d;
L067e: /* AB EX W */
    OBS(0x067e);
    AL(AB_EX, W);
    goto L067f;
L067f: /* A=A-B W */
    OBS(0x067f);
    AL(A_SUB_B, W);
    goto L0680;
L0680: /* NOP */
    OBS(0x0680);
    s->carry=false;
    goto L0681;
L0681: /* ?NC GOSUB 23E0 */
    OBS(0x0681);
    OBS(0x0682);
    s->carry=false;
    rc=fn23e0(t); if(rc!=HP_MD_OK)return rc;
    goto L0683;
L0683: /* JNC 068A */
    OBS(0x0683);
    s->carry=false;
    goto L068a;
L0684: /* C=C+1 X */
    OBS(0x0684);
    AL(C_INC, X);
    goto L0685;
L0685: /* ? C<>0 XS */
    OBS(0x0685);
    AL(C_NONZERO, XS);
    goto L0686;
L0686: /* JC 068A */
    OBS(0x0686);
    take=s->carry;
    s->carry=false;
    if(take) { goto L068a; }
    goto L0687;
L0687: /* A=A-B W */
    OBS(0x0687);
    AL(A_SUB_B, W);
    goto L0688;
L0688: /* JNC 067E */
    OBS(0x0688);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L067e; }
    goto L0689;
L0689: /* A=A+B W */
    OBS(0x0689);
    AL(A_ADD_B, W);
    goto L068a;
L068a: /* C=C-1 X */
    OBS(0x068a);
    AL(C_DEC, X);
    goto L068b;
L068b: /* NOP */
    OBS(0x068b);
    s->carry=false;
    goto L068c;
L068c: /* ?NC GOSUB 0EFF */
    OBS(0x068c);
    OBS(0x068d);
    s->carry=false;
    rc=(hp_rom_normalize_mantissa(t->s,0,0), HP_MD_OK); if(rc!=HP_MD_OK)return rc;
    goto L068e;
L068e: /* ? S=1 4 */
    OBS(0x068e);
    s->carry=(t->flags & (1u<<4))!=0;
    goto L068f;
L068f: /* JC 069A */
    OBS(0x068f);
    take=s->carry;
    s->carry=false;
    if(take) { goto L069a; }
    goto L0690;
L0690: /* C=M */
    OBS(0x0690);
    s->c=s->m; s->carry=false;
    goto L0691;
L0691: /* C=C+C W */
    OBS(0x0691);
    AL(C_DOUBLE, W);
    goto L0692;
L0692: /* C=C-1 X */
    OBS(0x0692);
    AL(C_DEC, X);
    goto L0693;
L0693: /* NOP */
    OBS(0x0693);
    s->carry=false;
    goto L0694;
L0694: /* ?NC GOSUB 0F61 */
    OBS(0x0694);
    OBS(0x0695);
    s->carry=false;
    rc=fn0f61(t); if(rc!=HP_MD_OK)return rc;
    goto L0696;
L0696: /* ?NC GOSUB 2804 */
    OBS(0x0696);
    OBS(0x0697);
    s->carry=false;
    rc=fn2804(t); if(rc!=HP_MD_OK)return rc;
    goto L0698;
L0698: /* ?NC GOSUB 0EE5 */
    OBS(0x0698);
    OBS(0x0699);
    s->carry=false;
    rc=hp_rom_mul_extended(t->s,0,0); if(rc!=HP_MD_OK)return rc;
    goto L069a;
L069a: /* CM EX */
    OBS(0x069a);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L069b;
L069b: /* AC EX W */
    OBS(0x069b);
    AL(AC_EX, W);
    goto L069c;
L069c: /* A=C W */
    OBS(0x069c);
    AL(A_FROM_C, W);
    goto L069d;
L069d: /* C=C+1 X */
    OBS(0x069d);
    AL(C_INC, X);
    goto L069e;
L069e: /* JNC 06A5 */
    OBS(0x069e);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06a5; }
    goto L069f;
L069f: /* AB EX W */
    OBS(0x069f);
    AL(AB_EX, W);
    goto L06a0;
L06a0: /* A SL W */
    OBS(0x06a0);
    AL(A_SL, W);
    goto L06a1;
L06a1: /* JNC 06A8 */
    OBS(0x06a1);
    s->carry=false;
    goto L06a8;
L06a2: /* DEC PT */
    OBS(0x06a2);
    nut_dec_pt(s);
    goto L06a3;
L06a3: /* ? PT= 6 */
    OBS(0x06a3);
    s->carry=nut_pt(s)==6;
    goto L06a4;
L06a4: /* JC 06D9 */
    OBS(0x06a4);
    take=s->carry;
    s->carry=false;
    if(take) { goto L06d9; }
    goto L06a5;
L06a5: /* C=C+1 X */
    OBS(0x06a5);
    AL(C_INC, X);
    goto L06a6;
L06a6: /* JNC 06A2 */
    OBS(0x06a6);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06a2; }
    goto L06a7;
L06a7: /* AB EX W */
    OBS(0x06a7);
    AL(AB_EX, W);
    goto L06a8;
L06a8: /* C=0 W */
    OBS(0x06a8);
    AL(C_ZERO, W);
    goto L06a9;
L06a9: /* ?NC GOSUB 05DF */
    OBS(0x06a9);
    OBS(0x06aa);
    s->carry=false;
    rc=fn05df(t); if(rc!=HP_MD_OK)return rc;
    goto L06ab;
L06ab: /* BC EX W */
    OBS(0x06ab);
    AL(BC_EX, W);
    goto L06ac;
L06ac: /* JNC 06AE */
    OBS(0x06ac);
    s->carry=false;
    goto L06ae;
L06ad: /* C=C+1 S */
    OBS(0x06ad);
    AL(C_INC, S);
    goto L06ae;
L06ae: /* A=A-B W */
    OBS(0x06ae);
    AL(A_SUB_B, W);
    goto L06af;
L06af: /* JNC 06AD */
    OBS(0x06af);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06ad; }
    goto L06b0;
L06b0: /* A=A+B W */
    OBS(0x06b0);
    AL(A_ADD_B, W);
    goto L06b1;
L06b1: /* DEC PT */
    OBS(0x06b1);
    nut_dec_pt(s);
    goto L06b2;
L06b2: /* C SR W */
    OBS(0x06b2);
    AL(C_SR, W);
    goto L06b3;
L06b3: /* A SL W */
    OBS(0x06b3);
    AL(A_SL, W);
    goto L06b4;
L06b4: /* ? PT= 6 */
    OBS(0x06b4);
    s->carry=nut_pt(s)==6;
    goto L06b5;
L06b5: /* JNC 06A9 */
    OBS(0x06b5);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06a9; }
    goto L06b6;
L06b6: /* CM EX */
    OBS(0x06b6);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L06b7;
L06b7: /* A SR W */
    OBS(0x06b7);
    AL(A_SR, W);
    goto L06b8;
L06b8: /* A SR W */
    OBS(0x06b8);
    AL(A_SR, W);
    goto L06b9;
L06b9: /* C=0 W */
    OBS(0x06b9);
    AL(C_ZERO, W);
    goto L06ba;
L06ba: /* PT= 12 */
    OBS(0x06ba);
    nut_set_pt(s,12);
    goto L06bb;
L06bb: /* LC 1 */
    OBS(0x06bb);
    nut_lc(s,1);
    goto L06bc;
L06bc: /* CM EX */
    OBS(0x06bc);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L06bd;
L06bd: /* PT= 0 */
    OBS(0x06bd);
    nut_set_pt(s,0);
    goto L06be;
L06be: /* LC 6 */
    OBS(0x06be);
    nut_lc(s,6);
    goto L06bf;
L06bf: /* LC 6 */
    OBS(0x06bf);
    nut_lc(s,6);
    goto L06c0;
L06c0: /* JNC 06CB */
    OBS(0x06c0);
    s->carry=false;
    goto L06cb;
L06c1: /* A SR WP */
    OBS(0x06c1);
    AL(A_SR, WP);
    goto L06c2;
L06c2: /* A SR WP */
    OBS(0x06c2);
    AL(A_SR, WP);
    goto L06c3;
L06c3: /* A=A-1 S */
    OBS(0x06c3);
    AL(A_DEC, S);
    goto L06c4;
L06c4: /* JNC 06C1 */
    OBS(0x06c4);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06c1; }
    goto L06c5;
L06c5: /* A=0 S */
    OBS(0x06c5);
    AL(A_ZERO, S);
    goto L06c6;
L06c6: /* CM EX */
    OBS(0x06c6);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L06c7;
L06c7: /* AC EX W */
    OBS(0x06c7);
    AL(AC_EX, W);
    goto L06c8;
L06c8: /* C=A-C W */
    OBS(0x06c8);
    AL(C_FROM_A_SUB_C, W);
    goto L06c9;
L06c9: /* A=A+B W */
    OBS(0x06c9);
    AL(A_ADD_B, W);
    goto L06ca;
L06ca: /* CM EX */
    OBS(0x06ca);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L06cb;
L06cb: /* B=A W */
    OBS(0x06cb);
    AL(B_FROM_A, W);
    goto L06cc;
L06cc: /* A=C S */
    OBS(0x06cc);
    AL(A_FROM_C, S);
    goto L06cd;
L06cd: /* C=C-1 P */
    OBS(0x06cd);
    AL(C_DEC, P);
    goto L06ce;
L06ce: /* JNC 06C3 */
    OBS(0x06ce);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06c3; }
    goto L06cf;
L06cf: /* AC EX W */
    OBS(0x06cf);
    AL(AC_EX, W);
    goto L06d0;
L06d0: /* A SL M */
    OBS(0x06d0);
    AL(A_SL, M);
    goto L06d1;
L06d1: /* AC EX W */
    OBS(0x06d1);
    AL(AC_EX, W);
    goto L06d2;
L06d2: /* ? C<>0 M */
    OBS(0x06d2);
    AL(C_NONZERO, M);
    goto L06d3;
L06d3: /* JNC 06E1 */
    OBS(0x06d3);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06e1; }
    goto L06d4;
L06d4: /* C=C-1 S */
    OBS(0x06d4);
    AL(C_DEC, S);
    goto L06d5;
L06d5: /* C=C-1 X */
    OBS(0x06d5);
    AL(C_DEC, X);
    goto L06d6;
L06d6: /* A=0 S */
    OBS(0x06d6);
    AL(A_ZERO, S);
    goto L06d7;
L06d7: /* A SR W */
    OBS(0x06d7);
    AL(A_SR, W);
    goto L06d8;
L06d8: /* JNC 06CB */
    OBS(0x06d8);
    s->carry=false;
    goto L06cb;
L06d9: /* C=M */
    OBS(0x06d9);
    s->c=s->m; s->carry=false;
    goto L06da;
L06da: /* ? S=1 13 */
    OBS(0x06da);
    s->carry=(t->flags & (1u<<13))!=0;
    goto L06db;
L06db: /* JC 06F1 */
    OBS(0x06db);
    take=s->carry;
    s->carry=false;
    if(take) { goto L06f1; }
    goto L06dc;
L06dc: /* ? S=1 10 */
    OBS(0x06dc);
    s->carry=(t->flags & (1u<<10))!=0;
    goto L06dd;
L06dd: /* JNC 06F1 */
    OBS(0x06dd);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06f1; }
    goto L06de;
L06de: /* ?NC GOSUB 0F43 */
    OBS(0x06de);
    OBS(0x06df);
    s->carry=false;
    rc=fn0f43(t); if(rc!=HP_MD_OK)return rc;
    goto L06e0;
L06e0: /* JNC 06F1 */
    OBS(0x06e0);
    s->carry=false;
    goto L06f1;
L06e1: /* C=0 S */
    OBS(0x06e1);
    AL(C_ZERO, S);
    goto L06e2;
L06e2: /* CM EX */
    OBS(0x06e2);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L06e3;
L06e3: /* AC EX W */
    OBS(0x06e3);
    AL(AC_EX, W);
    goto L06e4;
L06e4: /* C=M */
    OBS(0x06e4);
    s->c=s->m; s->carry=false;
    goto L06e5;
L06e5: /* A=A-1 W */
    OBS(0x06e5);
    AL(A_DEC, W);
    goto L06e6;
L06e6: /* ? S=1 13 */
    OBS(0x06e6);
    s->carry=(t->flags & (1u<<13))!=0;
    goto L06e7;
L06e7: /* JC 06EA */
    OBS(0x06e7);
    take=s->carry;
    s->carry=false;
    if(take) { goto L06ea; }
    goto L06e8;
L06e8: /* ? S=1 10 */
    OBS(0x06e8);
    s->carry=(t->flags & (1u<<10))!=0;
    goto L06e9;
L06e9: /* JC 06EC */
    OBS(0x06e9);
    take=s->carry;
    s->carry=false;
    if(take) { goto L06ec; }
    goto L06ea;
L06ea: /* C=-C X */
    OBS(0x06ea);
    AL(C_NEG, X);
    goto L06eb;
L06eb: /* AB EX W */
    OBS(0x06eb);
    AL(AB_EX, W);
    goto L06ec;
L06ec: /* ? B<>0 M */
    OBS(0x06ec);
    AL(B_NONZERO, M);
    goto L06ed;
L06ed: /* JNC 071B */
    OBS(0x06ed);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L071b; }
    goto L06ee;
L06ee: /* CM EX */
    OBS(0x06ee);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L06ef;
L06ef: /* ?NC GOSUB 0F70 */
    OBS(0x06ef);
    OBS(0x06f0);
    s->carry=false;
    rc=hp_rom_div_digits(t->s,0,0); if(rc!=HP_MD_OK)return rc;
    goto L06f1;
L06f1: /* ? S=1 12 */
    OBS(0x06f1);
    s->carry=(t->flags & (1u<<12))!=0;
    goto L06f2;
L06f2: /* JNC 06FB */
    OBS(0x06f2);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L06fb; }
    goto L06f3;
L06f3: /* ?NC GOSUB 101E */
    OBS(0x06f3);
    OBS(0x06f4);
    s->carry=false;
    rc=fn101e(t); if(rc!=HP_MD_OK)return rc;
    goto L06f5;
L06f5: /* ?NC GOSUB 21FF */
    OBS(0x06f5);
    OBS(0x06f6);
    s->carry=false;
    rc=fn21ff(t); if(rc!=HP_MD_OK)return rc;
    goto L06f7;
L06f7: /* ? S=1 13 */
    OBS(0x06f7);
    s->carry=(t->flags & (1u<<13))!=0;
    goto L06f8;
L06f8: /* JC 06FF */
    OBS(0x06f8);
    take=s->carry;
    s->carry=false;
    if(take) { return HP_MD_INVALID; /* outside real numeric region */ }
    goto L06f9;
L06f9: /* ?NC GOSUB 0F43 */
    OBS(0x06f9);
    OBS(0x06fa);
    s->carry=false;
    rc=fn0f43(t); if(rc!=HP_MD_OK)return rc;
    goto L06fb;
L06fb: /* ? S=1 6 */
    OBS(0x06fb);
    s->carry=(t->flags & (1u<<6))!=0;
    goto L06fc;
L06fc: /* ? NC RTN */
    OBS(0x06fc);
    take=!s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L06fd;
L06fd: /* C=-C-1 S */
    OBS(0x06fd);
    AL(C_NEG_MINUS_ONE, S);
    goto L06fe;
L06fe: /* RTN */
    OBS(0x06fe);
    s->carry=false; return HP_MD_OK;
L071b: /* C=0 W */
    OBS(0x071b);
    AL(C_ZERO, W);
    goto L071c;
L071c: /* PT= 12 */
    OBS(0x071c);
    nut_set_pt(s,12);
    goto L071d;
L071d: /* C=C-1 M */
    OBS(0x071d);
    AL(C_DEC, M);
    goto L071e;
L071e: /* C=C+1 XS */
    OBS(0x071e);
    AL(C_INC, XS);
    goto L071f;
L071f: /* A=C W */
    OBS(0x071f);
    AL(A_FROM_C, W);
    goto L0720;
L0720: /* B=A W */
    OBS(0x0720);
    AL(B_FROM_A, W);
    goto L0721;
L0721: /* ? S=1 12 */
    OBS(0x0721);
    s->carry=(t->flags & (1u<<12))!=0;
    goto L0722;
L0722: /* ? NC RTN */
    OBS(0x0722);
    take=!s->carry;
    s->carry=false;
    if(take) { return HP_MD_OK; }
    goto L0723;
L0723: /* JNC 06F1 */
    OBS(0x0723);
    s->carry=false;
    goto L06f1;
}
static hp_md_status fn0f43(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L0f43;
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
    return trig_div_prepared(t->s);
}
static hp_md_status fn0f61(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L0f61;
L0f61: /* M=C */
    OBS(0x0f61);
    s->m=s->c; s->carry=false;
    goto L0f62;
L0f62: /* C=0 X */
    OBS(0x0f62);
    AL(C_ZERO, X);
    return trig_div_prepared(t->s);
}
static hp_md_status fn101e(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L101e;
L101e: /* C=0 W */
    OBS(0x101e);
    AL(C_ZERO, W);
    goto L101f;
L101f: /* SEL RAM */
    OBS(0x101f);
    s->carry=false;
    goto L1020;
L1020: /* C=REG 5 */
    OBS(0x1020);
    s->c=t->scratch[1]; s->carry=false;
    goto L1021;
L1021: /* REG=C 6 */
    OBS(0x1021);
    t->scratch[2]=s->c; s->carry=false;
    goto L1022;
L1022: /* C=REG 4 */
    OBS(0x1022);
    s->c=t->scratch[0]; s->carry=false;
    goto L1023;
L1023: /* REG=C 5 */
    OBS(0x1023);
    t->scratch[1]=s->c; s->carry=false;
    goto L1024;
L1024: /* C=B W */
    OBS(0x1024);
    AL(C_FROM_B, W);
    goto L1025;
L1025: /* AC EX S */
    OBS(0x1025);
    AL(AC_EX, S);
    goto L1026;
L1026: /* A=C S */
    OBS(0x1026);
    AL(A_FROM_C, S);
    goto L1027;
L1027: /* REG=C 4 */
    OBS(0x1027);
    t->scratch[0]=s->c; s->carry=false;
    goto L1028;
L1028: /* C=REG 7 */
    OBS(0x1028);
    s->c=t->scratch[3]; s->carry=false;
    goto L1029;
L1029: /* AC EX M */
    OBS(0x1029);
    AL(AC_EX, M);
    goto L102a;
L102a: /* PT= 11 */
    OBS(0x102a);
    nut_set_pt(s,11);
    goto L102b;
L102b: /* A SL WP */
    OBS(0x102b);
    AL(A_SL, WP);
    goto L102c;
L102c: /* A SL WP */
    OBS(0x102c);
    AL(A_SL, WP);
    goto L102d;
L102d: /* A SL WP */
    OBS(0x102d);
    AL(A_SL, WP);
    goto L102e;
L102e: /* AC EX M */
    OBS(0x102e);
    AL(AC_EX, M);
    goto L102f;
L102f: /* REG=C 7 */
    OBS(0x102f);
    t->scratch[3]=s->c; s->carry=false;
    goto L1030;
L1030: /* AC EX WP */
    OBS(0x1030);
    AL(AC_EX, WP);
    goto L1031;
L1031: /* A SR WP */
    OBS(0x1031);
    AL(A_SR, WP);
    goto L1032;
L1032: /* A SR WP */
    OBS(0x1032);
    AL(A_SR, WP);
    goto L1033;
L1033: /* A SR WP */
    OBS(0x1033);
    AL(A_SR, WP);
    goto L1034;
L1034: /* JNC 1051 */
    OBS(0x1034);
    s->carry=false;
    goto L1051;
L1051: /* PT= 12 */
    OBS(0x1051);
    nut_set_pt(s,12);
    goto L1052;
L1052: /* RTN */
    OBS(0x1052);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn109e(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L109e;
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
    return hp_rom_add_prepared(t->s,0,0);
}
static hp_md_status fn1159(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L1159;
L1159: /* ? C<>0 M */
    OBS(0x1159);
    AL(C_NONZERO, M);
    goto L115a;
L115a: /* JC 115C */
    OBS(0x115a);
    take=s->carry;
    s->carry=false;
    if(take) { goto L115c; }
    goto L115b;
L115b: /* C=0 W */
    OBS(0x115b);
    AL(C_ZERO, W);
    goto L115c;
L115c: /* SET DEC */
    OBS(0x115c);
    nut_set_decimal(s,true);
    goto L115d;
L115d: /* PT= 12 */
    OBS(0x115d);
    nut_set_pt(s,12);
    goto L115e;
L115e: /* ? C<>0 XS */
    OBS(0x115e);
    AL(C_NONZERO, XS);
    goto L115f;
L115f: /* JNC 1164 */
    OBS(0x115f);
    take=!s->carry;
    s->carry=false;
    if(take) { goto L1164; }
    goto L1160;
L1160: /* C=-C X */
    OBS(0x1160);
    AL(C_NEG, X);
    goto L1161;
L1161: /* ? C<>0 XS */
    OBS(0x1161);
    AL(C_NONZERO, XS);
    goto L1162;
L1162: /* JC 1165 */
    OBS(0x1162);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1165; }
    goto L1163;
L1163: /* C=-C X */
    OBS(0x1163);
    AL(C_NEG, X);
    goto L1164;
L1164: /* RTN */
    OBS(0x1164);
    s->carry=false; return HP_MD_OK;
L1165: /* C=C+C XS */
    OBS(0x1165);
    AL(C_DOUBLE, XS);
    goto L1166;
L1166: /* JC 1169 */
    OBS(0x1166);
    take=s->carry;
    s->carry=false;
    if(take) { goto L1169; }
    goto L1167;
L1167: /* C=0 W */
    OBS(0x1167);
    AL(C_ZERO, W);
    goto L1168;
L1168: /* JNC 116E */
    OBS(0x1168);
    s->carry=false;
    goto L116e;
L1169: /* C=0 WP */
    OBS(0x1169);
    AL(C_ZERO, WP);
    goto L116a;
L116a: /* C=C-1 WP */
    OBS(0x116a);
    AL(C_DEC, WP);
    goto L116b;
L116b: /* C=0 XS */
    OBS(0x116b);
    AL(C_ZERO, XS);
    goto L116c;
L116c: /* S=1 0 */
    OBS(0x116c);
    t->flags |= 1u<<0; s->carry=false;
    goto L116d;
L116d: /* DEC PT */
    OBS(0x116d);
    nut_dec_pt(s);
    goto L116e;
L116e: /* DEC PT */
    OBS(0x116e);
    nut_dec_pt(s);
    goto L116f;
L116f: /* RTN */
    OBS(0x116f);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn201c(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L201c;
L201c: /* AC EX W */
    OBS(0x201c);
    AL(AC_EX, W);
    goto L201d;
L201d: /* A=C W */
    OBS(0x201d);
    AL(A_FROM_C, W);
    goto L201e;
L201e: /* M=C */
    OBS(0x201e);
    s->m=s->c; s->carry=false;
    goto L201f;
L201f: /* C=B W */
    OBS(0x201f);
    AL(C_FROM_B, W);
    goto L2020;
L2020: /* JNC 204D */
    OBS(0x2020);
    s->carry=false;
    goto L204d;
L204d: /* ?NC GOTO 0EE5 */
    OBS(0x204d);
    OBS(0x204e);
    s->carry=false;
    return hp_rom_mul_extended(t->s,0,0);
}
static hp_md_status fn21ff(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L21ff;
L21ff: /* AC EX X */
    OBS(0x21ff);
    AL(AC_EX, X);
    goto L2200;
L2200: /* A=C X */
    OBS(0x2200);
    AL(A_FROM_C, X);
    goto L2201;
L2201: /* C=B M */
    OBS(0x2201);
    AL(C_FROM_B, M);
    goto L2202;
L2202: /* ?NC GOSUB 1159 */
    OBS(0x2202);
    OBS(0x2203);
    s->carry=false;
    rc=fn1159(t); if(rc!=HP_MD_OK)return rc;
    goto L2204;
L2204: /* S=0 0 */
    OBS(0x2204);
    t->flags &= ~(1u<<0); s->carry=false;
    goto L2205;
L2205: /* ? PT= 12 */
    OBS(0x2205);
    s->carry=nut_pt(s)==12;
    goto L2206;
L2206: /* JC 220A */
    OBS(0x2206);
    take=s->carry;
    s->carry=false;
    if(take) { goto L220a; }
    goto L2207;
L2207: /* ? PT= 10 */
    OBS(0x2207);
    s->carry=nut_pt(s)==10;
    goto L2208;
L2208: /* JC 2210 */
    OBS(0x2208);
    take=s->carry;
    s->carry=false;
    if(take) { goto L2210; }
    goto L2209;
L2209: /* B=0 W */
    OBS(0x2209);
    AL(B_ZERO, W);
    goto L220a;
L220a: /* ?NC GOSUB 201C */
    OBS(0x220a);
    OBS(0x220b);
    s->carry=false;
    rc=fn201c(t); if(rc!=HP_MD_OK)return rc;
    goto L220c;
L220c: /* ?NC GOSUB 109E */
    OBS(0x220c);
    OBS(0x220d);
    s->carry=false;
    rc=fn109e(t); if(rc!=HP_MD_OK)return rc;
    goto L220e;
L220e: /* ?NC GOTO 0FA6 */
    OBS(0x220e);
    OBS(0x220f);
    s->carry=false;
    return trig_sqrt_prepared(t->s);
L2210: /* A=0 S */
    OBS(0x2210);
    AL(A_ZERO, S);
    goto L2211;
L2211: /* RTN */
    OBS(0x2211);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn23e0(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L23e0;
L23e0: /* ? S=1 10 */
    OBS(0x23e0);
    s->carry=(t->flags & (1u<<10))!=0;
    goto L23e1;
L23e1: /* JC 23E4 */
    OBS(0x23e1);
    take=s->carry;
    s->carry=false;
    if(take) { goto L23e4; }
    goto L23e2;
L23e2: /* S=1 10 */
    OBS(0x23e2);
    t->flags |= 1u<<10; s->carry=false;
    goto L23e3;
L23e3: /* RTN */
    OBS(0x23e3);
    s->carry=false; return HP_MD_OK;
L23e4: /* S=0 10 */
    OBS(0x23e4);
    t->flags &= ~(1u<<10); s->carry=false;
    goto L23e5;
L23e5: /* RTN */
    OBS(0x23e5);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn2804(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L2804;
L2804: /* C=0 W */
    OBS(0x2804);
    AL(C_ZERO, W);
    goto L2805;
L2805: /* CM EX */
    OBS(0x2805);
    nut_exchange(s,&s->c,&s->m,NUT_W); s->carry=false;
    goto L2806;
L2806: /* ?NC GOSUB 2818 */
    OBS(0x2806);
    OBS(0x2807);
    s->carry=false;
    rc=fn2818(t); if(rc!=HP_MD_OK)return rc;
    goto L2808;
L2808: /* C=C+C W */
    OBS(0x2808);
    AL(C_DOUBLE, W);
    goto L2809;
L2809: /* C SR W */
    OBS(0x2809);
    AL(C_SR, W);
    goto L280a;
L280a: /* RTN */
    OBS(0x280a);
    s->carry=false; return HP_MD_OK;
}
static hp_md_status fn2818(trans_ctx *t) {
    nut_state *s=t->s; bool take; hp_md_status rc; (void)take; (void)rc;
    goto L2818;
L2818: /* PT= 12 */
    OBS(0x2818);
    nut_set_pt(s,12);
    goto L2819;
L2819: /* C=0 W */
    OBS(0x2819);
    AL(C_ZERO, W);
    goto L281a;
L281a: /* LC 7 */
    OBS(0x281a);
    nut_lc(s,7);
    goto L281b;
L281b: /* LC 8 */
    OBS(0x281b);
    nut_lc(s,8);
    goto L281c;
L281c: /* LC 5 */
    OBS(0x281c);
    nut_lc(s,5);
    goto L281d;
L281d: /* LC 3 */
    OBS(0x281d);
    nut_lc(s,3);
    goto L281e;
L281e: /* LC 9 */
    OBS(0x281e);
    nut_lc(s,9);
    goto L281f;
L281f: /* LC 8 */
    OBS(0x281f);
    nut_lc(s,8);
    goto L2820;
L2820: /* LC 1 */
    OBS(0x2820);
    nut_lc(s,1);
    goto L2821;
L2821: /* LC 6 */
    OBS(0x2821);
    nut_lc(s,6);
    goto L2822;
L2822: /* LC 3 */
    OBS(0x2822);
    nut_lc(s,3);
    goto L2823;
L2823: /* LC 3 */
    OBS(0x2823);
    nut_lc(s,3);
    goto L2824;
L2824: /* LC 9 */
    OBS(0x2824);
    nut_lc(s,9);
    goto L2825;
L2825: /* LC 7 */
    OBS(0x2825);
    nut_lc(s,7);
    goto L2826;
L2826: /* LC 5 */
    OBS(0x2826);
    nut_lc(s,5);
    goto L2827;
L2827: /* PT= 12 */
    OBS(0x2827);
    nut_set_pt(s,12);
    goto L2828;
L2828: /* RTN */
    OBS(0x2828);
    s->carry=false; return HP_MD_OK;
}
