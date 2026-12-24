/* @unit 0c0b2c50-0c0b30c8 -extra=a=400 */
/* Gimmick 26: something that breaks and lets ten pieces rain down. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[4];
} ModelBank;
#define RND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Gimmick 26: creates the whole part. */
void stage_gimmick_26_spawn(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_GIMMICK, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_X;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_26_update;
        obj->kind = 15;
        obj->rec = rec;
        obj->variant = rec->variant;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 0;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_26_scale;
        obj->vel = k_gimmick_26_vel;
        obj_part_set_model(obj->part[0], &g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 26: when a fighter is thrown against it, prepares the pieces, shakes for 80 frames and is gone. */
void stage_gimmick_26_update(GameObject *obj)
{
    int i;
    int frames;

    switch (obj->state) {
    case 0:
        if (obj_find_hitting_player(obj)) {
            for (i = 10; i != 0; i--)
                stage_gimmick_26_spawn_b(obj, 2);
            obj->timer = 80;
            obj->state++;
        }
        break;
    case 1:
        frames = obj->timer;
        obj->rot.x -= k_gimmick_26_rot[frames & 3];
        if (--obj->timer == 0) {
            cam_set_shake_ramp(20, 20);
            obj->state++;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}

/* Gimmick 26: creates one piece, hidden at first. */
void stage_gimmick_26_spawn_b(GameObject *parent, char id)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = id;
        obj->flags = DRAW_POS | DRAW_ROT_X;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_26_update_b;
        obj->kind = 15;
        obj->rec = parent->rec;
        obj->variant = parent->variant;
        obj->hit_a = 22;
        obj->hit_b = 75;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = k_gimmick_26_scale;
        obj->vel.y = -2.0f;
        obj->pos.y += 200.0f;
        obj->pos.x -= RND(20) * 10.0f;
        obj->pos.z += RND(40) * 10.0f - 200.0f;
        obj->timer = RND(60) + 60;
        obj_part_set_model(obj->part[0], &g_res_stage_b, 15);
        obj->part[0]->active = 0;
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
    }
}

/* Gimmick 26: a piece appears after its own delay, falls with an attack and breaks on the ground. */
void stage_gimmick_26_update_b(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        if (--obj->timer == 0) {
            obj->hit_on[0] = 0;
            obj->hit_on[1] = 1;
            obj->hit_on[2] = 0;
            obj->part[0]->active = 1;
            obj->state++;
            obj_set_record(obj, 37);
        }
        break;
    case 1:
        obj->vel.y -= 1.0f;
        obj->pos.y += obj->vel.y;
        if (obj->ground_contact > 0.0f) {
            obj->hit_on[0] = 1;
            obj->vel.y = 0.0f;
            stage_obj_on_break(obj);
            fx_spawn_spark_rings(obj->slot, &obj->pos, 1.0f, 100.0f);
            obj->timer = 60;
            obj->state += 10;
        }
        break;
    case 2:
        if (--obj->timer == 0) {
            obj->timer = 8;
            obj->state++;
        }
        break;
    case 3:
        if (!((obj->part[0]->color.a = obj->timer / 8.0f) > 0.0f)) {
            obj->part[0]->color.a = 0.0f;
            obj->part[0]->active = 0;
            obj->state++;
        }
        obj->timer--;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
