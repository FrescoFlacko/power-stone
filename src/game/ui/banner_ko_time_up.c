/* @unit 0c056340-0c0567c4 -extra=a=400 -macsave=1 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char id0, id1, id2, id3;
} Rec;
extern Rec k_banner_time_up_parts[6];
extern Rec k_banner_hurry_up_parts[6];
extern int game_play_is_state_07(void);
extern int fx_tick_banner_ko;

void fx_spawn_banner_ko(void)
{
    GameObject *o;
    int i;
    Vec3 v;

    v = k_banner_ko_scale;
    for (i = 0; i < 2; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = (void (*)(GameObject *)) & fx_tick_banner_ko;
            o->scale = v;
        }
    }
}

void fx_tick_banner_time_up(GameObject *o)
{
    if (game_play_is_state_07())
        o->state = 2;
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], g_res_font, k_banner_time_up_parts[o->kind].id0);
        o->part[0]->active = 1;
        o->part[0]->pos = k_banner_time_up_parts[o->kind].pos;
        o->part[0]->scale = k_banner_time_up_parts[o->kind].scale;
        o->part[0]->flags = 0x11F;
        obj_part_set_model(o->part[1], g_res_font, k_banner_time_up_parts[o->kind].id1 + 1);
        o->part[1]->active = 1;
        o->part[1]->pos = k_banner_time_up_parts[o->kind].pos;
        o->part[1]->scale = k_banner_time_up_parts[o->kind].scale;
        o->part[1]->flags = 0x31F;
        o->part[1]->color.r = 0.0f;
        o->part[1]->color.g = 0.0f;
        o->part[1]->color.b = 1.0f;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 1;
                o->sub++;
            }
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[1]->active = 1;
                o->part[0]->pos.x += 4.0f;
                o->part[1]->pos.x += 4.0f;
                o->part[1]->scale.z = 0.29999998f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.x -= 0.099999994f;
            o->part[1]->pos.x -= 0.099999994f;
            if (o->part[0]->pos.x < -4.0f)
                o->state++;
            break;
        }
        if (0U) {
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_banner_time_up(void)
{
    GameObject *o;
    int i;
    Vec3 v;

    v = k_banner_time_up_scale;
    for (i = 0; i < 6; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = fx_tick_banner_time_up;
            o->scale = v;
        }
    }
}

void fx_tick_banner_hurry_up(GameObject *o)
{
    if (game_play_is_state_07())
        o->state = 2;
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], g_res_font, k_banner_hurry_up_parts[o->kind].id0);
        o->part[0]->active = 1;
        o->part[0]->pos = k_banner_hurry_up_parts[o->kind].pos;
        o->part[0]->scale = k_banner_hurry_up_parts[o->kind].scale;
        o->part[0]->flags = 0x71F;
        o->part[0]->color.a = 0.59999996f;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 0.0f;
        o->part[0]->color.b = 0.0f;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 1;
                o->sub++;
            }
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[0]->pos.x += 4.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.x -= 0.099999994f;
            if (o->part[0]->pos.x < -4.0f)
                o->state++;
            break;
        }
        if (0U) {
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
