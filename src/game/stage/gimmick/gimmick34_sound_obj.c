/* @unit 0c0b4a18-0c0b4c0c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p0[2];
    signed char model, f3, f4, f5, f6, f7, f8, f9;
} Cfg;
#define DEG(x) ((int)((x)*65536.0f / 360.0f + 0.5f) & 0xFFFF)

void stage_gimmick_34_spawn(Cfg *c)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 9;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_34_update;
        o->kind = 13;
        o->rec = (StageRec *)c;
        o->special_flag = c->f8;
        o->f2da = c->f9;
        o->hit_a = c->f4;
        o->hit_b = c->f5;
        o->rec_index = c->f6;
        obj_set_record(o, o->rec_index);
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_34_scale;
        obj_part_set_model(o->part[0], g_res_stage_b, c->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 1;
    }
}

void stage_gimmick_34_update(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (o->hit_count) {
            o->state++;
            o->timer = 0;
        } else if (++o->timer >= 60) {
            o->timer = 0;
            obj_set_record(o, o->rec_index);
        }
        break;
    default:
        if (++o->timer >= 60) {
            o->state = 0;
            o->timer = 0;
            obj_set_record(o, o->rec_index);
        }
        break;
    }
    o->count_a += 2;
    if (o->count_a >= 360)
        o->count_a = 0;
    o->rot.z = (int)(math_sin_angle16(DEG(o->count_a)) * 851968.0f / 360.0f + 0.5f) & 0xFFFF;
    if (o->count_a == 134 || o->count_a == 314)
        snd_play_stage_obj_se(g_stage_id, 2, 1);
}
