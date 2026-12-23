/* @unit 0c028a4c-0c028c88 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void demo_spawn_keyframe_mover(int a, int b, float c)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = demo_tick_keyframe_mover;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->kind = a;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 0x101f;
        o->part[0]->size = 1.0f;
        obj_part_set_model(o->part[0], g_res_syukyaku, a);
        o->state = 0;
        o->step = b;
        if (c != 1.0f) {
            o->flags |= 0x200;
            o->tint.x = c;
            o->tint.y = c;
            o->tint.z = c;
        }
    }
}

void demo_tick_text_slide(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->flags |= 0x200;
    case 1:
        switch (o->sub) {
        case 0:
            switch (o->step) {
            case 0:
                o->step++;
                o->count_c = o->timer;
            case 1:
                if (o->timer != 0) {
                    o->pos.y = o->vel.x + ((o->vel.y - o->vel.x) / (float)o->timer) *
                                              (float)(o->timer - o->count_c);
                } else {
                    o->pos.y = o->vel.y;
                }
                o->count_c--;
                if (o->count_c <= 0) {
                    o->step = 0;
                    o->sub++;
                }
                break;
            }
            break;
        case 1:
            switch (o->step) {
            case 0:
                o->step++;
                o->count_c = o->count_a;
                o->pos.y = o->vel.y;
            case 1:
                o->count_c--;
                if (o->count_c <= 0) {
                    o->step = 0;
                    o->sub++;
                }
                break;
            }
            break;
        case 2:
            switch (o->step) {
            case 0:
                o->step++;
                o->count_c = o->count_b;
            case 1:
                if (o->count_b != 0) {
                    o->pos.y = o->vel.y + ((o->vel.z - o->vel.y) / (float)o->count_b) *
                                              (float)(o->count_b - o->count_c);
                } else {
                    o->pos.y = o->vel.z;
                }
                o->count_c--;
                if (o->count_c <= 0) {
                    obj_destroy(o);
                }
                break;
            }
            break;
        }
        o->tint.x = o->tint.y = o->tint.z = 1.0f;
        break;
    }
}
