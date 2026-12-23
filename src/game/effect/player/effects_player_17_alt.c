/* player-bound effect objects (layer 1): spawn + update pairs for transform/power/hit effects (0c0bc690-0c0bcc64) */

struct o105_uchar {
    char p[0x105];
    unsigned char v;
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
struct o38_float {
    char p[0x38];
    float v;
};
struct o3C_float {
    char p[0x3C];
    float v;
};
struct o40_float {
    char p[0x40];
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
int game_should_end_effects(void);
int obj_destroy(int);

int fx_update_17(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register float F2;
    register float F3;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register float w0_0;
    v0_0 = a4;
    v0_1 = (game_should_end_effects()) != 1;
    v0_0 = (v0_0);
    if (v0_1)
        goto L_C0BCB56;
    *(unsigned char *)((v0_0 + 0x8)) = 0xFFFFFFFF;
L_C0BCB56:;
    v0_2 = *(signed char *)((v0_0 + 0x8));
    v0_1 = (v0_2);
    if ((v0_2 == 0))
        goto L_C0BCB6C;
    if ((v0_1 == 1))
        goto L_C0BCB96;
    if ((v0_1 == 2))
        goto L_C0BCB6C;
    if ((v0_1 == 3))
        goto L_C0BCB96;
    return obj_destroy(v0_0);
L_C0BCB96:;
    *(unsigned char *)(((0x105 + v0_0) + 0x2)) = 0x2;
    *(unsigned char *)(((0x105 + v0_0) + 0x1)) = 0x2;
    (((struct o105_uchar *)(v0_0))->v) = 0x2;
    v0_2 = *(signed char *)((v0_0 + 0x9));
    v0_1 = (v0_2);
    if ((v0_2 == 0))
        goto L_C0BCBB0;
    if ((v0_1 == 1))
        goto L_C0BCBD4;
L_C0BCBFC:;
    (((struct o20_float *)(v0_0))->v) =
        (((((struct o20_float *)(v0_0))->v)) + ((((struct o38_float *)(v0_0))->v)));
    (((struct o28_float *)(v0_0))->v) =
        (((((struct o28_float *)(v0_0))->v)) + ((((struct o40_float *)(v0_0))->v)));
    (((struct o24_float *)(v0_0))->v) =
        (((((struct o24_float *)(v0_0))->v)) + ((((struct o3C_float *)(v0_0))->v)));
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_1 + 0x10)) = ((*(int *)((v0_1 + 0x10))) + 0x200);
    v0_1 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_1 + 0x14)) = ((*(int *)((v0_1 + 0x14))) + 0x200);
    v0_0 = (((struct o2E0_int *)(v0_0))->v);
    *(unsigned int *)((v0_0 + 0x18)) = ((*(int *)((v0_0 + 0x18))) + 0x200);
    v0_1 = (0x2E0);
    return v0_1;
L_C0BCBD4:;
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    (((struct o40_float *)(((((struct o2E0_int *)(v0_0))->v))))->v) = ((float)v0_1 / 4.0f);
    w0_0 = (0.0f);
    FPUL_ = (v0_1);
    if ((((float)v0_1 / 4.0f) > 0.0f))
        goto L_C0BCBF4;
    *(unsigned char *)((v0_0 + 0x8)) = 0xA;
L_C0BCBF4:;
    (((struct oEC_ushort *)(v0_0))->v) = (((((struct oEC_short *)(v0_0))->v)) - 1);
    goto L_C0BCBFC;
L_C0BCBB0:;
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_1 - 1);
    if (((short)(v0_1 - 1) != 0))
        goto L_C0BCBFC;
L_C0BCBBE:;
    (((struct oEC_ushort *)(v0_0))->v) = 0x4;
    *(unsigned char *)((v0_0 + 0x9)) = ((*(signed char *)((v0_0 + 0x9))) + 0x1);
    goto L_C0BCBFC;
L_C0BCB6C:;
    v0_2 = *(signed char *)((v0_0 + 0x9));
    v0_1 = (v0_2);
    if ((v0_2 == 0))
        goto L_C0BCB7A;
    if ((v0_1 == 1))
        goto L_C0BCBD4;
    goto L_C0BCBFC;
L_C0BCB7A:;
    v0_1 = (((struct oEC_short *)(v0_0))->v);
    (((struct oEC_ushort *)(v0_0))->v) = (v0_1 - 1);
    if (((short)(v0_1 - 1) != 0))
        goto L_C0BCBFC;
    *(unsigned char *)(((0x105 + v0_0) + 0x2)) = 0x1;
    *(unsigned char *)(((0x105 + v0_0) + 0x1)) = 0x1;
    (((struct o105_uchar *)(v0_0))->v) = 0x1;
    goto L_C0BCBBE;
}
