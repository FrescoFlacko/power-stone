/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c037d88-0c0380d4) */

struct o0_float {
    float v;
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
struct o4_float {
    char p[0x4];
    float v;
};
struct oF2_ushort {
    char p[0xF2];
    unsigned short v;
};
int obj_create(int, int, int);
int obj_part_set_model(int, int, int);
int thunk_math_mat_get_translate(int, int);
struct o50_float {
    char p[0x50];
    float v;
};
struct o54_float {
    char p[0x54];
    float v;
};
struct o54_int {
    char p[0x54];
    int v;
};
struct o58_float {
    char p[0x58];
    float v;
};
struct o6C_float {
    char p[0x6C];
    float v;
};
struct o70_float {
    char p[0x70];
    float v;
};
struct o74_float {
    char p[0x74];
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
struct oF2_short {
    char p[0xF2];
    short v;
};
int fx_spawn_jack_blade_spin_flash(int);
int game_should_end_effects(void);
int obj_destroy(int, int, int, int);

int fx_spawn_jack_blade_glint(int a4, int a5)
{
    int stk[2];
    register int t0;
    register int t23;
    register int t3;
    register int t8;
    register float u17;

    *(unsigned char *)(((int)stk + 0)) = a5;
    t0 = ((int (*)(int, int, int, int))obj_create)(0x5, 0x1, 0x1, 0x0);
    t23 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned int *)((t0 + 0x10)) = 0xC037E74;
        *(unsigned int *)((t0 + 0x1C)) = a4;
        *(unsigned short *)((t0 + 0x6)) = 0x1F;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        (((struct oF2_ushort *)(t0))->v) = (unsigned char)(*(signed char *)(((int)stk + 0)));
        t3 = *(signed char *)((a4 + 0x3));
        *(unsigned int *)(((int)stk + 4)) =
            ((unsigned short)((unsigned short)t3 * (unsigned short)0x72D0) + 0xC7E40C4);
        thunk_math_mat_get_translate(
            (((((unsigned short)((unsigned short)t3 * (unsigned short)0x72D0) + 0xC7E40C4) +
               0x300) +
              (short)((short)(*(signed char *)((
                          ((unsigned short)((unsigned short)t3 * (unsigned short)0x72D0) +
                           0xC7E40C4) +
                          0x71F1))) *
                      (short)0xDC0)) +
             (short)((short)(*(int *)((((unsigned char)(*(signed char *)(((int)stk + 0))) << 2) +
                                       0xC321398))) *
                     (short)0xB0)),
            t0 + 0x20);
        t8 = *(signed char *)((a4 + 0x3));
        obj_part_set_model(((((struct o2E0_int *)(t0))->v)),
                           ((signed char)((((t8 << 1) + t8) << 2) << 1) + 0xC6002D0), 0x0);
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x1F;
        (((struct o1C_float *)(((((struct o2E0_int *)(t0))->v))))->v) =
            ((((struct o0_float *)0xC037EDC)->v));
        u17 = (((struct o4_float *)0xC037EDC)->v);
        (((struct o20_float *)(((((struct o2E0_int *)(t0))->v))))->v) = u17;
        (((struct o24_float *)(((((struct o2E0_int *)(t0))->v))))->v) = u17;
        *(unsigned int *)((((((struct o2E0_int *)(t0))->v)) + 0x10)) = 0x0;
        *(unsigned int *)((((((struct o2E0_int *)(t0))->v)) + 0x14)) = 0x0;
        *(unsigned int *)((((((struct o2E0_int *)(t0))->v)) + 0x18)) = 0x0;
        t23 = 0x2E0;
    }
    return t23;
}

int fx_tick_jack_blade_glint(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R7;
    register int R9;
    register int R12;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register float w0_0;
    v0_1 = a4;
    v0_2 = (game_should_end_effects()) == 0;
    v0_0 = (v0_1);
    if (v0_2)
        goto L_C037E8C;
    *(unsigned char *)((v0_0 + 0x8)) = 0x4;
L_C037E8C:;
    v0_2 = *(signed char *)((v0_0 + 0x8));
    v0_1 = (v0_2);
    if ((v0_2 == 0))
        goto L_C037EE8;
    if ((v0_1 == 1))
        goto L_C037EF4;
    if ((v0_1 != 2))
        goto L_C037E9E;
    v0_2 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_2 - 1);
    v0_1 = (0xEC);
    if (((short)(v0_2 - 1) != 0))
        goto L_C0380B6;
L_C03809E:;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_1 = ((v0_1 + 0x1));
L_C0380B6:;
    return v0_1;
L_C037E9E:;
    if (!((v0_1 != 3)))
        goto L_C0380A6;
    if ((v0_1 != 4))
        goto L_C037EAE;
    goto L_C0380A6;
L_C0380A6:;
    return obj_destroy(v0_0, R5, 0x0, R7);
L_C037EAE:;
    goto L_C0380B6;
L_C037EF4:;
    v0_3 = *(int *)((v0_0 + 0x1C));
    v0_2 = (0x0);
    v0_1 = (v0_3);
    if (((int)(*(signed char *)((v0_3 + 0xB))) > (int)0x5))
        goto L_C037F08;
    if (!(((*(signed char *)((v0_1 + 0x71BA))) == 11)))
        goto L_C037F08;
    v0_1 = *(signed char *)(((*(int *)((v0_0 + 0x1C))) + 0x3));
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_1 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_1 * (unsigned short)0x72D0) +
                       0xC7E40C4) +
                      0x71F1))) *
                  (short)0xDC0)) +
         (short)((short)(*(int *)(((((((struct oF2_short *)(v0_0))->v)) << 2) + 0xC321398))) *
                 (short)0xB0)),
        v0_0 + 0x20);
    v0_1 = (0x4000);
    if (((*(int *)((0xC321398 + (((((struct oF2_short *)(v0_0))->v)) << 2)))) != 8))
        goto L_C038000;
    v0_3 = *(int *)((v0_0 + 0x1C));
    *(unsigned int *)((v0_0 + 0x2C)) =
        (v0_1 +
         ((((struct o54_int *)(((short)((short)(*(signed char *)((v0_3 + 0x71F1))) * (short)0x6E0) +
                                (0x5580 + v0_3))))
               ->v)));
    *(unsigned int *)((v0_0 + 0x30)) = (*(int *)(((*(int *)((v0_0 + 0x1C))) + 0x30)));
    *(unsigned int *)((v0_0 + 0x34)) = v0_2;
    v0_1 = *(int *)((v0_0 + 0x1C));
    (((struct o50_float *)(v0_0))->v) = ((
        ((struct o6C_float *)(((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) +
                               (0x5580 + v0_1))))
            ->v));
    v0_1 = *(int *)((v0_0 + 0x1C));
    (((struct o54_float *)(v0_0))->v) = ((
        ((struct o70_float *)(((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) +
                               (0x5580 + v0_1))))
            ->v));
    v0_2 = *(int *)((v0_0 + 0x1C));
    v0_1 = (v0_2);
    w0_0 = ((
        (((struct o74_float *)(((short)((short)(*(signed char *)((v0_2 + 0x71F1))) * (short)0x6E0) +
                                (0x5580 + v0_2))))
             ->v)));
    goto L_C03806E;
L_C037F08:;
    *(unsigned char *)((((((struct o2E0_int *)(v0_0))->v)) + 0x0)) = v0_2;
    (((struct oEC_ushort *)(v0_0))->v) = 0x14;
    goto L_C03809E;
L_C03806E:;
    (((struct o58_float *)(v0_0))->v) = w0_0;
    v0_2 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_2 - 1);
    v0_1 = (0xEC);
    if (((short)(v0_2 - 1) != 0))
        goto L_C0380B6;
    fx_spawn_jack_blade_spin_flash(v0_0);
    (((struct oEC_ushort *)(v0_0))->v) = 0x3;
    v0_1 = (0xEC);
    goto L_C0380B6;
L_C038000:;
    v0_3 = *(int *)((v0_0 + 0x1C));
    *(unsigned int *)((v0_0 + 0x2C)) =
        (v0_1 +
         ((((struct o54_int *)(((short)((short)(*(signed char *)((v0_3 + 0x71F1))) * (short)0x6E0) +
                                (0x6340 + v0_3))))
               ->v)));
    *(unsigned int *)((v0_0 + 0x30)) = (*(int *)(((*(int *)((v0_0 + 0x1C))) + 0x30)));
    *(unsigned int *)((v0_0 + 0x34)) = v0_2;
    v0_1 = *(int *)((v0_0 + 0x1C));
    (((struct o50_float *)(v0_0))->v) = ((
        ((struct o6C_float *)(((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) +
                               (0x6340 + v0_1))))
            ->v));
    v0_1 = *(int *)((v0_0 + 0x1C));
    (((struct o54_float *)(v0_0))->v) = ((
        ((struct o70_float *)(((short)((short)(*(signed char *)((v0_1 + 0x71F1))) * (short)0x6E0) +
                               (0x6340 + v0_1))))
            ->v));
    v0_2 = *(int *)((v0_0 + 0x1C));
    v0_1 = (v0_2);
    w0_0 = ((
        (((struct o74_float *)(((short)((short)(*(signed char *)((v0_2 + 0x71F1))) * (short)0x6E0) +
                                (0x6340 + v0_2))))
             ->v)));
    goto L_C03806E;
L_C037EE8:;
    (((struct oEC_ushort *)(v0_0))->v) = 0x3;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    goto L_C037EF4;
}
