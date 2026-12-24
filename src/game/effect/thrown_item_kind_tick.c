/* @unit 0c0b6c5c-0c0b6dcc */
#include "game/globals.h"
#include "game/protos.h"

extern void mdl_slot_set_model(void *, void *, int);

/* Animates a thrown item effect until it hits or 180 frames pass */
void fx_update_thrown_item_kind(GameObject *obj)
{
    mdl_slot_set_model(((char *)&obj->part[0]->model), g_res_kyoutsuu,
                       (obj->count_a / 2) % 8 + 132);
    obj->count_a++;
    if (obj->ground_contact > 0.0f) {
        obj->vel = k_fx_spawn_thrown_item_kind_vel;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
    switch (obj->state) {
    case 0:
        obj->timer++;
        if (obj->timer == 5 && obj->variant != 0) {
            snd_play_side_se(2, 31);
        }
        if (obj->hit_count != 0) {
            obj->hit_on[0] = 1;
            obj->state++;
            obj->timer = 0;
            obj->shadow_size = 0;
            return;
        }
        if (obj->timer >= 180) {
            obj->hit_on[0] = 1;
            obj->state++;
            obj->timer = 0;
            obj->shadow_size = 0;
            return;
        }
        break;
    case 1:
        obj->part[0]->scale.x /= 1.01f;
        obj->part[0]->scale.y /= 1.1999999f;
        obj->part[0]->color.r /= 1.5f;
        obj->part[0]->color.g /= 1.5f;
        obj->part[0]->color.b /= 1.5f;
        if (++obj->timer >= 19) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
