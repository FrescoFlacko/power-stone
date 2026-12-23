/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c0485f8-0c0488b8) */

/* named globals (symbols.txt) */
extern char g_res_kyoutsuu[];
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
struct o28_uchar {
    char p[0x28];
    unsigned char v;
};
struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct o7228_short {
    char p[0x7228];
    short v;
};
struct oC_float {
    char p[0xC];
    float v;
};
int obj_destroy(int);
int obj_part_change_model(int, int, int);
float math_rand_float(void);
int _modlu(int);
int thunk_math_mat_get_translate(int, int);

int fx_tick_joint_rand_flash(int a4)
{
    int stk[1];

    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int R7;
    register float F3;
    register float F4;
    register float F9;
    register float F10;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    v0_1 = a4;
    v0_2 = *(int *)((v0_1 + 0x1C));
    v0_3 = (0x2);
    v0_0 = (v0_1);
    v0_1 = (v0_2);
    if ((((((struct o7228_short *)(v0_2))->v)) == 0))
        goto L_C0486D0;
    if (((*(signed char *)((v0_1 + 0x7226))) == 96))
        goto L_C0486D6;
L_C0486D0:;
    *(unsigned char *)((v0_0 + 0x8)) = v0_3;
L_C0486D6:;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    v0_5 = (v0_1);
    v0_4 = (0x0);
    if ((v0_1 == 0))
        goto L_C048718;
    if ((v0_5 == 1))
        goto L_C048752;
    if ((v0_5 != 2))
        goto L_C0486EA;
    return obj_destroy(v0_0);
L_C0486EA:;
L_C0488A0:;
    return v0_5;
L_C048752:;
    *(unsigned int *)(((int)stk + 0)) = (0x2E0 + v0_0);
    v0_2 = *(signed char *)((((((struct o2E0_int *)(v0_0))->v)) + 0x0));
    v0_5 = (v0_2);
    v0_1 = (v0_4);
    if ((v0_2 == 0))
        goto L_C04883C;
    v0_2 = *(signed char *)((v0_0 + 0x3));
    v0_6 = *(int *)(((*(int *)(((int)stk + 0))) + 0x0));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4);
    v0_2 = thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) +
                       0xC7E40C4) +
                      0x71F1))) *
                  (short)0xDC0)) +
         (short)((short)(*(signed char *)(((v0_6 + 0x28) + 0x2))) * (short)0xB0)),
        (v0_0 + 0x20));
    v0_7 = *(signed char *)(((v0_6 + 0x28) + 0x0));
    (((struct o28_uchar *)(v0_6))->v) = (v0_7 - 1);
    v0_5 = (v0_2);
    v0_2 = (v0_6);
    v0_1 = ((v0_1 + 0x1));
    v0_6 = ((v0_6 + 0x28));
    if (((signed char)(v0_7 - 1) != 0))
        goto L_C04883C;
    *(unsigned char *)((v0_6 + 0x0)) = v0_3;
    v0_3 = *(signed char *)((v0_6 + 0x1));
    *(unsigned char *)((v0_6 + 0x1)) = (v0_3 + 0x1);
    if (((int)(signed char)(v0_3 + 0x1) >= (int)0x4))
        goto L_C0487D4;
    v0_5 = ((obj_part_change_model(v0_2, 0xC4CFA68, ((*(signed char *)((v0_6 + 0x1))) + 0x42))));
L_C04883C:;
    if ((v0_1 != 0))
        goto L_C0488A0;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_5 = ((v0_1 + 0x1));
    goto L_C0488A0;
L_C0487D4:;
    v0_3 = *(signed char *)((v0_6 + 0x3));
    *(unsigned char *)((v0_6 + 0x3)) = (v0_3 - 1);
    v0_5 = ((signed char)(v0_3 - 1));
    if (((signed char)(v0_3 - 1) == 0))
        goto L_C04883A;
    *(unsigned char *)((v0_6 + 0x1)) = v0_4;
    obj_part_change_model(v0_2, 0xC4CFA68, ((*(signed char *)((v0_6 + 0x1))) + 0x42));
    *(unsigned int *)(((int)stk + 0)) = (*(int *)((v0_2 + 0x18)));
    w0_0 = math_rand_float();
    v0_5 = (0xC048878);
    w0_1 = (w0_0);
    w0_2 = (2.14748365e+09f);
    w0_1 = ((w0_0 * 255.0f));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_0 * 255.0f)))
        goto L_C048812;
    w0_0 = (w0_1 - (w0_2 + w0_2));
    w0_2 = ((w0_2 + w0_2));
    w0_1 = w0_0;
L_C048812:;
    v0_3 = (int)((unsigned int)(int)w0_1 % (unsigned int)0x10);
    *(unsigned int *)((v0_2 + 0x18)) = (((v0_3 << 8) << 2) << 2);
    v0_5 = ((((v0_3 << 8) << 2) << 2));
    FPUL_ = ((int)w0_1);
    if (((*(int *)((v0_2 + 0x18))) != (*(int *)(((int)stk + 0)))))
        goto L_C04883C;
    *(unsigned int *)((v0_2 + 0x18)) = (((*(int *)((v0_2 + 0x18))) + 0x4000) & 0xF000);
    goto L_C04883C;
L_C04883A:;
    *(unsigned char *)((v0_2 + 0x0)) = v0_4;
    goto L_C04883C;
L_C048718:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    (((struct oC_float *)(v0_1))->v) = 50.0f;
    *(unsigned char *)(((v0_1 + 0x28) + 0x1)) = v0_4;
    (((struct o28_uchar *)(v0_1))->v) = v0_3;
    *(unsigned char *)(((v0_1 + 0x28) + 0x2)) = (*(signed char *)0xC321827);
    *(unsigned char *)(((v0_1 + 0x28) + 0x3)) = 0x8;
    (((struct o24_float *)(v0_1))->v) = 2.0f;
    (((struct o20_float *)(v0_1))->v) = 2.0f;
    (((struct o1C_float *)(v0_1))->v) = 2.0f;
    goto L_C048752;
}
