/* @unit 0c0b7998-0c0b8460 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int math_atan_angle16(float t);
extern float math_signed_sqrt(float v);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void obj_set_record_char(GameObject *o, int n);
extern int game_should_end_effects(void);
extern void fx_spawn_impact_burst_kind1(Vec3 *pos, float size);
void fx_update_08(GameObject *o);

/* Effect 8: places one particle on a random sphere point */
void fx08_init_charge_particle(ObjPart *part)
{
    float radius;

    part->rot.x = (int)((float)((unsigned)(math_rand_float() * RAND_SPAN) % 36 * 10) * ANGLE_TURN /
                        DEGREES_TURN);
    part->rot.y = (int)((float)((unsigned)(math_rand_float() * RAND_SPAN) % 36 * 10) * ANGLE_TURN /
                        DEGREES_TURN);
    part->rot.z = 0;
    radius = (float)((unsigned)(math_rand_float() * RAND_SPAN) % 200) + 50.0f;
    part->pos.x = -(math_cos_angle16(HEADING_BASE - part->rot.y) *
                    math_sin_angle16(HEADING_BASE - part->rot.x) * radius);
    part->pos.z = -(math_sin_angle16(HEADING_BASE - part->rot.y) *
                    math_sin_angle16(HEADING_BASE - part->rot.x) * radius);
    part->pos.y = math_cos_angle16(HEADING_BASE - part->rot.x) * radius;
    part->frame = (unsigned)(math_rand_float() * RAND_SPAN) % 10 + 10;
    part->vel.x = -part->pos.x / part->frame;
    part->vel.z = -part->pos.z / part->frame;
    part->vel.y = -part->pos.y / part->frame;
    part->scale.x = 1.0f;
    part->scale.y = 1.0f;
    part->scale.z = 1.0f;
}

/* Spawns Falcon's burst attack (shot 8). Kind 0 is the charge: ten particles that cannot hit.
   Kinds 1 and 2 fire 20 missiles with attack record 116 in layers, kind 1 over the upper half only
   and kind 2 all around. */
void fx_spawn_08(GameObject *owner, signed char kind)
{
    GameObject *obj;
    int i, j;
    signed char *work;
    Vec3 unused;

    switch (kind) {
    case 0:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
            obj->active = 1;
            obj->slot = owner->slot;
            obj->visible = 1;
            obj->flags = DRAW_POS_ROT;
            obj->prio = LIGHTS_DEFAULT;
            obj->update = fx_update_08;
            obj->rot = owner->rot;
            thunk_math_mat_get_translate(PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form],
                                         &obj->pos);
            for (i = 0; i < 10; i++) {
                obj->part[i]->active = 1;
                obj->part[i]->flags = DRAW_POS_ROT_SCALE;
                obj_part_set_model(obj->part[i], SPR(owner->slot), 4);
                fx08_init_charge_particle(obj->part[i]);
            }
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
            obj->owner = owner;
            obj->timer = 65;
        }
        break;
    case 1:
    case 2:
        for (i = 0; i < 20; i++) {
            if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
                obj->active = 1;
                obj->slot = owner->slot;
                obj->visible = 1;
                obj->flags = DRAW_POS_ROT;
                obj->prio = LIGHTS_DEFAULT;
                obj->update = fx_update_08;
                obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
                thunk_math_mat_get_translate(
                    PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form], &obj->pos);
                for (j = 0; j < 2; j++) {
                    if (j == 0) {
                        obj->part[j]->active = 1;
                    } else {
                        obj->part[j]->active = 0;
                    }
                    obj->part[j]->flags = DRAW_POS_ROT_SCALE;
                    obj_part_set_model(obj->part[j], SPR(owner->slot), j);
                    obj->part[j]->scale.x = obj->part[j]->scale.y = obj->part[j]->scale.z = 1.0f;
                }
                obj->owner = owner;
                if (kind == 1) {
                    if (i < 10) {
                        obj->rot.x = 0;
                        obj->rot.y = (int)((float)(i * 36) * ANGLE_TURN / DEGREES_TURN);
                    } else if (i < 16) {
                        obj->rot.x = -5461;
                        obj->rot.y = (int)((float)((i - 10) * 60) * ANGLE_TURN / DEGREES_TURN);
                    } else {
                        obj->rot.x = -9102;
                        obj->rot.y = (int)((float)((i - 16) * 90) * ANGLE_TURN / DEGREES_TURN);
                    }
                } else {
                    if (i < 6) {
                        obj->rot.x = 0;
                        obj->rot.y = (int)((float)(i * 60) * ANGLE_TURN / DEGREES_TURN);
                    } else if (i < 10) {
                        obj->rot.x = -5461;
                        obj->rot.y = (int)((float)((i - 6) * 90) * ANGLE_TURN / DEGREES_TURN);
                    } else if (i < 13) {
                        obj->rot.x = -9102;
                        obj->rot.y = (int)((float)((i - 10) * 120) * ANGLE_TURN / DEGREES_TURN);
                    } else if (i < 17) {
                        obj->rot.x = 5461;
                        obj->rot.y = (int)((float)((i - 13) * 90) * ANGLE_TURN / DEGREES_TURN);
                    } else {
                        obj->rot.x = 9102;
                        obj->rot.y = (int)((float)((i - 17) * 120) * ANGLE_TURN / DEGREES_TURN);
                    }
                }
                obj->rot.z = 0;
                obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) *
                             math_sin_angle16(HEADING_BASE - obj->rot.x) * 35.0f;
                obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) *
                             math_sin_angle16(HEADING_BASE - obj->rot.x) * 35.0f;
                obj->vel.y = -(math_cos_angle16(HEADING_BASE - obj->rot.x) * 35.0f);
                obj->hit_a = 1;
                obj->hit_b = 1;
                obj_set_record_char(obj, 116);
                obj->timer = 0;
                work = ((signed char *)&obj->rec);
                work[0] = 15;
                work[1] = 0;
                obj->count_c = i;
                obj->state = kind;
            }
        }
        break;
    }
}

/* Effect 8: gathers particles at the fighter */
void fx08_gather_particles(GameObject *obj)
{
    int i;

    thunk_math_mat_get_translate(PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form], &obj->pos);
    for (i = 0; i < 10; i++) {
        if (--obj->part[i]->frame < 0.0f) {
            fx08_init_charge_particle(obj->part[i]);
        }
        obj->part[i]->pos.x += obj->part[i]->vel.x;
        obj->part[i]->pos.z += obj->part[i]->vel.z;
        obj->part[i]->pos.y += obj->part[i]->vel.y;
    }
    if (--obj->timer == 0 || ((Fighter *)obj->owner)->state_id != PL_STATE_SPECIAL) {
        obj->state = 5;
    }
}

/* Effect 8: flies and turns to the opponent */
void fx08_fly_to_opponent(GameObject *obj)
{
    Vec3 to_target;
    float x, z;
    int angle;
    signed char *work;

    work = ((signed char *)&obj->rec);
    if (work[0]) {
        if ((work[0] + obj->count_c) % 10 == 0) {
            obj->part[1]->active = 1;
            obj->part[1]->scale.x += 0.099999994f;
            obj->part[1]->scale.y += 0.099999994f;
            obj->part[1]->scale.z += 0.099999994f;
        } else {
            obj->part[1]->active = 0;
        }
        if (--work[0] == 0) {
            obj->part[1]->scale.x = 1.1999999f;
            obj->part[1]->scale.y = 1.1999999f;
            obj->part[1]->scale.z = 0.7f;
        }
    } else {
        if ((++work[1] + obj->count_c) & 3) {
            obj->part[1]->active = 0;
        } else {
            obj->part[1]->active = 1;
        }
    }
    if (obj->timer >= 7 && obj->timer < 40) {
        thunk_math_mat_get_translate(PLAYER(1 - obj->slot)->body[PLAYER(1 - obj->slot)->power_form],
                                     &to_target);
        to_target.x -= obj->pos.x;
        to_target.y -= obj->pos.y;
        to_target.z -= obj->pos.z;
        if (to_target.x == 0.0f) {
            to_target.x = 1e-6f;
        }
        angle = math_atan_angle16(-to_target.z / to_target.x) & ANGLE_MASK;
        if (to_target.x < 0.0f) {
            angle += ANGLE_180;
        }
        angle = (unsigned short)(angle + ANGLE_90);
        angle = (unsigned short)(angle - obj->rot.y);
        if (angle & ANGLE_SIGN) {
            angle |= ANGLE_SIGN_EXT;
        }
        if (angle > 0) {
            angle = 546;
        } else {
            angle = -546;
        }
        obj->rot.y = (unsigned short)(obj->rot.y + angle);
        angle = math_atan_angle16(-math_signed_sqrt((x = to_target.x) * x + (z = to_target.z) * z) /
                                  to_target.y);
        if (to_target.y < 0.0f) {
            angle += ANGLE_180;
        }
        angle = (unsigned short)(angle + ANGLE_90);
        angle = -angle;
        angle = (unsigned short)(angle - obj->rot.x);
        if (angle & ANGLE_SIGN) {
            angle |= ANGLE_SIGN_EXT;
        }
        if (angle > 0) {
            angle = 546;
        } else {
            angle = -546;
        }
        obj->rot.x = (unsigned short)(obj->rot.x + angle);
    }
    obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) *
                 math_sin_angle16(HEADING_BASE - obj->rot.x) * 20.0f;
    obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) *
                 math_sin_angle16(HEADING_BASE - obj->rot.x) * 20.0f;
    obj->vel.y = -(math_cos_angle16(HEADING_BASE - obj->rot.x) * 20.0f);
    obj->pos.x += obj->vel.x;
    obj->pos.z += obj->vel.z;
    obj->pos.y += obj->vel.y;
    obj->part[0]->rot.z = (unsigned short)(obj->part[0]->rot.z + 910);
    if (++obj->timer >= 180 || obj->hit_count || obj->nwalls || game_should_end_effects()) {
        obj->timer = 10;
        obj->scale.x = obj->scale.z = obj->scale.y = 1.0f;
        obj->state = 4;
        fx_spawn_impact_burst_kind1(&obj->pos, 2.0f);
        obj_destroy(obj);
    }
}

/* Effect 8: spawns the end burst */
void fx08_burst(GameObject *obj)
{
    fx_spawn_impact_burst_kind1(&obj->pos, 2.0f);
    obj->state++;
}

/* Effect 8: destroys the effect */
void fx08_destroy(GameObject *obj)
{
    obj_destroy(obj);
}

void fx_update_08(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        fx08_gather_particles(obj);
        break;
    case 1:
    case 2:
        fx08_fly_to_opponent(obj);
        break;
    case 4:
        fx08_burst(obj);
        break;
    case 5:
        fx08_destroy(obj);
        break;
    }
}
