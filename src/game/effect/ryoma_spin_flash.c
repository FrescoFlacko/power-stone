/* @unit 0c0350e0-0c035444 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern char g_spr_bank_player_fx[];
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern float math_sin_angle16(int);
void fx_tick_ryoma_spin_flash(GameObject *o);

/* Spawns three transparent models around Ryoma for his spinning attack, tilted back ten degrees. */
void fx_spawn_ryoma_spin_flash(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_ryoma_spin_flash;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->rot.y = owner->rot.y;
        obj->rot.x = -1820;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[0],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 19);
        obj->part[0]->color.a = 1.0f;
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[1],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 20);
        obj->part[1]->color.a = 1.0f;
        obj->part[2]->active = 1;
        obj->part[2]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[2],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 21);
        obj->part[2]->color.a = 1.0f;
    }
}

/* Spins the models under Ryoma while the attack lasts. Past step 1 they widen and fade out over
   ten frames. The effect ends at once when attack_kind is no longer 4. */
void fx_tick_ryoma_spin_flash(GameObject *obj)
{
    if (PLAYER(obj->slot)->attack_kind != POWER_ATTACK_AIR_Y) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 0;
    case 1:
        obj->pos = PLAYER(obj->slot)->pos;
        obj->pos.y -= 30.0f;
        obj->part[2]->scale.y += 0.099999994f;
        obj->part[0]->rot.y += 0x18E3;
        obj->part[1]->rot.y += 0x18E3;
        obj->part[2]->rot.y -= 0x38E;
        obj->timer++;
        switch (obj->sub) {
        case 0:
            obj->part[0]->scale.y += math_sin_angle16(obj->timer << 14) * 0.099999994f;
            obj->part[0]->scale.y = obj->part[1]->scale.y;
            if (PLAYER(obj->slot)->step2 > 1) {
                obj->sub++;
                obj->count_a = 10;
            }
            if (PLAYER(obj->slot)->state_id != PL_STATE_SPECIAL) {
                obj->state++;
            }
            break;
        case 1:
            obj->part[0]->color.a -= 0.19999999f;
            if (obj->part[0]->color.a < 0.0f) {
                obj->part[0]->color.a = 0.0f;
            }
            obj->part[1]->color.a = obj->part[0]->color.a;
            obj->part[2]->color.a -= 0.099999994f;
            if (obj->part[2]->color.a < 0.0f) {
                obj->part[2]->color.a = 0.0f;
            }
            obj->part[2]->color.a = obj->part[2]->color.a;
            obj->part[2]->scale.z -= 0.099999994f;
            if (obj->part[2]->scale.z < 0.0f) {
                obj->part[2]->scale.z = 0.0f;
            }
            obj->part[2]->scale.x = obj->part[2]->scale.z;
            obj->part[0]->scale.x += 0.099999994f;
            obj->part[1]->scale.z = obj->part[1]->scale.x = obj->part[0]->scale.z =
                obj->part[0]->scale.x;
            obj->count_a--;
            if (obj->count_a == 0) {
                obj->state++;
            }
            break;
        }
        if (game_should_end_effects()) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
