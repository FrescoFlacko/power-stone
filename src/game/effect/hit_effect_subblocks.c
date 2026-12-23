/* @unit 0c042150-0c042514 -extra=a=400 */

#define OWN_fx_spawn_ground_burst
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char dur;
    signed char part;
    unsigned char cmd;
    signed char next;
} AnimFrame;

extern void obj_part_set_model(ObjPart *, void *, char);
extern AnimFrame k_ground_burst_frames[];


void fx_init_subblock_effect(GameObject *o, Vec3 *pos, char kind, short flag)
{
    int i;

    o->active = 1;
    o->visible = 1;
    o->flags = 31;
    o->prio = 1;
    o->kind = kind;
    o->count_a = flag;
    o->rot.z = 0;
    o->rot.x = 0;
    o->rot.y = flag * 0x1000;
    o->update = fx_tick_ground_burst;
    o->pos = *pos;
    for (i = 0; i < 8; i++) {
        o->part[i]->active = 0;
        o->part[i]->flags = 31;
        obj_part_set_model(o->part[i], g_res_kyoutsuu, i + 58);
    }
}

void fx_spawn_ground_burst(Vec3 *pos, char kind)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        fx_init_subblock_effect(o, pos, kind, 1);
    }
}

void fx_spawn_ground_burst_ring(Vec3 *pos, char kind)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        fx_init_subblock_effect(o, pos, kind, 0);
    }
}

void fx_ground_burst_set_frame(GameObject *o, AnimFrame *anim, short idx)
{
    int i;

    for (i = 0; i < o->nparts; i++) {
        o->part[i]->active = 0;
    }
    o->count_c = anim[idx].dur;
    o->part[anim[idx].part]->active = 1;
    o->count_b = idx;
}

void fx_ground_burst_anim_tick(GameObject *o, AnimFrame *anim)
{
    if (--o->count_c == 0) {
        if (anim[o->count_b].cmd == 0xFF) {
            o->count_b = anim[o->count_b].next;
        } else {
            o->count_b++;
        }
        fx_ground_burst_set_frame(o, anim, o->count_b);
    }
}

void fx_tick_ground_burst(GameObject *o)
{
    float s = k_ground_burst_scales[o->kind];

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
        fx_ground_burst_set_frame(o, k_ground_burst_frames, 0);
        o->scale.x = s * 1.0f;
        o->scale.y = s * 0.5f;
        o->scale.z = s * 1.0f;
    case 1:
        fx_ground_burst_anim_tick(o, k_ground_burst_frames);
        o->scale.y += s * 0.375f;
        if (--o->timer == 56) {
            o->state++;
            o->scale.y = s * 2.0f;
        }
        break;
    case 2:
        fx_ground_burst_anim_tick(o, k_ground_burst_frames);
        o->scale.x += s * 0.01923076808f;
        o->scale.y += -(s * 0.07692307234f);
        o->scale.z += s * 0.01923076808f;
        if (o->timer == 52 && o->count_a != 0) {
            fx_spawn_ground_burst_ring(&o->pos, o->kind);
        }
        if (--o->timer == 30) {
            o->state++;
            o->flags |= 0x200;
            o->tint.x = 1.0f;
            o->tint.y = o->tint.x;
            o->tint.z = o->tint.y;
            o->scale.x = s * 1.5f;
            o->scale.y = s * 0.0f;
            o->scale.z = s * 1.5f;
        }
        break;
    case 3:
        fx_ground_burst_anim_tick(o, k_ground_burst_frames);
        o->scale.x += -(s * 0.03333333135f);
        o->scale.y += -(s * 0.06666666269f);
        o->scale.z += -(s * 0.03333333135f);
        o->tint.x += -0.03333333135f;
        o->tint.y += -0.03333333135f;
        o->tint.z += -0.03333333135f;
        if (--o->timer == 0) {
            o->state++;
            o->tint.x = 0.0f;
            o->tint.y = 0.0f;
            o->tint.z = 0.0f;
            o->scale.x = s * 0.5f;
            o->scale.y = -(s * 2.0f);
            o->scale.z = s * 0.5f;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
