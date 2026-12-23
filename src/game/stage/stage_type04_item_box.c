/* @unit 0c0af000-0c0af23c -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
extern void stage_obj_load_layout_pos(GameObject *);
extern void stage_obj_on_break(GameObject *);
extern void fx_spawn_thrown_item_kind(Vec3 *, int);
extern void snd_play_stage_obj_se(int, int, int);

void stage_type04_mode_00_spin(GameObject *o)
{
    switch (o->f30e) {
    case 1:
        o->rot.y = (unsigned short)(o->rot.y + 0x16C);
        break;
    }
}

void stage_type04_mode_19(GameObject *o)
{
    int stage;

    switch (o->state) {
    case 0:
        if (o->timer / 2 % 2)
            o->pos.x += 5.0f;
        else
            o->pos.x -= 5.0f;
        if (++o->timer >= 20) {
            o->state++;
            o->timer = 0;
            o->vel.y = 0.0f;
            o->acc.y = -1.0f;
            o->slot = o->owner->slot;
            o->hit_on[0] = 0;
            stage = g_stage_id;
            switch (o->f30e) {
            case 1:
                snd_play_stage_obj_se(stage, o->slot, 2);
                break;
            case 4:
                snd_play_stage_obj_se(stage, o->slot, 2);
                break;
            }
        }
        break;
    case 1:
        if (o->nwalls) {
            stage_obj_on_break(o);
            if (o->f30e == 2)
                fx_spawn_thrown_item_kind(&o->pos, 1);
            o->state++;
            return;
        }
        o->pos.y += o->vel.y;
        o->vel.y += o->acc.y;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void stage_type04_update(GameObject *o)
{
    switch (o->mode) {
    case 0:
        stage_type04_mode_00_spin(o);
        break;
    case 19:
        stage_type04_mode_19(o);
        break;
    }
}

void stage_spawn_type04(StageRec *rec)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 5;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->mode = 0;
        o->update = stage_type04_update;
        o->kind = 4;
        o->rec = rec;
        o->f30e = rec->f1;
        o->special_flag = 2;
        o->f2da = 1;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        o->rec_index = rec->rec_index;
        obj_set_record(o, rec->rec_index);
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        stage_obj_load_layout_pos(o);
        o->scale = k_stage_spawn_type04_scale;
        obj_part_set_model(o->part[0], g_res_stage_b, rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 1;
    }
}
