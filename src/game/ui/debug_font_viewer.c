/* @unit 0c05876c-0c0588d8 -macsave=1 -extra=a=400 */
#define OWN_g_res_font
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p0[12];
    unsigned short trig;
} PadStateView;
extern int g_res_font;

void fx_tick_debug_font_viewer(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(o->part[i], &g_res_font, o->kind + i);
            o->part[i]->active = 1;
            o->part[i]->flags = 287;
        }
    case 1:
        if (g_pad_state[0].trig & 0x40) {
            o->kind += 2;
            if (o->kind > 88) {
                o->kind = 0;
            }
            for (i = 0; i < 2; i++) {
                obj_part_set_model(o->part[i], &g_res_font, o->kind + i);
                o->part[i]->active = 1;
                o->part[i]->flags = 287;
            }
        } else if (g_pad_state[0].trig & 0x80) {
            o->kind -= 2;
            if (o->kind < 0) {
                o->kind = 88;
            }
            for (i = 0; i < 2; i++) {
                obj_part_set_model(o->part[i], &g_res_font, o->kind + i);
                o->part[i]->active = 1;
                o->part[i]->flags = 287;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
