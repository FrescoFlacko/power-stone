/* @unit 0c062f10-0c063318 */
#include "game/game.h"

typedef struct {
    float x, y, z;
} Vec3View;
typedef struct {
    int x, y, z;
} Rot3View;
typedef struct {
    char m[0xB0];
} Mat;
typedef struct FighterView FighterView;
struct FighterView {
    char p0000[3];
    signed char id; /* 0x0003 */
    signed char kind; /* 0x0004 */
    char p0005[0x0A - 5];
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char step3; /* 0x000C */
    char p000d[0x1C - 0x0D];
    FighterView *target; /* 0x001C */
    Vec3View pos; /* 0x0020 */
    Rot3View rot; /* 0x002C */
    Vec3View vel; /* 0x0038 */
    Vec3View acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short fee;
    short ff0;
    short ff2;
    char p00f4[0x27C - 0xF4];
    signed char ground_kind; /* 0x027C */
    char p027d[0x294 - 0x27D];
    FighterView *contact[17]; /* 0x0294 */
    char p02d8;
    signed char f2d9; /* 0x02D9 */
    char p02da[2];
    int buttons; /* 0x02DC */
    int f2e0;
    int pressed; /* 0x02E4 */
    char p02e8[0x300 - 0x2E8];
    Mat mats[8][20]; /* 0x0300 */
    char p7100[0x71A8 - 0x300 - 8 * 20 * 0xB0];
    signed char f71a8; /* 0x71A8 */
    signed char f71a9;
    char p71aa[0x71BA - 0x71AA];
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char f71bc; /* 0x71BC */
    char p71bd[0x71E4 - 0x71BD];
    float gravity; /* 0x71E4 */
    char p71e8[0x71F1 - 0x71E8];
    signed char form; /* 0x71F1 */
    char p71f2[0x7232 - 0x71F2];
    signed char f7232; /* 0x7232 */
    char p7233[3];
    signed char f7236; /* 0x7236 */
    char p7237[0x7243 - 0x7237];
    signed char f7243; /* 0x7243 */
    char p7244[4];
    int move_angle; /* 0x7248 */
    char p724c[0x7254 - 0x724C];
    float f7254; /* 0x7254 */
    char p7258[0x727C - 0x7258];
    Vec3View f727c; /* 0x727C */
    char p7288[4];
    float f728c; /* 0x728C */
    char p7290[0x72D0 - 0x7290];
};
extern FighterView g_players[2];
typedef struct {
    char p00[0x41];
    signed char f41; /* 0x41 */
    signed char f42; /* 0x42 */
    signed char f43; /* 0x43 */
    char p44[0x54 - 0x44];
    Rot3View rot; /* 0x54 */
    char p60[0x98 - 0x60];
    Vec3View off; /* 0x98 */
} JointView;
typedef struct {
    signed char f0; /* 0x00 */
    signed char f1; /* 0x01 */
    short f2; /* 0x02 */
    float len; /* 0x04 */
    float drop; /* 0x08 */
    int limit; /* 0x0C */
} Sway;
extern Sway *k_pl_sway_defs[][2];
typedef struct {
    signed char step;
    char p1[3];
} SwayState;
extern SwayState g_pl_sway_steps[];
extern signed char g_pl_pose_adjust_off_a;
extern signed char g_pl_pose_adjust_off_b;
extern JointView *pl_get_part_by_type(FighterView *f, int a, int b);
extern void math_clamp_angle16(int a, int *out, int hi, int lo);
extern void math_mat_get_translate(JointView *m, Vec3View *out);
extern void math_mat_transform_point(Vec3View *v, JointView *m);
extern float math_vec3_length(Vec3View *v);
extern void math_vec3_sub(Vec3View *out, Vec3View *a, Vec3View *b);
extern void math_vec3_add(Vec3View *out, Vec3View *a, Vec3View *b);
extern void math_vec3i_sub(Rot3View *out, Rot3View *a, Rot3View *b);
extern int math_atan2_angle16(float a, float b);
extern int math_atan_angle16(float a);
extern float math_signed_sqrt(float a);
extern void nlSelectMatrixStack(int n);
extern void nlLoadMatrix(void *m);
extern void nlStoreMatrix(void *m);
extern void nlInvertMatrix(int n);
extern void nlCalcPoint(Vec3View *in, Vec3View *out);
extern void nlTranslateV(Vec3View *v);
extern void nlRotateAY(int a);
extern void nlRotateAX(int a);
#define SIGN16(a)          \
    if ((a)&0x8000) {      \
        (a) |= 0xFFFF0000; \
    } else {               \
        (a) &= 0x7FFF;     \
    }

void pl_sway_update(register FighterView *f)
{
    Vec3View a;
    Vec3View b;
    Vec3View c;
    float mtx[16];
    Rot3View r;
    JointView *par;
    JointView *j;
    Sway *s;
    float l;
    int k;
    float z;

    s = k_pl_sway_defs[f->kind][f->form];
    nlSelectMatrixStack(1);
    switch (g_pl_sway_steps[f->id].step) {
    case 0:
        g_pl_sway_steps[f->id].step++;
        break;
    case 1:
        while (s->f0 != -1) {
            j = pl_get_part_by_type(f, s->f1, s->f2);
            par = pl_get_part_by_type(f, j->f42, j->f43);
            if (s->f0 == 0) {
                math_mat_get_translate(j, &a);
                math_mat_get_translate(par, &b);
                math_vec3_sub(&a, &a, &b);
                s->len = math_vec3_length(&a);
                s->f0 = 1;
            }
            j->f41 = 1;
            s++;
        }
        g_pl_sway_steps[f->id].step++;
        s = k_pl_sway_defs[f->kind][f->form];
    case 2:
        while (s->f0 != -1) {
            j = pl_get_part_by_type(f, s->f1, s->f2);
            par = pl_get_part_by_type(f, j->f42, j->f43);
            if (!f->f7232)
                if (!g_pl_pose_adjust_off_a)
                    if (!g_pl_pose_adjust_off_b) {
                        math_mat_get_translate(j, &a);
                        math_mat_get_translate(par, &b);
                        a.y -= s->drop;
                        nlLoadMatrix(par);
                        nlInvertMatrix(0);
                        nlCalcPoint(&a, &j->off);
                        nlStoreMatrix(mtx);
                        l = math_vec3_length(&j->off);
                        if (l == 0.0f) {
                            l = 9.99999975e-05f;
                        }
                        l = s->len / l;
                        j->off.x *= l;
                        j->off.y *= l;
                        j->off.z *= l;
                        r = j->rot;
                        if (j->off.z == 0.0f) {
                            j->off.z = 9.99999975e-05f;
                        }
                        j->rot.y = math_atan2_angle16(j->off.x, j->off.z);
                        l = math_signed_sqrt(j->off.x * j->off.x + (z = j->off.z) * z);
                        if (l == 0.0f) {
                            l = 9.99999975e-05f;
                        }
                        j->rot.x = math_atan_angle16(-j->off.y / l);
                        SIGN16(r.x)
                        SIGN16(r.y)
                        SIGN16(j->rot.x)
                        SIGN16(j->rot.y)
                        math_vec3i_sub(&r, &j->rot, &r);
                        math_clamp_angle16(r.y, &j->rot.y, k, (unsigned short)-(k = s->limit));
                        math_clamp_angle16(r.x, &j->rot.x, k, (unsigned short)-(k = s->limit));
                        nlLoadMatrix(par);
                        nlTranslateV(&j->off);
                        nlRotateAY(j->rot.y);
                        nlRotateAX(j->rot.x);
                        nlStoreMatrix(j);
                        math_mat_get_translate(j, &a);
                        c.x = c.y = 0.0f;
                        c.z = -(s->len * 1.0f);
                        math_mat_transform_point(&c, j);
                        math_vec3_sub(&c, &b, &c);
                        math_vec3_add(&a, &a, &c);
                        nlLoadMatrix(mtx);
                        nlCalcPoint(&a, &j->off);
                    }
            nlLoadMatrix(par);
            nlTranslateV(&j->off);
            nlRotateAY(j->rot.y);
            nlRotateAX(j->rot.x);
            nlStoreMatrix(j);
            s++;
        }
        break;
    }
}
