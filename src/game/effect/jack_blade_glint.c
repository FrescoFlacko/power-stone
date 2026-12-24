/* @unit 0c037d88-0c0380d4 -extra=a=400 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern int game_should_end_effects(void);
extern void fx_spawn_jack_blade_spin_flash(GameObject *o, int n);
#define OWNER ((Fighter *)obj->owner)
void fx_tick_jack_blade_glint(GameObject *o);

/* Spawns the glint that follows one of Jack's two blades; index picks the joint. */
void fx_spawn_jack_blade_glint(GameObject *owner, unsigned char index)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_jack_blade_glint;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->count_c = index;
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][k_jack_glint_parts[index]],
            &obj->pos);
        obj_part_set_model(obj->part[0], SPR(owner->slot), 0);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->scale.x = 3.0f;
        obj->part[0]->scale.y = 1.5f;
        obj->part[0]->scale.z = 1.5f;
        obj->part[0]->rot.x = 0;
        obj->part[0]->rot.y = 0;
        obj->part[0]->rot.z = 0;
    }
}

/* Copies the blade joint's position, tilt and size every frame and leaves a spinning flash behind
   every third frame. It hides when the special move is past step 5 or over, and is destroyed 20
   frames later. */
void fx_tick_jack_blade_glint(GameObject *obj)
{
    if (game_should_end_effects())
        obj->state = 4;
    switch (obj->state) {
    case 0:
        obj->timer = 3;
        obj->state++;
    case 1:
        if (obj->owner->step2 > 5 || OWNER->state_id != PL_STATE_SPECIAL) {
            obj->part[0]->active = 0;
            obj->timer = 20;
            obj->state++;
            break;
        }
        thunk_math_mat_get_translate(
            &PLAYER(obj->owner->slot)
                 ->body[PLAYER(obj->owner->slot)->power_form][k_jack_glint_parts[obj->count_c]],
            &obj->pos);
        if (k_jack_glint_parts[obj->count_c] == 8) {
            obj->rot.x = OWNER->hand_l[OWNER->power_form][0].rot.x + ANGLE_90;
            obj->rot.y = obj->owner->rot.y;
            obj->rot.z = 0;
            obj->scale.x = OWNER->hand_l[OWNER->power_form][0].scale.x;
            obj->scale.y = OWNER->hand_l[OWNER->power_form][0].scale.y;
            obj->scale.z = OWNER->hand_l[OWNER->power_form][0].scale.z;
        } else {
            obj->rot.x = OWNER->extra[OWNER->power_form][0].rot.x + ANGLE_90;
            obj->rot.y = obj->owner->rot.y;
            obj->rot.z = 0;
            obj->scale.x = OWNER->extra[OWNER->power_form][0].scale.x;
            obj->scale.y = OWNER->extra[OWNER->power_form][0].scale.y;
            obj->scale.z = OWNER->extra[OWNER->power_form][0].scale.z;
        }
        if (--obj->timer == 0) {
            fx_spawn_jack_blade_spin_flash(obj, 0);
            obj->timer = 3;
        }
        break;
    case 2:
        if (--obj->timer == 0)
            obj->state++;
        break;
    case 3:
    case 4:
        obj_destroy(obj);
        break;
    }
}
