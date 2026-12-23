/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c0454b4-0c04571c) */

/* named globals (symbols.txt) */
extern char g_res_kyoutsuu[];
struct o0_float {
    float v;
};
struct o118_uint {
    char p[0x118];
    unsigned int v;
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
struct o4_float {
    char p[0x4];
    float v;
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
struct o8_float {
    char p[0x8];
    float v;
};
struct oC_float {
    char p[0xC];
    float v;
};
int obj_create(int, int, int, int);
int obj_part_set_model(int, int, int);
extern int _quick_odd_mvn();
struct o44_float {
    char p[0x44];
    float v;
};
struct o48_float {
    char p[0x48];
    float v;
};
struct o4C_float {
    char p[0x4C];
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
int obj_destroy(int, int, int, int);

void fx_spawn_item_grow_shrink(int a4, int a5)
{
    int stk[2];
    register int t0;
    register int t2;
    register int t3;
    register float u7;
    register int t9;
    register float u12;

    *(unsigned int *)(((int)stk + 0)) = a4;
    *(unsigned char *)(((int)stk + 4)) = a5;
    t0 = obj_create(0x6, 0x1, 0x2, 0x0);
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = 0x2;
        *(unsigned short *)((t0 + 0x6)) = 0x21;
        *(unsigned char *)((t0 + 0x5)) = 0x20;
        *(unsigned int *)((t0 + 0x10)) = 0xC045592;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x20)) = *(struct mv3 *)((*(int *)(((int)stk + 0))));
        }
        (((struct o118_uint *)(t0))->v) = 0x0;
        *(unsigned int *)((t0 + 0x34)) = 0x0;
        *(unsigned int *)((t0 + 0x30)) = 0x0;
        *(unsigned int *)((t0 + 0x2C)) = 0x0;
        (((struct o58_float *)(t0))->v) = 1.0f;
        (((struct o54_float *)(t0))->v) = 1.0f;
        (((struct o50_float *)(t0))->v) = 1.0f;
        t2 = (((struct o2E0_int *)(t0))->v);
        t3 = *(signed char *)(((int)stk + 4));
        *(unsigned char *)(((int)stk + 0)) = (t3 << 1);
        obj_part_set_model(t2, 0xC4CFA68, ((t3 << 1) + 0x6F));
        *(unsigned char *)((t2 + 0x0)) = 0x1;
        (((struct oC_float *)(t2))->v) = ((((struct o0_float *)0xC045604)->v));
        *(unsigned short *)((t2 + 0x2)) = 0x19;
        u7 = (((struct o4_float *)0xC045604)->v);
        (((struct o24_float *)(t2))->v) = u7;
        (((struct o20_float *)(t2))->v) = u7;
        (((struct o1C_float *)(t2))->v) = u7;
        t9 = (((struct o2E4_int *)(t0))->v);
        obj_part_set_model(t9, 0xC4CFA68, ((*(signed char *)(((int)stk + 0))) + 0x70));
        *(unsigned char *)((t9 + 0x0)) = 0x1;
        (((struct oC_float *)(t9))->v) = ((((struct o8_float *)0xC045604)->v));
        *(unsigned short *)((t9 + 0x2)) = 0x211;
        u12 = (((struct o4_float *)0xC045604)->v);
        (((struct o24_float *)(t9))->v) = u12;
        (((struct o20_float *)(t9))->v) = u12;
        (((struct o1C_float *)(t9))->v) = u12;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t9 + 0x44)) = *(struct mv3 *)(0xC14A66C);
        }
    }
}

int fx_tick_item_grow_shrink(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register int R9;
    register int R12;
    register int R13;
    register int R14;
    register float F2;
    register float F3;
    register float F5;
    register float F10;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register float w0_0;
    v0_0 = a4;
    v0_5 = *(signed char *)((v0_0 + 0x8));
    v0_2 = (v0_5);
    v0_4 = (((((struct o2E0_int *)(v0_0))->v)));
    v0_3 = ((*(int *)(((0x2E0 + v0_0) + 0x4))));
    v0_1 = (0x2);
    if ((v0_5 == 0))
        goto L_C0455BA;
    if ((v0_2 == 1))
        goto L_C0455C6;
    if ((v0_2 != 2))
        goto L_C0455AE;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_2 = ((v0_1 + 0x1));
L_C045708:;
    return v0_2;
L_C0455AE:;
    if ((v0_2 != 3))
        goto L_C0455B6;
    return obj_destroy(v0_0, v0_4, v0_3, v0_1);
L_C0455B6:;
    goto L_C045708;
L_C0455C6:;
    *(unsigned int *)((v0_4 + 0x18)) = (unsigned short)((*(int *)((v0_4 + 0x18))) + 0xF8E4);
    v0_5 = *(signed char *)((v0_0 + 0x9));
    v0_2 = (v0_5);
    w0_0 = (0.099999994f);
    if ((v0_5 == 0))
        goto L_C04561C;
    if ((v0_2 == 1))
        goto L_C04564A;
    if (!((v0_2 == 2)))
        goto L_C04567A;
    v0_1 = ((v0_1 - 1));
    goto L_C04567A;
L_C04567A:;
    (((struct o1C_float *)(v0_3))->v) = (((((struct o1C_float *)(v0_3))->v)) + w0_0);
    (((struct o20_float *)(v0_3))->v) = (((((struct o20_float *)(v0_3))->v)) + w0_0);
    (((struct o24_float *)(v0_3))->v) = (((((struct o24_float *)(v0_3))->v)) + w0_0);
    v0_4 = *(signed char *)((v0_0 + 0xA));
    v0_2 = (v0_4);
    if ((v0_4 == 0))
        goto L_C0456A4;
    if ((v0_2 == 1))
        goto L_C0456BA;
    if (!((v0_2 == 2)))
        goto L_C0456EE;
    v0_1 = ((v0_1 - 1));
    goto L_C0456EE;
L_C0456EE:;
    if ((v0_1 != 0))
        goto L_C045708;
    v0_1 = *(signed char *)((v0_0 + 0x8));
    *(unsigned char *)((v0_0 + 0x8)) = (v0_1 + 0x1);
    v0_2 = ((v0_1 + 0x1));
    goto L_C045708;
L_C0456BA:;
    (((struct o44_float *)(v0_3))->v) = (((((struct o44_float *)(v0_3))->v)) - 0.125f);
    (((struct o48_float *)(v0_3))->v) = (((((struct o48_float *)(v0_3))->v)) - 0.125f);
    (((struct o4C_float *)(v0_3))->v) = (((((struct o4C_float *)(v0_3))->v)) - 0.125f);
    v0_2 = (0x44);
    if ((((((struct o44_float *)(v0_3))->v)) > 0.0f))
        goto L_C0456EE;
    v0_2 = *(signed char *)((v0_0 + 0xA));
    *(unsigned char *)((v0_0 + 0xA)) = (v0_2 + 0x1);
    *(unsigned char *)((v0_3 + 0x0)) = 0x0;
    v0_2 = ((v0_2 + 0x1));
    goto L_C0456EE;
L_C0456A4:;
    v0_3 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_3 - 1);
    v0_2 = (0xEC);
    if (((short)(v0_3 - 1) != 0))
        goto L_C0456EE;
    v0_2 = *(signed char *)((v0_0 + 0xA));
    *(unsigned char *)((v0_0 + 0xA)) = (v0_2 + 0x1);
    v0_2 = ((v0_2 + 0x1));
    goto L_C0456EE;
L_C04564A:;
    (((struct o1C_float *)(v0_4))->v) = (((((struct o1C_float *)(v0_4))->v)) - w0_0);
    (((struct o20_float *)(v0_4))->v) = (((((struct o20_float *)(v0_4))->v)) - w0_0);
    (((struct o24_float *)(v0_4))->v) = (((((struct o24_float *)(v0_4))->v)) - w0_0);
    if ((((((struct o1C_float *)(v0_4))->v)) > 0.0f))
        goto L_C04567A;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    *(unsigned char *)((v0_4 + 0x0)) = 0x0;
    goto L_C04567A;
L_C04561C:;
    (((struct o1C_float *)(v0_4))->v) = (((((struct o1C_float *)(v0_4))->v)) + 0.333333313f);
    (((struct o20_float *)(v0_4))->v) = (((((struct o20_float *)(v0_4))->v)) + 0.333333313f);
    (((struct o24_float *)(v0_4))->v) = (((((struct o24_float *)(v0_4))->v)) + 0.333333313f);
    if ((1.0f > ((((struct o1C_float *)(v0_4))->v))))
        goto L_C04567A;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    goto L_C04567A;
L_C0455BA:;
    *(unsigned char *)((v0_0 + 0x8)) = ((*(signed char *)((v0_0 + 0x8))) + 0x1);
    (((struct oEC_ushort *)(v0_0))->v) = 0x1;
    goto L_C0455C6;
}
