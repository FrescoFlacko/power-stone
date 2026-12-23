/* @unit 0c0567c4-0c056bb4 -macsave=1 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model;
    signed char model2;
    char pad[2];
} LabelDef;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_play_is_state_07(void);
extern int fx_tick_banner_hurry_up;
extern LabelDef k_banner_double_ko_parts[8];

void fx_tick_banner_double_ko(GameObject *o);

void fx_spawn_banner_hurry_up(void)
{
    Vec3 scale;
    GameObject *o;
    int i;

    scale = k_banner_hurry_up_scale;
    for (i = 0; i < 7; i++) {
        if ((o = obj_create(6, 1, 1, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = (void (*)(GameObject *)) & fx_tick_banner_hurry_up;
            o->scale = scale;
        }
    }
}

void fx_tick_banner_double_ko(GameObject *o)
{
    if (game_play_is_state_07()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        if (o->kind < 6) {
            obj_part_set_model(o->part[0], &g_res_font, k_banner_double_ko_parts[o->kind].model);
            o->part[0]->active = 0;
            o->part[0]->pos = k_banner_double_ko_parts[o->kind].pos;
            o->part[0]->scale = k_banner_double_ko_parts[o->kind].scale;
            o->part[0]->flags = 0x31F;
            o->part[0]->color.r = 0.0f;
            o->part[0]->color.g = 0.0f;
            o->part[0]->color.b = 1.0f;
            obj_part_set_model(o->part[1], &g_res_font, k_banner_double_ko_parts[o->kind].model2 + 1);
            o->part[1]->active = 0;
            o->part[1]->pos = k_banner_double_ko_parts[o->kind].pos;
            o->part[1]->scale = k_banner_double_ko_parts[o->kind].scale;
            o->part[1]->flags = 0x11F;
        } else {
            obj_part_set_model(o->part[0], &g_res_font, k_banner_double_ko_parts[o->kind].model);
            o->part[0]->active = 0;
            o->part[0]->pos = k_banner_double_ko_parts[o->kind].pos;
            o->part[0]->scale = k_banner_double_ko_parts[o->kind].scale;
            o->part[0]->flags = 0x31F;
            o->part[0]->color.r = 1.0f;
            o->part[0]->color.g = 0.299999982f;
            o->part[0]->color.b = 0.0f;
            obj_part_set_model(o->part[1], &g_res_font, k_banner_double_ko_parts[o->kind].model2 + 1);
            o->part[1]->active = 0;
            o->part[1]->pos = k_banner_double_ko_parts[o->kind].pos;
            o->part[1]->scale = k_banner_double_ko_parts[o->kind].scale;
            o->part[1]->flags = 0x11F;
        }
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = o->kind * 5 + 1;
                o->sub++;
            }
            break;
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[1]->active = 1;
                o->part[0]->pos.z = 0.0f;
                o->part[1]->pos.z = 0.0f;
                o->part[1]->scale.z = 1.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.z -= 0.199999988f;
            o->part[1]->pos.z -= 0.199999988f;
            if (o->part[1]->pos.z <= -5.0f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->scale.z -= 0.04f;
            if (o->part[1]->scale.z < 0.0f) {
                o->timer = 60 - o->kind * 5;
                o->sub++;
            }
            break;
        case 4:
            if (--o->timer == 0) {
                o->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(o);
}

void fx_spawn_banner_double_ko(void)
{
    Vec3 scale;
    GameObject *o;
    int i;

    scale = k_banner_double_ko_scale;
    for (i = 0; i < 8; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = fx_tick_banner_double_ko;
            o->scale = scale;
        }
    }
}
