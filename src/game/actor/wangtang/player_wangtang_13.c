/* character 2 (Wang Tang) (0c071e60-0c072818) */

struct o710A_uchar {
    char p[0x710A];
    unsigned char v;
};
struct o710B_uchar {
    char p[0x710B];
    unsigned char v;
};
struct o710C_uchar {
    char p[0x710C];
    unsigned char v;
};
struct o719E_short {
    char p[0x719E];
    short v;
};
int pl_play_side_se_at_frame(int, int, int);
int pl_play_common_motion_sounds(int, int, int, int);
int pl_play_voice_at_frame(int, int, int);
int pl_play_common_motion_voices(int);

int pl_wangtang_cue_at_frame(int a4, int a5, int a6, int a7);

int pl_wangtang_cue_at_frame(int a4, int a5, int a6, int a7)
{

    register int R0;
    register int R2;
    register int R3;
    register int R4;
    register int R5;
    register int R6;
    register int R7;
    register int T_;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R0 = (0x719E);
    if (((unsigned short)((((struct o719E_short *)(R4))->v)) != (signed char)R5))
        goto L_C071ECE;
    R0 = ((signed char)R6);
    if (((signed char)R6 == 0))
        goto L_C071E8A;
    if ((R0 == 1))
        goto L_C071E90;
    if ((R0 == 2))
        goto L_C071E96;
    if ((R0 == 3))
        goto L_C071EA0;
    if ((R0 == 4))
        goto L_C071EB0;
    if ((R0 == 5))
        goto L_C071EBE;
L_C071ECE:;
    return R0;
L_C071EBE:;
    R0 = (0x71F1);
    if (((*(signed char *)(((*(int *)((R4 + 0x1C))) + 0x71F1))) != 0))
        goto L_C071ECE;
    (((struct o710A_uchar *)((*(int *)((R4 + 0x1C)))))->v) = R7;
    R0 = (0x710A);
    goto L_C071ECE;
L_C071EB0:;
    R0 = (0x71F1);
    if (((*(signed char *)((R4 + 0x71F1))) != 0))
        goto L_C071ECE;
    (((struct o710A_uchar *)(R4))->v) = R7;
    R0 = (0x710A);
    goto L_C071ECE;
L_C071EA0:;
    (((struct o710B_uchar *)((*(int *)((R4 + 0x1C)))))->v) = R7;
    (((struct o710C_uchar *)((*(int *)((R4 + 0x1C)))))->v) = R7;
    R0 = (0x710C);
    goto L_C071ECE;
L_C071E96:;
    (((struct o710B_uchar *)(R4))->v) = R7;
    R0 = (0x710C);
L_C071E9C:;
    *(unsigned char *)((R4 + R0)) = R7;
    goto L_C071ECE;
L_C071E90:;
    R0 = (0x710C);
    goto L_C071E9C;
L_C071E8A:;
    R0 = (0x710B);
    goto L_C071E9C;
}

int pl_wangtang_motion_sfx(int a4, int a5, int a6, int a7)
{

    register int R1;
    register int R2;
    register int R3;
    register int R12;
    register int R13;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    v0_4 = a4;
    v0_0 = a5;
    v0_1 = a6;
    v0_2 = a7;
    v0_3 = R13;
    v0_6 = R12;
    v0_5 = *(signed char *)((v0_4 + 0x72B0));
    v0_3 = (v0_5);
    v0_4 = (v0_4);
    if ((v0_5 != 1))
        goto L_C071EF2;
L_C07280C:;
    return v0_3;
L_C071EF2:;
    pl_play_common_motion_sounds(v0_4, v0_0, v0_1, v0_2);
    pl_play_common_motion_voices(v0_4);
    v0_5 = *(signed char *)((v0_4 + 0x71A4));
    v0_6 = *(signed char *)((v0_4 + 0x71A5));
    v0_3 = (((v0_5 << 8) + (unsigned char)v0_6));
    R12 = (((v0_5 << 8) + (unsigned char)v0_6));
    R13 = (0xC0A37DA);
    if ((((v0_5 << 8) + (unsigned char)v0_6) != 21))
        goto L_C071F1A;
    v0_0 = (0x0);
    v0_1 = (0xE);
L_C072272:;
    pl_play_side_se_at_frame(v0_4, v0_0, v0_1);
L_C072276:;
    v0_3 = (R12);
    R13 = (0xC0A395C);
    if ((R12 != 21))
        goto L_C072284;
    v0_0 = (0x0);
    v0_1 = (0x10);
L_C072674:;
    pl_play_voice_at_frame(v0_4, v0_0, v0_1);
L_C072678:;
    v0_5 = *(signed char *)(((0x71A5 + v0_4) + 0x0));
    v0_6 = *(signed char *)((v0_4 + 0x71A4));
    v0_3 = (((v0_6 << 8) + (unsigned char)v0_5));
    if ((((v0_6 << 8) + (unsigned char)v0_5) == 0x10A))
        goto L_C0726D0;
    if ((v0_3 == 0x10C))
        goto L_C0726EC;
    if ((v0_3 == 0x110))
        goto L_C072704;
    if ((v0_3 == 0x111))
        goto L_C072720;
    if ((v0_3 == 0x112))
        goto L_C07273C;
    if ((v0_3 == 0x114))
        goto L_C072784;
    if ((v0_3 == 0x115))
        goto L_C07279C;
    if ((v0_3 == 0x14A))
        goto L_C0727AE;
    if ((v0_3 != 0x308))
        goto L_C0726C2;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x6, 0x2, 0x2);
L_C072800:;
    return pl_wangtang_cue_at_frame(v0_4, v0_0, v0_1, v0_2);
L_C0726C2:;
    if ((v0_3 != 0x400))
        goto L_C0726CC;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x1F, 0x2, 0x2);
    goto L_C072800;
L_C0726CC:;
    goto L_C07280C;
L_C0727AE:;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x7, 0x2, 0x2);
    goto L_C072800;
L_C07279C:;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x2);
L_C0727A6:;
    goto L_C072800;
L_C072784:;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x6, 0x2, 0x2);
    goto L_C0727A6;
L_C07273C:;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x7, 0x1, 0x2);
    pl_wangtang_cue_at_frame(v0_4, 0x9, 0x0, 0x2);
L_C07275A:;
    return pl_wangtang_cue_at_frame(v0_4, 0x19, 0x2, 0x0);
L_C072720:;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x4, 0x2, 0x2);
    goto L_C072800;
L_C072704:;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x6, 0x2, 0x2);
    goto L_C072800;
L_C0726EC:;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x6, 0x2, 0x2);
    goto L_C07275A;
L_C0726D0:;
    pl_wangtang_cue_at_frame(v0_4, 0x0, 0x2, 0x0);
    pl_wangtang_cue_at_frame(v0_4, 0x3, 0x1, 0x2);
    goto L_C072800;
L_C072284:;
    if ((v0_3 != 22))
        goto L_C07228C;
    v0_0 = (0x0);
    v0_1 = (0x10);
    goto L_C072674;
L_C07228C:;
    if ((v0_3 != 23))
        goto L_C072294;
    v0_0 = (0x0);
    v0_1 = (0x10);
    goto L_C072674;
L_C072294:;
    if ((v0_3 != 41))
        goto L_C07229C;
    v0_0 = (0x0);
    v0_1 = (0x10);
    goto L_C072674;
L_C07229C:;
    if ((v0_3 != 55))
        goto L_C0722A4;
    v0_0 = (0x0);
    v0_1 = (0x3);
    goto L_C072674;
L_C0722A4:;
    if ((v0_3 != 56))
        goto L_C0722AC;
    v0_0 = (0x0);
    v0_1 = (0x3);
    goto L_C072674;
L_C0722AC:;
    if ((v0_3 != 0x101))
        goto L_C0722B6;
    v0_0 = (0xA);
    v0_1 = (0x5);
    goto L_C072674;
L_C0722B6:;
    if ((v0_3 != 0x102))
        goto L_C0722C0;
    pl_play_voice_at_frame(v0_4, 0xA, 0x3);
    v0_0 = (0x14);
    v0_1 = (0x5);
    goto L_C072674;
L_C0722C0:;
    if ((v0_3 != 0x10A))
        goto L_C0722CA;
    v0_0 = (0x1);
    v0_1 = (0x3);
    goto L_C072674;
L_C0722CA:;
    if ((v0_3 != 0x10C))
        goto L_C0722D4;
    v0_0 = (0x1);
    v0_1 = (0x5);
    goto L_C072674;
L_C0722D4:;
    if ((v0_3 != 0x10E))
        goto L_C0722DE;
    v0_0 = (0xA);
    v0_1 = (0x6);
    goto L_C072674;
L_C0722DE:;
    if ((v0_3 != 0x110))
        goto L_C0722E8;
    v0_0 = (0xA);
    v0_1 = (0x3);
    goto L_C072674;
L_C0722E8:;
    if ((v0_3 != 0x111))
        goto L_C0722F2;
    v0_0 = (0xA);
    v0_1 = (0x4);
    goto L_C072674;
L_C0722F2:;
    if ((v0_3 != 0x112))
        goto L_C0722FC;
    v0_0 = (0xA);
    v0_1 = (0x5);
    goto L_C072674;
L_C0722FC:;
    if ((v0_3 != 0x113))
        goto L_C072306;
    v0_0 = (0xA);
    v0_1 = (0x6);
    goto L_C072674;
L_C072306:;
    if ((v0_3 != 0x114))
        goto L_C072310;
    v0_0 = (0xA);
    v0_1 = (0x5);
    goto L_C072674;
L_C072310:;
    if ((v0_3 != 0x115))
        goto L_C07231A;
    v0_0 = (0xA);
    v0_1 = (0x6);
    goto L_C072674;
L_C07231A:;
    if ((v0_3 != 0x118))
        goto L_C072324;
    v0_0 = (0xA);
    v0_1 = (0x3);
    goto L_C072674;
L_C072324:;
    if ((v0_3 != 0x119))
        goto L_C07232E;
    v0_0 = (0xA);
    v0_1 = (0x4);
    goto L_C072674;
L_C07232E:;
    if ((v0_3 != 0x11A))
        goto L_C072338;
    v0_0 = (0xA);
    v0_1 = (0x5);
    goto L_C072674;
L_C072338:;
    if ((v0_3 != 0x11B))
        goto L_C072342;
    v0_0 = (0xA);
    v0_1 = (0x6);
    goto L_C072674;
L_C072342:;
    if ((v0_3 != 0x11C))
        goto L_C07234C;
    pl_play_voice_at_frame(v0_4, 0xA, 0x3);
    v0_0 = (0x14);
    v0_1 = (0x4);
    goto L_C072674;
L_C07234C:;
    if ((v0_3 != 0x11E))
        goto L_C072356;
    v0_0 = (0xA);
    v0_1 = (0x5);
    goto L_C072674;
L_C072356:;
    v0_5 = (((v0_3 == 0x136)));
    if ((!v0_5))
        goto L_C07238E;
    v0_0 = (0x6);
    v0_1 = (0x3);
    goto L_C072674;
L_C07238E:;
    if ((v0_3 != 0x137))
        goto L_C072398;
    v0_0 = (0x5);
    v0_1 = (0x4);
    goto L_C072674;
L_C072398:;
    if ((v0_3 != 0x139))
        goto L_C0723A2;
    pl_play_voice_at_frame(v0_4, 0x1, 0x4);
    v0_0 = (0x1);
    v0_1 = (0x5);
    goto L_C072674;
L_C0723A2:;
    if ((v0_3 != 0x14A))
        goto L_C0723AC;
    v0_0 = (0x1);
    v0_1 = (0x5);
    goto L_C072674;
L_C0723AC:;
    if ((v0_3 != 0x160))
        goto L_C0723B6;
L_C0724E6:;
    pl_play_voice_at_frame(v0_4, 0x0, 0x18);
    v0_0 = (0xE);
    v0_1 = (0x32);
    goto L_C072674;
L_C0723B6:;
    if ((v0_3 != 0x161))
        goto L_C0723C0;
L_C0724F4:;
    v0_0 = (0xC);
    v0_1 = (0x32);
    goto L_C072674;
L_C0723C0:;
    if ((v0_3 != 0x162))
        goto L_C0723CA;
    v0_0 = (0x1D);
    v0_1 = (0x32);
    goto L_C072674;
L_C0723CA:;
    if ((v0_3 != 0x163))
        goto L_C0723D4;
    pl_play_voice_at_frame(v0_4, 0x13, 0x19);
    v0_0 = (0x13);
    v0_1 = (0x36);
    goto L_C072674;
L_C0723D4:;
    if ((v0_3 != 0x165))
        goto L_C0723DE;
    v0_0 = (0x0);
    v0_1 = (0x1C);
    goto L_C072674;
L_C0723DE:;
    if ((v0_3 != 0x167))
        goto L_C0723E8;
    goto L_C0724E6;
L_C0723E8:;
    if ((v0_3 != 0x168))
        goto L_C0723F2;
    goto L_C0724F4;
L_C0723F2:;
    if ((v0_3 != 0x169))
        goto L_C0723FC;
    v0_0 = (0x1D);
    v0_1 = (0x32);
    goto L_C072674;
L_C0723FC:;
    if ((v0_3 != 0x16A))
        goto L_C072406;
    v0_0 = (0x0);
    v0_1 = (0x1B);
    goto L_C072674;
L_C072406:;
    if ((v0_3 != 0x170))
        goto L_C072410;
    v0_0 = (0x0);
    v0_1 = (0x1C);
    goto L_C072674;
L_C072410:;
    if ((v0_3 != 0x194))
        goto L_C07241A;
    v0_0 = (0x1);
    v0_1 = (0x5);
    goto L_C072674;
L_C07241A:;
    if ((v0_3 != 0x197))
        goto L_C072424;
    v0_0 = (0x1);
    v0_1 = (0x4);
    goto L_C072674;
L_C072424:;
    if ((v0_3 != 0x19D))
        goto L_C07242E;
    v0_0 = (0x1);
    v0_1 = (0x5);
    goto L_C072674;
L_C07242E:;
    if ((v0_3 != 0x1A0))
        goto L_C072438;
    v0_0 = (0x1);
    v0_1 = (0x4);
    goto L_C072674;
L_C072438:;
    if ((v0_3 != 0x1A2))
        goto L_C072442;
    v0_0 = (0x1);
    v0_1 = (0x4);
    goto L_C072674;
L_C072442:;
    if ((v0_3 != 0x1A5))
        goto L_C07244C;
    v0_0 = (0x1);
    v0_1 = (0x5);
    goto L_C072674;
L_C07244C:;
    if ((v0_3 != 0x1A7))
        goto L_C072456;
    v0_0 = (0x1);
    v0_1 = (0x5);
    goto L_C072674;
L_C072456:;
    if ((v0_3 != 0x300))
        goto L_C072460;
    v0_0 = (0x14);
    v0_1 = (0x0);
    goto L_C072674;
L_C072460:;
    if ((v0_3 != 0x301))
        goto L_C07246A;
    v0_0 = (0xA);
    v0_1 = (0x1D);
    goto L_C072674;
L_C07246A:;
    v0_5 = (((v0_3 == 0x302)));
    if ((!v0_5))
        goto L_C0724A6;
    v0_0 = (0x0);
    v0_1 = (0x13);
    goto L_C072674;
L_C0724A6:;
    if ((v0_3 != 0x303))
        goto L_C0724B0;
    v0_0 = (0x0);
    v0_1 = (0x14);
    goto L_C072674;
L_C0724B0:;
    if ((v0_3 != 0x400))
        goto L_C0724BA;
    pl_play_voice_at_frame(v0_4, 0x1F, 0x3);
    pl_play_voice_at_frame(v0_4, 0x2C, 0x3);
    pl_play_voice_at_frame(v0_4, 0x38, 0x3);
    pl_play_voice_at_frame(v0_4, 0x45, 0x3);
    pl_play_voice_at_frame(v0_4, 0x50, 0x3);
    pl_play_voice_at_frame(v0_4, 0x5C, 0x3);
    v0_0 = (0x75);
    v0_1 = (0x7);
    goto L_C072674;
L_C0724BA:;
    if ((v0_3 != 0x401))
        goto L_C0724C4;
    v0_0 = (0x28);
    v0_1 = (0x5);
    goto L_C072674;
L_C0724C4:;
    if ((v0_3 != 0x404))
        goto L_C0724CE;
    v0_0 = (0x1);
    v0_1 = (0x5);
    goto L_C072674;
L_C0724CE:;
    if ((v0_3 != 0x407))
        goto L_C0724D8;
    pl_play_voice_at_frame((*(int *)((v0_4 + 0x1C))), 0x1F, 0xC);
    v0_0 = (0x1E);
    v0_1 = (0x5);
    goto L_C072674;
L_C0724D8:;
    goto L_C072678;
L_C071F1A:;
    if ((v0_3 != 22))
        goto L_C071F22;
    v0_0 = (0x0);
    v0_1 = (0xE);
    goto L_C072272;
L_C071F22:;
    if ((v0_3 != 23))
        goto L_C071F2A;
    v0_0 = (0x0);
    v0_1 = (0xE);
    goto L_C072272;
L_C071F2A:;
    if ((v0_3 != 41))
        goto L_C071F32;
    v0_0 = (0x0);
    v0_1 = (0xE);
    goto L_C072272;
L_C071F32:;
    if ((v0_3 != 0x101))
        goto L_C071F3C;
    pl_play_side_se_at_frame(v0_4, 0x1, 0x7);
    v0_0 = (0xE);
    v0_1 = (0x7);
    goto L_C072272;
L_C071F3C:;
    if ((v0_3 != 0x10A))
        goto L_C071F46;
    v0_0 = (0xB);
    v0_1 = (0x7);
    goto L_C072272;
L_C071F46:;
    if ((v0_3 != 0x10C))
        goto L_C071F50;
    v0_0 = (0xB);
    v0_1 = (0x9);
    goto L_C072272;
L_C071F50:;
    if ((v0_3 != 0x10E))
        goto L_C071F5A;
    v0_0 = (0x5);
    v0_1 = (0xA);
    goto L_C072272;
L_C071F5A:;
    if ((v0_3 != 0x110))
        goto L_C071F64;
    v0_0 = (0x5);
    v0_1 = (0x7);
    goto L_C072272;
L_C071F64:;
    if ((v0_3 != 0x111))
        goto L_C071F6E;
    v0_0 = (0x9);
    v0_1 = (0x8);
    goto L_C072272;
L_C071F6E:;
    if ((v0_3 != 0x112))
        goto L_C071F78;
    v0_0 = (0x8);
    v0_1 = (0x9);
    goto L_C072272;
L_C071F78:;
    if ((v0_3 != 0x113))
        goto L_C071F82;
    v0_0 = (0xD);
    v0_1 = (0xA);
    goto L_C072272;
L_C071F82:;
    if ((v0_3 != 0x114))
        goto L_C071F8C;
    v0_0 = (0x5);
    v0_1 = (0x9);
    goto L_C072272;
L_C071F8C:;
    if ((v0_3 != 0x115))
        goto L_C071F96;
    v0_0 = (0xA);
    v0_1 = (0x9);
    goto L_C072272;
L_C071F96:;
    if ((v0_3 != 0x117))
        goto L_C071FA0;
    v0_0 = (0x7);
    v0_1 = (0x8);
    goto L_C072272;
L_C071FA0:;
    if ((v0_3 != 0x118))
        goto L_C071FAA;
    v0_0 = (0x5);
    v0_1 = (0x7);
    goto L_C072272;
L_C071FAA:;
    if ((v0_3 != 0x119))
        goto L_C071FB4;
    v0_0 = (0x9);
    v0_1 = (0x8);
    goto L_C072272;
L_C071FB4:;
    if ((v0_3 != 0x11A))
        goto L_C071FBE;
    pl_play_side_se_at_frame(v0_4, 0x5, 0x9);
    v0_0 = (0x12);
    v0_1 = (0x9);
    goto L_C072272;
L_C071FBE:;
    if ((v0_3 != 0x11B))
        goto L_C071FC8;
    v0_0 = (0xB);
    v0_1 = (0xA);
    goto L_C072272;
L_C071FC8:;
    if ((v0_3 != 0x11E))
        goto L_C071FD2;
    v0_0 = (0xB);
    v0_1 = (0xA);
    goto L_C072272;
L_C071FD2:;
    if ((v0_3 != 0x135))
        goto L_C072012;
    v0_0 = (0x1);
    v0_1 = (0xF);
    goto L_C072272;
L_C072012:;
    if ((v0_3 != 0x136))
        goto L_C07201C;
    v0_0 = (0x6);
    v0_1 = (0x7);
    goto L_C072272;
L_C07201C:;
    if ((v0_3 != 0x137))
        goto L_C072026;
    v0_0 = (0x5);
    v0_1 = (0x8);
    goto L_C072272;
L_C072026:;
    if ((v0_3 != 0x138))
        goto L_C072030;
    v0_0 = (0x7);
    v0_1 = (0xF);
    goto L_C072272;
L_C072030:;
    if ((v0_3 != 0x139))
        goto L_C07203A;
    pl_play_side_se_at_frame(v0_4, 0x2, 0x8);
    v0_0 = (0xB);
    v0_1 = (0x9);
    goto L_C072272;
L_C07203A:;
    if ((v0_3 != 0x14A))
        goto L_C072044;
    v0_0 = (0xB);
    v0_1 = (0x9);
    goto L_C072272;
L_C072044:;
    if ((v0_3 != 0x193))
        goto L_C07204E;
    v0_0 = (0x19);
    v0_1 = (0xB);
    goto L_C072272;
L_C07204E:;
    if ((v0_3 != 0x194))
        goto L_C072058;
    v0_0 = (0x1);
    v0_1 = (0xA);
    goto L_C072272;
L_C072058:;
    if ((v0_3 != 0x197))
        goto L_C072062;
    v0_0 = (0x1);
    v0_1 = (0x9);
    goto L_C072272;
L_C072062:;
    if ((v0_3 != 0x19D))
        goto L_C07206C;
    v0_0 = (0xB);
    v0_1 = (0x9);
    goto L_C072272;
L_C07206C:;
    if ((v0_3 != 0x1A0))
        goto L_C072076;
    v0_0 = (0x1);
    v0_1 = (0x9);
    goto L_C072272;
L_C072076:;
    if ((v0_3 != 0x1A2))
        goto L_C072080;
    v0_0 = (0x1);
    v0_1 = (0xA);
    goto L_C072272;
L_C072080:;
    if ((v0_3 != 0x1A5))
        goto L_C07208A;
    v0_0 = (0xF);
    v0_1 = (0xC);
    goto L_C072272;
L_C07208A:;
    if ((v0_3 != 0x1A7))
        goto L_C072094;
    pl_play_side_se_at_frame(v0_4, 0x1, 0x7);
    pl_play_side_se_at_frame(v0_4, 0x1, 0x7);
    v0_0 = (0x1);
    v0_1 = (0x7);
    goto L_C072272;
L_C072094:;
    if ((v0_3 != 0x1A8))
        goto L_C07209E;
    pl_play_side_se_at_frame(v0_4, 0x1, 0x7);
    pl_play_side_se_at_frame(v0_4, 0x5, 0x7);
    pl_play_side_se_at_frame(v0_4, 0x9, 0x7);
    pl_play_side_se_at_frame(v0_4, 0xD, 0x7);
    v0_0 = (0x11);
    v0_1 = (0x8);
    goto L_C072272;
L_C07209E:;
    if ((v0_3 != 0x301))
        goto L_C0720A8;
    pl_play_side_se_at_frame(v0_4, 0x6, 0x7);
    v0_0 = (0x20);
    v0_1 = (0xF);
    goto L_C072272;
L_C0720A8:;
    if ((v0_3 != 0x307))
        goto L_C0720B2;
    pl_play_side_se_at_frame(v0_4, 0x7, 0xF);
    v0_0 = (0x12);
    v0_1 = (0xE);
    goto L_C072272;
L_C0720B2:;
    if ((v0_3 != 0x400))
        goto L_C0720BC;
    pl_play_side_se_at_frame(v0_4, 0x1F, 0x7);
    pl_play_side_se_at_frame(v0_4, 0x2C, 0x7);
    pl_play_side_se_at_frame(v0_4, 0x38, 0x7);
    pl_play_side_se_at_frame(v0_4, 0x45, 0x7);
    pl_play_side_se_at_frame(v0_4, 0x50, 0x7);
    pl_play_side_se_at_frame(v0_4, 0x5C, 0x7);
    v0_0 = (0x75);
    v0_1 = (0x9);
    goto L_C072272;
L_C0720BC:;
    if ((v0_3 != 0x403))
        goto L_C0720C6;
    v0_0 = (0xA);
    v0_1 = (0xC);
    goto L_C072272;
L_C0720C6:;
    if ((v0_3 != 0x407))
        goto L_C0720D0;
    v0_0 = (0xA);
    v0_1 = (0xB);
    goto L_C072272;
L_C0720D0:;
    goto L_C072276;
}
