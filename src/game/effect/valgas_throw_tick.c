/* @unit 0c0c8460-0c0c8acc -macsave=1 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    float min; /* 0x34 */
    float max; /* 0x38 */
    signed char grow; /* 0x3C */
    signed char color; /* 0x3D */
    signed char timer; /* 0x3E */
} PulseWork;
typedef struct {
    signed char frame;
    signed char timer;
} AnimWork;
extern ResModel g_spr_bank_player_fx[2];
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern void obj_set_record_char(GameObject *o, int id);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Thrown object effect: starts the next of three sprites */
void fx_thrown_object_emit_sprite(GameObject *obj)
{
    ObjPart *part;

    if (--obj->count_c == 0) {
        part = obj->part[obj->count_b];
        if (part->active) {
            obj->count_c = 1;
        } else {
            obj->count_c = RAND(4) + 1;
            obj->count_b = (obj->count_b + 1) % 3;
            part->active = 1;
            obj_part_change_model(part, &g_spr_bank_player_fx[obj->slot], 28);
            part->rot.z = (float)(RAND(32) << 11) * ANGLE_TURN / DEGREES_TURN;
            ((AnimWork *)(Vec3 *)&part->rvel)->frame = 0;
            ((AnimWork *)(Vec3 *)&part->rvel)->timer = 2;
        }
    }
}

/* Thrown object effect: turns and pulses two parts */
char fx_thrown_object_pulse_parts(GameObject *obj)
{
    int i;
    ObjPart *part;
    PulseWork *pulse;
    AnimWork *anim;
    char alive;

    for (i = 4; i < 6; i++) {
        part = obj->part[i];
        pulse = (PulseWork *)&(*(Vec3 *)&part->rvel);
        if (i == 4) {
            part->rot.z += 0x71C;
        } else {
            part->rot.z -= 0x71C;
        }
        if (--pulse->timer == 0) {
            pulse->timer = 1;
            pulse->color = (pulse->color + 1) % 4;
            *(Vec3 *)&part->color.r =
                k_fx_thrown_object_pulse_parts_color[(unsigned int)(math_rand_float() * RAND_SPAN) %
                                                     4];
        }
        if (pulse->grow != 0) {
            part->scale.x += 0.39999998f;
            if ((part->scale.y += 0.39999998f) >= pulse->max) {
                part->scale.x = pulse->max;
                part->scale.y = pulse->max;
                pulse->grow ^= 1;
                if ((pulse->max += 0.79999995f) >= 3.0f) {
                    pulse->max = 3.0f;
                }
            }
        } else {
            part->scale.x -= 0.39999998f;
            if ((part->scale.y -= 0.39999998f) <= pulse->min) {
                part->scale.x = pulse->min;
                part->scale.y = pulse->min;
                pulse->grow ^= 1;
                if ((pulse->min += 0.79999995f) >= 2.6f) {
                    pulse->max = 2.6f;
                }
            }
        }
        part->scale.x /= 1.5f;
        part->scale.y /= 1.5f;
        part->scale.z /= 1.5f;
    }
    alive = 0;
    for (i = 0; i < 3; i++) {
        if (obj->part[i]->active != 0) {
            alive++;
            part = obj->part[i];
            anim = (AnimWork *)&(*(Vec3 *)&part->rvel);
            if (--anim->timer == 0) {
                if (++anim->frame >= 4) {
                    part->active = 0;
                } else {
                    anim->timer = 2;
                    obj_part_change_model(part, &g_spr_bank_player_fx[obj->slot], anim->frame + 28);
                }
            }
        }
    }
    return alive;
}

/* Runs Valgas's random explosion: it moves to a random spot about 500 units ahead, throws sprites
   for ten frames, lets them finish, and then plays a five-model flash and darkens it. */
void fx_thrown_object_update(GameObject *obj)
{
    Vec3 pos;
    int ang;
    float rad;
    ObjPart *part;

    if (game_should_end_effects()) {
        obj->state = 5;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->hit_a = 3;
        obj->hit_b = 0;
        obj_set_record_char(obj, 122);
        pos = obj->pos;
        pos.x += math_sin_angle16(obj->rot.y) * 500.0f;
        pos.z += math_cos_angle16(obj->rot.y) * 500.0f;
        pos.y += RAND(30) * 10.0f;
        if (obj->count_a) {
            pos.y -= 150.0f;
        }
        ang = (float)RAND(32) * 134217728.0f / DEGREES_TURN;
        rad = -500.0f + ((float)RAND(10) + 1.0f) * 100.0f;
        pos.x += math_sin_angle16(ang) * rad;
        pos.z += math_cos_angle16(ang) * rad;
        obj->pos = pos;
        obj->timer = 10;
        obj->count_b = 0;
        obj->count_c = 1;
        break;
    case 1:
        fx_thrown_object_emit_sprite(obj);
        fx_thrown_object_pulse_parts(obj);
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        if (fx_thrown_object_pulse_parts(obj) == 0) {
            obj->state++;
            obj->part[3]->active = 1;
            obj->timer = 2;
            obj->count_c = 0;
            obj->part[4]->active = 0;
            obj->part[5]->active = 0;
        }
        break;
    case 3:
        if (--obj->timer == 0) {
            obj->timer = 2;
            if (++obj->count_c == 5) {
                obj->state++;
            }
            part = obj->part[3];
            obj_part_change_model(part, &g_spr_bank_player_fx[obj->slot], (char)obj->count_c + 12);
        }
        break;
    case 4: {
        part = obj->part[3];
        part->color.r -= 0.16666666f;
        part->color.g -= 0.16666666f;
        if ((part->color.b -= 0.16666666f) <= 0.0f) {
            obj->state++;
        }
    } break;
    case 5:
        obj_destroy(obj);
        break;
    }
}
