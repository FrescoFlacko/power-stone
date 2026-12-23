/* @unit 0c04add0-0c04b054 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    int frame;
    float val;
} Key;
typedef struct {
    char p0[2];
    unsigned char len;
    char p3;
    unsigned short flags;
    char p6[2];
    Key *alpha;
    Key *scale[3];
} Anim;
typedef struct {
    short f0, len;
    signed char *ids;
} Set;
extern Anim k_fx_keyframe_anims[24];
extern Set k_fx_keyframe_sets[];

signed char fx_keyframe_get_alpha(short frame, int id, float *out)
{
    Anim *t = &k_fx_keyframe_anims[id];
    Key *a, *b;
    int i;
    float n, d, v;

    if (frame > t->len)
        return 0;
    if (t->flags & 0x400) {
        for (i = 1;; i++) {
            a = &t->alpha[i - 1];
            b = &t->alpha[i];
            if (frame <= b->frame) {
                d = b->val - a->val;
                n = (float)(b->frame - a->frame);
                *out = a->val + d / n * (float)(frame - a->frame);
                break;
            }
        }
        if (*out == 0.0f)
            return 0;
    }
    return 1;
}

signed char fx_keyframe_get_scale(short frame, int id, float *out)
{
    Anim *t = &k_fx_keyframe_anims[id];
    Key *a, *q, *b;
    Key **k;
    int i, j;
    float n, d, v;

    if (frame > t->len)
        return 0;
    if (t->flags & 0x10) {
        j = 0;
        for (k = t->scale; j < 3; j++, out++, k++) {
            if (0U)
                out++;
            for (i = 1;; i++) {
                a = &(q = *k)[i - 1];
                if (frame <= q[i].frame) {
                    d = q[i].val - a->val;
                    n = (float)(q[i].frame - a->frame);
                    *out = a->val + d / n * (float)(frame - a->frame);
                    break;
                }
            }
        }
    }
    return 1;
}

void fx_tick_keyframed_parts(GameObject *o)
{
    int i;
    int r;

    g_hitreact_flash_fade -= 0.099999994f;
    if (g_hitreact_flash_fade <= 0.0f)
        g_hitreact_flash_fade = 1.0f;
    switch (o->state) {
    case 0:
        o->state++;
        o->count_c = k_fx_keyframe_sets[o->kind].len;
    case 1:
        for (i = 0; i < o->nparts; i++) {
            r = fx_keyframe_get_scale(o->count_b, k_fx_keyframe_sets[o->kind].ids[i], &o->part[i]->scale.x);
            if (r)
                r = fx_keyframe_get_alpha(o->count_b, k_fx_keyframe_sets[o->kind].ids[i], &o->part[i]->color.a);
            o->part[i]->active = r;
            o->part[i]->scale.x /= 10.0f;
            o->part[i]->scale.y /= 10.0f;
            o->part[i]->scale.z /= 10.0f;
            o->part[i]->color.r = g_hitreact_flash_fade;
            o->part[i]->color.g = g_hitreact_flash_fade;
            o->part[i]->color.b = g_hitreact_flash_fade;
        }
        if (o->count_b++ >= o->count_c)
            o->state++;
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
