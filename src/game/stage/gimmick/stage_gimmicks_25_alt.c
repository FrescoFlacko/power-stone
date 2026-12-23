/* stage gimmicks (record types 13/15): spawner table 0xC33A09C with their update functions (0c0b217c-0c0b2518) */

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
struct o2E0_int {
    char p[0x2E0];
    int v;
};
struct o308_int {
    char p[0x308];
    int v;
};
struct o308_uint {
    char p[0x308];
    unsigned int v;
};
struct o40_float {
    char p[0x40];
    float v;
};
struct oEC_ushort {
    char p[0xEC];
    unsigned short v;
};
int obj_create(int, int, int, int);
int obj_part_set_model(int, int, int);
int _quick_odd_mvn(int);

int stage_gimmick_23_spawn_b(int a4, int a5)
{
    int stk[1];
    register int t0;
    register int t10;

    *(unsigned char *)(((int)stk + 0)) = a5;
    t0 = obj_create(0x2, 0x1, 0x1, 0x0);
    t10 = t0;
    if (t0 != 0) {
        *(unsigned char *)((t0 + 0x0)) = 0x1;
        *(unsigned char *)((t0 + 0x1)) = 0x1;
        *(unsigned char *)((t0 + 0x3)) = (*(signed char *)(((int)stk + 0)));
        *(unsigned short *)((t0 + 0x6)) = 0x3;
        *(unsigned char *)((t0 + 0x5)) = 0x19;
        *(unsigned char *)((t0 + 0x8)) = 0x0;
        *(unsigned char *)((t0 + 0x9)) = 0x0;
        *(unsigned int *)((t0 + 0x10)) = 0xC0B2374;
        *(unsigned char *)((t0 + 0x4)) = 0xF;
        (((struct o308_uint *)(t0))->v) = ((((struct o308_int *)(a4))->v));
        (((struct o101_uchar *)(t0))->v) = 0x1F;
        (((struct o102_uchar *)(t0))->v) = 0x7C;
        (((struct o105_uchar *)(t0))->v) = 0x0;
        (((struct o106_uchar *)(t0))->v) = 0x1;
        (((struct o107_uchar *)(t0))->v) = 0x1;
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
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x50)) = *(struct mv3 *)(0xC33A654);
        }
        (((struct oEC_ushort *)(t0))->v) = 0x5A;
        obj_part_set_model(((((struct o2E0_int *)(t0))->v)), 0xC664958,
                           (*(signed char *)((((((struct o308_int *)(a4))->v)) + 0x2))));
        *(unsigned char *)((((((struct o2E0_int *)(t0))->v)) + 0x0)) = 0x1;
        *(unsigned short *)((((((struct o2E0_int *)(t0))->v)) + 0x2)) = 0x40F;
        (((struct o40_float *)(((((struct o2E0_int *)(t0))->v))))->v) = 1.0f;
        t10 = 0x40;
    }
    return t10;
}
