/* @unit 0c0af9f0-0c0b0150 -macsave=1 -extra=a=400 */
/* Gimmick 10: a hazard that comes out of the ground between two flaps. */

#include "game/game.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, char *res, char id);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *o, int id);
extern int game_should_end_effects(void);
extern void snd_play_stage_obj_se(int stage, int a, int b);
extern float math_rand_float(void);
extern float math_sin_angle16(int ang);
extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[12];
extern Vec3 k_gimmick_10_spawn_flaps_scale;
extern GameObject *obj_create_beside(int a, GameObject *b, int c, int d, int e);
void stage_gimmick_10_spawn_flaps(GameObject *owner);
void stage_gimmick_10_update_flaps(GameObject *o);

extern char g_res_stage_b;
extern signed char g_stage_id;
extern Rot3 k_gimmick_10_rot;
extern Vec3 k_gimmick_10_scale;

void stage_gimmick_10_update(GameObject *o);

/* Gimmick 10: spawns the timed hazard and its two flaps */
void stage_gimmick_10_spawn(void)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_10_update;
        obj->kind = 13;
        obj->sub = 0;
        obj->rot = k_gimmick_10_rot;
        obj->scale = k_gimmick_10_scale;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj_part_set_model(obj->part[0], &g_res_stage_b, 47);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[1], &g_res_stage_b, 39);
        obj->part[1]->active = 0;
        obj->part[1]->flags = DRAW_POS | DRAW_SCALE | DRAW_TINT;
        obj->part[1]->color.r = 1.0f;
        obj->part[1]->color.g = 1.0f;
        obj->part[1]->color.b = 1.0f;
        stage_gimmick_10_spawn_flaps(obj);
    }
}

/* Gimmick 10: steps the three-frame sprite */
void stage_gimmick_10_step_sprite(GameObject *obj)
{
    ObjPart *part = obj->part[1];

    if (!--*(int *)&part->vel.y) {
        *(int *)&part->vel.y = 2;
        *(int *)&part->vel.x = (*(int *)&part->vel.x + 1) % 3;
        obj_part_change_model(part, &g_res_stage_b, *(int *)&part->vel.x + 39);
    }
}

/* Gimmick 10: enables its hit again every 60 frames */
void stage_gimmick_10_rearm_hit(GameObject *obj)
{
    if (--obj->count_c == 0) {
        obj->count_c = 60;
        obj->hit_a = 26;
        obj->hit_b = 0;
        obj_set_record(obj, 42);
    }
}

/* Gimmick 10: rises, warns, hits and sinks */
void stage_gimmick_10_update(GameObject *obj)
{
    int model;

    if (obj->sub)
        return;
    if (game_should_end_effects()) {
        obj->visible = 0;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj->sub = 1;
        return;
    }
    obj->visible = 1;
    model = obj->timer % 8 + 47;
    switch (obj->state) {
    case 0:
        obj->timer++;
        obj->state++;
        obj->alpha = 1.0f;
        obj->scale.y = 0.0f;
        obj->scale.z = 1.0f;
        obj->scale.x = 1.0f;
        obj->part[0]->active = 1;
        snd_play_stage_obj_se(g_stage_id, 2, 2);
        return;
    case 1:
        obj->timer++;
        obj_part_set_model(obj->part[0], &g_res_stage_b, model);
        obj->scale.y += 0.19999999f;
        if (obj->scale.y >= 1.0f)
            obj->state++;
        break;
    case 2:
        obj->timer++;
        obj_part_set_model(obj->part[0], &g_res_stage_b, model);
        if (obj->timer > 60)
            obj->state++;
        break;
    case 3:
        obj->timer++;
        obj_part_set_model(obj->part[0], &g_res_stage_b, model);
        obj->alpha -= 0.099999994f;
        if (obj->timer > 70) {
            obj->state++;
            obj->part[0]->active = 0;
            obj->count_a = (unsigned int)(math_rand_float() * RAND_SPAN) % 2 * 60 + 480;
            obj->scale = k_gimmick_10_scale;
            obj->alpha = 1.0f;
            obj->part[1]->active = 1;
            *(int *)&obj->part[1]->vel.x = 2;
            *(int *)&obj->part[1]->vel.y = 1;
            obj->part[1]->color.r = 1.0f;
            obj->part[1]->color.g = 1.0f;
            obj->part[1]->color.b = 1.0f;
            stage_gimmick_10_step_sprite(obj);
            obj->count_b = 60;
            obj->count_c = 0;
        }
        break;
    case 4:
        stage_gimmick_10_step_sprite(obj);
        obj->scale.y = 0.19999999f + math_sin_angle16(obj->count_c) * 0.099999994f;
        obj->count_c = (obj->count_c + 0x2000) & 0x7fff;
        if (obj->count_b != 0)
            obj->count_b--;
        if (!obj->count_b && !obj->count_c) {
            obj->state++;
            obj->count_c = 8;
            obj->part[1]->active = 0;
        }
        break;
    case 5:
        if (--obj->count_c == 0) {
            obj->state++;
            obj->part[1]->active = 1;
            obj->hit_on[0] = 0;
            obj->count_c = 1;
            stage_gimmick_10_rearm_hit(obj);
            snd_play_stage_obj_se(g_stage_id, 2, 3);
            return;
        }
        break;
    case 6:
        stage_gimmick_10_step_sprite(obj);
        stage_gimmick_10_rearm_hit(obj);
        if ((obj->scale.y += 0.125f) >= 1.0f) {
            obj->scale.y = 1.0f;
            obj->state++;
            obj->count_b = 120;
        }
        break;
    case 7:
        stage_gimmick_10_step_sprite(obj);
        stage_gimmick_10_rearm_hit(obj);
        if (--obj->count_b == 0) {
            obj->state++;
            obj->hit_on[0] = 1;
        }
        break;
    case 8:
        stage_gimmick_10_step_sprite(obj);
        obj->part[1]->color.r -= 0.125f;
        obj->part[1]->color.g -= 0.125f;
        obj->part[1]->color.b -= 0.125f;
        if (obj->part[1]->color.r <= 0.0f) {
            obj->state++;
            obj->part[1]->active = 0;
        }
        return;
    case 9:
        if (1U) { /* no effect: steers SHC's registers */
        } else {
            return;
        }
        obj->timer++;
        if (obj->timer > obj->count_a) {
            obj->state = 0;
            obj->timer = 0;
        }
        break;
    }
}

/* Gimmick 10: spawns the two flaps */
void stage_gimmick_10_spawn_flaps(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create_beside(2, owner, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->update = stage_gimmick_10_update_flaps;
        obj->kind = 13;
        obj->attach_mtx = 0;
        obj->owner = owner;
        obj->rot = k_gimmick_10_rot;
        obj->scale = k_gimmick_10_spawn_flaps_scale;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        for (i = 0;;) {
            part = obj->part[i];
            obj_part_set_model(part, &g_res_stage_b, i + 4);
            part->active = 1;
            part->flags = DRAW_POS_ROT;
            part->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[i + 4];
            obj->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[i + 4];
            i++;
            if (i >= 2) {
                break;
            }
        }
    }
}

/* Gimmick 10: opens and closes the flaps with the hazard */
void stage_gimmick_10_update_flaps(GameObject *obj)
{
    GameObject *owner = obj->owner;
    int angle;

    switch (obj->state) {
    case 0:
        if (game_should_end_effects()) {
            obj->part[0]->rot.x = 0;
            obj->part[1]->rot.x = 0;
            obj->state = 1;
            break;
        }
        switch (obj->sub) {
        case 0:
            if (owner->state >= 5 && owner->state < 9) {
                obj->sub++;
                obj->part[0]->rot.x = 0;
                obj->part[1]->rot.x = 0;
            }
            break;
        case 1:
            angle = (unsigned short)(obj->part[0]->rot.x + ANGLE_10);
            if (angle >= 11832) {
                obj->sub++;
                angle = 11832;
            }
            obj->part[0]->rot.x = angle;
            obj->part[1]->rot.x = (unsigned short)-angle;
            break;
        case 2:
            if (owner->state < 5 || owner->state >= 9) {
                obj->sub++;
            }
            break;
        case 3:
            angle = (unsigned short)(obj->part[0]->rot.x + 0xFC72);
            if ((short)angle <= 0) {
                obj->sub = 0;
                angle = 0;
            }
            obj->part[0]->rot.x = angle;
            obj->part[1]->rot.x = (unsigned short)-angle;
            break;
        }
        break;
    }
}
