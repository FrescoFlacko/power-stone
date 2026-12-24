/* @unit 0c0c07bc-0c0c0c70 -macsave=1 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern float _builtin_sqrtf(float x);
extern int math_atan2_angle16(float y, float x);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void math_vec3_accumulate(Vec3 *dst, Vec3 *src);
extern GameObject *obj_create(int cls, int count, int parts, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_set_record_char(GameObject *o, int id);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int game_should_end_effects(void);
extern signed char hit_has_any_contact(GameObject *o);
extern void fx_spawn_ayame_state11_ring(Vec3 *, signed char);
extern void fx_spawn_ayame_state11_petals(Vec3 *, char);
extern char g_spr_bank_player_fx[];

void fx_update_state11_pulse(GameObject *o);

/* Computes a velocity toward a point with a pitch limited to 60 degrees */
void math_calc_velocity_to_point(Vec3 *out, float speed, Vec3 *from, Vec3 *dest, int yaw)
{
    Vec3 delta;
    int pitch;
    float cos_pitch, cos_yaw, sin_pitch, sin_yaw;

    delta.x = dest->x - from->x;
    delta.y = dest->y - from->y;
    delta.z = dest->z - from->z;
    cos_pitch = _builtin_sqrtf(delta.x * delta.x + delta.z * delta.z);
    pitch = math_atan2_angle16(delta.y, cos_pitch);
    if (pitch > 0x2AAB && pitch < 0xD555) {
        if (pitch > 0x2AAB && pitch < ANGLE_90) {
            pitch = 0x2AAB;
        } else if (pitch > ANGLE_270 && pitch < 0xD555) {
            pitch = 0xD555;
        } else {
            pitch = 0;
        }
    }
    cos_pitch = math_cos_angle16(pitch);
    cos_yaw = math_cos_angle16(yaw);
    sin_pitch = math_sin_angle16(pitch);
    sin_yaw = math_sin_angle16(yaw);
    out->x = speed * cos_pitch * sin_yaw;
    out->y = speed * sin_pitch;
    out->z = speed * cos_pitch * cos_yaw;
}

void fx_spawn_state11_pulse(GameObject *owner, signed char kind, signed char variant)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->kind = kind;
        obj->flags = DRAW_POS | DRAW_ROT_Y;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = fx_update_state11_pulse;
        obj->owner = owner;
        obj->pos = owner->pos;
        obj->pos.x +=
            k_fx_spawn_state11_pulse_pos.x * math_cos_angle16(HEADING_BASE - owner->rot.y);
        obj->pos.y += k_fx_spawn_state11_pulse_pos.y;
        obj->pos.z +=
            k_fx_spawn_state11_pulse_pos.z * math_sin_angle16(HEADING_BASE - owner->rot.y);
        obj->rot = owner->rot;
        obj->scale = k_fx_spawn_state11_pulse_scale;
        math_calc_velocity_to_point(&obj->vel, 30.0f, &owner->pos, &owner->owner->pos,
                                    owner->rot.y);
        obj->hit_a = 3;
        obj->hit_b = 0;
        obj_set_record_char(obj, (variant == 1 && kind == 2) ? 0x79 : 0x71);
        obj_part_set_model(obj->part[0],
                           g_spr_bank_player_fx + (signed char)(owner->slot * SPR_BANK_SIZE), 3);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS | DRAW_ROT_X | DRAW_ROT_Z;
        obj->part[0]->rot.z = ANGLE_90;
        obj_part_set_model(obj->part[1],
                           g_spr_bank_player_fx + (signed char)(owner->slot * SPR_BANK_SIZE), 4);
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS | DRAW_ROT_X | DRAW_ROT_Z | DRAW_SCALE | DRAW_TINT;
        obj->part[1]->color.r = 0.5f;
        obj->part[1]->color.g = 0.5f;
        obj->part[1]->color.b = 0.5f;
        obj->part[1]->rot.z = ANGLE_90;
    }
}

void fx_update_state11_pulse(GameObject *obj)
{
    float unused_s, amp;
    int i;

    if (game_should_end_effects() != 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        if (obj->owner->owner->kind != 10) {
            if (obj->owner->hitstop)
                return;
            if (obj->owner->owner->hitstop)
                return;
        }
        if (hit_has_any_contact(obj) != 0) {
            obj->state++;
            obj->timer = 0;
            fx_spawn_ayame_state11_ring(&obj->pos, obj->slot);
            obj->hit_on[0] = 1;
            obj->part[1]->active = 0;
            return;
        }
        if (obj->kind == 0 && obj->timer % 5 == 0) {
            fx_spawn_ayame_state11_petals(&obj->pos, obj->slot);
        }
        obj->timer++;
        amp = (math_sin_angle16((int)((float)(obj->timer * 30) * ANGLE_TURN / DEGREES_TURN + 0.5f) &
                                ANGLE_MASK) *
                   0.5f +
               0.5f) *
              0.5f;
        obj->part[1]->scale.x = amp + 1.0f;
        obj->part[1]->scale.y = amp + 1.0f;
        obj->part[1]->scale.z = amp + 1.0f;
        obj->part[1]->color.r = 1.0f - amp;
        obj->part[1]->color.g = 1.0f - amp;
        obj->part[1]->color.b = 1.0f - amp;
        math_vec3_accumulate(&obj->pos, &obj->vel);
        for (i = 0; i < 2; i++) {
            obj->part[i]->rot.x += 0x1555;
            obj->part[i]->rot.z += 0x71C;
            if (obj->part[i]->rot.z >= ANGLE_180) {
                obj->part[i]->rot.z = ANGLE_180;
            }
        }
        break;
    default:
        obj->visible = obj->timer % 2;
        if (++obj->timer >= 20) {
            obj_destroy(obj);
        }
        break;
    }
}
