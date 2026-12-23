/* @unit 0c0c6658-0c0c67c4 -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    float m[16];
} Mat;

typedef struct {
    char p0[0x300];
    Mat mats[8][55];
    char p7100[0x71F1 - 0x300 - 8 * 55 * 64];
    signed char f71f1;
    char p71f2[0x72D0 - 0x71F2];
} Player;

extern void obj_part_set_model(ObjPart *, void *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_update_34(GameObject *);

extern ResModel g_spr_bank_player_fx[2];
extern Fighter g_players[2];

void fx_spawn_34(GameObject *owner, signed char kind)
{
    GameObject *o;
    Player *pl;
    ObjPart *p;
    int i;

    if ((o = obj_create(1, 1, 4, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 543;
        o->prio = 25;
        o->update = fx_update_34;
        o->kind = kind;
        o->rot = owner->rot;
        o->owner = owner;
        thunk_math_mat_get_translate(
            (Joint *)(&(pl = (Player *)&g_players[owner->slot])->mats[pl->f71f1][11]), &o->pos);
        o->pos.x += math_sin_angle16(o->rot.y) * 10.0f;
        o->pos.z += math_cos_angle16(o->rot.y) * 10.0f;

        p = o->part[0];
        p->active = 1;
        p->flags = 15;
        obj_part_set_model(p, &g_spr_bank_player_fx[owner->slot], 4);

        for (i = 0; i < 3; i++) {
            p = o->part[i + 1];
            p->active = 1;
            p->flags = 63;
            obj_part_set_model(p, &g_spr_bank_player_fx[owner->slot], 5);
        }
    }
}
