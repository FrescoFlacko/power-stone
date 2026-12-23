/* @unit 0c09f6a8-0c09f8e0 @fill 00 -macsave=1 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[0x40];
    float f40;
    float f44;
    short f48;
    short f4a;
} CharSubParam;

extern CharSubParam g_pl_char_param_tbl[][2];


void pl_enter_state_07(Fighter *p, char move)
{
    char dir;
    int ang;

    p->state_id = 7;
    p->ground_mode = 0;
    p->held_kind = 0;
    p->rot.y = pl_angle_to_opponent(p);
    dir = k_pl_state07_dirs[move - 1];
    p->hit_on[1] = 11;
    p->count_c = 0;
    if (move == 10 || move == 11) {
        p->timer = 20;
        p->target_yaw = pl_angle_to_opponent(p);
        if (move == 10) {
            p->target_yaw = (unsigned short)(p->target_yaw + 0xc000);
            p->f7244 = 0x4000;
        } else {
            p->target_yaw = (unsigned short)(p->target_yaw + 0xc000);
            p->f7244 = 0xc000;
        }
        p->move_speed = math_sin_angle16(0x16c) * g_fighter_distance * 2.0f;
        p->step = 1;
        pl_start_motion(p, 0, 41);
    } else {
        p->timer = g_pl_char_param_tbl[p->chara][p->power_form].f48;
        ang = (unsigned short)(dir * 0x2000 + g_cam_yaw16);
        p->vel.x =
            math_cos_angle16(0x14000 - ang) * g_pl_char_param_tbl[p->chara][p->power_form].f40;
        p->vel.z =
            math_sin_angle16(0x14000 - ang) * g_pl_char_param_tbl[p->chara][p->power_form].f40;
        p->acc.x =
            math_cos_angle16(0x14000 - ang) * g_pl_char_param_tbl[p->chara][p->power_form].f44;
        p->acc.z =
            math_sin_angle16(0x14000 - ang) * g_pl_char_param_tbl[p->chara][p->power_form].f44;
        p->vel.y = p->acc.y = 0.0f;
        move = (unsigned short)(p->rot.y - ang + 0x1000) / 0x2000;
        pl_start_motion(p, 0, k_pl_state07_motions[move]);
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_enter_state_08(Fighter *p)
{
    p->state_id = 8;
    p->held_kind = 0;
    p->held_obj = 0;
}
