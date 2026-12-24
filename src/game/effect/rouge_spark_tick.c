/* @unit 0c03ba28-0c03bcac -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void obj_part_change_model(ObjPart *p, void *res, int id);

/* Advances the 16-frame flipbook of this effect */
void fx_anim_flipbook_rouge_spark_burst(GameObject *obj)
{
    if (--obj->count_b < 0) {
        obj->count_b = 4;
        if (++obj->count_c > 15)
            obj->count_c = 0;
        obj_part_change_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
            (signed char)obj->count_c + 10);
    }
}

void fx_tick_rouge_spark_burst(GameObject *obj)
{
    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 0;
        obj->vel.x = math_sin_angle16(obj->rot.y) * (float)(obj->kind * 2);
        obj->vel.z = math_cos_angle16(obj->rot.y) * (float)(obj->kind * 2);
        obj->vel.y = 0.0f;
        obj->scale.z = 0.01f;
    case 1:
        obj->timer++;
        if (obj->scale.z < 0.049999997f + (float)obj->kind * 0.029999999f)
            obj->scale.z += 0.01f;
        obj->scale.x = obj->scale.y = obj->scale.z;
        obj->part[0]->scale.x = obj->scale.x;
        obj->part[0]->scale.y = obj->scale.y;
        obj->part[0]->scale.z = obj->scale.z;
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        if (obj->timer >= 20) {
            obj->state++;
            obj->timer = 10;
            obj->vel.x = math_sin_angle16(obj->rot.y) * 2.0f;
            obj->vel.z = math_cos_angle16(obj->rot.y) * 2.0f;
            obj->vel.y = 2.0f;
        }
        fx_anim_flipbook_rouge_spark_burst(obj);
        break;
    case 2:
        if (--obj->timer == 0)
            obj->state++;
        obj->part[0]->color.r -= 0.099999994f;
        obj->part[0]->color.g -= 0.099999994f;
        obj->part[0]->color.b -= 0.099999994f;
        if (obj->part[0]->color.r < 0.0f)
            obj->part[0]->color.r = 0.0f;
        if (obj->part[0]->color.g < 0.0f)
            obj->part[0]->color.g = 0.0f;
        if (obj->part[0]->color.b < 0.0f)
            obj->part[0]->color.b = 0.0f;
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        fx_anim_flipbook_rouge_spark_burst(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
