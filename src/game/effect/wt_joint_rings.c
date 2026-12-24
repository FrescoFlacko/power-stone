/* @unit 0c037ab8-0c037d88 -macsave=1 -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern int game_should_end_effects(GameObject *o);

/* Spawns three billboard rings for Wang-Tang, out of sight and at zero size. */
void obj_spawn_wt_joint_rings(GameObject *owner)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = obj_tick_wt_joint_rings;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -500.0f;
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->rot.z = 0;
        for (i = 0; i < 3; i++) {
            obj_part_set_model(obj->part[i],
                               ((char *)g_spr_bank_player_fx) +
                                   (signed char)(owner->slot * SPR_BANK_SIZE),
                               i + 23);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
            obj->part[i]->scale.x = 0.0f;
            obj->part[i]->scale.y = 0.0f;
            obj->part[i]->scale.z = 0.0f;
            obj->part[i]->rot.z = 0;
        }
    }
}

/* Follows Wang-Tang's joint 18, hidden for 100 frames, then shows rings 1 and 2 growing and
   turning for 36 frames. */
void obj_tick_wt_joint_rings(GameObject *obj)
{
    Vec3 joint_pos;
    int i;

    if (game_should_end_effects(obj)) {
        obj->state = 4;
    }
    switch (obj->state) {
    case 0:
        obj->part[0]->scale.x = 1.0f;
        obj->part[0]->scale.y = 1.0f;
        obj->part[0]->scale.z = 1.0f;
        obj->part[0]->active = 0;
        obj->part[1]->active = 0;
        obj->part[2]->active = 0;
        obj->timer = 100;
        obj->state++;
    case 1:
        thunk_math_mat_get_translate(
            &PLAYER(obj->owner->slot)->body[PLAYER(obj->owner->slot)->power_form][18], &joint_pos);
        obj->pos.x = joint_pos.x;
        obj->pos.y = joint_pos.y;
        obj->pos.z = joint_pos.z;
        if (--obj->timer == 0) {
            obj->part[0]->active = 0;
            obj->part[1]->active = 1;
            obj->part[2]->active = 1;
            obj->timer = 36;
            obj->state++;
        }
        break;
    case 2:
        thunk_math_mat_get_translate(
            &PLAYER(obj->owner->slot)->body[PLAYER(obj->owner->slot)->power_form][18], &joint_pos);
        obj->pos.x = joint_pos.x;
        obj->pos.y = joint_pos.y;
        obj->pos.z = joint_pos.z;
        for (i = 0; i < 3; i++) {
            obj->part[i]->scale.x += 0.049999997f;
            obj->part[i]->scale.y += 0.049999997f;
            obj->part[i]->scale.z += 0.049999997f;
            obj->part[i]->rot.z += -182;
        }
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 3:
    case 4:
        obj_destroy(obj);
        break;
    }
}
