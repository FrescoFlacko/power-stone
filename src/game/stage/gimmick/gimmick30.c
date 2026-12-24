/* @unit 0c0b3ea0-0c0b4010 -macsave=1 -extra=a=400 */
/* Gimmick 30: a surface that trembles under a landing. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[4];
} ModelBank;
extern signed char obj_is_touched_by_landing_player(GameObject *);


/* Gimmick 30: creates it. */
void stage_gimmick_30_spawn(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_GIMMICK, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_30_update;
        obj->kind = 15;
        obj->rec = rec;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 0;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_30_scale;
        obj_part_set_model(obj->part[0], &g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 30: trembles for 15 frames when a fighter lands on it. */
void stage_gimmick_30_update(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        if (obj_is_touched_by_landing_player(obj) != 0) {
            obj->state++;
            obj->timer = 15;
        }
        break;
    case 1:
        if (obj->timer % 2 != 0) {
            obj->part[0]->pos.y = (float)obj->timer * 5.0f / 15.0f;
        } else {
            obj->part[0]->pos.y = -((float)obj->timer * 5.0f) / 15.0f;
        }
        if (--obj->timer <= 0) {
            obj->part[0]->pos.y = 0.0f;
            obj->state = 0;
        }
        break;
    }
}
