/* @unit 0c033670-0c033990 -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
void fx_tick_ryoma_mode21(GameObject *o);

/* Spawns three billboards stacked in depth for Ryoma's mode 21, all at zero size. */
void fx_spawn_ryoma_mode21(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_ryoma_mode21;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0], SPR(obj->slot), 11);
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 0.0f;
        obj->part[0]->pos.z = 100.0f;
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[1], SPR(obj->slot), 12);
        obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z = 0.0f;
        obj->part[1]->pos.z = 105.0f;
        obj->part[2]->active = 1;
        obj->part[2]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[2], SPR(obj->slot), 23);
        obj->part[2]->scale.x = obj->part[2]->scale.y = obj->part[2]->scale.z = 0.0f;
        obj->part[2]->pos.z = 102.0f;
    }
}

/* Pops the flash open at joint 12 in four frames while it rolls, then shrinks the parts at
   different speeds; part 2 is the last to go. */
void fx_tick_ryoma_mode21(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 4;
        thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][12],
                                     &obj->pos);
    case 1:
        obj->part[0]->rot.z += 546;
        obj->part[2]->rot.z = obj->part[0]->rot.z;
        switch (obj->sub) {
        case 0:
            obj->part[0]->scale.z += 0.099999994f;
            obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z =
                obj->part[2]->scale.x = obj->part[2]->scale.y = obj->part[2]->scale.z =
                    obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z;
            if (obj->part[0]->scale.z >= 0.39999998f)
                obj->sub++;
            break;
        case 1:
            obj->part[1]->scale.z -= 0.099999994f;
            if (obj->part[1]->scale.z < 0.0f)
                obj->part[1]->scale.z = 0.0f;
            obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z;
            obj->part[0]->scale.z -= 0.02f;
            if (obj->part[0]->scale.z < 0.0f)
                obj->part[0]->scale.z = 0.0f;
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z;
            obj->part[2]->scale.z -= 0.01f;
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
