/* @unit 0c0a16bc-0c0a18f8 @fill 00 */

#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"


extern void pl_start_motion(Fighter *p, char a, int b);

void pl_enter_state_24(Fighter *p, char mode)
{
    int diff;
    float spd;

    p->state_id = 24;
    p->f71df = 0;
    pl_reset_pose(p);
    p->effect_flag_c = p->effect_flag_b = p->effect_flag_a = 0;
    pl_reset_combo_counter(p);
    p->count_b = mode;
    switch (mode) {
    case 0:
    default:
        if (p->ground_mode == 1) {
            pl_start_motion(p, 0, 1);
        } else {
            pl_start_motion(p, 0, 0);
        }
        p->key_frames_left = p->key_length = 8;
        p->timer = 8;
        p->count_a = 0;
        p->f720c = 5;
        break;
    case 1:
        pl_start_motion(p, 2, 0x9c);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->f720c = 5;
        break;
    case 2:
        pl_start_motion(p, 2, 0x9d);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->f720c = 5;
        break;
    case 3:
        p->rot.y = pl_angle_to_opponent(p);
        pl_start_motion(p, 1, 0x53);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        break;
    case 4:
        pl_start_motion(p, 2, 0x9d);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->f720c = 5;
        if (p->held & 0xf0) {
            p->rot.y = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16 + 0x8000);
        }
        spd = -9.0f;
        diff = (unsigned short)(p->rot.y - pl_angle_to_opponent(p));
        if (diff & 0x8000) {
            diff |= 0xffff0000;
        }
        if (diff > 0x4000 || diff < -0x4000) {
            spd = -4.5f;
        }
        p->vel.y = 18.0f;
        p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * spd;
        p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * spd;
        p->hit_on[1] = 10;
        break;
    }
}

void pl_enter_state_25_pickup_item(Fighter *p)
{
    void *item;

    p->state_id = 25;
    p->ground_mode = 0;
    pl_start_motion(p, 2, 0xe2);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->rot.y = pl_angle_to_opponent(p);
    item = (void *)p->near_obj;
    if (item) {
        if (obj_touched_by_slot(item, p->slot)) {
            obj_set_mode_owner(item, 5, p->slot);
            p->held_obj = (GameObject *)item;
            p->held_kind = 1;
        }
    }
}
