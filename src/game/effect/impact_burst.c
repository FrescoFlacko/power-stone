/* @unit 0c048c18-0c049288 -macsave=1 -extra=a=400 */

#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char frame_timer;
    signed char frame;
    signed char delay;
    signed char done;
} PartSub;

typedef struct {
    signed char count;
    signed char flag;
} FxMeta;

extern int g_res_kyoutsuu;
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *, void *, signed char);
extern void snd_play_side_se(int, int);
extern float math_rand_float(void);

void fx_tick_impact_burst(GameObject *o);

void fx_spawn_impact_burst(Vec3 *pos, float scale, signed char flag)
{
    GameObject *obj;
    FxMeta *meta;
    int i, count;

    if (g_game_state.burst_count >= 4) {
        return;
    }
    g_game_state.burst_count++;
    if (flag) {
        count = (unsigned int)(math_rand_float() * RAND_SPAN) % 2 + 3;
    } else {
        count = (g_game_state.frame & 1) + 1;
    }
    if ((obj = obj_create(OBJ_CLASS_FX, 1, count + 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_impact_burst;
        obj->slot = 2;
        obj->pos = *pos;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = scale * 1.0f;
        meta = &(*(FxMeta *)&obj->rec);
        meta->count = count;
        meta->flag = flag;
        obj_part_set_model(obj->part[0], &g_res_kyoutsuu, 72);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE | DRAW_TINT;
        obj->part[0]->color.a = 1.0f;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 1.0f;
        obj->part[0]->color.b = 1.0f;
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
        obj->part[0]->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 16) << 12;
        obj->part[0]->pos.z = 100.0f;
        for (i = 1; i < meta->count + 1; i++) {
            obj_part_set_model(obj->part[i], &g_res_kyoutsuu, 33);
            obj->part[i]->active = 0;
            obj->part[i]->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE | DRAW_TINT | DRAW_ALPHA;
            obj->part[i]->color.a = 1.0f;
            obj->part[i]->color.r = 0.0f;
            obj->part[i]->color.g = 0.0f;
            obj->part[i]->color.b = 0.0f;
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 0.099999994f;
            obj->part[i]->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 16) << 12;
            obj->part[i]->pos.z = 90.0f;
        }
    }
}

/* Spawns this effect as kind 0 */
void fx_spawn_impact_burst_kind0(Vec3 *pos, float scale)
{
    fx_spawn_impact_burst(pos, scale, 0);
}

/* Spawns this effect as kind 1 */
void fx_spawn_impact_burst_kind1(Vec3 *pos, float scale)
{
    fx_spawn_impact_burst(pos, scale, 1);
}

/* Plays an impact: a central flash of eight models and a cloud of smoke sprites, each with a
   random offset and delay. The sound depends on the size of the burst. It ends when nothing is
   left to show. */
void fx_tick_impact_burst(register GameObject *obj)
{
    FxMeta *meta;
    ObjPart *part;
    PartSub *anim;
    int i;
    int alive;

    meta = &(*(FxMeta *)&obj->rec);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 4;
        obj->count_a = 0;
        for (i = 1; i < meta->count + 1; i++) {
            part = obj->part[i];
            anim = &(*(PartSub *)&part->rot);
            part->pos.x +=
                (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 40 - 20.0f) * obj->scale.x;
            part->pos.y +=
                (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 20 - 10.0f) * obj->scale.y;
            anim->delay = (unsigned int)(math_rand_float() * RAND_SPAN) % 4;
            anim->frame = 0;
            anim->frame_timer = 2;
            anim->done = 0;
        }
        if (meta->flag) {
            int se_id;
            if (obj->scale.x <= 0.299999982f) {
                se_id = 32;
            } else if (obj->scale.x <= 0.599999964f) {
                se_id = 33;
            } else {
                se_id = 34;
            }
            snd_play_side_se(obj->slot, se_id);
        }
    case 1:
        part = obj->part[0];
        alive = 0;
        if (part->active) {
            alive++;
            if (--obj->timer == 0) {
                obj->timer = 4;
                if (++obj->count_a <= 7) {
                    obj_part_change_model(part, &g_res_kyoutsuu, obj->count_a + 72);
                } else {
                    part->active = 0;
                }
            }
            if (part->active && obj->count_a >= 4) {
                part->color.r -= 0.0625f;
                part->color.g -= 0.0625f;
                part->color.b -= 0.0625f;
            }
        }
        for (i = 1; i < meta->count + 1; i++) {
            part = obj->part[i];
            anim = &(*(PartSub *)&part->rot);
            if (!anim->delay && !anim->done) {
                part->scale.x += 0.049999997f;
                part->scale.y += 0.049999997f;
                part->scale.z += 0.049999997f;
                part->pos.y += 0.5f;
                alive++;
                if (--anim->frame_timer == 0) {
                    anim->frame_timer = 2;
                    if (++anim->frame <= 15) {
                        obj_part_change_model(part, &g_res_kyoutsuu, anim->frame + 33);
                    } else {
                        part->active = 0;
                        anim->done = 1;
                    }
                }
                if (anim->frame <= 12) {
                    part->color.a =
                        ((float)anim->frame * 2.0f - (float)anim->frame_timer + 2.0f) / 24.0f;
                } else {
                    part->color.a =
                        ((float)anim->frame_timer + (16.0f - (float)anim->frame) * 2.0f + -2.0f) /
                        8.0f;
                }
            } else if (!anim->done && anim->delay) {
                if (--anim->delay == 0) {
                    part->active = 1;
                }
            }
        }
        if (alive == 0) {
            obj->state++;
        }
        break;
    case 2:
        g_game_state.burst_count--;
        obj_destroy(obj);
        break;
    }
}
