/* @unit 0c056bb4-0c056e2c -macsave=1 -extra=a=400 */
/* Update of the DRAW banner */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model;
    signed char model2;
    char pad[2];
} LabelDef;
extern LabelDef k_banner_draw_parts[4];

/* Runs one letter of the DRAW banner: it opens behind its stretching copy, stays for 60 frames and
   fades out. It ends early when the win pose is over. */
void fx_tick_banner_draw(GameObject *obj)
{
    if (game_play_is_state_07() || game_is_win_pose_over()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], g_res_font, k_banner_draw_parts[obj->kind].model);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_draw_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_draw_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 0.7f;
        obj->part[0]->color.b = 0.0f;
        obj_part_set_model(obj->part[1], g_res_font, k_banner_draw_parts[obj->kind].model2 + 1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_draw_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_draw_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 1;
                obj->sub++;
            }
        case 1:
            if (--obj->timer == 0) {
                obj->part[1]->active = 1;
                obj->part[1]->scale.z = 0.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[1]->scale.z += 0.049999997f;
            if (obj->part[1]->scale.z > 0.5f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.049999997f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[1]->active = 0;
                obj->timer = 60;
                obj->sub++;
            }
            break;
        case 4:
            if (--obj->timer == 0) {
                obj->sub++;
            }
            break;
        case 5:
            obj->part[0]->color.a -= 0.099999994f;
            if (obj->part[0]->color.a < 0.0f) {
                obj->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(obj);
}
