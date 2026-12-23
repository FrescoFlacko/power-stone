/* @unit 0c0b6c5c-0c0b6dcc */
#include "game/globals.h"
#include "game/protos.h"

extern void mdl_slot_set_model(void *, void *, int);

void fx_update_thrown_item_kind(GameObject *o)
{
    mdl_slot_set_model(((char *)&o->part[0]->model), g_res_kyoutsuu, (o->count_a / 2) % 8 + 132);
    o->count_a++;
    if (o->ground_contact > 0.0f) {
        o->vel = k_fx_spawn_thrown_item_kind_vel;
    }
    math_vec3_accumulate(&o->pos, &o->vel);
    math_vec3_accumulate(&o->vel, &o->acc);
    switch (o->state) {
    case 0:
        o->timer++;
        if (o->timer == 5 && o->f30e != 0) {
            snd_play_side_se(2, 31);
        }
        if (o->hit_count != 0) {
            o->hit_on[0] = 1;
            o->state++;
            o->timer = 0;
            o->f30f = 0;
            return;
        }
        if (o->timer >= 180) {
            o->hit_on[0] = 1;
            o->state++;
            o->timer = 0;
            o->f30f = 0;
            return;
        }
        break;
    case 1:
        o->part[0]->scale.x /= 1.01f;
        o->part[0]->scale.y /= 1.1999999f;
        o->part[0]->color.r /= 1.5f;
        o->part[0]->color.g /= 1.5f;
        o->part[0]->color.b /= 1.5f;
        if (++o->timer >= 19) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
