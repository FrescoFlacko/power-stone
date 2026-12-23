/* @unit 0c0b1b34-0c0b1e50 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char m[4];
} ModelBank;
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void stage_gimmick_21_spawn(StageRec *rec)
{
    GameObject *o;
    int i;

    for (i = 0; i < 7; i++) {
        if ((o = obj_create(4, 1, 1, 0)) != 0) {
            o->active = 1;
            o->visible = 1;
            o->slot = 2;
            o->flags = 5;
            o->prio = 25;
            o->state = 0;
            o->sub = 0;
            o->update = stage_gimmick_21_update;
            o->kind = 15;
            o->rec = rec;
            o->f30e = rec->f1;
            o->hit_a = rec->hit_a;
            o->hit_b = rec->hit_b;
            o->hit_on[0] = 1;
            o->hit_on[1] = 1;
            o->hit_on[2] = 0;
            o->pos = k_gimmick_21_pos[i];
            o->rot = k_gimmick_21_rot_a;
            o->rot.y = k_gimmick_21_rot_b[i];
            o->scale = k_gimmick_21_scale;
            obj_part_set_model(o->part[0], &(*(ModelBank *)g_res_stage_b), rec->model);
            o->part[0]->active = 1;
            o->part[0]->flags = 15;
        }
    }
}

void stage_gimmick_21_update(GameObject *o)
{
    GameObject *p;

    switch (o->state) {
    case 0:
        if ((p = obj_find_hitting_player(o)) != 0) {
            stage_gimmick_21_spawn_b(o, -p->slot + 1);
            o->state++;
        }
        break;
    case 1:
        obj_destroy(o);
        break;
    }
}

void stage_gimmick_21_spawn_b(GameObject *src, char id)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 5;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_21_update_b;
        o->kind = 15;
        o->rec = src->rec;
        o->hit_a = 16;
        o->hit_b = 43;
        o->hit_on[0] = 0;
        o->hit_on[1] = 1;
        o->hit_on[2] = 0;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale = k_gimmick_21_scale;
        o->timer = RAND(20) + 70;
        o->vel.y = -2.0f;
        obj_part_set_model(o->part[0], &(*(ModelBank *)g_res_stage_b), src->rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_21_update_b(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (--o->timer == 0) {
            o->state++;
            obj_set_record(o, 32);
        }
        break;
    case 1:
        o->pos.y += o->vel.y;
        o->vel.y -= 1.0f;
        if (o->ground_contact > 0.0f) {
            o->state++;
            o->vel.y = 0.0f;
            o->hit_on[0] = 1;
            o->timer = 60;
            stage_obj_on_break(o);
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
