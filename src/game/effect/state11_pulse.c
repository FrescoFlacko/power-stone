/* @unit 0c0c07bc-0c0c0c70 -macsave=1 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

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

void math_calc_velocity_to_point(Vec3 *out, float speed, Vec3 *src, Vec3 *dst, int yaw)
{
    Vec3 d;
    int pitch;
    float cp, cy, sp, sy;

    d.x = dst->x - src->x;
    d.y = dst->y - src->y;
    d.z = dst->z - src->z;
    cp = _builtin_sqrtf(d.x * d.x + d.z * d.z);
    pitch = math_atan2_angle16(d.y, cp);
    if (pitch > 0x2AAB && pitch < 0xD555) {
        if (pitch > 0x2AAB && pitch < 0x4000) {
            pitch = 0x2AAB;
        } else if (pitch > 0xC000 && pitch < 0xD555) {
            pitch = 0xD555;
        } else {
            pitch = 0;
        }
    }
    cp = math_cos_angle16(pitch);
    cy = math_cos_angle16(yaw);
    sp = math_sin_angle16(pitch);
    sy = math_sin_angle16(yaw);
    out->x = speed * cp * sy;
    out->y = speed * sp;
    out->z = speed * cp * cy;
}

void fx_spawn_state11_pulse(GameObject *owner, signed char kind, signed char variant)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->kind = kind;
        o->flags = 5;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = fx_update_state11_pulse;
        o->owner = owner;
        o->pos = owner->pos;
        o->pos.x += k_fx_spawn_state11_pulse_pos.x * math_cos_angle16(0x14000 - owner->rot.y);
        o->pos.y += k_fx_spawn_state11_pulse_pos.y;
        o->pos.z += k_fx_spawn_state11_pulse_pos.z * math_sin_angle16(0x14000 - owner->rot.y);
        o->rot = owner->rot;
        o->scale = k_fx_spawn_state11_pulse_scale;
        math_calc_velocity_to_point(&o->vel, 30.0f, &owner->pos, &owner->owner->pos, owner->rot.y);
        o->hit_a = 3;
        o->hit_b = 0;
        obj_set_record_char(o, (variant == 1 && kind == 2) ? 0x79 : 0x71);
        obj_part_set_model(o->part[0], g_spr_bank_player_fx + (signed char)(owner->slot * 24), 3);
        o->part[0]->active = 1;
        o->part[0]->flags = 11;
        o->part[0]->rot.z = 0x4000;
        obj_part_set_model(o->part[1], g_spr_bank_player_fx + (signed char)(owner->slot * 24), 4);
        o->part[1]->active = 1;
        o->part[1]->flags = 0x21B;
        o->part[1]->color.r = 0.5f;
        o->part[1]->color.g = 0.5f;
        o->part[1]->color.b = 0.5f;
        o->part[1]->rot.z = 0x4000;
    }
}

void fx_update_state11_pulse(GameObject *o)
{
    float s, amp;
    int i;

    if (game_should_end_effects() != 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        if (o->owner->owner->kind != 10) {
            if (o->owner->hitstop)
                return;
            if (o->owner->owner->hitstop)
                return;
        }
        if (hit_has_any_contact(o) != 0) {
            o->state++;
            o->timer = 0;
            fx_spawn_ayame_state11_ring(&o->pos, o->slot);
            o->hit_on[0] = 1;
            o->part[1]->active = 0;
            return;
        }
        if (o->kind == 0 && o->timer % 5 == 0) {
            fx_spawn_ayame_state11_petals(&o->pos, o->slot);
        }
        o->timer++;
        amp = (math_sin_angle16((int)((float)(o->timer * 30) * 65536.0f / 360.0f + 0.5f) & 0xFFFF) *
                   0.5f +
               0.5f) *
              0.5f;
        o->part[1]->scale.x = amp + 1.0f;
        o->part[1]->scale.y = amp + 1.0f;
        o->part[1]->scale.z = amp + 1.0f;
        o->part[1]->color.r = 1.0f - amp;
        o->part[1]->color.g = 1.0f - amp;
        o->part[1]->color.b = 1.0f - amp;
        math_vec3_accumulate(&o->pos, &o->vel);
        for (i = 0; i < 2; i++) {
            o->part[i]->rot.x += 0x1555;
            o->part[i]->rot.z += 0x71C;
            if (o->part[i]->rot.z >= 0x8000) {
                o->part[i]->rot.z = 0x8000;
            }
        }
        break;
    default:
        o->visible = o->timer % 2;
        if (++o->timer >= 20) {
            obj_destroy(o);
        }
        break;
    }
}
