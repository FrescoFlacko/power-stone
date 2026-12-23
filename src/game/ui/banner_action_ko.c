/* @unit 0c05600c-0c056340 -extra=a=400 -macsave=1 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char id0, id1, id2, id3;
} Rec;
extern Rec k_banner_ko_parts[4];
extern int fx_tick_banner_action;

void fx_spawn_banner_action(void)
{
    GameObject *o;
    int i;
    Vec3 v;

    v = k_banner_action_scale;
    for (i = 0; i < 7; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = (void (*)(GameObject *)) & fx_tick_banner_action;
            o->scale = v;
        }
    }
}

void fx_tick_banner_ko(GameObject *o)
{
    if (game_play_is_state_07())
        o->state = 2;
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], g_res_font, k_banner_ko_parts[o->kind].id0);
        o->part[0]->active = 0;
        o->part[0]->pos = k_banner_ko_parts[o->kind].pos;
        o->part[0]->scale = k_banner_ko_parts[o->kind].scale;
        o->part[0]->flags = 0x11F;
        obj_part_set_model(o->part[1], g_res_font, k_banner_ko_parts[o->kind].id1);
        o->part[1]->active = 0;
        o->part[1]->pos = k_banner_ko_parts[o->kind].pos;
        o->part[1]->scale = k_banner_ko_parts[o->kind].scale;
        o->part[1]->flags = 0x31F;
        o->part[1]->color.r = 0.099999994f;
        o->part[1]->color.g = 0.099999994f;
        o->part[1]->color.b = 0.099999994f;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = o->kind * 10 + 1;
                o->sub++;
            }
            break;
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[1]->active = 0;
                o->part[0]->pos.z = 0.099999994f;
                o->part[1]->pos.z = 0.0f;
                o->part[1]->scale.z = 1.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.z -= 0.19999999f;
            o->part[1]->pos.z -= 0.19999999f;
            if (o->part[1]->pos.z <= -5.0f) {
                o->timer = 11 - o->kind * 10;
                o->sub++;
            }
            break;
        case 3:
            if (--o->timer == 0) {
                o->part[1]->active = 1;
                o->timer = 5;
                o->sub++;
            }
            break;
        case 4:
            o->part[0]->pos.x -= 0.01f;
            o->part[0]->pos.y += 0.01f;
            o->part[1]->pos.x += 0.01f;
            o->part[1]->pos.y -= 0.01f;
            if (--o->timer == 0) {
                o->timer = 70;
                o->sub++;
            }
            break;
        case 5:
            if (--o->timer == 0)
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
