/* @unit 0c03b1ec-0c03b384 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int math_rand_next(void);

void fx_tick_ayame_state11_ring(GameObject *o);

void fx_spawn_ayame_state11_ring(Vec3 *pos, signed char id)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->pos = *pos;
        o->rot = k_ayame_state11_ring_rot;
        o->scale = k_ayame_state11_ring_scale;
        o->update = fx_tick_ayame_state11_ring;
        part = o->part[0];
        obj_part_set_model(part, ((char *)g_spr_bank_player_fx) + (signed char)(id * 24), 23);
        part->active = 1;
        part->flags = 0x239;
        part->rot.z = (int)((float)(math_rand_next() % 180) * 65536.0f / 360.0f + 0.5f) & 0xffff;
        part->scale.x = 0.19999999f;
        part->scale.y = 0.19999999f;
        part->scale.z = 0.19999999f;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 1.0f;
    }
}

void fx_tick_ayame_state11_ring(GameObject *o)
{
    ObjPart *part;

    switch (o->state) {
    case 0:
        if (++o->timer > 8) {
            o->state++;
        }
        part = o->part[0];
        part->scale.x += 0.19999999f;
        part->scale.y += 0.19999999f;
        part->scale.z += 0.19999999f;
        part->color.r -= 0.099999994f;
        part->color.g -= 0.099999994f;
        part->color.b -= 0.099999994f;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
