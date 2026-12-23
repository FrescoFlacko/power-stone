/* @unit 0c056bb4-0c056e2c -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model;
    signed char model2;
    char pad[2];
} LabelDef;
extern LabelDef k_banner_draw_parts[4];

void fx_tick_banner_draw(GameObject *o)
{
    if (game_play_is_state_07() || game_is_win_pose_over()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], g_res_font, k_banner_draw_parts[o->kind].model);
        o->part[0]->active = 0;
        o->part[0]->pos = k_banner_draw_parts[o->kind].pos;
        o->part[0]->scale = k_banner_draw_parts[o->kind].scale;
        o->part[0]->flags = 0x71F;
        o->part[0]->color.a = 1.0f;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 0.7f;
        o->part[0]->color.b = 0.0f;
        obj_part_set_model(o->part[1], g_res_font, k_banner_draw_parts[o->kind].model2 + 1);
        o->part[1]->active = 0;
        o->part[1]->pos = k_banner_draw_parts[o->kind].pos;
        o->part[1]->scale = k_banner_draw_parts[o->kind].scale;
        o->part[1]->flags = 0x11F;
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
                o->part[1]->active = 1;
                o->part[1]->scale.z = 0.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[1]->scale.z += 0.049999997f;
            if (o->part[1]->scale.z > 0.5f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->scale.z -= 0.049999997f;
            if (o->part[1]->scale.z < 0.0f) {
                o->part[1]->active = 0;
                o->timer = 60;
                o->sub++;
            }
            break;
        case 4:
            if (--o->timer == 0) {
                o->sub++;
            }
            break;
        case 5:
            o->part[0]->color.a -= 0.099999994f;
            if (o->part[0]->color.a < 0.0f) {
                o->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(o);
}
