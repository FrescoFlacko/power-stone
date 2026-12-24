/* @unit 0c042150-0c042514 -extra=a=400 */

#define OWN_fx_spawn_ground_burst
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char dur;
    signed char part;
    unsigned char cmd;
    signed char next;
} AnimFrame;

extern void obj_part_set_model(ObjPart *, void *, char);
extern AnimFrame k_ground_burst_frames[];


void fx_init_subblock_effect(GameObject *obj, Vec3 *pos, char kind, short flag)
{
    int i;

    obj->active = 1;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = LIGHT_SCENE;
    obj->kind = kind;
    obj->count_a = flag;
    obj->rot.z = 0;
    obj->rot.x = 0;
    obj->rot.y = flag * 0x1000;
    obj->update = fx_tick_ground_burst;
    obj->pos = *pos;
    for (i = 0; i < 8; i++) {
        obj->part[i]->active = 0;
        obj->part[i]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[i], g_res_kyoutsuu, i + 58);
    }
}

/* Spawns a ground burst that starts a second ring */
void fx_spawn_ground_burst(Vec3 *pos, char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        fx_init_subblock_effect(obj, pos, kind, 1);
    }
}

/* Spawns the second ring of a ground burst */
void fx_spawn_ground_burst_ring(Vec3 *pos, char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        fx_init_subblock_effect(obj, pos, kind, 0);
    }
}

/* Shows the part of one ground burst frame */
void fx_ground_burst_set_frame(GameObject *obj, AnimFrame *anim, short idx)
{
    int i;

    for (i = 0; i < obj->nparts; i++) {
        obj->part[i]->active = 0;
    }
    obj->count_c = anim[idx].dur;
    obj->part[anim[idx].part]->active = 1;
    obj->count_b = idx;
}

/* Advances the ground burst part animation */
void fx_ground_burst_anim_tick(GameObject *obj, AnimFrame *anim)
{
    if (--obj->count_c == 0) {
        if (anim[obj->count_b].cmd == 0xFF) {
            obj->count_b = anim[obj->count_b].next;
        } else {
            obj->count_b++;
        }
        fx_ground_burst_set_frame(obj, anim, obj->count_b);
    }
}

/* Stretches, spreads and fades the ground burst */
void fx_tick_ground_burst(GameObject *obj)
{
    float size = k_ground_burst_scales[obj->kind];

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 60;
        fx_ground_burst_set_frame(obj, k_ground_burst_frames, 0);
        obj->scale.x = size * 1.0f;
        obj->scale.y = size * 0.5f;
        obj->scale.z = size * 1.0f;
    case 1:
        fx_ground_burst_anim_tick(obj, k_ground_burst_frames);
        obj->scale.y += size * 0.375f;
        if (--obj->timer == 56) {
            obj->state++;
            obj->scale.y = size * 2.0f;
        }
        break;
    case 2:
        fx_ground_burst_anim_tick(obj, k_ground_burst_frames);
        obj->scale.x += size * 0.01923076808f;
        obj->scale.y += -(size * 0.07692307234f);
        obj->scale.z += size * 0.01923076808f;
        if (obj->timer == 52 && obj->count_a != 0) {
            fx_spawn_ground_burst_ring(&obj->pos, obj->kind);
        }
        if (--obj->timer == 30) {
            obj->state++;
            obj->flags |= DRAW_TINT;
            obj->tint.x = 1.0f;
            obj->tint.y = obj->tint.x;
            obj->tint.z = obj->tint.y;
            obj->scale.x = size * 1.5f;
            obj->scale.y = size * 0.0f;
            obj->scale.z = size * 1.5f;
        }
        break;
    case 3:
        fx_ground_burst_anim_tick(obj, k_ground_burst_frames);
        obj->scale.x += -(size * 0.03333333135f);
        obj->scale.y += -(size * 0.06666666269f);
        obj->scale.z += -(size * 0.03333333135f);
        obj->tint.x += -0.03333333135f;
        obj->tint.y += -0.03333333135f;
        obj->tint.z += -0.03333333135f;
        if (--obj->timer == 0) {
            obj->state++;
            obj->tint.x = 0.0f;
            obj->tint.y = 0.0f;
            obj->tint.z = 0.0f;
            obj->scale.x = size * 0.5f;
            obj->scale.y = -(size * 2.0f);
            obj->scale.z = size * 0.5f;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
