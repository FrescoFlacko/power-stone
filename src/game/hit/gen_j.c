/* Straight-line functions with calls and guards (batch gen_j): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o10_float {
    char p[0x10];
    float v;
};
struct o14_float {
    char p[0x14];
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
struct o4_float {
    char p[0x4];
    float v;
};
struct o8_float {
    char p[0x8];
    float v;
};
struct oC_float {
    char p[0xC];
    float v;
};
float math_interval_overlap(float, float, float, float, float, float, float);
int hit_box_vs_cylinder_side(int a4, int a5, int a6, float f4, float f5, float f6, float f7, float f8, float f9,
                 float f10);

int hit_box_vs_cylinder_side(int a4, int a5, int a6, float f4, float f5, float f6, float f7, float f8, float f9,
                 float f10)
{
    int stk[7];

    register int R2;
    register int R3;
    register float F7;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    register float w0_5;
    v0_5 = a4;
    v0_0 = a5;
    v0_6 = a6;
    w0_3 = *(float *)((v0_5 + 0x0));
    w0_4 = *(float *)((v0_6 + 0x0));
    v0_4 = (0xC);
    v0_3 = ((((int)stk + 0) + 0x10));
    v0_0 = (v0_0);
    v0_1 = (v0_6);
    v0_2 = (v0_5);
    w0_0 = ((((((struct oC_float *)(v0_5))->v)) + ((((struct oC_float *)(v0_6))->v))));
    w0_2 = (w0_4);
    w0_1 = ((w0_3 - w0_4));
    w0_5 = (w0_3);
    if ((!(0.0f > (w0_3 - w0_4))))
        goto L_C0249C4;
    w0_1 = ((w0_2 - w0_5));
L_C0249C6:;
    *(float *)((v0_3 + 0x0)) = (w0_0 - w0_1);
    w0_3 = (((struct o8_float *)(v0_2))->v);
    w0_4 = (((struct o8_float *)(v0_1))->v);
    w0_0 = (((((struct o14_float *)(v0_2))->v)) + (*(float *)((v0_1 + v0_4))));
    v0_4 = (0x8);
    w0_0 = w0_0;
    w0_2 = ((w0_3 - w0_4));
    w0_1 = (w0_3);
    w0_5 = (w0_4);
    if ((!(0.0f > (w0_3 - w0_4))))
        goto L_C0249E8;
    w0_1 = ((w0_5 - w0_1));
L_C0249EA:;
    *(float *)((v0_3 + v0_4)) = (w0_0 - w0_1);
    w0_0 = (((struct o4_float *)(v0_1))->v);
    *(float *)(((int)stk + 8)) = w0_0;
    w0_1 = (((struct o10_float *)(v0_1))->v);
    *(float *)(((int)stk + 12)) = w0_1;
    w0_2 = *(float *)(((int)stk + 8));
    w0_3 = (((struct o4_float *)(v0_2))->v);
    *(float *)(((int)stk + 0)) = w0_3;
    w0_4 = (((struct o10_float *)(v0_2))->v);
    *(float *)(((int)stk + 4)) = w0_4;
    w0_0 = math_interval_overlap((w0_4 + (*(float *)(((int)stk + 0)))), (w0_3 - w0_4),
                                 (w0_1 + w0_2), (w0_0 - w0_1), f8, f9, f10);
    (((struct o4_float *)(v0_3))->v) = w0_0;
    w0_2 = (w0_0);
    w0_1 = (0.0f);
    if (!((!(0.0f > (*(float *)((v0_3 + 0x0)))))))
        goto L_C024B4E;
    if ((!(w0_1 > ((((struct o8_float *)(v0_3))->v)))))
        goto L_C024A42;
    goto L_C024B4E;
L_C024B4E:;
    v0_4 = (0x0);
L_C024B50:;
    return v0_4;
L_C024A42:;
    if ((!(0.0f > ((((struct o4_float *)(v0_3))->v)))))
        goto L_C024A50;
    goto L_C024B4E;
L_C024A50:;
    if (((*(signed char *)((v0_0 + 0x2D9))) != 0))
        goto L_C024B4A;
    w0_2 = *(float *)((v0_3 + 0x0));
    w0_3 = (((struct o4_float *)(v0_3))->v);
    w0_1 = (w0_3);
    w0_0 = (w0_2);
    if ((w0_2 > w0_3))
        goto L_C024AB0;
    if ((w0_0 > ((((struct o8_float *)(v0_3))->v))))
        goto L_C024AB0;
    w0_0 = *(float *)((v0_1 + 0x0));
    w0_3 = *(float *)((v0_2 + 0x0));
    w0_2 = (w0_3);
    w0_1 = (w0_0);
    if ((!(w0_3 > w0_0)))
        goto L_C024A88;
    w0_0 = (((w0_2 - ((((struct oC_float *)(v0_2))->v))) - ((((struct oC_float *)(v0_1))->v))));
L_C024A94:;
    w0_2 = (((struct o20_float *)(v0_0))->v);
    (((struct o20_float *)(v0_0))->v) = ((w0_0 - w0_1) + w0_2);
    w0_1 = (w0_2);
    if ((!((*(float *)((v0_2 + 0x0))) > (*(float *)((v0_1 + 0x0))))))
        goto L_C024AAC;
    v0_4 = (0x5);
    goto L_C024B50;
L_C024AAC:;
    v0_4 = (0x7);
    goto L_C024B50;
L_C024A88:;
    w0_0 = (((w0_2 + ((((struct oC_float *)(v0_2))->v))) + ((((struct oC_float *)(v0_1))->v))));
    goto L_C024A94;
L_C024AB0:;
    w0_3 = (((struct o8_float *)(v0_3))->v);
    v0_4 = (0x8);
    w0_2 = (w0_3);
    if ((!(w0_0 > w0_3)))
        goto L_C024B00;
    if ((!(w0_1 > w0_2)))
        goto L_C024B00;
    w0_0 = *(float *)((v0_1 + v0_4));
    w0_3 = *(float *)((v0_2 + v0_4));
    w0_2 = (w0_0);
    w0_1 = (w0_3);
    if ((!(w0_3 > w0_0)))
        goto L_C024AD4;
    w0_0 = (((w0_1 - ((((struct o14_float *)(v0_2))->v))) - ((((struct oC_float *)(v0_1))->v))));
L_C024AE2:;
    w0_1 = (((struct o28_float *)(v0_0))->v);
    (((struct o28_float *)(v0_0))->v) = ((w0_0 - w0_2) + w0_1);
    w0_1 = (w0_1);
    if ((!(((((struct o8_float *)(v0_2))->v)) > ((((struct o8_float *)(v0_1))->v)))))
        goto L_C024AFC;
    v0_4 = (0x4);
    goto L_C024B50;
L_C024AFC:;
    v0_4 = (0x6);
    goto L_C024B50;
L_C024AD4:;
    w0_0 = (((w0_1 + ((((struct o14_float *)(v0_2))->v))) + ((((struct oC_float *)(v0_1))->v))));
    goto L_C024AE2;
L_C024B00:;
    if ((w0_1 > w0_0))
        goto L_C024B4A;
    if ((w0_1 > w0_2))
        goto L_C024B4A;
    w0_0 = (((struct o4_float *)(v0_1))->v);
    w0_3 = (((struct o4_float *)(v0_2))->v);
    w0_2 = (w0_3);
    w0_1 = (w0_0);
    if ((!(w0_3 > w0_0)))
        goto L_C024B20;
    w0_0 = (((w0_2 - ((((struct o10_float *)(v0_2))->v))) - ((((struct o10_float *)(v0_1))->v))));
L_C024B2C:;
    w0_2 = (((struct o24_float *)(v0_0))->v);
    (((struct o24_float *)(v0_0))->v) = ((w0_0 - w0_1) + w0_2);
    w0_1 = (w0_2);
    if ((!(((((struct o4_float *)(v0_2))->v)) > ((((struct o4_float *)(v0_1))->v)))))
        goto L_C024B46;
    v0_4 = (0x3);
    goto L_C024B50;
L_C024B46:;
    v0_4 = (0x2);
    goto L_C024B50;
L_C024B20:;
    w0_0 = (((w0_2 + ((((struct o10_float *)(v0_2))->v))) + ((((struct o10_float *)(v0_1))->v))));
    goto L_C024B2C;
L_C024B4A:;
    v0_4 = (0x1);
    goto L_C024B50;
L_C0249E8:;
    w0_1 = (w0_2);
    goto L_C0249EA;
L_C0249C4:;
    w0_1 = (w0_1);
    goto L_C0249C6;
}
