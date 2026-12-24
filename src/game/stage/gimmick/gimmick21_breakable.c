/* @unit 0c0b1b34-0c0b1e50 -extra=a=400 */
/* Gimmick 21: seven parts that fall down when a fighter is thrown against the wall below. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[4];
} ModelBank;
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Gimmick 21: creates the seven waiting parts. */
void stage_gimmick_21_spawn(StageRec *rec)
{
    GameObject *obj;
    int i;

    for (i = 0; i < 7; i++) {
        if ((obj = obj_create(OBJ_CLASS_GIMMICK, 1, 1, 0)) != 0) {
            obj->active = 1;
            obj->visible = 1;
            obj->slot = SLOT_NONE;
            obj->flags = DRAW_POS | DRAW_ROT_Y;
            obj->prio = LIGHTS_DEFAULT;
            obj->state = 0;
            obj->sub = 0;
            obj->update = stage_gimmick_21_update;
            obj->kind = 15;
            obj->rec = rec;
            obj->variant = rec->variant;
            obj->hit_a = rec->hit_a;
            obj->hit_b = rec->hit_b;
            obj->hit_on[0] = 1;
            obj->hit_on[1] = 1;
            obj->hit_on[2] = 0;
            obj->pos = k_gimmick_21_pos[i];
            obj->rot = k_gimmick_21_rot_a;
            obj->rot.y = k_gimmick_21_rot_b[i];
            obj->scale = k_gimmick_21_scale;
            obj_part_set_model(obj->part[0], &(*(ModelBank *)g_res_stage_b), rec->model);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT;
        }
    }
}

/* Gimmick 21: waits for a fighter in the wall bounce; the loose part then counts for the opponent. */
void stage_gimmick_21_update(GameObject *obj)
{
    GameObject *hitter;

    switch (obj->state) {
    case 0:
        if ((hitter = obj_find_hitting_player(obj)) != 0) {
            stage_gimmick_21_spawn_b(obj, -hitter->slot + 1);
            obj->state++;
        }
        break;
    case 1:
        obj_destroy(obj);
        break;
    }
}

/* Gimmick 21: creates the loose part. */
void stage_gimmick_21_spawn_b(GameObject *parent, char id)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = id;
        obj->flags = DRAW_POS | DRAW_ROT_Y;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_21_update_b;
        obj->kind = 15;
        obj->rec = parent->rec;
        obj->hit_a = 16;
        obj->hit_b = 43;
        obj->hit_on[0] = 0;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 0;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = k_gimmick_21_scale;
        obj->timer = RAND(20) + 70;
        obj->vel.y = -2.0f;
        obj_part_set_model(obj->part[0], &(*(ModelBank *)g_res_stage_b), parent->rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 21: hangs for 70 to 89 frames, falls with an attack and breaks on the ground. */
void stage_gimmick_21_update_b(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        if (--obj->timer == 0) {
            obj->state++;
            obj_set_record(obj, 32);
        }
        break;
    case 1:
        obj->pos.y += obj->vel.y;
        obj->vel.y -= 1.0f;
        if (obj->ground_contact > 0.0f) {
            obj->state++;
            obj->vel.y = 0.0f;
            obj->hit_on[0] = 1;
            obj->timer = 60;
            stage_obj_on_break(obj);
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
