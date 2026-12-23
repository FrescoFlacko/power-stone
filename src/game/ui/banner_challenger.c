/* @unit 0c0584e8-0c05876c -macsave=1 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model, model2;
} Title;
extern Title k_banner_new_challenger_parts[23];

void fx_tick_banner_new_challenger(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], g_res_font, k_banner_new_challenger_parts[o->kind].model);
        o->part[0]->active = 1;
        o->part[0]->pos = k_banner_new_challenger_parts[o->kind].pos;
        o->part[0]->scale = k_banner_new_challenger_parts[o->kind].scale;
        o->part[0]->flags = 287;
        obj_part_set_model(o->part[1], g_res_font, k_banner_new_challenger_parts[o->kind].model2 + 1);
        o->part[1]->active = 1;
        o->part[1]->pos = k_banner_new_challenger_parts[o->kind].pos;
        o->part[1]->scale = k_banner_new_challenger_parts[o->kind].scale;
        o->part[1]->flags = 287;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 1;
                o->sub++;
            }
            break;
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[1]->active = 1;
                o->part[0]->pos.z = 0.0f;
                o->part[1]->pos.z = 0.0f;
                o->part[1]->scale.z = 0.299999982f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.z -= 0.199999988f;
            o->part[1]->pos.z -= 0.199999988f;
            if (o->part[1]->pos.z <= -5.0f)
                o->sub++;
            break;
        case 3:
            o->part[1]->scale.z -= 0.0299999993f;
            if (o->part[1]->scale.z < 0.0f)
                o->sub++;
            break;
        case 4:
            if (g_boot_screen_step[0] != 7)
                o->state++;
            break;
        }
        return;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_banner_new_challenger(void)
{
    GameObject *o;
    int i;
    Vec3 s;

    s = k_banner_new_challenger_scale;
    for (i = 0; i < 23; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = fx_tick_banner_new_challenger;
            o->scale = s;
        }
    }
}
