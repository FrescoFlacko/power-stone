/* @unit 0c056e2c-0c057128 -macsave=1 -extra=a=400 */
/* The spawner of DRAW and the update of the winner's name */
#define OWN_g_res_font
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char model; /* 0x18 */
    char p19[3];
} FontPart;
extern FontPart *k_banner_name_parts_region0[];
extern int g_res_font;
extern int fx_tick_banner_draw;

void fx_spawn_banner_draw(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;

    scale = k_banner_draw_scale;
    for (i = 0; i < 4; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = (void (*)(GameObject *)) & fx_tick_banner_draw;
            obj->scale = scale;
        }
    }
}

/* Runs one letter of the round winner's name. The letters open ten frames apart and all leave
   together. The fade-out lasts only one frame, because its test ends the letter while the alpha is
   still above zero. */
void fx_tick_banner_winner_name(GameObject *obj)
{
    FontPart *font;
    int i;

    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        font = k_banner_name_parts_region0[*(
            signed char *)&g_player0_char_id[(unsigned short)(g_round_winner_side * 0x72D0)]];
        for (i = 0; i < 2; i++) {
            obj_part_set_model(obj->part[i], &g_res_font, font[obj->kind].model + i);
            obj->part[i]->active = 0;
            obj->part[i]->pos = font[obj->kind].pos;
            obj->part[i]->scale = font[obj->kind].scale;
            if (i == 0) {
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT | DRAW_ALPHA;
                obj->part[i]->color.a = 1.0f;
                obj->part[i]->color.r = 1.0f;
                obj->part[i]->color.g = 1.0f;
                obj->part[i]->color.b = 0.0f;
            } else {
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
            }
        }
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = obj->kind * 10 + 1;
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
                obj->timer = 100 - obj->kind * 10;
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
            if (obj->part[0]->color.a) {
                obj->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(obj);
}
