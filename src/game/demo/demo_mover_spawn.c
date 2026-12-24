/* @unit 0c028a4c-0c028c88 -extra=a=400 */
/* Attract demo: sliding text and the spawner of the keyframe movers */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


void demo_spawn_keyframe_mover(int kind, int step, float tint)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = demo_tick_keyframe_mover;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->kind = kind;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_CULL_RADIUS;
        obj->part[0]->size = 1.0f;
        obj_part_set_model(obj->part[0], g_res_syukyaku, kind);
        obj->state = 0;
        obj->step = step;
        if (tint != 1.0f) {
            obj->flags |= DRAW_TINT;
            obj->tint.x = tint;
            obj->tint.y = tint;
            obj->tint.z = tint;
        }
    }
}

/* Slides a line of demo text in, holds it and slides it out */
void demo_tick_text_slide(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->flags |= DRAW_TINT;
    case 1:
        switch (obj->sub) {
        case 0:
            switch (obj->step) {
            case 0:
                obj->step++;
                obj->count_c = obj->timer;
            case 1:
                if (obj->timer != 0) {
                    obj->pos.y = obj->vel.x + ((obj->vel.y - obj->vel.x) / (float)obj->timer) *
                                                  (float)(obj->timer - obj->count_c);
                } else {
                    obj->pos.y = obj->vel.y;
                }
                obj->count_c--;
                if (obj->count_c <= 0) {
                    obj->step = 0;
                    obj->sub++;
                }
                break;
            }
            break;
        case 1:
            switch (obj->step) {
            case 0:
                obj->step++;
                obj->count_c = obj->count_a;
                obj->pos.y = obj->vel.y;
            case 1:
                obj->count_c--;
                if (obj->count_c <= 0) {
                    obj->step = 0;
                    obj->sub++;
                }
                break;
            }
            break;
        case 2:
            switch (obj->step) {
            case 0:
                obj->step++;
                obj->count_c = obj->count_b;
            case 1:
                if (obj->count_b != 0) {
                    obj->pos.y = obj->vel.y + ((obj->vel.z - obj->vel.y) / (float)obj->count_b) *
                                                  (float)(obj->count_b - obj->count_c);
                } else {
                    obj->pos.y = obj->vel.z;
                }
                obj->count_c--;
                if (obj->count_c <= 0) {
                    obj_destroy(obj);
                }
                break;
            }
            break;
        }
        obj->tint.x = obj->tint.y = obj->tint.z = 1.0f;
        break;
    }
}
