/* @unit 0c034eb0-0c0350e0 -macsave=1 -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_g_players
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern int game_should_end_effects(void);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_sin_angle16(int);

/* Follows Ryoma while he is in one of a few attack or pose states or throwing. The two parts spin
   and part 0 grows to full size with a small flicker, then the effect fades out over ten frames. */
void fx_tick_ryoma_owner_flash(GameObject *obj)
{
    int unused_state;

    if (PLAYER(obj->slot)->ctrl == PL_CTRL_SELF || PLAYER(obj->slot)->ctrl == PL_CTRL_THROWING) {
        if (PLAYER(obj->slot)->ctrl == PL_CTRL_THROWING) {
            goto run;
        } else if (PLAYER(obj->slot)->state_id == PL_STATE_ATTACK ||
                   PLAYER(obj->slot)->state_id == PL_STATE_SPECIAL ||
                   PLAYER(obj->slot)->state_id == 12 ||
                   PLAYER(obj->slot)->state_id == PL_STATE_ENTRANCE ||
                   PLAYER(obj->slot)->state_id == PL_STATE_RESULT_POSE) {
            goto run;
        }
    }
    obj->visible = 0;
    obj_destroy(obj);
    return;
run:
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        thunk_math_mat_get_translate(PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form],
                                     &obj->pos);
        obj->rot = obj->owner->rot;
        obj->rot.y += ANGLE_90;
        obj->part[1]->rot.y += 0x1555;
        obj->part[0]->rot.z += 0xE38;
        switch (obj->sub) {
        case 0:
            obj->sub++;
            break;
        case 1:
            obj->visible = 1;
            obj->sub++;
        case 2:
            obj->timer--;
            obj->part[0]->scale.z = (float)(obj->count_a - obj->timer) / (float)obj->count_a * 0.5f;
            obj->part[0]->scale.z += 0.5f + math_sin_angle16(obj->timer << 14) * 0.099999994f;
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z;
            if (!obj->timer) {
                obj->sub++;
                obj->timer = 10;
            }
            break;
        case 3:
            obj->alpha -= 0.099999994f;
            obj->timer--;
            if (!obj->timer) {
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
