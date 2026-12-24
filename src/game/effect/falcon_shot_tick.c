/* @unit 0c0b7590-0c0b7998 -macsave=1 -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_fx_spawn_effect_at_point
#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern int g_frame_counter;
extern int game_should_end_effects(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_spawn_effect_at_point(int id, Vec3 *pos);

/* Pulses the shot's glow and leaves a puff every eighth frame. Types 0 and 1 turn up to 546 angle
   units (3 degrees) a frame towards the opponent from frame 7 to 39 and fly at 20 units a frame;
   types 2 and 3 keep their velocity. The shot bursts when it hits, touches a wall or runs out of
   time. */
void fx_update_falcon_shot(GameObject *obj)
{
    Vec3 to_target;
    int angle;
    register int unused_c;
    float speed;
    unsigned short unused_u;
    signed char *work;

    work = ((signed char *)&obj->rec);
    if (work[0]) {
        obj->part[1]->scale.x += 0.19999999f;
        obj->part[1]->scale.y += 0.19999999f;
        obj->part[1]->scale.z += 0.099999994f;
        work[0]--;
    } else {
        if (work[1]++ & 1) {
            obj->part[1]->scale.x = 0.7f;
            obj->part[1]->scale.y = 0.7f;
            obj->part[1]->scale.z = 1.1999999f;
        } else {
            obj->part[1]->scale.x = 1.3f;
            obj->part[1]->scale.y = 1.3f;
            obj->part[1]->scale.z = 0.79999995f;
        }
    }
    obj->part[0]->rot.z = (unsigned short)(obj->part[0]->rot.z + 910);
    if (!(g_frame_counter & 7)) {
        fx_spawn_effect_at_point(obj->slot, &obj->pos);
    }
    switch (obj->state) {
    case 0:
    case 1:
        if (obj->count_b >= 7 && obj->count_b < 40) {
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
        obj->count_b++;
        speed = 20.0f;
        obj->count_a++;
        obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) *
                     math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
        obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) *
                     math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
        obj->vel.y = -(math_cos_angle16(-obj->rot.x + HEADING_BASE) * speed);
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->pos.y += obj->vel.y;
        if (--obj->timer == 0 || obj->hit_count || obj->nwalls || game_should_end_effects()) {
            obj->timer = 10;
            obj->state = 4;
        }
        break;
    case 2:
    case 3:
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        if (--obj->timer == 0 || obj->hit_count || obj->nwalls || game_should_end_effects()) {
            obj->timer = 5;
            obj->state = 4;
        }
        break;
    case 4:
        fx_spawn_impact_burst_kind1(&obj->pos, 2.0f);
        obj->state++;
        break;
    case 5:
        obj_destroy(obj);
        break;
    }
}
