/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c046360-0c046798) */

/* named globals (symbols.txt) */
int fx_spawn_hitreact_rubble(int a4);
extern char g_camera_pos[];
extern char g_res_kyoutsuu[];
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
struct o34_float {
    char p[0x34];
    float v;
};
int obj_create(int, int, int);
int obj_part_set_model(int, int, int);
float math_rand_float(void);
int _modlu(void);
int _quick_odd_mvn(void);
int memset(int, int, int);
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
struct oF0_short {
    char p[0xF0];
    short v;
};
struct oF0_ushort {
    char p[0xF0];
    unsigned short v;
};
struct oF2_short {
    char p[0xF2];
    short v;
};
struct oF2_ushort {
    char p[0xF2];
    unsigned short v;
};
int fx_spawn_dark_smoke_puff(int, int);
int obj_destroy(int);
int math_vec3_sub(int, int, int);
int obj_part_change_model(int, int, int);
int math_vec3_normalize_fast(int);
int _modls(int);
int thunk_math_mat_get_translate(int, int);


int fx_tick_hitreact_rubble(int a4)
{
    int stk[4];
    register int t0;
    register int t3;
    register int t4;
    register int t13;
    register int t27;
    register int t32;
    register int t58;
    register int t60;
    register int t74;
    register int t89;
    register int t124;
    int t2;
    int t28;
    register int t127;

    t0 = *(int *)((a4 + 0x1C));
    if (((*(signed char *)((t0 + 0x71DD))) == 21) && (t2 = *(signed char *)((t0 + 0x9)), t2 == 1)) {
        t3 = (((struct o2E0_int *)(a4))->v);
        t4 = *(signed char *)((a4 + 0x3));
        *(unsigned int *)(((int)stk + 0)) =
            ((unsigned short)((unsigned short)t4 * (unsigned short)0x72D0) + 0xC7E40C4);
        thunk_math_mat_get_translate(
            (((((unsigned short)((unsigned short)t4 * (unsigned short)0x72D0) + 0xC7E40C4) +
               0x300) +
              (short)((short)(*(signed char *)((
                          ((unsigned short)((unsigned short)t4 * (unsigned short)0x72D0) +
                           0xC7E40C4) +
                          0x71F1))) *
                      (short)0xDC0)) +
             0x160),
            (t3 + 0x4));
        math_vec3_sub((((int)stk + 0) + 0x4), (((((struct o2E0_int *)(a4))->v)) + 0x4), 0xC7F2AB4);
        math_vec3_normalize_fast((((int)stk + 0) + 0x4));
        *(float *)(((int)stk + 4)) = ((*(float *)(((int)stk + 4))) * 30.0f);
        *(float *)(((int)stk + 8)) = ((*(float *)(((int)stk + 8))) * 30.0f);
        *(float *)(((int)stk + 12)) = ((*(float *)(((int)stk + 12))) * 30.0f);
        t13 = (((struct o2E0_int *)(a4))->v);
        *(unsigned int *)(((int)stk + 0)) = t13;
        math_vec3_sub(((*(int *)(((int)stk + 0))) + 0x4), (t13 + 0x4), (((int)stk + 0) + 0x4));
        if (((*(int *)0xC7F307C) & 7) == 0) {
            fx_spawn_dark_smoke_puff(
                (*(signed char *)((a4 + 0x3))),
                ((*(int *)((((((((struct oF2_short *)(a4))->v)) << 2) + (0x2E0 + a4)) + 0x0))) +
                 0x4));
            (((struct oF2_ushort *)(a4))->v) = 0x0;
        }
    } else {
        *(unsigned char *)((a4 + 0x8)) = 0x2;
    }
    t27 = (((struct oEC_short *)(a4))->v);
    (((struct oEC_ushort *)(a4))->v) = (t27 - 1);
    if (((short)(t27 - 1) == 0) && (t28 = (((struct oEE_short *)(a4))->v), t28 == 0)) {
        (((struct oEE_ushort *)(a4))->v) = 0x1;
    }
    t32 = *(signed char *)((a4 + 0x8));
    if (t32 != 0) {
        if (t32 == 1) {
            *(unsigned char *)((a4 + 0x8)) = ((*(signed char *)((a4 + 0x8))) + 0x1);
            t127 = (obj_destroy(a4));
        } else {
            if (t32 == 2) {
                *(unsigned char *)((a4 + 0x8)) = ((*(signed char *)((a4 + 0x8))) + 0x1);
                t127 = (obj_destroy(a4));
            } else {
                t127 = t32;
                if (t32 == 3) {
                    t127 = (obj_destroy(a4));
                }
            }
        }
    } else {
        t58 = (((struct o2E0_int *)(a4))->v);
        if ((*(signed char *)(((t58 + 0x34) + 0x4))) != 0) {
            t60 = *(signed char *)(((t58 + 0x34) + 0x5));
            *(unsigned char *)(((t58 + 0x34) + 0x5)) = (t60 - 1);
            if ((signed char)(t60 - 1) == 0) {
                *(unsigned char *)(((t58 + 0x34) + 0x5)) = 0x2;
                *(unsigned char *)(((t58 + 0x34) + 0x6)) =
                    ((int)((int)((*(signed char *)(((t58 + 0x34) + 0x6))) + 0x1) % (int)0x4));
                obj_part_change_model(t58, 0xC4CFA68, ((*(signed char *)(((t58 + 0x34) + 0x6))) + 0x75));
            }
            if (((((struct oEE_short *)(a4))->v)) != 0) {
                if ((*(signed char *)(((t58 + 0x34) + 0x9))) == 0) {
                    t74 = *(signed char *)(((t58 + 0x34) + 0x7));
                    *(unsigned char *)(((t58 + 0x34) + 0x7)) = (t74 - 1);
                    if ((signed char)(t74 - 1) == 0) {
                        *(unsigned char *)(((t58 + 0x34) + 0x7)) = (*(signed char *)((
                            0xC14A77C + ((*(signed char *)(((t58 + 0x34) + 0x8))) << 1))));
                        *(unsigned char *)(((t58 + 0x34) + 0x9)) =
                            ((*(signed char *)(((t58 + 0x34) + 0x9))) + 0x1);
                        *(unsigned char *)((t58 + 0x0)) = 0x0;
                        (((struct o1C_float *)(t58))->v) = (((((struct o1C_float *)(t58))->v)) -
                                                            ((((struct o34_float *)(t58))->v)));
                        (((struct o20_float *)(t58))->v) = (((((struct o20_float *)(t58))->v)) -
                                                            ((((struct o34_float *)(t58))->v)));
                        (((struct o24_float *)(t58))->v) = (((((struct o24_float *)(t58))->v)) -
                                                            ((((struct o34_float *)(t58))->v)));
                    }
                } else {
                    t89 = *(signed char *)(((t58 + 0x34) + 0x7));
                    *(unsigned char *)(((t58 + 0x34) + 0x7)) = (t89 - 1);
                    if ((signed char)(t89 - 1) == 0) {
                        *(unsigned char *)(((t58 + 0x34) + 0x7)) = (*(signed char *)((
                            (((*(signed char *)(((t58 + 0x34) + 0x8))) << 1) + 0xC14A77C) + 0x1)));
                        *(unsigned char *)(((t58 + 0x34) + 0x8)) =
                            ((*(signed char *)(((t58 + 0x34) + 0x8))) + 0x1);
                        *(unsigned char *)(((t58 + 0x34) + 0x9)) = 0x0;
                        *(unsigned char *)((t58 + 0x0)) = 0x1;
                        if (!(4.0f > (float)(*(signed char *)(((t58 + 0x34) + 0x8))))) {
                            *(unsigned char *)(((t58 + 0x34) + 0x4)) = 0x0;
                            (((struct oF0_ushort *)(a4))->v) =
                                (((((struct oF0_short *)(a4))->v)) - 1);
                            *(unsigned char *)((t58 + 0x0)) = 0x0;
                        }
                    }
                }
            }
        }
        t127 = 0xF0;
        if (((((struct oF0_short *)(a4))->v)) == 0) {
            t124 = *(signed char *)((a4 + 0x8));
            *(unsigned char *)((a4 + 0x8)) = (t124 + 0x1);
            t127 = (t124 + 0x1);
        }
    }
    return t127;
}
