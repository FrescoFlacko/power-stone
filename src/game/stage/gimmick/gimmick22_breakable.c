/* @unit 0c0b1e50-0c0b217c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char m[4];
} ModelBank;

void stage_gimmick_22_spawn(StageRec *rec)
{
    GameObject *o;

    if ((o = obj_create(4, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 9;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_22_update;
        o->kind = 15;
        o->rec = rec;
        o->f30e = rec->f1;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 0;
        stage_obj_load_layout_pos(o);
        o->rot = k_gimmick_22_rot;
        o->scale = k_gimmick_22_scale;
        obj_part_set_model(o->part[0], &g_res_stage_b, rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_22_update(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (obj_find_hitting_player(o)) {
            stage_gimmick_22_spawn_b(o, 2);
            o->state++;
        }
        break;
    case 1:
        obj_destroy(o);
        break;
    }
}

void stage_gimmick_22_spawn_b(GameObject *src, char id)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 9;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_22_update_b;
        o->kind = 15;
        o->rec = src->rec;
        o->hit_a = 18;
        o->hit_b = 61;
        o->hit_on[0] = 0;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale = k_gimmick_22_scale;
        o->vel = k_gimmick_22_spawn_b_vel;
        o->timer = 90;
        obj_part_set_model(o->part[0], &g_res_stage_b, src->rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 1039;
        o->part[0]->color.a = 1.0f;
    }
}

void stage_gimmick_22_update_b(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        if (--o->timer <= 60) {
            i = o->timer;
            o->rot.z -= k_gimmick_22_update_b_rot[i & 3];
            if (o->timer == 0) {
                o->state++;
                obj_set_record(o, 35);
            }
        }
        break;
    case 1:
        o->vel.z += 24.0f;
        o->rot.z -= o->vel.z;
        o->rot.z &= 0xFFFF;
        if (o->rot.z <= 0xC000) {
            o->hit_on[0] = 1;
            o->rot.z = 0xC000;
            fx_spawn_spark_rings(o->slot, &o->pos, 2.0f, 240.0f);
            snd_play_stage_obj_se(g_stage_id, o->slot, 3);
            cam_set_shake_ramp(20, 20);
            o->timer = 60;
            o->state++;
            stage_obj_on_break(o);
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
