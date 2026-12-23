/* hit box data converters, per-frame object lists, hit edit draw (0c02380c-0c023bf4) */

struct o10_float {
    char p[0x10];
    float v;
};
struct o14_float {
    char p[0x14];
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

int hit_side_cylinder_box(int a4, int a5, float f4, float f5, float f6, float f7, float f8, float f9,
                 float f10)
{
    int stk[7];
    register float u0;
    register float u1;
    register float u2;
    register float u3;
    register float u4;
    register float u6;
    register float u7;
    register float u8;
    register float u9;
    register float u10;
    register float u12;
    register float u13;
    register float u14;
    register float u15;
    register float u16;
    register float t18;
    register float u19;
    register float u52;
    float u20;
    register int t76;
    float u53;

    u0 = *(float *)((a4 + 0x0));
    u1 = *(float *)((a5 + 0x0));
    u2 = (((struct oC_float *)(a4))->v);
    u3 = (((struct oC_float *)(a5))->v);
    u4 = (u0 - u1);
    if (0.0f > (u0 - u1)) {
        u4 = (u1 - u0);
    }
    (((struct o10_float *)(((int)stk + 0)))->v) = ((u3 + u2) - u4);
    u6 = (((struct oC_float *)(a4))->v);
    u7 = (((struct o14_float *)(a5))->v);
    u8 = (((struct o8_float *)(a4))->v);
    u9 = (((struct o8_float *)(a5))->v);
    u10 = (u8 - u9);
    if (0.0f > (u8 - u9)) {
        u10 = (u9 - u8);
    }
    (((struct o8_float *)((((int)stk + 0) + 0x10)))->v) = ((u7 + u6) - u10);
    u12 = (((struct o4_float *)(a4))->v);
    *(float *)(((int)stk + 0)) = u12;
    u13 = (((struct o10_float *)(a4))->v);
    *(float *)(((int)stk + 12)) = u13;
    u14 = *(float *)(((int)stk + 0));
    u15 = (((struct o4_float *)(a5))->v);
    *(float *)(((int)stk + 8)) = u15;
    u16 = (((struct o10_float *)(a5))->v);
    *(float *)(((int)stk + 4)) = u16;
    t18 = math_interval_overlap((u16 + (*(float *)(((int)stk + 8)))), (u15 - u16), (u13 + u14),
                                (u12 - u13), f8, f9, f10);
    (((struct o4_float *)((((int)stk + 0) + 0x10)))->v) = t18;
    u19 = (((struct o10_float *)(((int)stk + 0)))->v);
    if (!(u19 > t18) && (u20 = (((struct o8_float *)((((int)stk + 0) + 0x10)))->v), !(u19 > u20))) {
        t76 = 0x7;
        if ((*(float *)((a5 + 0x0))) > (*(float *)((a4 + 0x0)))) {
            t76 = 0x5;
        }
    } else {
        u52 = (((struct o8_float *)((((int)stk + 0) + 0x10)))->v);
        if ((((((struct o10_float *)(((int)stk + 0)))->v)) > u52) &&
            (u53 = (((struct o4_float *)((((int)stk + 0) + 0x10)))->v), u53 > u52)) {
            t76 = 0x6;
            if (((((struct o8_float *)(a5))->v)) > ((((struct o8_float *)(a4))->v))) {
                t76 = 0x4;
            }
        } else {
            t76 = 0x2;
            if (((((struct o4_float *)(a5))->v)) > ((((struct o4_float *)(a4))->v))) {
                t76 = 0x3;
            }
        }
    }
    return t76;
}
