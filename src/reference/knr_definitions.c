/* REFERENCE ONLY, not built: behaviour C of six functions that also have matching C (the file is named above each one).
   Their matching definitions are in the K&R style, which tools/5-generated/audit_equivalent.py does not read, and it
   refuses a function of tests/equivalent.txt it finds no C for. Delete this file once that tool reads K&R definitions. */

struct o101_uchar {
    char p[0x101];
    unsigned char v;
};
struct o102_uchar {
    char p[0x102];
    unsigned char v;
};
struct o105_uchar {
    char p[0x105];
    unsigned char v;
};
struct o107_uchar {
    char p[0x107];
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
struct o28_float {
    char p[0x28];
    float v;
};
struct o2D4_float {
    char p[0x2D4];
    float v;
};
struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct o308_uchar {
    char p[0x308];
    unsigned char v;
};
struct o40_float {
    char p[0x40];
    float v;
};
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
struct oC_float {
    char p[0xC];
    float v;
};
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
int obj_create(int, int, int, int);
int obj_part_set_model(int, int, int);
int obj_set_record_char(int, int);
int pl_angle_to_opponent(int);
float math_rand_float(void);
float math_cos_angle16(int);
float math_sin_angle16(int);
int thunk_math_mat_get_translate(int, int);

/* 0x0C03B86C, built in rouge_spark_spawn.c */
int fx_spawn_rouge_spark_burst(int a4)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = ((int (*)(int, int, int, int))obj_create)(0x5, 0x1, 0x1, 0x0);
    if (t0 == 0) {
    } else {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned short *)((t0 + 0x6)) = 0x1F;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned int *)((t0 + 0x10)) = 0xC03BA7A;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x20)) = *(struct mv3 *)((a4 + 0x20));
        }
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x2C)) = *(struct mv3 *)((a4 + 0x2C));
        }
        (((struct o58_float *)(t0))->v) = 0.099999994f;
        (((struct o54_float *)(t0))->v) = 0.099999994f;
        (((struct o50_float *)(t0))->v) = 0.099999994f;
        t1 = *(signed char *)((a4 + 0x3));
        thunk_math_mat_get_translate(
            (((((unsigned short)((unsigned short)t1 * (unsigned short)0x72D0) + 0xC7E40C4) +
               0x300) +
              (short)((short)(*(signed char *)((
                          ((unsigned short)((unsigned short)t1 * (unsigned short)0x72D0) +
                           0xC7E40C4) +
                          0x71F1))) *
                      (short)0xDC0)) +
             0x840),
            t0 + 0x20);
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x23F;
        t1 = (int)((unsigned int)(math_rand_float() * 255.0f) % 16u);
        t2 = *(signed char *)((a4 + 0x3));
        obj_part_set_model(((((struct o2E0_int *)(t0))->v)),
                           ((signed char)((((t2 << 1) + t2) << 2) << 1) + 0xC6002D0), (t1 + 0xA));
        (((struct o1C_float *)(((((struct o2E0_int *)(t0))->v))))->v) =
            ((((struct o50_float *)(t0))->v));
        (((struct o20_float *)(((((struct o2E0_int *)(t0))->v))))->v) =
            ((((struct o54_float *)(t0))->v));
        (((struct o24_float *)(((((struct o2E0_int *)(t0))->v))))->v) =
            ((((struct o58_float *)(t0))->v));
        (((struct o40_float *)(((((struct o2E0_int *)(t0))->v))))->v) = 1.0f;
        (((struct o44_float *)(((((struct o2E0_int *)(t0))->v))))->v) = 1.0f;
        (((struct o48_float *)(((((struct o2E0_int *)(t0))->v))))->v) = 1.0f;
        (((struct o4C_float *)(((((struct o2E0_int *)(t0))->v))))->v) = 1.0f;
        *(unsigned int *)((t0 + 0x1C)) = a4;
    }
    return t0;
}

/* 0x0C03C904, built in rouge_joint_flame.c */
int fx_spawn_rouge_joint_flame(int a4, int a5)
{
    int stk[2];
    register int t0;
    register int t20;
    register int t4;
    register int t11;
    register float u16;

    *(unsigned char *)(((int)stk + 0)) = a5;
    t0 = ((int (*)(int, int, int, int))obj_create)(0x5, 0x1, 0x1, 0x0);
    t20 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)((a4 + 0x3)));
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned short *)((t0 + 0x6)) = 0xF;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned int *)((t0 + 0x10)) = 0xC03CA16;
        (((struct o58_float *)(t0))->v) = 1.0f;
        (((struct o54_float *)(t0))->v) = 1.0f;
        (((struct o50_float *)(t0))->v) = 1.0f;
        *(unsigned int *)((t0 + 0x1C)) = a4;
        *(unsigned char *)((t0 + 0x4)) = (*(signed char *)(((int)stk + 0)));
        t4 = *(signed char *)(((*(int *)((a4 + 0x1C))) + 0x3));
        *(unsigned int *)(((int)stk + 4)) =
            ((unsigned short)((unsigned short)t4 * (unsigned short)0x72D0) + 0xC7E40C4);
        thunk_math_mat_get_translate(
            (((((unsigned short)((unsigned short)t4 * (unsigned short)0x72D0) + 0xC7E40C4) +
               0x300) +
              (short)((short)(*(signed char *)((
                          ((unsigned short)((unsigned short)t4 * (unsigned short)0x72D0) +
                           0xC7E40C4) +
                          0x71F1))) *
                      (short)0xDC0)) +
             0x2C0),
            t0 + 0x20);
        (((struct o24_float *)(t0))->v) = (((((struct o24_float *)(t0))->v)) + 50.0f);
        *(unsigned int *)((t0 + 0x30)) =
            (((((*(signed char *)(((int)stk + 0))) << 8) << 2) << 2) << 2);
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x1F;
        t11 = *(signed char *)((a4 + 0x3));
        obj_part_set_model(((((struct o2E0_int *)(t0))->v)),
                           ((signed char)((((t11 << 1) + t11) << 2) << 1) + 0xC6002D0), 0x9);
        u16 = *(float *)0xC03CA68;
        (((struct o1C_float *)(((((struct o2E0_int *)(t0))->v))))->v) = u16;
        (((struct o20_float *)(((((struct o2E0_int *)(t0))->v))))->v) = u16;
        (((struct o24_float *)(((((struct o2E0_int *)(t0))->v))))->v) = u16;
        t20 = 0x24;
    }
    return t20;
}

/* 0x0C0C2A20, built in shot29_rouge.c */
int fx_spawn_29(int a4, int a5, int a6)
{
    int stk[4];
    register int t0;
    register int t5;
    register int t11;
    register float u12;
    register float u13;
    register float u20;
    register int t25;
    register int t30;

    *(unsigned int *)(((int)stk + 8)) = a4;
    *(unsigned char *)(((int)stk + 4)) = a5;
    *(unsigned char *)(((int)stk + 0)) = a6;
    t0 = obj_create(0x1, 0x1, 0x1, 0x0);
    if (t0 == 0) {
        return t0;
    }
    *(unsigned char *)((t0 + 0x0)) = 0x1;
    *(unsigned char *)((t0 + 0x3)) = (*(signed char *)(((*(int *)(((int)stk + 8))) + 0x3)));
    *(unsigned char *)((t0 + 0x4)) = (*(signed char *)(((int)stk + 4)));
    *(unsigned short *)((t0 + 0x6)) = 0x1F;
    *(unsigned char *)((t0 + 0x5)) = 0x19;
    *(unsigned int *)((t0 + 0x10)) = 0xC0C2C6A;
    t5 = pl_angle_to_opponent(
        ((unsigned short)((unsigned short)(*(signed char *)((t0 + 0x3))) * (unsigned short)0x72D0) +
         0xC7E40C4));
    t11 = *(signed char *)(((int)stk + 0));
    u12 = (float)(((short)t11 * (short)0x96) + 0xC8);
    u13 = ((((struct o20_float *)(((unsigned short)((unsigned short)(*(signed char *)((t0 + 0x3))) *
                                                    (unsigned short)0x72D0) +
                                   0xC7E40C4)))
                ->v));
    u13 =
        u13 +
        u12 *
            (math_sin_angle16(
                (unsigned short)((((((*(signed char *)((t0 + 0x4))) << 8) << 2) << 2) << 1) + t5)));
    (((struct oC_float *)(((int)stk + 0)))->v) = (float)(((short)t11 * (short)0x96) + 0xC8);
    (((struct o20_float *)(t0))->v) = u13;
    u20 = ((((struct o28_float *)(((unsigned short)((unsigned short)(*(signed char *)((t0 + 0x3))) *
                                                    (unsigned short)0x72D0) +
                                   0xC7E40C4)))
                ->v));
    u20 =
        u20 +
        (*(float *)(((int)stk + 12))) *
            (math_cos_angle16(
                (unsigned short)((((((*(signed char *)((t0 + 0x4))) << 8) << 2) << 2) << 1) + t5)));
    (((struct o28_float *)(t0))->v) = u20;
    (((struct o24_float *)(t0))->v) =
        ((((struct o2D4_float *)((0xC7E40C4 +
                                  (unsigned short)((unsigned short)(*(signed char *)((t0 + 0x3))) *
                                                   (unsigned short)0x72D0))))
              ->v));
    {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)((t0 + 0x50)) = *(struct mv3 *)(0xC1531C0);
    }
    (((struct oEC_ushort *)(t0))->v) = 0x0;
    (((struct o105_uchar *)(t0))->v) = 0x1;
    (((struct o107_uchar *)(t0))->v) = 0x1;
    *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
    *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x1F;
    t25 = *(signed char *)((t0 + 0x3));
    obj_part_set_model(((((struct o2E0_int *)(t0))->v)),
                       ((signed char)((((t25 << 1) + t25) << 2) << 1) + 0xC6002D0), 0x1D);
    t30 = (((struct o2E0_int *)(t0))->v);
    (((struct o24_float *)(t30))->v) = 1.0f;
    (((struct o20_float *)(t30))->v) = 1.0f;
    (((struct o1C_float *)(t30))->v) = 1.0f;
    (((struct o101_uchar *)(t0))->v) = 0x5;
    (((struct o102_uchar *)(t0))->v) = 0x5;
    *(unsigned char *)(((0x308 + t0) + 0x1)) = 0x0;
    (((struct o308_uchar *)(t0))->v) = 0x0;
    *(unsigned char *)(((0x308 + t0) + 0x2)) = (*(signed char *)(((int)stk + 0)));
    return obj_set_record_char(t0, 0x7C);
}

/* 0x0C01181C, built in vmu_save_load.c */
int vmu_write_vmgame_file(int a4, int a5)
{
    int stk[8];

    *(unsigned int *)(((int)stk + 8)) = a4;
    *(unsigned char *)0xC15CE08 = a5;
    syRtcGetDate((((int)stk + 8) + 0xC));
    *(unsigned short *)(((int)stk + 12)) = (*(short *)(((int)stk + 20)));
    *(unsigned char *)(((int)stk + 14)) = (*(signed char *)(((int)stk + 22)));
    *(unsigned char *)(((int)stk + 15)) = (*(signed char *)(((int)stk + 23)));
    *(unsigned char *)(((int)stk + 16)) = (*(signed char *)(((int)stk + 24)));
    *(unsigned char *)(((int)stk + 17)) = (*(signed char *)(((int)stk + 25)));
    *(unsigned char *)(((int)stk + 18)) = (*(signed char *)(((int)stk + 26)));
    *(unsigned char *)(((int)stk + 19)) = (*(signed char *)(((int)stk + 27)));
    *(int *)((int)stk + 4) = 0x800000FF;
    *(int *)((int)stk + 0) = (((int)stk + 4) + 0x8);
    return (buSaveExecFile((*(int *)(((int)stk + 8))), 0xC116220, 0xC15C408, 0x80,
                           (((int)stk + 4) + 0x8), 0x800000FF));
}

/* 0x0C011C2E, built in vmu_save_load.c */
int vmu_rewrite_vmgame_data(int a4, int a5)
{
    *(unsigned char *)0xC352240 = a5;
    return (buRewriteExecFile(a4, 0xC116220, 0xC352240, 0x5, 0x1));
}

/* 0x0C101B1C, built in vmsfs_init.c */
int vmsfs_init_work_new(int a4)
{
    register int t0;

    t0 = *(int *)0xC80DBC4;
    if (a4 != 15) {
        if (a4 != 33) {
            if (a4 != 65) {
                if (a4 != 122) {
                    return 0xFFFFFF00;
                }
                *(unsigned int *)((t0 + 0x4)) = 0x3;
                return 0x0;
            }
            *(unsigned int *)((t0 + 0x4)) = 0x2;
            return 0x0;
        }
        *(unsigned int *)((t0 + 0x4)) = 0x1;
        return 0x0;
    }
    *(unsigned int *)((t0 + 0x4)) = 0x0;
    return 0x0;
}
