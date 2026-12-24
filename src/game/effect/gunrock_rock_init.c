/* @unit 0c0bd640-0c0bd930 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char p[24];
} Res;
typedef struct {
    float x, z;
} Vec2View;
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern Res g_spr_bank_player_fx[2];

/* Spawns a thrown rock of Gunrock's power attack */
void fx_spawn_gunrock_rock(Fighter *owner, char arg)
{
    GameObject *obj;
    Vec3 joint_pos;
    unsigned char variant;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_gunrock_rock;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->hit_a = 1;
        obj->hit_b = 1;
        obj_set_record_char(obj, 116);
        obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 0);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->owner = (GameObject *)owner;
        if (arg == 127) {
            if (g_fighter_distance <= 500.0f) {
                thunk_math_mat_get_translate(
                    PLAYER(1 - obj->slot)->body[PLAYER(1 - obj->slot)->power_form], &obj->pos);
            } else {
                thunk_math_mat_get_translate(PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form],
                                             &obj->pos);
            }
        } else {
            thunk_math_mat_get_translate(PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form],
                                         &obj->pos);
            variant = arg;
            variant &= 3;
            obj->pos.x += k_fx_spawn_gunrock_rock_pos[variant * 2];
            obj->pos.z += k_fx_spawn_gunrock_rock_pos[variant * 2 + 1];
            obj->pos.x = obj->pos.x +
                         (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 10) * 20.0f +
                         -100.0f;
            obj->pos.z = obj->pos.z +
                         (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 10) * 20.0f +
                         -100.0f;
        }
        thunk_math_mat_get_translate(PLAYER(1 - obj->slot)->body[PLAYER(1 - obj->slot)->power_form],
                                     &joint_pos);
        obj->pos.y = joint_pos.y += 800.0f;
        obj->vel.y = 0.0f;
        obj->acc.y = -1.0f;
        obj->acc.x = obj->acc.z = 0.0f;
        obj->timer = 180;
        obj->state = 0;
    }
}
