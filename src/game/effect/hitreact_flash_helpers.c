/* @unit 0c04add0-0c04b054 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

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

/* Interpolates the alpha of a keyframe track */
signed char fx_keyframe_get_alpha(short frame, int anim_id, float *out)
{
    Anim *anim = &k_fx_keyframe_anims[anim_id];
    Key *key, *next_key;
    int i;
    float span, delta, unused_v;

    if (frame > anim->len)
        return 0;
    if (anim->flags & DRAW_ALPHA) {
        for (i = 1;; i++) {
            key = &anim->alpha[i - 1];
            next_key = &anim->alpha[i];
            if (frame <= next_key->frame) {
                delta = next_key->val - key->val;
                span = (float)(next_key->frame - key->frame);
                *out = key->val + delta / span * (float)(frame - key->frame);
                break;
            }
        }
        if (*out == 0.0f)
            return 0;
    }
    return 1;
}

/* Interpolates the three scale values of a keyframe track */
signed char fx_keyframe_get_scale(short frame, int anim_id, float *out)
{
    Anim *anim = &k_fx_keyframe_anims[anim_id];
    Key *key, *keys, *unused_key;
    Key **k;
    int i, j;
    float span, delta, unused_v;

    if (frame > anim->len)
        return 0;
    if (anim->flags & DRAW_SCALE) {
        j = 0;
        for (k = anim->scale; j < 3; j++, out++, k++) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                out++;
            for (i = 1;; i++) {
                key = &(keys = *k)[i - 1];
                if (frame <= keys[i].frame) {
                    delta = keys[i].val - key->val;
                    span = (float)(keys[i].frame - key->frame);
                    *out = key->val + delta / span * (float)(frame - key->frame);
                    break;
                }
            }
        }
    }
    return 1;
}

/* Animates effect parts from keyframe tracks */
void fx_tick_keyframed_parts(GameObject *obj)
{
    int i;
    int running;

    g_hitreact_flash_fade -= 0.099999994f;
    if (g_hitreact_flash_fade <= 0.0f)
        g_hitreact_flash_fade = 1.0f;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->count_c = k_fx_keyframe_sets[obj->kind].len;
    case 1:
        for (i = 0; i < obj->nparts; i++) {
            running = fx_keyframe_get_scale(obj->count_b, k_fx_keyframe_sets[obj->kind].ids[i],
                                            &obj->part[i]->scale.x);
            if (running)
                running = fx_keyframe_get_alpha(obj->count_b, k_fx_keyframe_sets[obj->kind].ids[i],
                                                &obj->part[i]->color.a);
            obj->part[i]->active = running;
            obj->part[i]->scale.x /= 10.0f;
            obj->part[i]->scale.y /= 10.0f;
            obj->part[i]->scale.z /= 10.0f;
            obj->part[i]->color.r = g_hitreact_flash_fade;
            obj->part[i]->color.g = g_hitreact_flash_fade;
            obj->part[i]->color.b = g_hitreact_flash_fade;
        }
        if (obj->count_b++ >= obj->count_c)
            obj->state++;
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
