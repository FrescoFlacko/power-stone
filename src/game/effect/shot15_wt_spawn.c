/* @unit 0c0b9b0c-0c0b9c54 -extra=a=400 -macsave=1 */
#define OWN_fx_spawn_15
#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char f0, f1, f2, f3, f4, f5, f6, f7, f8;
} StageRecView;
extern void obj_part_set_model(ObjPart *, void *, char);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void fx_spawn_15(GameObject *a, unsigned char k)
{
    GameObject *o;
    int i;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = a->slot;
        o->update = fx_update_15;
        o->owner = a;
        o->flags = 31;
        o->prio = 25;
        o->rot.x = a->rot.x;
        o->rot.y = a->rot.y;
        o->rot.z = a->rot.z;
        o->scale.x = 1.5f;
        o->scale.y = 1.5f;
        o->scale.z = 1.5f;
        thunk_math_mat_get_translate(
            &PLAYER(a->slot)->body[PLAYER(a->slot)->power_form][k_wt_spawn_parts[k]], &o->pos);
        obj_set_record_char(o, 113);
        o->hit_a = 1;
        o->hit_b = 1;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(o->part[i], SPR(a->slot), i * 5);
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
        }
    }
}
