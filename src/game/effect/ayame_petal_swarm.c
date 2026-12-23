/* @unit 0c0c1360-0c0c18ec -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void obj_set_record_char(GameObject *o, int id);

void fx_spawn_ayame_spin_burst(GameObject *owner, char kind)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if ((o = obj_create(1, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->kind = kind;
        o->owner = owner;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][0],
                                     &o->pos);
        o->rot = owner->rot;
        o->scale = k_fx_spawn_ayame_spin_burst_scale;
        o->attach_mtx = 0;
        o->update = fx_update_ayame_spin_burst;
        o->hit_a = 2;
        o->hit_b = 0;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        obj_set_record_char(o, 112);
        part = o->part[0];
        obj_part_set_model(part, SPR(owner->slot), 2);
        part->active = 1;
        part->flags = 0x215;
        part->pos.y = 0.0f;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 1.0f;
        for (i = 1; i < 10; i++) {
            part = o->part[i];
            obj_part_set_model(part, SPR(owner->slot), 1);
            *(char *)part = 1;
            part->flags = 0x215;
            part->pos.x = (float)(math_rand_next() % 100) - 50.0f;
            part->pos.y = (float)(math_rand_next() % 200) - 100.0f;
            part->pos.z = (float)(math_rand_next() % 100) - 50.0f;
            part->rot.y =
                (int)((float)(math_rand_next() % 360) * 65536.0f / 360.0f + 0.5f) & 0xFFFF;
            part->scale.y = math_rand_float() * 2.0f + 0.5f;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
    }
}

void fx_update_ayame_spin_burst(GameObject *o)
{
    int i;

    o->timer++;
    if (o->kind != 0) {
        if (o->timer == 40) {
            obj_set_record_char(o, 123);
        } else if (o->timer % 10 == 0) {
            obj_set_record_char(o, 112);
        }
    } else {
        if (o->timer % 10 == 0) {
            obj_set_record_char(o, 112);
        }
    }
    switch (o->state) {
    case 0:
        o->part[0]->rot.y += 0x71C;
        o->part[0]->scale.x += 0.19999999f;
        o->part[0]->scale.y += 0.19999999f;
        o->part[0]->scale.z += 0.19999999f;
        if (o->timer >= 17) {
            o->state++;
        }
        break;
    case 1:
        o->part[0]->rot.y += 0x71C;
        o->part[0]->color.r -= 0.17999999f;
        o->part[0]->color.g -= 0.17999999f;
        o->part[0]->color.b -= 0.17999999f;
        if (o->part[0]->color.r <= 0.0f) {
            o->part[0]->color.r = 0.0f;
        }
        if (o->part[0]->color.g <= 0.0f) {
            o->part[0]->color.g = 0.0f;
        }
        if (o->part[0]->color.b <= 0.0f) {
            o->part[0]->color.b = 0.0f;
        }
        if (o->timer >= 22) {
            o->part[0]->active = 0;
            o->state++;
        }
        break;
    }
    switch (o->sub) {
    case 0:
        for (i = 1; i < 10; i++) {
            o->part[i]->rot.y += 2731;
            o->part[i]->scale.x += 0.049999997f;
            o->part[i]->scale.z += 0.049999997f;
        }
        if (o->timer >= 21) {
            for (i = 1; i < 10; i++) {
                o->part[i]->color.r -= 0.099999994f;
                o->part[i]->color.g -= 0.099999994f;
                o->part[i]->color.b -= 0.099999994f;
                if (o->part[i]->color.r <= 0.0f) {
                    o->part[i]->color.r = 0.0f;
                }
                if (o->part[i]->color.g <= 0.0f) {
                    o->part[i]->color.g = 0.0f;
                }
                if (o->part[i]->color.b <= 0.0f) {
                    o->part[i]->color.b = 0.0f;
                }
            }
        }
        if (o->timer >= 30) {
            o->sub++;
            for (i = 0; i < 10; i++) {
                o->part[i]->active = 0;
            }
            obj_part_set_model(o->part[0], SPR(o->slot), 8);
            o->part[0]->active = 1;
            o->part[0]->flags = 49;
            o->part[0]->pos.x = 0.0f;
            o->part[0]->pos.y = 0.0f;
            o->part[0]->pos.z = 0.0f;
        }
        break;
    default:
        o->part[0]->scale.x -= 0.099999994f;
        o->part[0]->scale.y += 0.5f;
        break;
    }
    if (o->timer > 40) {
        obj_destroy(o);
    }
}
