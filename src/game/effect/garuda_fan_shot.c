/* @unit 0c0bda68-0c0bdf9c -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void obj_set_record_char(GameObject *o, int id);
extern int math_atan_angle16(float t);
extern float math_signed_sqrt(float x);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int game_should_end_effects(void);
extern void fx_spawn_21(GameObject *o, int kind);
void fx_update_garuda_fan_shot(GameObject *o);

/* Fires Garuda's fan-shaped shot from joint 8 with attack record 112. Kind 0 flies straight; kinds
   1 and 2 start 30 degrees to either side. */
void fx_spawn_garuda_fan_shot(GameObject *owner, char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_garuda_fan_shot;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][8],
                                     &obj->pos);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[0], SPR(owner->slot), 0);
        obj->part[0]->color.a = 1.0f;
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[1], SPR(owner->slot), 1);
        obj->part[1]->color.a = 1.0f;
        obj->owner = owner;
        obj->timer = 180;
        obj->state = 0;
        obj->hit_a = 1;
        obj->hit_b = 2;
        obj_set_record_char(obj, 112);
        obj->count_a = 1;
        obj->count_b = 5;
        obj->count_c = 20;
        switch (kind) {
        case 0:
            break;
        case 1:
            obj->rot.y = (obj->rot.y + 5461) & ANGLE_MASK;
            break;
        case 2:
            obj->rot.y = (obj->rot.y + 0xEAAB) & ANGLE_MASK;
            break;
        }
    }
}

/* Flies the shot with growing speed, turning towards the opponent on the ground plane between
   frames 5 and 20 and leaving an afterimage every fourth frame. The vertical turn is worked out
   but never applied. At a wall or after 180 frames the shot stops hitting, wobbles for 15 frames
   and fades out. */
void fx_update_garuda_fan_shot(GameObject *obj)
{
    Vec3 to_target;
    float speed;
    int angle;

    if (game_should_end_effects() == 1) {
        obj->state = -1;
    }
    switch (obj->state) {
    case 0:
        if (--obj->count_c == 0) {
            obj->count_b = 255;
        }
        if (!obj->count_b) {
            thunk_math_mat_get_translate(
                &PLAYER(1 - obj->slot)->body[PLAYER(1 - obj->slot)->power_form][0], &to_target);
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
            obj->rot.y = (obj->rot.y + angle) & ANGLE_MASK;
            angle = math_atan_angle16(
                -math_signed_sqrt(to_target.x * to_target.x + to_target.z * to_target.z) /
                to_target.y);
            if (to_target.y < 0.0f) {
                angle += ANGLE_180;
            }
            angle = (angle + ANGLE_90) & ANGLE_MASK;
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
        } else {
            obj->count_b--;
        }
        speed = obj->count_a * 0.5f + 30.0f;
        obj->count_a++;
        obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) *
                     math_sin_angle16(HEADING_BASE - obj->rot.x) * speed;
        obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) *
                     math_sin_angle16(HEADING_BASE - obj->rot.x) * speed;
        obj->vel.y = -(math_cos_angle16(HEADING_BASE - obj->rot.x) * speed);
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->pos.y += obj->vel.y;
        if (!(obj->timer & 3)) {
            fx_spawn_21(obj, 0);
        }
        angle = obj->timer;
        angle &= 7;
        obj->part[1]->scale.x = k_fx_update_garuda_fan_shot_scale[(signed char)angle];
        obj->part[1]->scale.y = k_fx_update_garuda_fan_shot_scale[(signed char)angle];
        obj->part[1]->scale.z = k_fx_update_garuda_fan_shot_scale[(signed char)angle];
        if (--obj->timer == 0 || obj->nwalls) {
            obj->part[1]->active = 0;
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
            obj->timer = 15;
            obj->state++;
        }
        break;
    case 1:
        angle = obj->timer;
        angle &= 15;
        obj->rot.y += k_fx_update_garuda_fan_shot_rot[(signed char)angle];
        obj->rot.y &= ANGLE_MASK;
        if (--obj->timer == 0) {
            obj->count_a = 10;
            obj->state++;
        }
        break;
    case 2:
        if ((obj->part[0]->color.a = obj->count_a / 10.0f) <= 0.0f) {
            obj->part[0]->color.a = 0.0f;
            obj->state++;
        }
        obj->count_a--;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
