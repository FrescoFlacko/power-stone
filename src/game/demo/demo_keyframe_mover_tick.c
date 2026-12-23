/* @unit 0c028524-0c028a4c */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
typedef struct {
    int time; /* 0x00 */
    int flags; /* 0x04 */
    Vec3 pos; /* 0x08 */
    Rot3 rot; /* 0x14 */
    float sx, sy; /* 0x20 */
} Key;
extern Key *k_demo_mover_keys[];

void demo_tick_keyframe_mover(GameObject *o)
{
    Key *k = k_demo_mover_keys[o->step];
    ObjPart *p = o->part[0];
    float t;

    switch (o->state) {
    case 0:
        o->state++;
        p->pos = k->pos;
        p->rot = k->rot;
        p->scale.x = k->sx;
        p->scale.y = k->sy;
        p->scale.z = 1.0f;
        o->timer = 0;
        o->count_b = 0;
        o->count_a = 0;
        o->count_c = 0;
        o->acc.x = 0.0f;
    }
    o->count_b++;
    o->count_c++;
    if (o->count_b >= o->timer) {
        o->count_a++;
        if (k[o->count_a].time == 0) {
            p->pos = k[o->count_a].pos;
            p->rot = k[o->count_a].rot;
            p->scale.x = k[o->count_a].sx;
            p->scale.y = k[o->count_a].sy;
            o->count_a++;
        }
        if (k[o->count_a].time == -1) {
            obj_destroy(o);
            return;
        }
        o->count_b = 0;
        if (g_render_frame_skip_on != 0) {
            o->timer = (short)(((float)k[o->count_a].time + o->acc.x) * 0.833333313f);
            o->acc.x = (float)k[o->count_a].time + o->acc.x - (float)o->timer / 0.833333313f;
        } else {
            o->timer = k[o->count_a].time;
        }
        t = (float)o->timer;
        math_vec3_sub(&p->vel, &k[o->count_a].pos, &k[o->count_a - 1].pos);
        p->vel.x /= t;
        p->vel.y /= t;
        p->vel.z /= t;
        math_vec3i_sub((unsigned int *)&p->rvel, (unsigned int *)&k[o->count_a].rot,
                       (unsigned int *)(&k[o->count_a - 1].rot));
        p->rvel.x /= t;
        p->rvel.y /= t;
        p->rvel.z /= t;
        o->scale.x = k[o->count_a].sx - k[o->count_a - 1].sx;
        o->scale.y = k[o->count_a].sy - k[o->count_a - 1].sy;
        o->scale.x /= t;
        o->scale.y /= t;
    }
    math_vec3_add(&p->pos, &p->pos, &p->vel);
    math_vec3i_add(&p->rot, &p->rot, &p->rvel);
    p->scale.x += o->scale.x;
    p->scale.y += o->scale.y;
    if (k[o->count_a].flags & 1) {
        p->pos.x += (float)(o->count_c & 2) * (float)((o->count_c & 1) ? -1 : 1) * 2.0f;
    }
    if (k[o->count_a].flags & 2) {
        p->pos.y += (float)(o->count_c & 4) * (float)((o->count_c & 2) ? -1 : 1) * 1.0f;
    }
    if (k[o->count_a].flags & 4) {
        p->scale.x += (float)((o->count_c & 4) ? -1 : 1) * 0.0399999991f;
    }
    if (k[o->count_a].flags & 8) {
        p->scale.y += (float)((o->count_c & 4) ? -1 : 1) * 0.0399999991f;
    }
    if (k[o->count_a].flags & 0x40) {
        t = (float)k[o->count_a - 1].time;
        if (g_render_frame_skip_on != 0) {
            t *= 0.833333313f;
        }
        o->flags |= 0x200;
        o->tint.y = o->tint.z = o->tint.x = -((float)o->count_b / t) + 1.0f;
    }
    if (k[o->count_a].flags & 0x80) {
        if ((o->count_c & 2) == 0) {
            demo_spawn_falling_petal(p->pos.y + -200.0f);
        }
    }
    p->size = p->scale.x;
    if (p->size < 1.0f) {
        p->size = 1.0f;
    }
    if (p->size < p->scale.y) {
        p->size = p->scale.y;
    }
}
