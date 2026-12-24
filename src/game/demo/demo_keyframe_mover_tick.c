/* @unit 0c028524-0c028a4c */
/* Attract demo: moves an object along keyframes */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
/* Key.flags: effects that run while this key is active */
#define MOVER_KEY_SHAKE_X 0x01
#define MOVER_KEY_SHAKE_Y 0x02
#define MOVER_KEY_PULSE_X 0x04
#define MOVER_KEY_PULSE_Y 0x08
#define MOVER_KEY_DARKEN 0x40
#define MOVER_KEY_PETALS 0x80
typedef struct {
    int time; /* 0x00 */
    int flags; /* 0x04 */
    Vec3 pos; /* 0x08 */
    Rot3 rot; /* 0x14 */
    float sx, sy; /* 0x20 */
} Key;
extern Key *k_demo_mover_keys[];

/* Moves the object along its keys in a straight line, interpolating position, angle and size. A
   key with time 0 is a jump and -1 ends the object. The key's flags can also shake it, pulse its
   size, darken it or drop petals. With frame skipping on, times are scaled by 0.833 and the
   rounding error is carried to the next key. */
void demo_tick_keyframe_mover(GameObject *obj)
{
    Key *k = k_demo_mover_keys[obj->step];
    ObjPart *part = obj->part[0];
    float frames;

    switch (obj->state) {
    case 0:
        obj->state++;
        part->pos = k->pos;
        part->rot = k->rot;
        part->scale.x = k->sx;
        part->scale.y = k->sy;
        part->scale.z = 1.0f;
        obj->timer = 0;
        obj->count_b = 0;
        obj->count_a = 0;
        obj->count_c = 0;
        obj->acc.x = 0.0f;
    }
    obj->count_b++;
    obj->count_c++;
    if (obj->count_b >= obj->timer) {
        obj->count_a++;
        if (k[obj->count_a].time == 0) {
            part->pos = k[obj->count_a].pos;
            part->rot = k[obj->count_a].rot;
            part->scale.x = k[obj->count_a].sx;
            part->scale.y = k[obj->count_a].sy;
            obj->count_a++;
        }
        if (k[obj->count_a].time == -1) {
            obj_destroy(obj);
            return;
        }
        obj->count_b = 0;
        if (g_render_frame_skip_on != 0) {
            obj->timer = (short)(((float)k[obj->count_a].time + obj->acc.x) * 0.833333313f);
            obj->acc.x =
                (float)k[obj->count_a].time + obj->acc.x - (float)obj->timer / 0.833333313f;
        } else {
            obj->timer = k[obj->count_a].time;
        }
        frames = (float)obj->timer;
        math_vec3_sub(&part->vel, &k[obj->count_a].pos, &k[obj->count_a - 1].pos);
        part->vel.x /= frames;
        part->vel.y /= frames;
        part->vel.z /= frames;
        math_vec3i_sub((unsigned int *)&part->rvel, (unsigned int *)&k[obj->count_a].rot,
                       (unsigned int *)(&k[obj->count_a - 1].rot));
        part->rvel.x /= frames;
        part->rvel.y /= frames;
        part->rvel.z /= frames;
        obj->scale.x = k[obj->count_a].sx - k[obj->count_a - 1].sx;
        obj->scale.y = k[obj->count_a].sy - k[obj->count_a - 1].sy;
        obj->scale.x /= frames;
        obj->scale.y /= frames;
    }
    math_vec3_add(&part->pos, &part->pos, &part->vel);
    math_vec3i_add(&part->rot, &part->rot, &part->rvel);
    part->scale.x += obj->scale.x;
    part->scale.y += obj->scale.y;
    if (k[obj->count_a].flags & MOVER_KEY_SHAKE_X) {
        part->pos.x += (float)(obj->count_c & 2) * (float)((obj->count_c & 1) ? -1 : 1) * 2.0f;
    }
    if (k[obj->count_a].flags & MOVER_KEY_SHAKE_Y) {
        part->pos.y += (float)(obj->count_c & 4) * (float)((obj->count_c & 2) ? -1 : 1) * 1.0f;
    }
    if (k[obj->count_a].flags & MOVER_KEY_PULSE_X) {
        part->scale.x += (float)((obj->count_c & 4) ? -1 : 1) * 0.0399999991f;
    }
    if (k[obj->count_a].flags & MOVER_KEY_PULSE_Y) {
        part->scale.y += (float)((obj->count_c & 4) ? -1 : 1) * 0.0399999991f;
    }
    if (k[obj->count_a].flags & MOVER_KEY_DARKEN) {
        frames = (float)k[obj->count_a - 1].time;
        if (g_render_frame_skip_on != 0) {
            frames *= 0.833333313f;
        }
        obj->flags |= DRAW_TINT;
        obj->tint.y = obj->tint.z = obj->tint.x = -((float)obj->count_b / frames) + 1.0f;
    }
    if (k[obj->count_a].flags & MOVER_KEY_PETALS) {
        if ((obj->count_c & 2) == 0) {
            demo_spawn_falling_petal(part->pos.y + -200.0f);
        }
    }
    part->size = part->scale.x;
    if (part->size < 1.0f) {
        part->size = 1.0f;
    }
    if (part->size < part->scale.y) {
        part->size = part->scale.y;
    }
}
