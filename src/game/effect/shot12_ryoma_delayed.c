/* @unit 0c0b9288-0c0b9694 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void fx_spawn_12(GameObject *owner, int kind, float dist, signed char delay)
{
    register GameObject *o;
    ObjPart *p;
    int a;
    int i;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 0;
        o->kind = kind;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_12;
        o->rot = owner->rot;
        o->pos = owner->pos;
        o->owner = owner;
        a = -o->rot.y + 0x14000;
        o->pos.x += dist * math_cos_angle16(a);
        o->pos.z += dist * math_sin_angle16(a);
        o->pos.y += 300.0f;
        o->vel.x = o->pos.x;
        o->vel.z = o->pos.z;
        o->timer = delay;
        o->scale.x = o->scale.z = 1.0f;
        o->scale.y = 0.0f;
        o->hit_a = 0;
        o->hit_b = 1;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 0;
        obj_set_record_char(o, 120);
        for (i = 0; i < 2; i++) {
            p = o->part[i];
            p->active = 1;
            p->flags = 31;
            obj_part_set_model(p, SPR(owner->slot), 5);
            p->rot.y = k_fx_spawn_12_rot[i] + -0x4000;
            p->scale.x = p->scale.z = 3.0f;
        }
    }
}

void fx_update_12(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->count_a = 0;
        o->count_b = 0;
    case 1:
        o->count_b++;
        if (o->count_b & 1) {
            o->part[0]->scale.y += 0.099999994f;
        } else {
            o->part[0]->scale.y -= 0.099999994f;
        }
        if ((o->count_b + 1) & 1) {
            o->part[1]->scale.y += 0.099999994f;
        } else {
            o->part[1]->scale.y -= 0.099999994f;
        }
        switch (o->sub) {
        case 0:
            o->sub++;
            break;
        case 1:
            o->visible = 1;
            o->pos.y = o->ground_height;
            o->sub++;
            o->count_a = 0;
            if (k_ryoma_shot12_scales[o->kind] <= 2.0f) {
                o->hit_a = 5;
            } else {
                o->hit_a = 6;
            }
            o->hit_b = 0;
            o->special_flag = 2;
            o->hit_on[0] = 0;
            o->hit_on[1] = 1;
            o->hit_on[2] = 1;
        case 2:
            o->special_flag = 2;
            o->scale.y += k_ryoma_shot12_scales[o->kind] / 3.0f;
            o->count_a++;
            if (o->count_a == 1) {
                if (o->f270 == 0.0f && o->f278 == 0.0f) {
                    if (o->kind != 0) {
                        fx_spawn_12(o, o->kind - 1, 225.0f, o->timer);
                    }
                } else {
                    if (o->timer != 0) {
                        fx_spawn_12(o, o->kind - 1, 225.0f, o->timer - 1);
                    }
                    obj_destroy(o);
                    return;
                }
            }
            if (o->count_a >= 3) {
                o->sub++;
                o->count_a = 0;
            }
            break;
        case 3:
            o->scale.y -= k_ryoma_shot12_scales[o->kind] / 12.0f;
            o->count_a++;
            for (i = 0; i < 2; i++) {
                o->part[i]->rot.z += k_fx_update_12_rot[i];
            }
            if (o->count_a >= 12) {
                o->state++;
            }
            if (o->count_a >= 6) {
                o->hit_a = 0;
                o->hit_b = 0;
                o->hit_on[0] = 1;
                o->hit_on[1] = 1;
                o->hit_on[2] = 1;
            }
            break;
        }
        if (game_should_end_effects()) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
