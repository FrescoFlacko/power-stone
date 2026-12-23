/* @unit 0c056e2c-0c057128 -macsave=1 -extra=a=400 */
#define OWN_g_res_font
#include "game/globals.h"
#include "game/protos.h"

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
    GameObject *o;
    int i;

    scale = k_banner_draw_scale;
    for (i = 0; i < 4; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = (void (*)(GameObject *)) & fx_tick_banner_draw;
            o->scale = scale;
        }
    }
}

void fx_tick_banner_winner_name(GameObject *o)
{
    FontPart *font;
    int i;

    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        font = k_banner_name_parts_region0[*(
            signed char *)&g_player0_char_id[(unsigned short)(g_round_winner_side * 0x72D0)]];
        for (i = 0; i < 2; i++) {
            obj_part_set_model(o->part[i], &g_res_font, font[o->kind].model + i);
            o->part[i]->active = 0;
            o->part[i]->pos = font[o->kind].pos;
            o->part[i]->scale = font[o->kind].scale;
            if (i == 0) {
                o->part[i]->flags = 0x71F;
                o->part[i]->color.a = 1.0f;
                o->part[i]->color.r = 1.0f;
                o->part[i]->color.g = 1.0f;
                o->part[i]->color.b = 0.0f;
            } else {
                o->part[i]->flags = 0x11F;
            }
        }
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = o->kind * 10 + 1;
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
                o->timer = 100 - o->kind * 10;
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
            if (o->part[0]->color.a) {
                o->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(o);
}
