/* @unit 0c0b87b0-0c0b8968 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern int game_should_end_effects(void);
void fx_update_10(GameObject *o);

void fx_spawn_10(GameObject *s, int arg)
{
    register GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = s->slot;
        o->visible = 1;
        o->kind = arg;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_10;
        o->rot = s->rot;
        o->pos = s->pos;
        o->scale = k_fx_spawn_10_scale[arg];
        for (i = 0; i < o->nparts; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
            obj_part_set_model(o->part[i], SPR(s->slot), 2);
        }
    }
}

void fx_update_10(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 8;
        o->count_a = 0;
    case 1:
        o->count_a++;
        if (o->count_a & 2) {
            o->scale.z = o->scale.x += 0.02f;
        } else {
            o->scale.z = o->scale.x -= 0.02f;
        }
        math_vec3_add(&o->scale, &o->scale, &k_fx_update_10_offset[o->kind]);
        if (--o->timer == 0) {
            obj_destroy(o);
            return;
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
