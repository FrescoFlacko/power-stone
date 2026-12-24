/* @unit 0c062f10-0c063318 */
/* Per-frame update of a fighter's hidden parts */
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
    short count_a;
    short count_b;
    short count_c;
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
    signed char world_frozen; /* 0x7232 */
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
    signed char hidden; /* 0x41 */
    signed char parent_set; /* 0x42 */
    signed char parent_index; /* 0x43 */
    char p44[0x54 - 0x44];
    Rot3View rot; /* 0x54 */
    char p60[0x98 - 0x60];
    Vec3View off; /* 0x98 */
} JointView;
typedef struct {
    signed char state; /* 0x00 */
    signed char part_kind; /* 0x01 */
    short part_index; /* 0x02 */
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

/* Updates the hidden parts of a fighter */
void pl_sway_update(register FighterView *fighter)
{
    Vec3View to_joint;
    Vec3View parent_pos;
    Vec3View tail;
    float matrix[16];
    Rot3View angles;
    JointView *par;
    JointView *j;
    Sway *sway;
    float length;
    int k;
    float z;

    sway = k_pl_sway_defs[fighter->kind][fighter->form];
    nlSelectMatrixStack(1);
    switch (g_pl_sway_steps[fighter->id].step) {
    case 0:
        g_pl_sway_steps[fighter->id].step++;
        break;
    case 1:
        while (sway->state != -1) {
            j = pl_get_part_by_type(fighter, sway->part_kind, sway->part_index);
            par = pl_get_part_by_type(fighter, j->parent_set, j->parent_index);
            if (sway->state == 0) {
                math_mat_get_translate(j, &to_joint);
                math_mat_get_translate(par, &parent_pos);
                math_vec3_sub(&to_joint, &to_joint, &parent_pos);
                sway->len = math_vec3_length(&to_joint);
                sway->state = 1;
            }
            j->hidden = 1;
            sway++;
        }
        g_pl_sway_steps[fighter->id].step++;
        sway = k_pl_sway_defs[fighter->kind][fighter->form];
    case 2:
        while (sway->state != -1) {
            j = pl_get_part_by_type(fighter, sway->part_kind, sway->part_index);
            par = pl_get_part_by_type(fighter, j->parent_set, j->parent_index);
            if (!fighter->world_frozen)
                if (!g_pl_pose_adjust_off_a)
                    if (!g_pl_pose_adjust_off_b) {
                        math_mat_get_translate(j, &to_joint);
                        math_mat_get_translate(par, &parent_pos);
                        to_joint.y -= sway->drop;
                        nlLoadMatrix(par);
                        nlInvertMatrix(0);
                        nlCalcPoint(&to_joint, &j->off);
                        nlStoreMatrix(matrix);
                        length = math_vec3_length(&j->off);
                        if (length == 0.0f) {
                            length = 9.99999975e-05f;
                        }
                        length = sway->len / length;
                        j->off.x *= length;
                        j->off.y *= length;
                        j->off.z *= length;
                        angles = j->rot;
                        if (j->off.z == 0.0f) {
                            j->off.z = 9.99999975e-05f;
                        }
                        j->rot.y = math_atan2_angle16(j->off.x, j->off.z);
                        length = math_signed_sqrt(j->off.x * j->off.x + (z = j->off.z) * z);
                        if (length == 0.0f) {
                            length = 9.99999975e-05f;
                        }
                        j->rot.x = math_atan_angle16(-j->off.y / length);
                        SIGN16(angles.x)
                        SIGN16(angles.y)
                        SIGN16(j->rot.x)
                        SIGN16(j->rot.y)
                        math_vec3i_sub(&angles, &j->rot, &angles);
                        math_clamp_angle16(angles.y, &j->rot.y, k,
                                           (unsigned short)-(k = sway->limit));
                        math_clamp_angle16(angles.x, &j->rot.x, k,
                                           (unsigned short)-(k = sway->limit));
                        nlLoadMatrix(par);
                        nlTranslateV(&j->off);
                        nlRotateAY(j->rot.y);
                        nlRotateAX(j->rot.x);
                        nlStoreMatrix(j);
                        math_mat_get_translate(j, &to_joint);
                        tail.x = tail.y = 0.0f;
                        tail.z = -(sway->len * 1.0f);
                        math_mat_transform_point(&tail, j);
                        math_vec3_sub(&tail, &parent_pos, &tail);
                        math_vec3_add(&to_joint, &to_joint, &tail);
                        nlLoadMatrix(matrix);
                        nlCalcPoint(&to_joint, &j->off);
                    }
            nlLoadMatrix(par);
            nlTranslateV(&j->off);
            nlRotateAY(j->rot.y);
            nlRotateAX(j->rot.x);
            nlStoreMatrix(j);
            sway++;
        }
        break;
    }
}
