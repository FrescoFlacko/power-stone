/* @unit 0c0a07e4-0c0a0b78 -extra=a=400 */

#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 pos;
    Vec3 size;
} HitBox;

extern void pl_start_motion(Fighter *p, signed char bank, short id);
extern signed char hit_find_wall_entry_by_kind(Fighter *p, int kind);

void pl_enter_state_36(Fighter *p, signed char mode)
{
    HitBox box;
    signed char idx;

    p->state_id = 36;
    p->ground_mode = 2;
    pl_timer_disable(p);
    p->vel.y = 0.0f;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.y = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    if (mode != 1) {
        pl_start_motion(p, 2, 207);
        snd_play_char_voice(p, 15);
        snd_play_side_se(p->slot, 14);
    } else {
        pl_start_motion(p, 2, 208);
        p->step = 1;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    if (mode != 2) {
        if ((idx = hit_find_wall_entry_by_kind(p, 9)) != 0) {
            box = *((HitBox **)p->wall_vol)[idx - 1];
            p->pos.y = box.pos.y - box.size.y - hit_get_body_height(p) + 3.0f;
        }
    } else {
        p->pos.y = p->f729c + 3.0f;
    }
}

void pl_enter_state_37(Fighter *p, signed char mode)
{
    p->state_id = 37;
    p->ground_mode = 0;
    pl_timer_disable(p);
    p->held_kind = 0;
    p->f7244 = pl_angle_to_opponent(p);
    if (p->opponent->state_id == 15) {
        p->timer = 1;
        p->f720a = 0;
        return;
    }
    if (!mode) {
        p->timer = 10;
        p->f720a = 0;
        pl_start_motion(p, 1, 84);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    } else {
        p->timer = 1;
        p->f720a = 0;
        p->cmd_a = 1;
    }
}

void pl_enter_state_38(Fighter *p, signed char dir)
{
    p->state_id = 38;
    p->ground_mode = 2;
    pl_timer_disable(p);
    p->f721a++;
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    pl_start_motion(p, 2, 206);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->rot.y = (dir - 4) * 0x4000;
    p->timer = 8;
}

void pl_enter_state_39(Fighter *p, signed char mode)
{
    HitBox box;
    signed char idx;

    p->state_id = 39;
    p->ground_mode = 2;
    pl_timer_disable(p);
    p->f721c = 0;
    p->vel.y = 0.0f;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.y = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    if (mode == 0) {
        pl_start_motion(p, 2, 207);
        snd_play_side_se(p->slot, 14);
        snd_play_char_voice(p, 15);
    } else {
        pl_start_motion(p, 2, 208);
        p->step = 1;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    idx = hit_find_wall_entry_by_kind(p, 10);
    box = *((HitBox **)p->wall_vol)[idx - 1];
    if (box.size.x > box.size.z) {
        p->pos.z = box.pos.z;
    } else {
        p->pos.x = box.pos.x;
    }
    p->pos.y = box.pos.y - box.size.y - hit_get_body_height(p) + 3.0f;
}

void pl_enter_state_40(Fighter *p, signed char mode)
{
    p->state_id = 40;
    p->ground_mode = 0;
    pl_timer_arm_forever(p);
    switch (mode) {
    case 0:
        pl_start_motion(p, 0, 0);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 60;
        break;
    case 1:
    default:
        pl_start_motion(p, 1, 63);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step = 1;
        break;
    }
}
