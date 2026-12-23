/* effect object constructor and update pairs for character special moves (unidentified kinds) (0c0c8acc-0c0c964c) */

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
struct o28_float {
    char p[0x28];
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
struct o2E8_int {
    char p[0x2E8];
    int v;
};
struct o2EC_int {
    char p[0x2EC];
    int v;
};
struct o4_float {
    char p[0x4];
    float v;
};
struct o8_float {
    char p[0x8];
    float v;
};
struct oEC_short {
    char p[0xEC];
    short v;
};
struct oEE_short {
    char p[0xEE];
    short v;
};
struct oF0_float {
    char p[0xF0];
    float v;
};
struct oF0_ushort {
    char p[0xF0];
    unsigned short v;
};
int fx_spawn_valgas_trail_afterglow(int);
int game_should_end_effects(void);
int obj_destroy(int, int, int);
int snd_play_char_voice(int, int);
int fx_trail_set_part_lengths(int, int, int, float);
int fx_trail_resize_chain(int);
int fx_trail_find_hit_segment(int);
int fx_trail_update_flash(int);
float math_cos_angle16(int);
float math_sin_angle16(int);

float fx_update_trail_chain(int a4)
{
    int stk[2];

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int R8;
    register float F2;
    register float F3;
    register float F12;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    register float w0_5;
    v0_1 = a4;
    v0_3 = (0x3);
    v0_0 = (v0_1);
    if (((*(signed char *)((0x71BA + (*(int *)((v0_1 + 0x1C)))))) == 11))
        goto L_C0C8DAE;
    *(unsigned char *)((v0_0 + 0x8)) = v0_3;
L_C0C8DAE:;
    v0_1 = (game_should_end_effects()) == 0;
    if (v0_1)
        goto L_C0C8DBE;
    *(unsigned char *)((v0_0 + 0x8)) = v0_3;
L_C0C8DBE:;
    *(unsigned int *)(((int)stk + 4)) = (0x308 + v0_0);
    *(unsigned int *)((v0_0 + 0x30)) = (*(int *)(((*(int *)((v0_0 + 0x1C))) + 0x30)));
    (((struct o20_float *)(v0_0))->v) = ((((struct o20_float *)((*(int *)((v0_0 + 0x1C)))))->v));
    (((struct o28_float *)(v0_0))->v) = ((((struct o28_float *)((*(int *)((v0_0 + 0x1C)))))->v));
    v0_1 = *(signed char *)((v0_0 + 0xEE));
    (((struct o24_float *)(v0_0))->v) =
        (((((struct o24_float *)((*(int *)((v0_0 + 0x1C)))))->v)) +
         ((((struct o4_float *)(((signed char)(((v0_1 << 1) + v0_1) << 2) + 0xC33C900)))->v)));
    w0_0 = math_sin_angle16((*(int *)((v0_0 + 0x30))));
    *(float *)(((int)stk + 0)) = w0_0;
    v0_1 = *(signed char *)(((0xEE + v0_0) + 0x0));
    w0_1 = (((struct o8_float *)(((signed char)(((v0_1 << 1) + v0_1) << 2) + 0xC33C900)))->v);
    v0_1 = *(signed char *)(((0xEE + v0_0) + 0x0));
    w0_2 = ((math_cos_angle16((*(int *)((v0_0 + 0x30))))) *
            (*(float *)((((signed char)(((v0_1 << 1) + v0_1) << 2) + 0xC33C900) + 0x0))));
    w0_2 = w0_2 + w0_1 * w0_0;
    (((struct o20_float *)(v0_0))->v) = (((((struct o20_float *)(v0_0))->v)) + w0_2);
    w0_0 = math_cos_angle16((*(int *)((v0_0 + 0x30))));
    v0_1 = *(signed char *)(((0xEE + v0_0) + 0x0));
    w0_2 = (((struct o8_float *)(((signed char)(((v0_1 << 1) + v0_1) << 2) + 0xC33C900)))->v);
    w0_1 = math_sin_angle16((*(int *)((v0_0 + 0x30))));
    v0_1 = *(signed char *)(((0xEE + v0_0) + 0x0));
    w0_3 = *(float *)((((signed char)(((v0_1 << 1) + v0_1) << 2) + 0xC33C900) + 0x0));
    w0_4 = (w0_1 * w0_3);
    (((struct o28_float *)(v0_0))->v) =
        (((((struct o28_float *)(v0_0))->v)) + (((w0_0 * w0_2)) - w0_4));
    v0_3 = (0xEC);
    w0_0 = ((w0_1 * w0_3));
    if ((((((struct oEC_short *)(v0_0))->v)) == 0))
        goto L_C0C8EAA;
    v0_1 = *(short *)((v0_0 + v0_3));
    *(unsigned short *)((v0_0 + v0_3)) = (v0_1 - 1);
    if (((short)(v0_1 - 1) != 0))
        goto L_C0C8EAA;
    fx_spawn_valgas_trail_afterglow(v0_0);
L_C0C8EAA:;
    v0_4 = *(signed char *)((v0_0 + 0x8));
    v0_3 = (v0_4);
    v0_1 = (0xC059330);
    v0_1 = (0x1);
    v0_2 = (0x0);
    w0_1 = (0.099999994f);
    if ((v0_4 == 0))
        goto L_C0C8EF8;
    if ((v0_3 == 1))
        goto L_C0C8F8E;
    if ((v0_3 != 2))
        goto L_C0C8EC6;
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_1))->v) = (((((struct o1C_float *)(v0_1))->v)) - w0_1);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o20_float *)(v0_1))->v) = (((((struct o20_float *)(v0_1))->v)) - w0_1);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_1))->v) = (((((struct o1C_float *)(v0_1))->v)) - w0_1);
    v0_1 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o20_float *)(v0_1))->v) = (((((struct o20_float *)(v0_1))->v)) - w0_1);
    v0_1 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_1))->v) = (((((struct o1C_float *)(v0_1))->v)) - w0_1);
    v0_1 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o20_float *)(v0_1))->v) = (((((struct o20_float *)(v0_1))->v)) - w0_1);
    v0_3 = (0x1C);
    if ((((((struct o1C_float *)(((((struct o2E0_int *)(v0_0))->v))))->v)) > 0.0f))
        goto L_C0C91B6;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_3 = ((v0_1 + 0x1));
L_C0C91B6:;
    return w0_0;
L_C0C8EC6:;
    if ((v0_3 != 3))
        goto L_C0C8ECE;
    v0_3 = ((obj_destroy(v0_0, R5, R6)));
    goto L_C0C91B6;
L_C0C8ECE:;
    goto L_C0C91B6;
L_C0C8F8E:;
    if (((*(signed char *)((v0_0 + 0xB))) == 0))
        goto L_C0C8F9A;
    *(unsigned char *)((v0_0 + 0xB)) = ((*(signed char *)((v0_0 + 0xB))) - 1);
L_C0C8F9A:;
    if (((*(signed char *)((v0_0 + 0xC))) == 0))
        goto L_C0C8FA6;
    *(unsigned char *)((v0_0 + 0xC)) = ((*(signed char *)((v0_0 + 0xC))) - 1);
L_C0C8FA6:;
    if (((*(signed char *)((v0_0 + 0xD))) == 0))
        goto L_C0C8FB8;
    *(unsigned char *)((v0_0 + 0xD)) = ((*(signed char *)((v0_0 + 0xD))) - 1);
    *(unsigned char *)((v0_0 + 0xB)) = v0_1;
L_C0C8FB8:;
    w0_2 = (100.0f);
    if (((*(signed char *)((v0_0 + 0xD))) != 0))
        goto L_C0C902A;
    w0_3 = (((struct oF0_float *)(v0_0))->v);
    fx_trail_find_hit_segment(v0_0);
    w0_3 = (w0_3);
    if (((*(signed char *)((v0_0 + 0xF))) != 0))
        goto L_C0C9004;
    if (((*(signed char *)(((*(int *)((v0_0 + 0x1C))) + 0x10B))) != 0))
        goto L_C0C902A;
    (((struct oF0_float *)(v0_0))->v) = (((((struct oF0_float *)(v0_0))->v)) + w0_2);
L_C0C902A:;
    w0_3 = ((((struct oF0_float *)(v0_0))->v));
    w0_3 = w0_3 + w0_2 * (*(float *)((0xC33C960 + (((((struct oEE_short *)(v0_0))->v)) << 2))));
    *(float *)(((*(int *)(((int)stk + 4))) + 0x0)) = w0_3;
    fx_trail_set_part_lengths(v0_0, 0x0, 0x1, w0_3);
    fx_trail_set_part_lengths(v0_0, 0x1, 0x2, w0_3);
    fx_trail_set_part_lengths(v0_0, 0x2, 0x3, w0_3);
    fx_trail_resize_chain(v0_0);
    fx_trail_update_flash(v0_0);
    v0_3 = (0xC33C960);
    if ((((((struct o1C_float *)(((((struct o2E0_int *)(v0_0))->v))))->v)) >
         (*(float *)((0xC33C960 + (((((struct oEE_short *)(v0_0))->v)) << 2))))))
        goto L_C0C9096;
    v0_4 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_4))->v) = (((((struct o1C_float *)(v0_4))->v)) + w0_1);
    v0_4 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o20_float *)(v0_4))->v) = (((((struct o20_float *)(v0_4))->v)) + w0_1);
L_C0C9096:;
    if ((((((struct o1C_float *)(((((struct o2E4_int *)(v0_0))->v))))->v)) >
         (*(float *)((v0_3 + (((((struct oEE_short *)(v0_0))->v)) << 2))))))
        goto L_C0C90C2;
    v0_4 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_4))->v) = (((((struct o1C_float *)(v0_4))->v)) + w0_1);
    v0_4 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o20_float *)(v0_4))->v) = (((((struct o20_float *)(v0_4))->v)) + w0_1);
L_C0C90C2:;
    if ((((((struct o1C_float *)(((((struct o2E8_int *)(v0_0))->v))))->v)) >
         (*(float *)((v0_3 + (((((struct oEE_short *)(v0_0))->v)) << 2))))))
        goto L_C0C90EE;
    v0_3 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o1C_float *)(v0_3))->v) = (((((struct o1C_float *)(v0_3))->v)) + w0_1);
    v0_3 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o20_float *)(v0_3))->v) = (((((struct o20_float *)(v0_3))->v)) + w0_1);
L_C0C90EE:;
    if (((*(signed char *)((v0_0 + 0xA))) != 0))
        goto L_C0C9106;
    if (((int)((((struct oEC_short *)((*(int *)((v0_0 + 0x1C)))))->v)) >= (int)0xF))
        goto L_C0C9106;
    *(unsigned char *)((v0_0 + 0xA)) = v0_1;
L_C0C9106:;
    v0_3 = (0xEE);
    if ((((((struct oEE_short *)((*(int *)((v0_0 + 0x1C)))))->v)) == 0))
        goto L_C0C91B6;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    v0_1 = (v0_2);
    v0_3 = ((*(int *)((v0_0 + 0x18))));
    v0_4 = (0xC0C9760);
L_C0C9146:;
    if (((int)v0_1 < (int)(*(signed char *)((v0_0 + 0xE)))))
        goto L_C0C9138;
#ifdef NATIVE_PORT
L_trail_end:;
#endif
    *(unsigned char *)((((((struct o2EC_int *)(v0_0))->v)) + 0x0)) = v0_2;
    v0_3 = (0x2EC);
    goto L_C0C91B6;
L_C0C9138:;
#ifdef NATIVE_PORT
    /* the segments are counted (+0xE) along the object list (+0x18), and one that destroyed itself left the count as it
       was: past the end of the list the console reads boot ROM; here the loop ends there (fx_trail_find_hit_segment does the same) */
    if (v0_3 == 0)
        goto L_trail_end;
#endif
    if (((*(int *)((v0_3 + 0x10))) != v0_4))
        goto L_C0C9142;
    obj_destroy(v0_3, R5, R6);
L_C0C9142:;
    v0_1 = ((v0_1 + 0x1));
    v0_3 = ((*(int *)((v0_3 + 0x18))));
    goto L_C0C9146;
L_C0C9004:;
    if (((*(signed char *)((v0_0 + 0xB))) == 0))
        goto L_C0C902A;
    w0_4 = (((struct oF0_float *)(v0_0))->v);
    w0_5 = (((w0_4 - w0_3) + w0_2));
    if ((!(((w0_4 - w0_3) + w0_2) > 0.0f)))
        goto L_C0C902A;
    if ((!(200.0f > w0_5)))
        goto L_C0C902A;
    (((struct oF0_float *)(v0_0))->v) = w0_3;
    goto L_C0C902A;
L_C0C8EF8:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    v0_3 = (((struct o2E0_int *)(v0_0))->v);
    (((struct o20_float *)(v0_3))->v) = 0.0f;
    (((struct o1C_float *)(v0_3))->v) = 0.0f;
    w0_2 = (0.0f);
    v0_3 = (((struct o2E4_int *)(v0_0))->v);
    (((struct o20_float *)(v0_3))->v) = w0_2;
    (((struct o1C_float *)(v0_3))->v) = w0_2;
    v0_3 = (((struct o2E8_int *)(v0_0))->v);
    (((struct o20_float *)(v0_3))->v) = w0_2;
    (((struct o1C_float *)(v0_3))->v) = w0_2;
    (((struct oF0_ushort *)(v0_0))->v) = v0_2;
    *(unsigned char *)((v0_0 + 0xF)) = v0_2;
    *(unsigned char *)((v0_0 + 0xE)) = v0_2;
    *(unsigned char *)((v0_0 + 0xD)) = v0_2;
    *(unsigned char *)((v0_0 + 0xC)) = v0_2;
    *(unsigned char *)((v0_0 + 0xB)) = v0_2;
    *(unsigned char *)((v0_0 + 0xA)) = v0_2;
    snd_play_char_voice((*(int *)((v0_0 + 0x1C))),
                        (*(signed char *)((((((struct oEE_short *)(v0_0))->v)) + 0xC153356))));
    goto L_C0C8F8E;
}
