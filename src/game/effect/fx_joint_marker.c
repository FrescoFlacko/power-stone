/* @unit 0c048aa0-0c048c18 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    char p0[0x2C0];
    Joint m4;
    char p370[0xDC0 - 0x2C0 - 0xB0];
} FormMats;
typedef struct {
    char p000[0x300];
    FormMats mats[8];
    char p7100[0x71BA - 0x300 - 8 * 0xDC0];
    signed char state_id;
    char p71bb[0x71F1 - 0x71BB];
    signed char form;
} Pl;
extern char g_players[];
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_smoke_and_debris(Vec3 *, char);
void fx_tick_joint_marker(GameObject *o);

void fx_spawn_joint_marker(GameObject *owner)
{
    GameObject *o;

    if (g_stage_id != 2) {
        return;
    }
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->prio = 25;
        o->flags = 15;
        o->update = fx_tick_joint_marker;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->pos.x = 0.0f;
        o->pos.y = 50.0f;
        o->pos.z = 0.0f;
        o->rot.x = o->rot.y = 0;
        o->rot.z = 0x8000;
        o->attach_mtx = &PLAYER(owner->slot)->mats[PLAYER(owner->slot)->form].m4;
        obj_part_set_model(o->part[0], &g_res_stage_b, 15);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void fx_tick_joint_marker(GameObject *o)
{
    Vec3 v;

    switch (o->state) {
    case 0:
        if (PLAYER(o->slot)->state_id != 13) {
            thunk_math_mat_get_translate(&PLAYER(o->slot)->mats[PLAYER(o->slot)->form].m4, &v);
            fx_spawn_smoke_and_debris(&v, o->slot);
            o->state++;
        }
        break;
    case 1:
        obj_destroy(o);
        break;
    }
}
