/* @unit 0c0bc690-0c0bcc64 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern float math_rand_float(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern ResModel g_spr_bank_player_fx[2];

void fx_update_17(GameObject *o);

void fx_spawn_17(GameObject *owner, signed char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 1055;
        o->prio = 25;
        o->update = fx_update_17;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->state = kind;
        o->sub = 0;

        switch (kind) {
        case 0:
        case 2:
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 2);
            o->part[0]->active = 1;
            o->part[0]->flags = 1055;
            o->part[0]->color.a = 1.0f;
            o->hit_a = 2;
            o->hit_b = 2;
            obj_set_record_char(o, 118);
            if (kind == 2) {
                o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
            }
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z =
                k_fx_spawn_17_scale[(unsigned int)(math_rand_float() * 255.0f) % 8] + 3.0f;
            o->rot.x += (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 360) * 65536.0f /
                              360.0f);
            o->rot.y += (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 360) * 65536.0f /
                              360.0f);
            o->rot.z += (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 360) * 65536.0f /
                              360.0f);
            o->rot.x &= 0xFFFF;
            o->rot.y &= 0xFFFF;
            o->rot.z &= 0xFFFF;
            o->vel.x =
                math_cos_angle16(0x14000 - o->rot.y) * math_sin_angle16(0x14000 - o->rot.x) * 60.0f;
            o->vel.z =
                math_sin_angle16(0x14000 - o->rot.y) * math_sin_angle16(0x14000 - o->rot.x) * 60.0f;
            o->vel.y = -(math_cos_angle16(0x14000 - o->rot.x) * 60.0f);
            o->owner = owner;
            o->timer = 10;
            break;

        case 1:
        case 3:
            if (kind == 3) {
                o->pos = owner->owner->pos;
                if (0U) {
                    o->vel.x = math_cos_angle16(0);
                    o->vel.x = 65536.0f;
                    o->vel.x = 360.0f;
                    o->vel.y = 360.0f;
                    o->vel.x = math_sin_angle16(0);
                    o->vel.y = math_sin_angle16(0);
                    o->vel.x = 255.0f;
                    o->vel.y = 255.0f;
                    o->vel.x = math_rand_float();
                    o->vel.y = math_rand_float();
                    owner->rot.x = 0x14000;
                    owner->rot.y = 0x14000;
                    owner->rot.z = 360;
                }
            }
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[owner->slot], 2);
            o->part[0]->active = 1;
            o->part[0]->flags = 1055;
            o->part[0]->color.a = 1.0f;
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z =
                k_fx_spawn_17_scale[(unsigned int)(math_rand_float() * 255.0f) % 8] + 2.0f;
            o->rot.x += (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 360) * 65536.0f /
                              360.0f);
            o->rot.z += (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 360) * 65536.0f /
                              360.0f);
            o->vel.x =
                math_cos_angle16(0x14000 - o->rot.y) * math_sin_angle16(0x14000 - o->rot.x) * 30.0f;
            o->vel.z =
                math_sin_angle16(0x14000 - o->rot.y) * math_sin_angle16(0x14000 - o->rot.x) * 30.0f;
            o->vel.y = -(math_cos_angle16(0x14000 - o->rot.x) * 30.0f);
            o->owner = owner;
            o->timer = 4;
            break;
        }
    }
}

void fx_update_17(GameObject *o)
{
    if (game_should_end_effects() == 1) {
        o->state = -1;
    }

    switch (o->state) {
    case 0:
    case 2:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
                o->timer = 4;
                o->sub++;
            }
            break;
        case 1:
            if ((o->part[0]->color.a = (float)o->timer / 4.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += o->vel.y;
        o->part[0]->rot.x += 0x200;
        o->part[0]->rot.y += 0x200;
        o->part[0]->rot.z += 0x200;
        break;

    case 1:
    case 3:
        o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 4;
                o->sub++;
            }
            break;
        case 1:
            if ((o->part[0]->color.a = (float)o->timer / 4.0f) <= 0.0f) {
                o->state = 10;
            }
            o->timer--;
            break;
        }
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += o->vel.y;
        o->part[0]->rot.x += 0x200;
        o->part[0]->rot.y += 0x200;
        o->part[0]->rot.z += 0x200;
        break;

    default:
        obj_destroy(o);
        break;
    }
}
