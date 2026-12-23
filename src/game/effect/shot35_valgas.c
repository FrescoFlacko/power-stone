/* @unit 0c0c6e6c-0c0c74bc -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

typedef struct {
    char m[0xDC0];
} BoneSlot;

typedef struct {
    char p0[0x300];
    BoneSlot bones[8];
    char p7100[0x71F1 - 0x300 - 8 * 0xDC0];
    signed char f71f1;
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

void fx_spawn_35(GameObject *owner, unsigned char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_35;
        o->pos = owner->pos;
        o->rot.x = owner->rot.x + 0x2AAA;
        o->rot.y = owner->rot.y;
        o->rot.z = owner->rot.z;
        o->scale.x = o->scale.y = o->scale.z = 0.099999994f;

        o->part[0]->active = 1;
        o->part[0]->flags = 1055;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 0);
        o->part[0]->color.a = 1.0f;

        o->part[1]->active = 1;
        o->part[1]->flags = 63;
        obj_part_set_model(o->part[1], &g_spr_bank_player_fx[owner->slot], 1);
        o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = 0.099999994f;

        o->owner = owner;
        o->timer = 30;
        o->count_a = kind;
        o->hit_a = 1;
        o->hit_b = 0;
        obj_set_record_char(o, 112);

        o->pos.x += math_sin_angle16(o->rot.y) * k_fx_spawn_35_pos[(signed char)o->count_a].z +
                    math_cos_angle16(o->rot.y) * k_fx_spawn_35_pos[(signed char)o->count_a].x;
        o->pos.z += math_cos_angle16(o->rot.y) * k_fx_spawn_35_pos[(signed char)o->count_a].z -
                    math_sin_angle16(o->rot.y) * k_fx_spawn_35_pos[(signed char)o->count_a].x;
        o->pos.y += k_fx_spawn_35_pos[(signed char)o->count_a].y;
        o->rot.y += k_fx_spawn_35_rot[o->count_a];
    }
}

Rot3 fx35_calc_angles_to_point(GameObject *owner, GameObject *other)
{
    Vec3 delta;
    Rot3 ang;
    Player *pl;
    GameObject *p;
    float dx;
    float dz;

    thunk_math_mat_get_translate(
        (Joint *)(&(pl = (Player *)(&g_players[(p = owner)->slot]))->bones[pl->f71f1]), &delta);
    math_vec3_sub(&delta, &delta, &other->pos);
    if (!delta.z) {
        delta.z = 0.00001f;
    }
    ang.y = math_atan_angle16(delta.x / delta.z);
    if (delta.z < 0.0f) {
        ang.y += 0x8000;
    }
    if (!delta.y) {
        delta.y = 0.00001f;
    }
    ang.x =
        math_atan_angle16(math_signed_sqrt((dx = delta.x) * dx + (dz = delta.z) * dz) / delta.y) -
        16384;
    if (delta.y < 0.0f) {
        ang.x += 0x8000;
    }
    return ang;
}

void fx_update_35(GameObject *o)
{
    Rot3 ang;
    float s;
    int d;

    if (game_should_end_effects() != 0) {
        o->state = 3;
    }

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 600;
        o->count_a = 30;
        o->count_b = 5;
        o->count_c = 0;
    case 1:
        o->part[0]->rot.x += 0xE38;
        o->part[0]->rot.y += 0x71C;
        o->count_c = o->count_c + 0x800;
        if ((s = math_sin_angle16(o->count_c)) <= 0.0f) {
            s = 0.0f;
            o->count_c = 0;
        }
        o->part[0]->scale.x = s / 2.0f + 1.0f;
        o->part[0]->scale.y = s / 2.0f + 1.0f;
        o->part[0]->scale.z = s / 2.0f + 1.0f;
        o->part[1]->scale.x = o->part[0]->scale.x / 10.0f;
        o->part[1]->scale.y = o->part[0]->scale.y / 10.0f;
        o->part[1]->scale.z = o->part[0]->scale.z / 10.0f;
        if (o->count_b != 0) {
            o->count_b--;
        }
        if (o->count_a && !o->count_b) {
            o->count_a--;
            ang = fx35_calc_angles_to_point(o->owner->owner, o);
            d = (unsigned short)(ang.y - o->rot.y);
            if (d >= 0xAAA && d <= 0xF556) {
                if (d < 0x8000) {
                    o->rot.y += 0x38E;
                } else {
                    o->rot.y -= 0x38E;
                }
            }
            d = (unsigned short)(ang.x - o->rot.x);
            if (d >= 0xAAA && d <= 0xF556) {
                if (d < 0x8000) {
                    o->rot.x += 0x38E;
                } else {
                    o->rot.x -= 0x38E;
                }
            }
        }
        o->pos.x += math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 20.0f;
        o->pos.z += math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 20.0f;
        o->pos.y += -(math_sin_angle16(o->rot.x) * 20.0f);
        if (o->nwalls || o->hit_count) {
            o->state++;
            o->part[1]->active = 0;
            o->part[0]->rot = k_fx_update_35_rot;
            o->part[0]->scale = k_fx_update_35_scale;
        }
        if (--o->timer == 0) {
            o->state = 3;
        }
        break;
    case 2:
        o->pos.x += math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 5.0f;
        o->pos.z += math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 5.0f;
        o->pos.y += -(math_sin_angle16(o->rot.x) * 5.0f);
        o->part[0]->color.a -= 0.19999999f;
        o->part[0]->scale.x += 0.79999995f;
        o->part[0]->scale.y += 0.79999995f;
        if ((o->part[0]->scale.z -= 0.19999999f) <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
