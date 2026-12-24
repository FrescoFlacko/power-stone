/* @unit 0c035444-0c0355cc -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);

void fx_tick_ryoma_joint_flash(GameObject *o);

/* Spawns a tinted flash model that faces the way the owner does. */
void fx_spawn_ryoma_joint_flash(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_ryoma_joint_flash;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->tint.x = obj->tint.y = obj->tint.z = 1.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
            22);
    }
}

/* Places the flash at joint 1, widens it for ten frames and darkens it over the last five. */
void fx_tick_ryoma_joint_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 10;
        thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][1],
                                     &obj->pos);
    case 1:
        obj->scale.x += 0.049999997f;
        obj->scale.z += 0.049999997f;
        obj->timer--;
        if (obj->timer == 0) {
            obj->state++;
        }
        if (obj->timer < 6) {
            obj->tint.x = obj->tint.y = obj->tint.z -= 0.14999999f;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
