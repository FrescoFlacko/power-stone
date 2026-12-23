/* @unit 0c0b2c50-0c0b30c8 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char m[4];
} ModelBank;
#define RND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void stage_gimmick_26_spawn(StageRec *rec)
{
    GameObject *o;

    if ((o = obj_create(4, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 3;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_26_update;
        o->kind = 15;
        o->rec = rec;
        o->f30e = rec->f1;
        o->hit_a = rec->hit_a;
        o->hit_b = rec->hit_b;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 0;
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_26_scale;
        o->vel = k_gimmick_26_vel;
        obj_part_set_model(o->part[0], &g_res_stage_b, rec->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_26_update(GameObject *o)
{
    int i;
    int n;

    switch (o->state) {
    case 0:
        if (obj_find_hitting_player(o)) {
            for (i = 10; i != 0; i--)
                stage_gimmick_26_spawn_b(o, 2);
            o->timer = 80;
            o->state++;
        }
        break;
    case 1:
        n = o->timer;
        o->rot.x -= k_gimmick_26_rot[n & 3];
        if (--o->timer == 0) {
            cam_set_shake_ramp(20, 20);
            o->state++;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}

void stage_gimmick_26_spawn_b(GameObject *src, char id)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 3;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_26_update_b;
        o->kind = 15;
        o->rec = src->rec;
        o->f30e = src->f30e;
        o->hit_a = 22;
        o->hit_b = 75;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale = k_gimmick_26_scale;
        o->vel.y = -2.0f;
        o->pos.y += 200.0f;
        o->pos.x -= RND(20) * 10.0f;
        o->pos.z += RND(40) * 10.0f - 200.0f;
        o->timer = RND(60) + 60;
        obj_part_set_model(o->part[0], &g_res_stage_b, 15);
        o->part[0]->active = 0;
        o->part[0]->flags = 0x40F;
        o->part[0]->color.a = 1.0f;
    }
}

void stage_gimmick_26_update_b(GameObject *o)
{
    switch (o->state) {
    case 0:
        if (--o->timer == 0) {
            o->hit_on[0] = 0;
            o->hit_on[1] = 1;
            o->hit_on[2] = 0;
            o->part[0]->active = 1;
            o->state++;
            obj_set_record(o, 37);
        }
        break;
    case 1:
        o->vel.y -= 1.0f;
        o->pos.y += o->vel.y;
        if (o->ground_contact > 0.0f) {
            o->hit_on[0] = 1;
            o->vel.y = 0.0f;
            stage_obj_on_break(o);
            fx_spawn_spark_rings(o->slot, &o->pos, 1.0f, 100.0f);
            o->timer = 60;
            o->state += 10;
        }
        break;
    case 2:
        if (--o->timer == 0) {
            o->timer = 8;
            o->state++;
        }
        break;
    case 3:
        if (!((o->part[0]->color.a = o->timer / 8.0f) > 0.0f)) {
            o->part[0]->color.a = 0.0f;
            o->part[0]->active = 0;
            o->state++;
        }
        o->timer--;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
