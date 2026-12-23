/* @unit 0c038b98-0c039090 -extra=a=400 */
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void fx_spawn_gunrock_debris_burst(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->owner = owner;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->scale = k_gunrock_debris_burst_scale;
        o->acc = k_gunrock_debris_burst_acc;
        o->attach_mtx = 0;
        o->update = fx_tick_gunrock_debris_burst;
        p = o->part[0];
        obj_part_set_model(p, SPR(owner->slot), 2);
        p->active = 1;
        p->flags = 0x215;
        p->pos.y = 100.0f;
        p->color.r = 1.0f;
        p->color.g = 1.0f;
        p->color.b = 1.0f;
        for (i = 1; i < 10; i++) {
            p = o->part[i];
            obj_part_set_model(p, SPR(owner->slot), 1);
            *(char *)p = 1;
            p->flags = 0x215;
            p->pos.x = (float)(math_rand_next() % 100) + -50.0f;
            p->pos.y = (float)(math_rand_next() % 200) + 0.0f;
            p->pos.z = (float)(math_rand_next() % 100) + -50.0f;
            p->rot.y = (int)((float)(math_rand_next() % 360) * 65536.0f / 360.0f + 0.5f) & 0xFFFF;
            p->scale.y = math_rand_float() * 2.0f + 0.5f;
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
        }
    }
}

void fx_tick_gunrock_debris_burst(GameObject *o)
{
    int i;

    o->timer++;
    switch (o->state) {
    case 0:
        o->part[0]->rot.y += 0x71C;
        o->part[0]->scale.x += 0.19999999f;
        o->part[0]->scale.y += 0.19999999f;
        o->part[0]->scale.z += 0.19999999f;
        if (o->timer >= 17) {
            o->state++;
        }
        break;
    case 1:
        o->part[0]->rot.y += 0x71C;
        o->part[0]->color.r -= 0.17999999f;
        o->part[0]->color.g -= 0.17999999f;
        o->part[0]->color.b -= 0.17999999f;
        if (o->part[0]->color.r <= 0.0f) {
            o->part[0]->color.r = 0.0f;
        }
        if (o->part[0]->color.g <= 0.0f) {
            o->part[0]->color.g = 0.0f;
        }
        if (o->part[0]->color.b <= 0.0f) {
            o->part[0]->color.b = 0.0f;
        }
        if (o->timer >= 22) {
            o->part[0]->active = 0;
            o->state++;
        }
        break;
    }
    switch (o->sub) {
    case 0:
        for (i = 1; i < 10; i++) {
            o->part[i]->rot.y += 0xAAB;
            o->part[i]->scale.x += 0.049999997f;
            o->part[i]->scale.z += 0.049999997f;
        }
        if (o->timer >= 21) {
            for (i = 1; i < 10; i++) {
                o->part[i]->color.r -= 0.099999994f;
                o->part[i]->color.g -= 0.099999994f;
                o->part[i]->color.b -= 0.099999994f;
                if (o->part[i]->color.r <= 0.0f) {
                    o->part[i]->color.r = 0.0f;
                }
                if (o->part[i]->color.g <= 0.0f) {
                    o->part[i]->color.g = 0.0f;
                }
                if (o->part[i]->color.b <= 0.0f) {
                    o->part[i]->color.b = 0.0f;
                }
            }
        }
        if (o->timer >= 30) {
            o->sub++;
            for (i = 0; i < 10; i++) {
                o->part[i]->active = 0;
            }
            obj_part_set_model(o->part[0], SPR(o->slot), 8);
            o->part[0]->active = 1;
            o->part[0]->flags = 49;
            o->part[0]->pos.x = 0.0f;
            o->part[0]->pos.y = 100.0f;
            o->part[0]->pos.z = 0.0f;
        }
        break;
    default:
        o->part[0]->scale.x -= 0.099999994f;
        o->part[0]->scale.y += 0.5f;
        break;
    }
    if (40 <= o->timer) {
        obj_destroy(o);
    }
}
