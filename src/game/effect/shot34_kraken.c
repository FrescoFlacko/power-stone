/* @unit 0c0c6658-0c0c67c4 -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float m[16];
} Mat;

typedef struct {
    char p0[0x300];
    Mat mats[8][55];
    char p7100[0x71F1 - 0x300 - 8 * 55 * 64];
    signed char power_form;
    char p71f2[0x72D0 - 0x71F2];
} Player;

extern void obj_part_set_model(ObjPart *, void *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_update_34(GameObject *);

extern ResModel g_spr_bank_player_fx[2];
extern Fighter g_players[2];

/* Spawns Kraken's shot 34 ten units ahead of joint 11: one solid model and three billboards. */
void fx_spawn_34(GameObject *owner, signed char kind)
{
    GameObject *obj;
    Player *fighter;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_34;
        obj->kind = kind;
        obj->rot = owner->rot;
        obj->owner = owner;
        thunk_math_mat_get_translate((Joint *)(&(fighter = (Player *)&g_players[owner->slot])
                                                    ->mats[fighter->power_form][11]),
                                     &obj->pos);
        obj->pos.x += math_sin_angle16(obj->rot.y) * 10.0f;
        obj->pos.z += math_cos_angle16(obj->rot.y) * 10.0f;

        part = obj->part[0];
        part->active = 1;
        part->flags = DRAW_POS_ROT;
        obj_part_set_model(part, &g_spr_bank_player_fx[owner->slot], 4);

        for (i = 0; i < 3; i++) {
            part = obj->part[i + 1];
            part->active = 1;
            part->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
            obj_part_set_model(part, &g_spr_bank_player_fx[owner->slot], 5);
        }
    }
}
