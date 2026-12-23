/* @unit 0c047df4-0c048074 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *part, void *res, char id);
void fx_tick_item_sparkle(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_spawn_item_sparkle(Vec3 *pos)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) == 0)
        return;
    o->active = 1;
    o->visible = 1;
    o->slot = 2;
    o->flags = 41;
    o->prio = 1;
    o->update = fx_tick_item_sparkle;
    o->pos = *pos;
    o->pos.x += ((float)RAND(5) + 1.0f) * 10.0f - 25.0f;
    o->pos.y += ((float)RAND(4) + 1.0f) * 10.0f;
    o->pos.z += ((float)RAND(5) + 1.0f) * 10.0f - 25.0f;
    o->attach_mtx = 0;
    o->rot = k_fx_spawn_item_sparkle_rot;
    o->rot.z = (RAND(4) * 0x4000) & 0xFFFF;
    o->scale = k_fx_spawn_item_sparkle_scale;
    o->owner = 0;
    o->timer = 4;
    o->count_a = 0;
    part = o->part[0];
    obj_part_set_model(part, g_res_kyoutsuu, o->count_a + 128);
    part->active = 1;
    part->flags = 15;
    part->pos.z = 50.0f;
}

void fx_tick_item_sparkle(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (--o->timer == 0) {
            if (++o->count_a >= 4) {
                o->state++;
                o->visible = 0;
            } else {
                o->timer = 4;
                obj_part_change_model(o->part[0], g_res_kyoutsuu, o->count_a + 128);
            }
        }
        break;
    case 1:
        o->state++;
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
