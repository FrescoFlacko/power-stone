/* @unit 0c032fd4-0c033114 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern ResModel g_spr_bank_player_fx[2];
extern Fighter g_players[2];


/* Attaches the three-part ring to the fighter for Falcon's spinning attack, for up to 600 frames.
   Only kind 0 exists. */
void fx_spawn_falcon_atk68_ring(Fighter *fighter, char kind)
{
    GameObject *obj;
    int i;

    switch (kind) {
    case 0:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
            obj->active = 1;
            obj->slot = fighter->slot;
            obj->visible = 1;
            obj->flags = DRAW_POS_ROT;
            obj->prio = LIGHTS_DEFAULT;
            obj->update = fx_tick_falcon_atk68_ring;
            obj->pos = k_falcon_atk68_ring_pos;
            obj->scale = k_falcon_atk68_ring_scale;
            obj->rot.x = ANGLE_90;
            obj->rot.y = 0;
            obj->rot.z = 0;
            for (i = 0; i < 3; i++) {
                obj->part[i]->active = 1;
                obj->part[i]->flags = DRAW_POS_ROT_SCALE;
                obj_part_set_model(obj->part[i], &g_spr_bank_player_fx[fighter->slot], i + 11);
                obj->part[i]->pos = k_falcon_atk68_ring_pos;
                obj->part[i]->scale = k_falcon_atk68_ring_scale;
            }
            obj->attach_mtx = &(*(Joint *)g_players[obj->slot].mtx);
            obj->state = kind;
            obj->owner = (GameObject *)fighter;
            obj->timer = 600;
            obj->count_a = 0;
        }
        break;
    }
}
