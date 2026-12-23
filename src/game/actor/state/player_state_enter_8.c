/* @unit 0c0a066c-0c0a07e4 */
#include "game/globals.h"
#include "game/protos.h"

struct S3 {
    char pad[0x7236];
    char b7236;
};
void pl_set_item_carry_motion(Fighter *pp, int u)
{
    register Fighter *p = pp;
    register void (*fn)(Fighter *, int, int) = pl_start_motion;
    int v;
    switch (((struct S3 *)p)->b7236 = pl_get_held_item_class(p)) {
    case 0:
    case 1:
    case 11:
    case 17:
    case 18:
    case 19:
        fn(p, 2, 219);
        break;
    case 13:
        fn(p, 2, 54);
        break;
    case 5:
    case 6:
    case 7:
        fn(p, 2, 195);
        break;
    case 14:
        fn(p, 2, 30);
        break;
    case 2:
    case 3:
        fn(p, 2, 237);
        break;
    case 15:
        fn(p, 2, 103);
        break;
    case 9:
    case 10:
    case 12:
        fn(p, 2, 229);
        break;
    case 4:
    case 16:
        fn(p, 2, 80);
        break;
    case 8:
        fn(p, 2, 247);
        break;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step = 0;
}
void pl_enter_state_35_pickup_item(Fighter *pp)
{
    register Fighter *p = pp;
    register GameObject *o;
    int d, t;
    unsigned short us;
    p->state_id = 35;
    p->ground_mode = 0;
    o = p->near_obj;
    if (o) {
        if (p->near_obj->kind == 6) {
            snd_play_char_voice(p, 18);
            snd_play_side_se(p->slot, 14);
        }
        d = math_angle_between_points_xz((Vec3 *)(((char *)&p->pos)), (Vec3 *)((char *)o + 32));
        d = (unsigned short)(d - p->rot.y);
        if (d & 0x8000)
            d |= 0xffff0000;
        if (d >= 0x4000 || d <= -0x4000) {
            *(short *)((char *)p + 236) = 5;
            p->step = 1;
            return;
        }
        if (obj_touched_by_slot(o, p->slot)) {
            obj_set_mode_owner(o, 5, p->slot);
            p->held_obj = o;
        }
    }
    pl_set_item_carry_motion(p, 0);
}
