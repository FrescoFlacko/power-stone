/* @unit 0c0c6e6c-0c0c74bc -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char m[0xDC0];
} BoneSlot;

typedef struct {
    char p0[0x300];
    BoneSlot bones[8];
    char p7100[0x71F1 - 0x300 - 8 * 0xDC0];
    signed char power_form;
    char p71f2[0x72D0 - 0x71F2];
} Player;

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);

extern ResModel g_spr_bank_player_fx[2];
extern Fighter g_players[2];

void fx_update_35(GameObject *o);

/* Fires Valgas's shell (shot 35) with attack record 112. kind picks its start offset and yaw from
   tables. */
void fx_spawn_35(GameObject *owner, unsigned char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_35;
        obj->pos = owner->pos;
        obj->rot.x = owner->rot.x + 0x2AAA;
        obj->rot.y = owner->rot.y;
        obj->rot.z = owner->rot.z;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;

        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 0);
        obj->part[0]->color.a = 1.0f;

        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
        obj_part_set_model(obj->part[1], &g_spr_bank_player_fx[owner->slot], 1);
        obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z = 0.099999994f;

        obj->owner = owner;
        obj->timer = 30;
        obj->count_a = kind;
        obj->hit_a = 1;
        obj->hit_b = 0;
        obj_set_record_char(obj, 112);

        obj->pos.x +=
            math_sin_angle16(obj->rot.y) * k_fx_spawn_35_pos[(signed char)obj->count_a].z +
            math_cos_angle16(obj->rot.y) * k_fx_spawn_35_pos[(signed char)obj->count_a].x;
        obj->pos.z +=
            math_cos_angle16(obj->rot.y) * k_fx_spawn_35_pos[(signed char)obj->count_a].z -
            math_sin_angle16(obj->rot.y) * k_fx_spawn_35_pos[(signed char)obj->count_a].x;
        obj->pos.y += k_fx_spawn_35_pos[(signed char)obj->count_a].y;
        obj->rot.y += k_fx_spawn_35_rot[obj->count_a];
    }
}

/* Returns the yaw and pitch from other to the root joint of owner's player. It nudges zero
   distances to avoid dividing by zero. */
Rot3 fx35_calc_angles_to_point(GameObject *owner, GameObject *other)
{
    Vec3 delta;
    Rot3 ang;
    Player *fighter;
    GameObject *source;
    float dx;
    float dz;

    thunk_math_mat_get_translate(
        (Joint *)(&(fighter = (Player *)(&g_players[(source = owner)->slot]))
                       ->bones[fighter->power_form]),
        &delta);
    math_vec3_sub(&delta, &delta, &other->pos);
    if (!delta.z) {
        delta.z = 0.00001f;
    }
    ang.y = math_atan_angle16(delta.x / delta.z);
    if (delta.z < 0.0f) {
        ang.y += ANGLE_180;
    }
    if (!delta.y) {
        delta.y = 0.00001f;
    }
    ang.x =
        math_atan_angle16(math_signed_sqrt((dx = delta.x) * dx + (dz = delta.z) * dz) / delta.y) -
        16384;
    if (delta.y < 0.0f) {
        ang.x += ANGLE_180;
    }
    return ang;
}

/* Flies the shell at 20 units a frame while it spins and pulses. After five frames it may turn up
   to 5 degrees a frame towards the opponent for 30 frames. When it hits or touches a wall it
   flattens and fades out; after 600 frames it just disappears. */
void fx_update_35(GameObject *obj)
{
    Rot3 ang;
    float pulse;
    int turn;

    if (game_should_end_effects() != 0) {
        obj->state = 3;
    }

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 600;
        obj->count_a = 30;
        obj->count_b = 5;
        obj->count_c = 0;
    case 1:
        obj->part[0]->rot.x += 0xE38;
        obj->part[0]->rot.y += 0x71C;
        obj->count_c = obj->count_c + 0x800;
        if ((pulse = math_sin_angle16(obj->count_c)) <= 0.0f) {
            pulse = 0.0f;
            obj->count_c = 0;
        }
        obj->part[0]->scale.x = pulse / 2.0f + 1.0f;
        obj->part[0]->scale.y = pulse / 2.0f + 1.0f;
        obj->part[0]->scale.z = pulse / 2.0f + 1.0f;
        obj->part[1]->scale.x = obj->part[0]->scale.x / 10.0f;
        obj->part[1]->scale.y = obj->part[0]->scale.y / 10.0f;
        obj->part[1]->scale.z = obj->part[0]->scale.z / 10.0f;
        if (obj->count_b != 0) {
            obj->count_b--;
        }
        if (obj->count_a && !obj->count_b) {
            obj->count_a--;
            ang = fx35_calc_angles_to_point(obj->owner->owner, obj);
            turn = (unsigned short)(ang.y - obj->rot.y);
            if (turn >= 0xAAA && turn <= 0xF556) {
                if (turn < ANGLE_180) {
                    obj->rot.y += 0x38E;
                } else {
                    obj->rot.y -= 0x38E;
                }
            }
            turn = (unsigned short)(ang.x - obj->rot.x);
            if (turn >= 0xAAA && turn <= 0xF556) {
                if (turn < ANGLE_180) {
                    obj->rot.x += 0x38E;
                } else {
                    obj->rot.x -= 0x38E;
                }
            }
        }
        obj->pos.x += math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 20.0f;
        obj->pos.z += math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 20.0f;
        obj->pos.y += -(math_sin_angle16(obj->rot.x) * 20.0f);
        if (obj->nwalls || obj->hit_count) {
            obj->state++;
            obj->part[1]->active = 0;
            obj->part[0]->rot = k_fx_update_35_rot;
            obj->part[0]->scale = k_fx_update_35_scale;
        }
        if (--obj->timer == 0) {
            obj->state = 3;
        }
        break;
    case 2:
        obj->pos.x += math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 5.0f;
        obj->pos.z += math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 5.0f;
        obj->pos.y += -(math_sin_angle16(obj->rot.x) * 5.0f);
        obj->part[0]->color.a -= 0.19999999f;
        obj->part[0]->scale.x += 0.79999995f;
        obj->part[0]->scale.y += 0.79999995f;
        if ((obj->part[0]->scale.z -= 0.19999999f) <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
