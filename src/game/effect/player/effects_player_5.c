/* player-bound effect objects (layer 1): spawn + update pairs for transform/power/hit effects (0c0b8b00-0c0b8ddc) */

struct o101_uchar {
    char p[0x101];
    unsigned char v;
};
struct o102_uchar {
    char p[0x102];
    unsigned char v;
};
struct o1C_float {
    char p[0x1C];
    float v;
};
struct o20_float {
    char p[0x20];
    float v;
};
struct o24_float {
    char p[0x24];
    float v;
};
struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct o2E4_int {
    char p[0x2E4];
    int v;
};
struct o50_float {
    char p[0x50];
    float v;
};
struct o54_float {
    char p[0x54];
    float v;
};
struct o58_float {
    char p[0x58];
    float v;
};
struct oEC_short {
    char p[0xEC];
    short v;
};
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
struct oEE_short {
    char p[0xEE];
    short v;
};
struct oEE_ushort {
    char p[0xEE];
    unsigned short v;
};
int fx_spawn_ryoma_shot_hit_flash(int);
int game_should_end_effects(void);
int obj_destroy(int, int, int);
int math_vec3_add(int, int, int);
int math_vec3_sub(int, int, int);
int math_vec3_mul_xyz(int, float, float, float);
int math_vec3_normalize(int);
int snd_play_char_voice(int, int);
int thunk_math_mat_get_translate(int, int);

int fx_update_11(int a4, int a5, int a6)
{
    int stk[4];

    register int R1;
    register int R3;
    int R4;
    register int R12;
    register float F1;
    register float F2;
    register float F5;
    register float F6;
    register float F15;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register float w0_0;
    R4 = a4;
    v0_3 = a5;
    v0_4 = a6;
    v0_5 = *(signed char *)((R4 + 0x8));
    v0_2 = (v0_5);
    v0_0 = (0x3);
    v0_1 = (R4);
    if ((v0_5 == 0))
        goto L_C0B8B28;
    if ((v0_2 == 1))
        goto L_C0B8B3E;
    if ((v0_2 != 2))
        goto L_C0B8B24;
    (((struct oEC_ushort *)(v0_1))->v) = (((((struct oEC_short *)(v0_1))->v)) - 1);
    w0_0 = (0.0399999991f);
    if (((((((struct oEC_short *)(v0_1))->v)) & 8) == 0))
        goto L_C0B8D58;
    v0_4 = (((struct o2E4_int *)(v0_1))->v);
    v0_2 = (0x1C);
    v0_3 = (v0_4);
    w0_0 = ((((((struct o1C_float *)(v0_4))->v)) + w0_0));
L_C0B8D62:;
    *(float *)((v0_3 + v0_2)) = w0_0;
    (((struct o50_float *)(v0_1))->v) = (((((struct o50_float *)(v0_1))->v)) - 0.099999994f);
    v0_2 = (((struct o2E0_int *)(v0_1))->v);
    w0_0 = (((struct o50_float *)(v0_1))->v);
    (((struct o54_float *)(v0_1))->v) = w0_0;
    (((struct o58_float *)(v0_1))->v) = w0_0;
    (((struct o24_float *)(v0_2))->v) = w0_0;
    (((struct o20_float *)(v0_2))->v) = w0_0;
    (((struct o1C_float *)(v0_2))->v) = w0_0;
    FPUL_ = (0x3DCCCCCC);
    if ((((((struct o50_float *)(v0_1))->v)) > 0.0f))
        goto L_C0B8D9E;
    *(unsigned char *)((v0_1 + 0x8)) = ((*(signed char *)((v0_1 + 0x8))) + 0x1);
L_C0B8D9E:;
    v0_3 = game_should_end_effects();
    v0_2 = (v0_3);
    if ((v0_3 == 0))
        goto L_C0B8DB6;
    *(unsigned char *)((v0_1 + 0x8)) = v0_0;
    v0_2 = (v0_0);
L_C0B8DB6:;
    return v0_2;
L_C0B8D58:;
    v0_4 = (((struct o2E4_int *)(v0_1))->v);
    v0_2 = (0x1C);
    v0_3 = (v0_4);
    w0_0 = ((((((struct o1C_float *)(v0_4))->v)) - w0_0));
    goto L_C0B8D62;
L_C0B8B24:;
    v0_2 = ((obj_destroy(v0_1, v0_3, v0_4)));
    goto L_C0B8DB6;
L_C0B8B3E:;
    v0_3 = *(signed char *)((v0_1 + 0x9));
    v0_2 = (v0_3);
    R4 = (0x4);
    if ((v0_3 == 0))
        goto L_C0B8B4E;
    if ((v0_2 == 1))
        goto L_C0B8B98;
    goto L_C0B8D9E;
L_C0B8B98:;
    w0_0 = (0.119999997f);
    if (((((((struct oEC_short *)(v0_1))->v)) & R4) == 0))
        goto L_C0B8BD0;
    v0_2 = (((struct o2E4_int *)(v0_1))->v);
    (((struct o1C_float *)(v0_2))->v) = (((((struct o1C_float *)(v0_2))->v)) - w0_0);
    v0_2 = (((struct o2E0_int *)(v0_1))->v);
    (((struct o1C_float *)(v0_2))->v) = (((((struct o1C_float *)(v0_2))->v)) + w0_0);
L_C0B8BE8:;
    v0_2 = (((struct o2E0_int *)(v0_1))->v);
    *(unsigned int *)((v0_2 + 0x18)) = ((*(int *)((v0_2 + 0x18))) + 0x5B0);
    v0_2 = (((struct o2E4_int *)(v0_1))->v);
    *(unsigned int *)((v0_2 + 0x18)) = ((*(int *)((v0_2 + 0x18))) + 0x2D8);
    v0_2 = (((struct o2E0_int *)(v0_1))->v);
    w0_0 = (((struct o1C_float *)(v0_2))->v);
    (((struct o24_float *)(v0_2))->v) = w0_0;
    (((struct o20_float *)(v0_2))->v) = w0_0;
    v0_2 = (((struct o2E4_int *)(v0_1))->v);
    w0_0 = (((struct o1C_float *)(v0_2))->v);
    (((struct o24_float *)(v0_2))->v) = w0_0;
    (((struct o20_float *)(v0_2))->v) = w0_0;
    v0_3 = (((struct oEE_short *)(v0_1))->v);
    (((struct oEE_ushort *)(v0_1))->v) = (v0_3 - 1);
    v0_2 = (0xEE);
    if (((short)(v0_3 - 1) != 0))
        goto L_C0B8CA4;
    *(unsigned short *)((v0_1 + v0_2)) = R4;
    v0_2 = *(signed char *)(((*(int *)((v0_1 + 0x1C))) + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4);
    thunk_math_mat_get_translate(
        ((((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
         (short)((short)(*(signed char *)((
                     ((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4) +
                     0x71F1))) *
                 (short)0xDC0)),
        (int)stk + 4);
    math_vec3_sub((((int)stk + 0) + 0x4), (((int)stk + 0) + 0x4), (v0_1 + 0x20));
    math_vec3_normalize((v0_1 + 0x38));
    math_vec3_normalize((((int)stk + 0) + 0x4));
    math_vec3_add((v0_1 + 0x38), (((int)stk + 0) + 0x4), (((int)stk + 0) + 0x4));
    math_vec3_normalize((v0_1 + 0x38));
    math_vec3_mul_xyz((v0_1 + 0x38), 8.0f, 8.0f, 8.0f);
L_C0B8CA4:;
    math_vec3_add((v0_1 + 0x20), (v0_1 + 0x20), (v0_1 + 0x38));
    v0_2 = (((struct oEC_short *)(v0_1))->v);
    (((struct oEC_ushort *)(v0_1))->v) = (v0_2 - 1);
    if (((short)(v0_2 - 1) != 0))
        goto L_C0B8CD0;
    (((struct o101_uchar *)(v0_1))->v) = 0x0;
    (((struct o102_uchar *)(v0_1))->v) = 0x0;
    *(unsigned char *)((v0_1 + 0x8)) = 0x2;
    R4 = (0x0);
L_C0B8CD0:;
    if (((*(signed char *)((v0_1 + 0x108))) != 0))
        goto L_C0B8CE0;
    if (((*(signed char *)((v0_1 + 0x10A))) == 0))
        goto L_C0B8D9E;
L_C0B8CE0:;
    *(unsigned char *)((v0_1 + 0x8)) = v0_0;
    fx_spawn_ryoma_shot_hit_flash(v0_1);
    snd_play_char_voice(v0_1, 0x32);
    goto L_C0B8D9E;
L_C0B8BD0:;
    v0_2 = (((struct o2E4_int *)(v0_1))->v);
    (((struct o1C_float *)(v0_2))->v) = (((((struct o1C_float *)(v0_2))->v)) + w0_0);
    v0_2 = (((struct o2E0_int *)(v0_1))->v);
    (((struct o1C_float *)(v0_2))->v) = (((((struct o1C_float *)(v0_2))->v)) - w0_0);
    goto L_C0B8BE8;
L_C0B8B4E:;
    v0_2 = (((struct o2E0_int *)(v0_1))->v);
    (((struct o20_float *)(v0_2))->v) = (((((struct o20_float *)(v0_2))->v)) - 1.0f);
    v0_2 = (((struct oEC_short *)(v0_1))->v);
    (((struct oEC_ushort *)(v0_1))->v) = (v0_2 - 1);
    w0_0 = (1.0f);
    if (((short)(v0_2 - 1) == 0))
        goto L_C0B8B6E;
    goto L_C0B8D9E;
L_C0B8B6E:;
    *(unsigned char *)((v0_1 + 0x9)) = ((*(signed char *)((v0_1 + 0x9))) + 0x1);
    (((struct o20_float *)(((((struct o2E0_int *)(v0_1))->v))))->v) = w0_0;
    (((struct oEC_ushort *)(v0_1))->v) = 0x78;
    (((struct oEE_ushort *)(v0_1))->v) = 0x1E;
    (((struct o101_uchar *)(v0_1))->v) = R4;
    (((struct o102_uchar *)(v0_1))->v) = 0x1;
    goto L_C0B8D9E;
L_C0B8B28:;
    (((struct oEC_ushort *)(v0_1))->v) = v0_0;
    (((struct o20_float *)(((((struct o2E0_int *)(v0_1))->v))))->v) = 4.0f;
    *(unsigned char *)((v0_1 + 0x8)) = ((*(signed char *)((v0_1 + 0x8))) + 0x1);
    goto L_C0B8B3E;
}
