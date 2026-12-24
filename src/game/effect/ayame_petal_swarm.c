/* @unit 0c0c1360-0c0c18ec -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void obj_set_record_char(GameObject *o, int id);

/* Spawns the ten-part spinning burst of Ayame */
void fx_spawn_ayame_spin_burst(GameObject *owner, char kind)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->kind = kind;
        obj->owner = owner;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][0],
                                     &obj->pos);
        obj->rot = owner->rot;
        obj->scale = k_fx_spawn_ayame_spin_burst_scale;
        obj->attach_mtx = 0;
        obj->update = fx_update_ayame_spin_burst;
        obj->hit_a = 2;
        obj->hit_b = 0;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj_set_record_char(obj, 112);
        part = obj->part[0];
        obj_part_set_model(part, SPR(owner->slot), 2);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_ROT_Y | DRAW_SCALE | DRAW_TINT;
        part->pos.y = 0.0f;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 1.0f;
        for (i = 1; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(part, SPR(owner->slot), 1);
            *(char *)part = 1;
            part->flags = DRAW_POS | DRAW_ROT_Y | DRAW_SCALE | DRAW_TINT;
            part->pos.x = (float)(math_rand_next() % 100) - 50.0f;
            part->pos.y = (float)(math_rand_next() % 200) - 100.0f;
            part->pos.z = (float)(math_rand_next() % 100) - 50.0f;
            part->rot.y =
                (int)((float)(math_rand_next() % 360) * ANGLE_TURN / DEGREES_TURN + 0.5f) &
                ANGLE_MASK;
            part->scale.y = math_rand_float() * 2.0f + 0.5f;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
    }
}

/* Grows and fades Ayame's spinning burst and renews its hit */
void fx_update_ayame_spin_burst(GameObject *obj)
{
    int i;

    obj->timer++;
    if (obj->kind != 0) {
        if (obj->timer == 40) {
            obj_set_record_char(obj, 123);
        } else if (obj->timer % 10 == 0) {
            obj_set_record_char(obj, 112);
        }
    } else {
        if (obj->timer % 10 == 0) {
            obj_set_record_char(obj, 112);
        }
    }
    switch (obj->state) {
    case 0:
        obj->part[0]->rot.y += 0x71C;
        obj->part[0]->scale.x += 0.19999999f;
        obj->part[0]->scale.y += 0.19999999f;
        obj->part[0]->scale.z += 0.19999999f;
        if (obj->timer >= 17) {
            obj->state++;
        }
        break;
    case 1:
        obj->part[0]->rot.y += 0x71C;
        obj->part[0]->color.r -= 0.17999999f;
        obj->part[0]->color.g -= 0.17999999f;
        obj->part[0]->color.b -= 0.17999999f;
        if (obj->part[0]->color.r <= 0.0f) {
            obj->part[0]->color.r = 0.0f;
        }
        if (obj->part[0]->color.g <= 0.0f) {
            obj->part[0]->color.g = 0.0f;
        }
        if (obj->part[0]->color.b <= 0.0f) {
            obj->part[0]->color.b = 0.0f;
        }
        if (obj->timer >= 22) {
            obj->part[0]->active = 0;
            obj->state++;
        }
        break;
    }
    switch (obj->sub) {
    case 0:
        for (i = 1; i < 10; i++) {
            obj->part[i]->rot.y += 2731;
            obj->part[i]->scale.x += 0.049999997f;
            obj->part[i]->scale.z += 0.049999997f;
        }
        if (obj->timer >= 21) {
            for (i = 1; i < 10; i++) {
                obj->part[i]->color.r -= 0.099999994f;
                obj->part[i]->color.g -= 0.099999994f;
                obj->part[i]->color.b -= 0.099999994f;
                if (obj->part[i]->color.r <= 0.0f) {
                    obj->part[i]->color.r = 0.0f;
                }
                if (obj->part[i]->color.g <= 0.0f) {
                    obj->part[i]->color.g = 0.0f;
                }
                if (obj->part[i]->color.b <= 0.0f) {
                    obj->part[i]->color.b = 0.0f;
                }
            }
        }
        if (obj->timer >= 30) {
            obj->sub++;
            for (i = 0; i < 10; i++) {
                obj->part[i]->active = 0;
            }
            obj_part_set_model(obj->part[0], SPR(obj->slot), 8);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD;
            obj->part[0]->pos.x = 0.0f;
            obj->part[0]->pos.y = 0.0f;
            obj->part[0]->pos.z = 0.0f;
        }
        break;
    default:
        obj->part[0]->scale.x -= 0.099999994f;
        obj->part[0]->scale.y += 0.5f;
        break;
    }
    if (obj->timer > 40) {
        obj_destroy(obj);
    }
}
