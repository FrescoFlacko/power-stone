/* @unit 0c0b1e50-0c0b217c -extra=a=400 */
/* Gimmick 22: something tall that falls over when a fighter is thrown against it. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[4];
} ModelBank;

/* Gimmick 22: creates the standing part. */
void stage_gimmick_22_spawn(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_GIMMICK, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_Z;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_22_update;
        obj->kind = 15;
        obj->rec = rec;
        obj->variant = rec->variant;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 0;
        stage_obj_load_layout_pos(obj);
        obj->rot = k_gimmick_22_rot;
        obj->scale = k_gimmick_22_scale;
        obj_part_set_model(obj->part[0], &g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 22: waits for a fighter in the wall bounce. */
void stage_gimmick_22_update(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        if (obj_find_hitting_player(obj)) {
            stage_gimmick_22_spawn_b(obj, 2);
            obj->state++;
        }
        break;
    case 1:
        obj_destroy(obj);
        break;
    }
}

/* Gimmick 22: creates the falling part. */
void stage_gimmick_22_spawn_b(GameObject *parent, char id)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = id;
        obj->flags = DRAW_POS | DRAW_ROT_Z;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_22_update_b;
        obj->kind = 15;
        obj->rec = parent->rec;
        obj->hit_a = 18;
        obj->hit_b = 61;
        obj->hit_on[0] = 0;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = k_gimmick_22_scale;
        obj->vel = k_gimmick_22_spawn_b_vel;
        obj->timer = 90;
        obj_part_set_model(obj->part[0], &g_res_stage_b, parent->rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
    }
}

/* Gimmick 22: shakes for a second, tips over faster and faster around Z with an attack, and breaks when it lies. */
void stage_gimmick_22_update_b(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        if (--obj->timer <= 60) {
            i = obj->timer;
            obj->rot.z -= k_gimmick_22_update_b_rot[i & 3];
            if (obj->timer == 0) {
                obj->state++;
                obj_set_record(obj, 35);
            }
        }
        break;
    case 1:
        obj->vel.z += 24.0f;
        obj->rot.z -= obj->vel.z;
        obj->rot.z &= ANGLE_MASK;
        if (obj->rot.z <= ANGLE_270) {
            obj->hit_on[0] = 1;
            obj->rot.z = ANGLE_270;
            fx_spawn_spark_rings(obj->slot, &obj->pos, 2.0f, 240.0f);
            snd_play_stage_obj_se(g_stage_id, obj->slot, 3);
            cam_set_shake_ramp(20, 20);
            obj->timer = 60;
            obj->state++;
            stage_obj_on_break(obj);
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
