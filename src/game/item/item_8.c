/* item objects (class 2): create, modes, held/thrown ticks; consecutive rows are one module game_item (0c05ca54-0c05cd68) */

int obj_launch_power_stone(int, int, int, int, float);
/* named globals (symbols.txt) */
extern char g_item_state[];
extern char g_res_kyoutsuu[];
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
struct o106_uchar {
    char p[0x106];
    unsigned char v;
};
struct o107_uchar {
    char p[0x107];
    unsigned char v;
};
struct o2D9_uchar {
    char p[0x2D9];
    unsigned char v;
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
struct o30D_uchar {
    char p[0x30D];
    unsigned char v;
};
struct o30F_uchar {
    char p[0x30F];
    unsigned char v;
};
struct o8_float {
    char p[0x8];
    float v;
};
int obj_create(int, int, int, int);
int obj_part_set_model(int, int, int);
extern int _quick_odd_mvn();
void mdl_slot_set_model(char *model, void *table, int kind);
float math_cos_angle16(int angle);
float math_sin_angle16(int angle);
void fx_spawn_projectile_glitter_row(char *e);
void snd_play_side_se(int side, int action);
typedef struct {
    float x, y, z;
} VEC3;
#define G ((char *)g_item_state)
#define SLOT(i) (((char **)(G + 0x318))[i])
#define H(o, n) (*(short *)((o) + (n)))
#define F(o, n) (*(float *)((o) + (n)))
#define MDL(e, n) (*(char **)((e) + 0x2E0 + (n)))

int obj_spawn_power_stone_burst(int a4)
{
    int stk[1];
    register int t0;
    register int t17;

    *(unsigned char *)(((int)stk + 0)) = a4;
    t0 = obj_create(0x3, 0x1, 0x4, 0x0);
    t17 = 0x0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x1)) = 0x0;
        *(unsigned char *)((t0 + 0x3)) = 0x2;
        *(unsigned char *)((t0 + 0x4)) = 0x5;
        *(unsigned short *)((t0 + 0x6)) = 0x1;
        *(unsigned char *)((t0 + 0x5)) = 0x20;
        (((struct o30D_uchar *)(t0))->v) = 0x3;
        *(unsigned char *)((t0 + 0x8)) = 0x0;
        *(unsigned char *)((t0 + 0x9)) = 0x0;
        *(unsigned char *)((t0 + 0xA)) = 0x0;
        *(unsigned char *)((t0 + 0xB)) = 0x0;
        *(unsigned char *)((t0 + 0xC)) = 0x0;
        *(unsigned char *)((t0 + 0xD)) = 0xFFFFFFFF;
        *(unsigned char *)((t0 + 0xE)) = (*(signed char *)(((int)stk + 0)));
        (((struct o30F_uchar *)(t0))->v) = 0x1;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x50)) = *(struct mv3 *)(0xC33632C);
        }
        *(unsigned int *)((t0 + 0x10)) = 0xC05CD68;
        (((struct o2D9_uchar *)(t0))->v) = 0x0;
        (((struct o101_uchar *)(t0))->v) = 0x0;
        (((struct o102_uchar *)(t0))->v) = 0x5;
        (((struct o105_uchar *)(t0))->v) = 0x1;
        (((struct o106_uchar *)(t0))->v) = 0x1;
        (((struct o107_uchar *)(t0))->v) = 0x1;
        obj_part_set_model(((((struct o2E0_int *)(t0))->v)), 0xC4CFA68,
                           ((*(signed char *)(((int)stk + 0))) + 0x59));
        obj_part_set_model(((((struct o2E4_int *)(t0))->v)), 0xC4CFA68, 0x35);
        obj_part_set_model(((((struct o2E8_int *)(t0))->v)), 0xC4CFA68, 0x36);
        obj_part_set_model(((((struct o2EC_int *)(t0))->v)), 0xC4CFA68, 0x37);
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x15;
        *(unsigned short *)((((((struct o2E4_int *)(t0))->v)) + 0x2)) = 0x7;
        *(unsigned short *)((((((struct o2E8_int *)(t0))->v)) + 0x2)) = 0x20;
        *(unsigned short *)((((((struct o2EC_int *)(t0))->v)) + 0x2)) = 0x11;
        (((struct o8_float *)(((((struct o2EC_int *)(t0))->v))))->v) = (*(float *)0xC05CBCC);
        t17 = t0;
    }
    return t17;
}

int obj_spawn_power_stone_knocked_out(int a4, int a5, int a6)
{
    return ((int (*)(int, int, int, int))(0xC05CB5C))(a4, a5, a6, 0xFFFFFFFF);
}

int obj_spawn_power_stone_at(int a4, int a5, int a6)
{
    int stk[2];

    *(unsigned char *)(((int)stk + 0)) = a5;
    *(unsigned char *)(((int)stk + 4)) = a6;
    return obj_launch_power_stone(a4, 0x0, (*(signed char *)(((int)stk + 0))),
                        (*(signed char *)(((int)stk + 4))), 0.0f);
}
