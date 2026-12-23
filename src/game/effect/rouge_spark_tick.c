/* @unit 0c03ba28-0c03bcac -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void obj_part_change_model(ObjPart *p, void *res, int id);

void fx_anim_flipbook_rouge_spark_burst(GameObject *o)
{
    if (--o->count_b < 0) {
        o->count_b = 4;
        if (++o->count_c > 15)
            o->count_c = 0;
        obj_part_change_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                     (signed char)o->count_c + 10);
    }
}

void fx_tick_rouge_spark_burst(GameObject *o)
{
    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 0;
        o->vel.x = math_sin_angle16(o->rot.y) * (float)(o->kind * 2);
        o->vel.z = math_cos_angle16(o->rot.y) * (float)(o->kind * 2);
        o->vel.y = 0.0f;
        o->scale.z = 0.01f;
    case 1:
        o->timer++;
        if (o->scale.z < 0.049999997f + (float)o->kind * 0.029999999f)
            o->scale.z += 0.01f;
        o->scale.x = o->scale.y = o->scale.z;
        o->part[0]->scale.x = o->scale.x;
        o->part[0]->scale.y = o->scale.y;
        o->part[0]->scale.z = o->scale.z;
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        if (o->timer >= 20) {
            o->state++;
            o->timer = 10;
            o->vel.x = math_sin_angle16(o->rot.y) * 2.0f;
            o->vel.z = math_cos_angle16(o->rot.y) * 2.0f;
            o->vel.y = 2.0f;
        }
        fx_anim_flipbook_rouge_spark_burst(o);
        break;
    case 2:
        if (--o->timer == 0)
            o->state++;
        o->part[0]->color.r -= 0.099999994f;
        o->part[0]->color.g -= 0.099999994f;
        o->part[0]->color.b -= 0.099999994f;
        if (o->part[0]->color.r < 0.0f)
            o->part[0]->color.r = 0.0f;
        if (o->part[0]->color.g < 0.0f)
            o->part[0]->color.g = 0.0f;
        if (o->part[0]->color.b < 0.0f)
            o->part[0]->color.b = 0.0f;
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        fx_anim_flipbook_rouge_spark_burst(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}
