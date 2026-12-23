/* @unit 0c0a0b78-0c0a0ccc */
#include "game/globals.h"
#include "game/protos.h"

struct S2 {
    char pad[0x71ba];
    char b71ba;
    char pad0[0x71cc - 0x71bb];
    int i71cc;
    char pad1[0x7225 - 0x71d0];
    char b7225;
    char pad2[0x7236 - 0x7226];
    char b7236;
};
void pl_enter_state_41(Fighter *p)
{
    p->state_id = 41;
    p->ground_mode = 2;
    pl_timer_arm_forever(p);
    p->vel.y = 0;
    p->vel.z = 0;
    p->vel.x = 0;
    p->acc.y = 0;
    p->acc.z = 0;
    p->acc.x = 0;
    pl_start_motion(p, 2, 207);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 15);
    snd_play_side_se(p->slot, 14);
    if (p->near_obj) {
        if (obj_can_interact(p->near_obj, 11, p->slot)) {
            p->pos.x = p->near_obj->pos.x;
            p->pos.z = p->near_obj->pos.z;
            p->pos.y = p->near_obj->pos.y - hit_get_body_height(p);
            obj_set_mode_owner(p->near_obj, 19, p->slot);
        }
    }
    *(short *)((char *)p + 236) = 20;
    *(short *)((char *)p + 238) = 0;
}
void pl_enter_state_42(struct S2 *p)
{
    p->b71ba = 42;
    p->b7225 = 0;
    p->b7236 = 0;
    p->i71cc = 0;
}
char pl_check_pickup_input(Fighter *p)
{
    volatile char r;
    if (pl_get_held_item_class(p))
        return 0;
    if (*((char *)p + 0x721a))
        return 0;
    if (!(p->pressed & 4))
        return 0;
    if (!(p->held & 0xf0))
        return 0;
    if ((r = hit_find_contact_direction(p)) != 0)
        return r;
    return 0;
}
