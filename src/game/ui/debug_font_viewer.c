/* @unit 0c05876c-0c0588d8 -macsave=1 -extra=a=400 */
/* Debug viewer of the font sprites */
#define OWN_g_res_font
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char p0[12];
    unsigned short trig;
} PadStateView;
extern int g_res_font;

void fx_tick_debug_font_viewer(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 60;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(obj->part[i], &g_res_font, obj->kind + i);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        }
    case 1:
        if (g_pad_state[0].trig & BTN_LEFT) {
            obj->kind += 2;
            if (obj->kind > 88) {
                obj->kind = 0;
            }
            for (i = 0; i < 2; i++) {
                obj_part_set_model(obj->part[i], &g_res_font, obj->kind + i);
                obj->part[i]->active = 1;
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
            }
        } else if (g_pad_state[0].trig & BTN_RIGHT) {
            obj->kind -= 2;
            if (obj->kind < 0) {
                obj->kind = 88;
            }
            for (i = 0; i < 2; i++) {
                obj_part_set_model(obj->part[i], &g_res_font, obj->kind + i);
                obj->part[i]->active = 1;
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
