/* @unit 0c034884-0c034bfc -macsave=1 -extra=a=400 */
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
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
void fx_tick_ryoma_atk2_flash(GameObject *o);

/* Spawns three billboards stacked in depth for Ryoma's attack, all at zero size. */
void fx_spawn_ryoma_atk2_flash(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_ryoma_atk2_flash;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 11);
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 0.0f;
        obj->part[0]->pos.z = 100.0f;
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[1],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 12);
        obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z = 0.0f;
        obj->part[1]->pos.z = 105.0f;
        obj->part[2]->active = 1;
        obj->part[2]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[2],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 23);
        obj->part[2]->scale.x = obj->part[2]->scale.y = obj->part[2]->scale.z = 0.0f;
        obj->part[2]->pos.z = 102.0f;
    }
}

/* Pops the flash open at the fighter's root joint in two frames while it rolls, then shrinks the
   parts at different speeds; part 2 is the last to go. */
void fx_tick_ryoma_atk2_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 4;
        thunk_math_mat_get_translate(PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form],
                                     &obj->pos);
    case 1:
        switch (obj->sub) {
        case 0:
            obj->part[0]->rot.z += 0x222;
            obj->part[2]->rot.z = obj->part[0]->rot.z;
            obj->part[0]->scale.z += 1.0f;
            obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z =
                obj->part[2]->scale.x = obj->part[2]->scale.y = obj->part[2]->scale.z =
                    obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z;
            if (obj->part[0]->scale.z >= 2.0f) {
                obj->sub++;
            }
            break;
        case 1:
            obj->part[0]->rot.z += 0x222;
            obj->part[2]->rot.z = obj->part[0]->rot.z;
            obj->part[1]->scale.z -= 0.5f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[1]->scale.z = 0.0f;
            }
            obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z;
            obj->part[2]->scale.z -= 0.049999997f;
            if (obj->part[2]->scale.z < 0.0f) {
                obj->part[2]->scale.z = 0.0f;
            }
            obj->part[2]->scale.x = obj->part[2]->scale.y = obj->part[2]->scale.z;
            obj->part[0]->scale.z -= 0.099999994f;
            if (obj->part[0]->scale.z < 0.0f) {
                obj->part[0]->scale.z = 0.0f;
                obj->sub++;
            }
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z;
            break;
        case 2:
            obj->part[0]->rot.z += 0x888;
            obj->part[2]->scale.z -= 0.099999994f;
            if (obj->part[2]->scale.z < 0.0f) {
                obj->part[2]->scale.z = 0.0f;
                obj->state++;
            }
            obj->part[2]->scale.x = obj->part[2]->scale.y = obj->part[2]->scale.z;
            break;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
