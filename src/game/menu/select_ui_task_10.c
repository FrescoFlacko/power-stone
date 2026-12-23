/* @unit 0c0a71c4-0c0a7320 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


void menu_ui_task_10(GameObject *o)
{
    if (!o->owner) {
        obj_destroy(o);
        return;
    }

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 5;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], g_res_csel_ksel, o->kind + 6);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->part[0]->rot.y = o->kind * 7281;
        o->pos.y = 0.0f;
        o->pos.x = 0.0f;
        o->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->count_a = (unsigned int)(math_rand_float() * 255.0f) % 6 + 5;
        o->vel.y = o->owner->part[0]->rot.y;
        break;
    case 1:
        o->acc.y = o->owner->part[0]->rot.y - o->vel.y;
        o->vel.y = o->owner->part[0]->rot.y;
        o->part[0]->rot.y += o->acc.y + o->count_a;
        o->part[0]->rot.y &= 0xFFFF;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
