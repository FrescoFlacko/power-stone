/* @unit 0c0559bc-0c055d38 -macsave=1 -extra=a=400 */

#include "game/globals.h"

typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model;
    signed char model2;
    char pad[2];
} Title;

extern Title k_banner_challenge_parts[11];

extern int game_play_is_state_07(void);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, signed char id);

void fx_tick_banner_challenge(GameObject *o)
{
    if (game_play_is_state_07()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        if (o->kind != 10) {
            obj_part_set_model(o->part[0], &g_res_font, k_banner_challenge_parts[o->kind].model);
            o->part[0]->active = 0;
            o->part[0]->pos = k_banner_challenge_parts[o->kind].pos;
            o->part[0]->scale = k_banner_challenge_parts[o->kind].scale;
            o->part[0]->flags = 0x11F;
            obj_part_set_model(o->part[1], &g_res_font, k_banner_challenge_parts[o->kind].model2 + 1);
            o->part[1]->active = 0;
            o->part[1]->pos = k_banner_challenge_parts[o->kind].pos;
            o->part[1]->scale = k_banner_challenge_parts[o->kind].scale;
            o->part[1]->flags = 0x31F;
            o->part[1]->color.r = 1.0f;
            o->part[1]->color.g = 0.6999999881f;
            o->part[1]->color.b = 0.0f;
        } else {
            obj_part_set_model(o->part[0], &g_res_font, k_banner_challenge_parts[o->kind].model + g_7f304b);
            o->part[0]->active = 0;
            o->part[0]->pos = k_banner_challenge_parts[o->kind].pos;
            o->part[0]->scale = k_banner_challenge_parts[o->kind].scale;
            o->part[0]->flags = 0x11F;
            obj_part_set_model(o->part[1], &g_res_font,
                               k_banner_challenge_parts[o->kind].model2 + g_7f304b * 2);
            o->part[1]->active = 0;
            o->part[1]->pos = k_banner_challenge_parts[o->kind].pos;
            o->part[1]->scale = k_banner_challenge_parts[o->kind].scale;
            o->part[1]->flags = 0x31F;
            o->part[1]->color.r = 1.0f;
            o->part[1]->color.g = 0.6999999881f;
            o->part[1]->color.b = 0.0f;
        }
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = o->kind * 2 + 1;
                o->sub++;
            }
        case 1:
            if (--o->timer == 0) {
                o->part[1]->active = 1;
                o->part[1]->scale.z = 0.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[1]->scale.z += 0.04999999702f;
            if (o->part[1]->scale.z > 0.5f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->scale.z -= 0.04999999702f;
            if (o->part[1]->scale.z < 0.0f) {
                o->part[0]->flags = 0x71F;
                o->part[0]->color.a = 1.0f;
                o->part[0]->color.r = 1.0f;
                o->part[0]->color.g = 1.0f;
                o->part[0]->color.b = 1.0f;
                o->part[1]->active = 0;
                o->sub++;
            }
            break;
        case 4:
            o->part[0]->color.a -= 0.04999999702f;
            if (o->part[0]->color.a < 0.0f) {
                o->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(o);
}

void fx_spawn_banner_challenge(void)
{
    GameObject *o;
    int i;
    Vec3 s;

    s = k_banner_challenge_scale;
    for (i = 0; i < 11; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = fx_tick_banner_challenge;
            o->scale = s;
        }
    }
}
