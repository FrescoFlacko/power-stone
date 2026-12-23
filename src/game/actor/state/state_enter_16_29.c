/* @unit 0c0a0eec-0c0a10b6 -extra=a=400 */
#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"

extern int g_cam_yaw16;

void pl_enter_state_16_29(Fighter *p, char mode)
{
    p->state_id = 16;
    p->ground_mode = 1;
    pl_reset_pose(p);
    p->effect_flag_a = 0;
    p->effect_flag_b = 0;
    p->effect_flag_c = 0;
    p->timer = 30;
    p->count_a = 0;
    p->count_c = 0;
    p->f7243 = 4;
    p->hit_on[1] = 1;
    p->vel.y = p->acc.x = p->acc.y = p->acc.z = 0.0f;
    if (p->f7214 || p->f71df) {
        if (p->f71df)
            p->f7214 = k_pl_stun_limit_by_char[p->chara];
        if ((p->held & 0xF0) || mode) {
            pl_start_motion(p, 2, 148);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->rot.y = pl_angle_to_opponent(p);
            p->step = 1;
            p->timer = 60;
            p->count_a = 0;
            p->count_b = 4;
            switch (mode) {
            case 0:
                p->rot.y = pl_stick_dir_angle(p) + g_cam_yaw16;
                p->rot.y &= 0xFFFF;
                break;
            case 1:
                p->count_a = 20;
                break;
            case 2:
                p->count_a = 20;
                p->rot.y = (unsigned short)(p->rot.y + 0x8000);
                break;
            }
        } else {
            if (p->f7205) {
                if (p->chara != 3)
                    pl_start_motion(p, 2, 147);
                else
                    pl_start_motion(p, 0, 52);
            } else {
                if (p->chara != 3)
                    pl_start_motion(p, 2, 146);
                else
                    pl_start_motion(p, 0, 51);
            }
            p->count_b = 10;
        }
    } else {
        if (p->f7205) {
            if (p->chara != 3)
                pl_start_motion(p, 2, 147);
            else
                pl_start_motion(p, 0, 52);
        } else {
            if (p->chara != 3)
                pl_start_motion(p, 2, 146);
            else
                pl_start_motion(p, 0, 51);
        }
        p->count_b = 0;
    }
    p->f7205 = 0;
}
