/* @unit 0c0ace1c-0c0ad15c -extra=a=400 */
/* Effects of a breaking stage object. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
typedef struct {
    char m[4];
} ModelBank;
extern int g_res_stage_c;
extern int math_rand_next(void);
extern void math_vec3_normalize_fast(Vec3 *);
extern void fx_spawn_with_params(Vec3 *, float, float, float, float);
extern void snd_play_stage_obj_se(char, int, int);
void stage_obj_on_break(GameObject *o);
void fx_spawn_debris_sprites(Vec3 *pos, char n);
void fx_update_debris_sprites(GameObject *o);
void stage_obj_play_break_se(GameObject *o);

/* Spawns smoke and debris with a stage sound */
void fx_spawn_smoke_and_debris(Vec3 *pos, char side)
{
    fx_spawn_with_params(pos, 1.0f, 1.0f, 1.0f, 2.0f);
    fx_spawn_debris_sprites(pos, 2);
    snd_play_stage_obj_se(g_stage_id, side, 3);
}

/* Smoke, debris and sound of a broken object. */
void stage_obj_on_break(GameObject *obj)
{
    fx_spawn_with_params(&obj->pos, 1.0f, 1.0f, 1.0f, 2.0f);
    if (obj->rec->debris != -1) {
        fx_spawn_debris_sprites(&obj->pos, obj->rec->debris);
        stage_obj_play_break_se(obj);
    }
}

/* Spawns five pieces of debris of model `group`. */
void fx_spawn_debris_sprites(Vec3 *pos, char group)
{
    GameObject *obj;
    ObjPart *part;
    int i;
    int base;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 5, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos = *pos;
        obj->rot = k_fx_spawn_debris_sprites_rot;
        obj->scale = k_fx_spawn_debris_sprites_scale;
        obj->attach_mtx = 0;
        obj->update = fx_update_debris_sprites;
        i = 0;
        for (base = group * 5; i < 5; i++) {
            part = obj->part[i];
            obj_part_set_model(part, &g_res_stage_c, i + base);
            part->active = 1;
            part->flags = DRAW_POS_ROT_SCALE;
            part->scale.x = 1.5f;
            part->scale.y = 1.5f;
            part->scale.z = 1.5f;
            if (0U) { /* no effect: steers SHC's registers */
                i++;
                i++;
                group = 5;
                part->active = 1;
            }
        }
    }
}

/* Moves five debris sprites for 15 frames */
void fx_update_debris_sprites(GameObject *obj)
{
    ObjPart *part;
    int i;

    switch (obj->state) {
    case 0:
        for (i = 0; i < 5; i++) {
            part = obj->part[i];
            part->vel.x = math_rand_next() % 10 - 5;
            part->vel.y = math_rand_next() % 5;
            part->vel.z = math_rand_next() % 10 - 5;
            math_vec3_normalize_fast(&part->vel);
            part->vel.x *= 20.0f;
            part->vel.y *= 20.0f;
            part->vel.z *= 20.0f;
            part->rot = k_fx_spawn_debris_sprites_rot;
            part->rvel.y = 3641;
        }
        obj->state++;
        break;
    case 1:
        for (i = 0; i < 5; i++) {
            part = obj->part[i];
            part->pos.x += part->vel.x;
            part->pos.y += part->vel.y;
            part->pos.z += part->vel.z;
            part->rot.y += part->rvel.y;
        }
        if (++obj->timer > 15)
            obj->state++;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Plays the sound that the stage has for this debris. */
void stage_obj_play_break_se(GameObject *obj)
{
    signed char stage;
    int cue;

    if (obj->rec->debris != -1) {
        stage = g_stage_id;
        cue = g_stage_obj_se_cue_tbl[stage][obj->rec->debris];
        snd_play_stage_obj_se(stage, obj->slot, cue);
    }
}
