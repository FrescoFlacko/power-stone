/* @unit 0c09fe58-0c0a0074 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short x, z;
} Pt;
extern signed char hit_dispatch_shape_pair(int a, int b, void *sa, void *sb);
extern signed char hit_find_wall_entry_by_kind(Fighter *p, int k);

void pl_enter_state_33(Fighter *p)
{
    p->state_id = 33;
    p->ground_mode = 0;
    pl_timer_disable(p);
}

int pl_can_enter_state34_climb(Fighter *p)
{
    if (pl_get_held_item_class(p)) {
        return 0;
    }
    if (p->state_id == 10 && p->state_prev == 34) {
        return 0;
    }
    if (p->ground_mode != 2) {
        return 0;
    }
    if (((void *)p->near_obj) != 0) {
        if (obj_can_interact(((void *)p->near_obj), 1, p->slot)) {
            return 1;
        }
    }
    return 0;
}

int pl_can_enter_state26_climb(Fighter *p)
{
    if (pl_get_held_item_class(p)) {
        return 0;
    }
    if (p->state_id == 10 && p->state_prev == 26) {
        return 0;
    }
    if (p->ground_mode != 2) {
        return 0;
    }
    if (((void *)p->near_obj) != 0) {
        if (obj_can_interact(((void *)p->near_obj), 2, p->slot)) {
            return 1;
        }
    }
    return 0;
}

int pl_can_enter_state36_hang(Fighter *p)
{
    float dz;
    Pt *t;
    float dx;
    char shape[24];
    int i;
    char *q;

    if (pl_get_held_item_class(p)) {
        return 0;
    }
    hit_build_part_shape(p, shape);
    for (i = 0, q = shape; i < p->nwalls; i++) {
        if (p->wall_type[i] == 9) {
            if (hit_dispatch_shape_pair(1, p->wall_shape[i], q, p->wall_vol[i]) != 3) {
                return 0;
            }
        }
    }
    if (p->state_id == 10 && p->state_prev == 36) {
        return 0;
    }
    if (p->ground_mode != 2) {
        return 0;
    }
    if (hit_find_wall_entry_by_kind(p, 9)) {
        return 1;
    }
    if (p->state_id == 36) {
        return 0;
    }
    if (p->f729c) {
        if (p->pos.y > p->f729c + -20.0f) {
            if (0U) {
                p++;
            }
            if (math_signed_sqrt((dx = (t = (Pt *)p->f72a0)->x - p->pos.x) * dx +
                                 (dz = t->z - p->pos.z) * dz) > 30.0f) {
                return 0;
            }
            return 2;
        }
    }
    return 0;
}

int pl_is_touching_wall_kind9(Fighter *p)
{
    if (hit_find_wall_entry_by_kind(p, 9)) {
        return 1;
    }
    return 0;
}
