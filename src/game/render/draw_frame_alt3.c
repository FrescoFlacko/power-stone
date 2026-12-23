/* scene render per frame (cameras, split screen), then HUD (0c02ca74-0c02d774) */

/* named globals (symbols.txt) */
extern char g_obj_class_head[];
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
struct o5C_float {
    char p[0x5C];
    float v;
};
struct o60_float {
    char p[0x60];
    float v;
};
struct o64_float {
    char p[0x64];
    float v;
};
struct o68_float {
    char p[0x68];
    float v;
};
struct o98_float {
    char p[0x98];
    float v;
};
struct o9C_int {
    char p[0x9C];
    int v;
};
int mdl_set_mesh_clip_side(int);
int draw_object_shadow(int, float, float);
int draw_set_layer_lighting(int, float);
int nlSetLightColor(float, float, float);
int nlLoadMatrix(int, int, int, float, float, float);
int nlSelectMatrixStack(int);
int nl_set_cull_radius_scale(float);
int _slow_mvn(int);
int nl_model_compute_env_map_uvs(int);
int nlObjPut(int);
int nlObjPutTrnsl(int, float);
int nlObjPutUseViewMatrix(int);
int nlObjPutUseViewMatrixTrnsl(int, float);

int draw_object_classes(int a4)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
    register int R6;
    int R8;
    int R10;
    int R11;
    register float F4;
    register float F5;
    register float F6;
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
    v0_2 = a4;
    {
        struct mvb8 {
            char b[8];
        };
        *(struct mvb8 *)((((int)stk + 0) + 0x8)) = *(struct mvb8 *)(0xC149288);
    }
    v0_2 = *(int *)0xC4CFA70;
    v0_0 = ((((int)stk + 0) + 0x8));
    v0_1 = (v0_2);
    w0_0 = ((*(float *)((((*(signed char *)0xC7F3051) << 2) + 0xC14924C))));
    if ((v0_2 == 0))
        goto L_C02CF58;
    mdl_set_mesh_clip_side((*(int *)((v0_1 + 0x0))));
L_C02CF58:;
    *(unsigned char *)(((int)stk + 4)) = 0x0;
    nlSelectMatrixStack(0x1);
    R10 = (0x200);
    R11 = (0x400);
    R8 = (0x800);
    v0_1 = (0xC0DCD20);
    w0_1 = (0.75f);
    w0_2 = (1.0f);
    w0_3 = (1.5f);
L_C02D192:;
    v0_1 = *(signed char *)((v0_0 + (*(signed char *)(((int)stk + 4)))));
    v0_2 = (v0_1);
    if ((v0_1 == -1))
        goto L_C02D19E;
    v0_1 = ((*(int *)((((*(signed char *)((v0_0 + (*(signed char *)(((int)stk + 4)))))) << 2) +
                       0xC7E4070))));
L_C02D184:;
    if ((v0_1 == 0))
        goto L_C02D18C;
    if (!(((*(signed char *)((v0_1 + 0x0))) != 0)))
        goto L_C02D182;
    if (((*(signed char *)((v0_1 + 0x1))) != 0))
        goto L_C02CF96;
    goto L_C02D182;
L_C02D182:;
    v0_1 = ((*(int *)((v0_1 + 0x18))));
    goto L_C02D184;
L_C02CF96:;
    if ((((unsigned short)(*(short *)((v0_1 + 0x6))) & 128) == 0))
        goto L_C02CFA2;
    goto L_C02D182;
L_C02CFA2:;
    draw_set_layer_lighting((*(signed char *)((v0_1 + 0x5))), F4);
    if ((((unsigned short)(*(short *)((v0_1 + 0x6))) & R10) == 0))
        goto L_C02CFC0;
    nlSetLightColor(((((struct o60_float *)(v0_1))->v)), ((((struct o64_float *)(v0_1))->v)),
                    ((((struct o68_float *)(v0_1))->v)));
L_C02CFC0:;
    *(unsigned char *)(((int)stk + 0)) = 0x0;
L_C02D132:;
    if (((int)(*(signed char *)(((int)stk + 0))) >= (int)(*(signed char *)((v0_1 + 0x2DC)))))
        goto L_C02D140;
    v0_2 = *(int *)(((((*(signed char *)(((int)stk + 0))) << 2) + (0x2E0 + v0_1)) + 0x0));
    v0_3 = (v0_2);
    if (!(((*(signed char *)((v0_2 + 0x0))) != 0)))
        goto L_C02D12C;
    nlLoadMatrix((v0_3 + 0x50), 0x0, R6, F4, F5, F6);
    v0_2 = (0x9C);
    if ((((((struct o9C_int *)(v0_3))->v)) != 0))
        goto L_C02D036;
    goto L_C02D12C;
L_C02D12C:;
    *(unsigned char *)(((int)stk + 0)) = ((*(signed char *)(((int)stk + 0))) + 0x1);
    goto L_C02D132;
L_C02D036:;
    if (((int)(*(int *)(((*(int *)((v0_3 + v0_2))) + 0x0))) < 0))
        goto L_C02D12C;
    if ((((unsigned short)(*(short *)((v0_3 + 0x2))) & 0x1000) == 0))
        goto L_C02D050;
    nl_set_cull_radius_scale(((((struct o98_float *)(v0_3))->v)));
L_C02D050:;
    mdl_set_mesh_clip_side(((((struct o9C_int *)(v0_3))->v)));
    v0_4 = *(short *)((v0_3 + 0x2));
    v0_2 = ((unsigned short)v0_4);
    if ((((unsigned short)v0_4 & 0x100) == 0))
        goto L_C02D0BA;
    if ((((unsigned short)(*(short *)((v0_3 + 0x2))) & R8) == 0))
        goto L_C02D070;
    nl_model_compute_env_map_uvs(((((struct o9C_int *)(v0_3))->v)));
L_C02D070:;
    if ((((unsigned short)(*(short *)((v0_3 + 0x2))) & R10) == 0))
        goto L_C02D086;
    nlSetLightColor(((((struct o44_float *)(v0_3))->v)), ((((struct o48_float *)(v0_3))->v)),
                    ((((struct o4C_float *)(v0_3))->v)));
L_C02D086:;
    if ((((unsigned short)(*(short *)((v0_3 + 0x2))) & R11) == 0))
        goto L_C02D096;
    v0_2 = (0x9C);
    F4 = (((((struct o40_float *)(v0_3))->v)));
L_C02D0A4:;
    nlObjPutTrnsl((*(int *)((v0_3 + v0_2))), F4);
    goto L_C02D12C;
L_C02D096:;
    if ((((unsigned short)(*(short *)((v0_1 + 0x6))) & R11) == 0))
        goto L_C02D0AE;
    v0_2 = (0x9C);
    F4 = (((((struct o5C_float *)(v0_1))->v)));
    goto L_C02D0A4;
L_C02D0AE:;
    nlObjPut(((((struct o9C_int *)(v0_3))->v)));
    goto L_C02D12C;
L_C02D0BA:;
    if (((v0_2 & R8) == 0))
        goto L_C02D0C6;
    nl_model_compute_env_map_uvs(((((struct o9C_int *)(v0_3))->v)));
L_C02D0C6:;
    if ((((unsigned short)(*(short *)((v0_3 + 0x2))) & R10) == 0))
        goto L_C02D0DC;
    nlSetLightColor(((((struct o44_float *)(v0_3))->v)), ((((struct o48_float *)(v0_3))->v)),
                    ((((struct o4C_float *)(v0_3))->v)));
L_C02D0DC:;
    if ((((unsigned short)(*(short *)((v0_3 + 0x2))) & R11) == 0))
        goto L_C02D10C;
    v0_2 = (0x9C);
    F4 = (((((struct o40_float *)(v0_3))->v)));
L_C02D11A:;
    nlObjPutUseViewMatrixTrnsl((*(int *)((v0_3 + v0_2))), F4);
    goto L_C02D12C;
L_C02D10C:;
    if ((((unsigned short)(*(short *)((v0_1 + 0x6))) & R11) == 0))
        goto L_C02D124;
    v0_2 = (0x9C);
    F4 = (((((struct o5C_float *)(v0_1))->v)));
    goto L_C02D11A;
L_C02D124:;
    nlObjPutUseViewMatrix(((((struct o9C_int *)(v0_3))->v)));
    goto L_C02D12C;
L_C02D140:;
    v0_3 = *(signed char *)(((int)stk + 4));
    v0_2 = (v0_3);
    if (((int)v0_3 < 0))
        goto L_C02D182;
    if (((int)v0_2 > (int)0x1))
        goto L_C02D182;
    v0_3 = *(signed char *)((v0_1 + 0x30F));
    v0_2 = (v0_3);
    if ((v0_3 == 1))
        goto L_C02D166;
    if ((v0_2 == 2))
        goto L_C02D16E;
    if ((v0_2 == 3))
        goto L_C02D174;
    if ((v0_2 == 4))
        goto L_C02D17A;
    goto L_C02D182;
L_C02D17A:;
    F4 = (w0_3);
    F5 = (w0_0);
L_C02D17E:;
    draw_object_shadow(v0_1, F4, F5);
    goto L_C02D182;
L_C02D174:;
    F4 = (w0_2);
    F5 = (w0_0);
    goto L_C02D17E;
L_C02D16E:;
    F4 = (w0_1);
    F5 = (w0_0);
    goto L_C02D17E;
L_C02D166:;
    F4 = (0.25f);
    F5 = (w0_0);
    goto L_C02D17E;
L_C02D18C:;
    *(unsigned char *)(((int)stk + 4)) = ((*(signed char *)(((int)stk + 4))) + 0x1);
    goto L_C02D192;
L_C02D19E:;
    return v0_2;
}
