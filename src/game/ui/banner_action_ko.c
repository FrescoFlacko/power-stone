/* @unit 0c05600c-0c056340 -extra=a=400 -macsave=1 */
/* Update of the KO banner and the spawner of ACTION */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char id0, id1, id2, id3;
} Rec;
extern Rec k_banner_ko_parts[4];
extern int fx_tick_banner_action;

void fx_spawn_banner_action(void)
{
    GameObject *obj;
    int i;
    Vec3 scale;

    scale = k_banner_action_scale;
    for (i = 0; i < 7; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = (void (*)(GameObject *)) & fx_tick_banner_action;
            obj->scale = scale;
        }
    }
}

/* Runs one letter of the K.O. banner. The letters fly in ten frames apart; then a dark copy
   appears behind each and the two slide apart for five frames, which leaves a drop shadow. The
   banner stays for 70 more frames. */
void fx_tick_banner_ko(GameObject *obj)
{
    if (game_play_is_state_07())
        obj->state = 2;
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], g_res_font, k_banner_ko_parts[obj->kind].id0);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_ko_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_ko_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        obj_part_set_model(obj->part[1], g_res_font, k_banner_ko_parts[obj->kind].id1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_ko_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_ko_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 0.099999994f;
        obj->part[1]->color.g = 0.099999994f;
        obj->part[1]->color.b = 0.099999994f;
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = obj->kind * 10 + 1;
                obj->sub++;
            }
            break;
        case 1:
            if (--obj->timer == 0) {
                obj->part[0]->active = 1;
                obj->part[1]->active = 0;
                obj->part[0]->pos.z = 0.099999994f;
                obj->part[1]->pos.z = 0.0f;
                obj->part[1]->scale.z = 1.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->pos.z -= 0.19999999f;
            obj->part[1]->pos.z -= 0.19999999f;
            if (obj->part[1]->pos.z <= -5.0f) {
                obj->timer = 11 - obj->kind * 10;
                obj->sub++;
            }
            break;
        case 3:
            if (--obj->timer == 0) {
                obj->part[1]->active = 1;
                obj->timer = 5;
                obj->sub++;
            }
            break;
        case 4:
            obj->part[0]->pos.x -= 0.01f;
            obj->part[0]->pos.y += 0.01f;
            obj->part[1]->pos.x += 0.01f;
            obj->part[1]->pos.y -= 0.01f;
            if (--obj->timer == 0) {
                obj->timer = 70;
                obj->sub++;
            }
            break;
        case 5:
            if (--obj->timer == 0)
                obj->state++;
            break;
        }
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
