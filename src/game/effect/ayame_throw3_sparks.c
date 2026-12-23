/* @unit 0c039c6c-0c039ed8 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int math_rand_next(void);
void fx_spawn_ayame_throw3_sparks(Vec3 *pos, Rot3 *rot, signed char id, signed char delay);
void fx_tick_ayame_throw3_sparks(GameObject *o);

void fx_spawn_ayame_throw3_sparks_default(Vec3 *pos, Rot3 *rot, signed char id)
{
    fx_spawn_ayame_throw3_sparks(pos, rot, id, 10);
    if (0U)
        pos = 0;
}

void fx_spawn_ayame_throw3_sparks(Vec3 *pos, Rot3 *rot, signed char id, signed char delay)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 5;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = delay;
        o->pos = *pos;
        o->rot = *rot;
        o->scale = k_ayame_throw3_sparks_scale;
        o->attach_mtx = 0;
        o->update = fx_tick_ayame_throw3_sparks;
        for (i = 0; i < 10; i++) {
            part = o->part[i];
            obj_part_set_model(part, ((char *)g_spr_bank_player_fx) + (signed char)(id * 24), 20);
            part->active = 0;
            part->flags = 19;
        }
    }
}

void fx_tick_ayame_throw3_sparks(GameObject *o)
{
    ObjPart *part;
    int i;

    switch (o->state) {
    case 0:
        for (i = 0; i < 10; i++) {
            part = o->part[i];
            part->pos.x = math_rand_next() % 100 - 50;
            part->pos.y = math_rand_next() % 100 + 150;
            part->pos.z = math_rand_next() % 100;
            part->rot.x = 0x2000;
        }
        o->state++;
        break;
    case 1:
        o->timer++;
        for (i = 0; i < 10; i++) {
            if (o->timer > o->count_a + i + 5) {
                o->part[i]->active = 0;
            } else if (o->timer > o->count_a + i) {
                part = o->part[i];
                part->active = 1;
                part->pos.y += 30.0f;
                part->pos.z += 30.0f;
                part->scale.x -= 0.14999999f;
                part->scale.y += 0.5f;
                part->scale.z -= 0.14999999f;
            }
        }
        if (o->timer > o->count_a + 15) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
