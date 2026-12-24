/* @unit 0c0b5f78-0c0b6368 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern char g_res_kyoutsuu[];
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
extern void obj_set_record(GameObject *o, int n);
extern void fx_spawn_with_params(Vec3 *pos, float a, float b, float c, float d);
extern void fx_spawn_03(Vec3 *, signed char, int, float);
extern void fx_spawn_impact_burst_kind1(Vec3 *pos, float scale);
extern signed char hit_has_any_contact(GameObject *o);
extern void fx_update_02(GameObject *o);

/* Fires the homing item shot (shot 2) at 20 units a frame in direction ang with hit record 2. */
void fx_spawn_02(Vec3 *pos, int ang, signed char slot)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->count_b = 5;
        obj->pos = *pos;
        obj->rot = k_fx_spawn_02_rot;
        obj->rot.y = ang;
        obj->scale = k_fx_spawn_02_scale;
        obj->vel.x = math_cos_angle16(HEADING_BASE - ang) * 20.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - ang) * 20.0f;
        obj->hit_a = 2;
        obj->hit_b = 11;
        obj_set_record(obj, 2);
        obj->attach_mtx = 0;
        obj->update = fx_update_02;
        part = obj->part[0];
        obj_part_set_model(part, g_res_kyoutsuu, 57);
        part->active = 1;
        part->flags = DRAW_POS_ROT;
    }
}

/* Flies the shot with a smoke puff every second frame. For the first five frames it turns three
   degrees a frame towards the opponent. When it hits a fighter or the stage it sets off a blast
   (shot 3). */
void fx_update_02(GameObject *obj)
{
    Vec3 to_target;

    int angle;

    switch (obj->state) {
    case 0:
        fx_spawn_with_params(&obj->pos, 1.0f, 1.0f, 1.0f, 3.0f);
        goto next;
    case 1:
        if (obj->hit_count) {
            fx_spawn_impact_burst_kind1(&obj->pos, 3.0f);
            goto hit;
        }
        if (hit_has_any_contact(obj)) {
        hit:
            fx_spawn_03(&obj->pos, obj->slot, 3, 0.5f);
        next:
            obj->state++;
            break;
        }
        if (++obj->timer % 2) {
            fx_spawn_with_params(&obj->pos, 1.0f, 1.0f, 1.0f, 1.0f);
        }
        if (obj->count_b != 0) {
            thunk_math_mat_get_translate(
                PLAYER(1 - obj->slot)->body[PLAYER(1 - obj->slot)->power_form], &to_target);
            to_target.x -= obj->pos.x;
            to_target.y -= obj->pos.y;
            to_target.z -= obj->pos.z;
            if (to_target.x == 0.0f) {
                to_target.x = 0.000001f;
            }
            angle = math_atan_angle16(-to_target.z / to_target.x) & ANGLE_MASK;
            if (to_target.x < 0.0f) {
                angle += ANGLE_180;
            }
            angle = (angle + ANGLE_90) & ANGLE_MASK;
            angle = (angle - obj->rot.y) & ANGLE_MASK;
            if (angle & ANGLE_SIGN) {
                angle |= ANGLE_SIGN_EXT;
            }
            if (angle > 0) {
                angle = 546;
            } else {
                angle = -546;
            }
            obj->rot.y = (unsigned short)(obj->rot.y + angle);

            angle = math_atan_angle16(
                -math_signed_sqrt(to_target.x * to_target.x + to_target.z * to_target.z) /
                to_target.y);
            if (to_target.y < 0.0f) {
                angle += ANGLE_180;
            }
            angle = (unsigned short)(angle + ANGLE_90);
            angle = -angle;
            angle = (angle - obj->rot.x) & ANGLE_MASK;
            if (angle & ANGLE_SIGN) {
                angle |= ANGLE_SIGN_EXT;
            }
            if (angle > 0) {
                angle = 546;
            } else {
                angle = -546;
            }
            obj->rot.x = (unsigned short)(obj->rot.x + angle);
            obj->count_b--;
        }
        obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) *
                     math_sin_angle16(-obj->rot.x + HEADING_BASE) * 20.0f;
        obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) *
                     math_sin_angle16(-obj->rot.x + HEADING_BASE) * 20.0f;
        obj->vel.y = -(math_cos_angle16(-obj->rot.x + HEADING_BASE) * 20.0f);
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
