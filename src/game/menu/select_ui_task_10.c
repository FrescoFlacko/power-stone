/* @unit 0c0a71c4-0c0a7320 -macsave=1 -extra=a=400 */
/* Update of player select UI task 10 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


void menu_ui_task_10(GameObject *obj)
{
    if (!obj->owner) {
        obj_destroy(obj);
        return;
    }

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 5;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], g_res_csel_ksel, obj->kind + 6);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->part[0]->rot.y = obj->kind * 7281;
        obj->pos.y = 0.0f;
        obj->pos.x = 0.0f;
        obj->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->count_a = (unsigned int)(math_rand_float() * RAND_SPAN) % 6 + 5;
        obj->vel.y = obj->owner->part[0]->rot.y;
        break;
    case 1:
        obj->acc.y = obj->owner->part[0]->rot.y - obj->vel.y;
        obj->vel.y = obj->owner->part[0]->rot.y;
        obj->part[0]->rot.y += obj->acc.y + obj->count_a;
        obj->part[0]->rot.y &= ANGLE_MASK;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
