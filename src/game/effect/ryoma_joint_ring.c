/* @unit 0c034eb0-0c0350e0 -macsave=1 -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_g_players
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern int game_should_end_effects(void);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_sin_angle16(int);

void fx_tick_ryoma_owner_flash(GameObject *o)
{
    int st;

    if (PLAYER(o->slot)->ctrl == 0 || PLAYER(o->slot)->ctrl == 2) {
        if (PLAYER(o->slot)->ctrl == 2) {
            goto run;
        } else if (PLAYER(o->slot)->state_id == 10 || PLAYER(o->slot)->state_id == 11 ||
                   PLAYER(o->slot)->state_id == 12 || PLAYER(o->slot)->state_id == 22 ||
                   PLAYER(o->slot)->state_id == 21) {
            goto run;
        }
    }
    o->visible = 0;
    obj_destroy(o);
    return;
run:
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        thunk_math_mat_get_translate(PLAYER(o->slot)->body[PLAYER(o->slot)->power_form], &o->pos);
        o->rot = o->owner->rot;
        o->rot.y += 0x4000;
        o->part[1]->rot.y += 0x1555;
        o->part[0]->rot.z += 0xE38;
        switch (o->sub) {
        case 0:
            o->sub++;
            break;
        case 1:
            o->visible = 1;
            o->sub++;
        case 2:
            o->timer--;
            o->part[0]->scale.z = (float)(o->count_a - o->timer) / (float)o->count_a * 0.5f;
            o->part[0]->scale.z += 0.5f + math_sin_angle16(o->timer << 14) * 0.099999994f;
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z;
            if (!o->timer) {
                o->sub++;
                o->timer = 10;
            }
            break;
        case 3:
            o->alpha -= 0.099999994f;
            o->timer--;
            if (!o->timer) {
                o->state++;
            }
            break;
        }
        if (game_should_end_effects()) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
