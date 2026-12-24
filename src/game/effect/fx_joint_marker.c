/* @unit 0c048aa0-0c048c18 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* On stage 2 only, attaches a stage model upside down to the owner's joint 4, 50 units along it. */
void fx_spawn_joint_marker(GameObject *owner)
{
    GameObject *obj;

    if (g_stage_id != 2) {
        return;
    }
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->prio = LIGHTS_DEFAULT;
        obj->flags = DRAW_POS_ROT;
        obj->update = fx_tick_joint_marker;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->pos.x = 0.0f;
        obj->pos.y = 50.0f;
        obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = 0;
        obj->rot.z = ANGLE_180;
        obj->attach_mtx = &PLAYER(owner->slot)->mats[PLAYER(owner->slot)->form].m4;
        obj_part_set_model(obj->part[0], &g_res_stage_b, 15);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Waits until the fighter is no longer stunned, then replaces the model with smoke and debris. */
void fx_tick_joint_marker(GameObject *obj)
{
    Vec3 joint_pos;

    switch (obj->state) {
    case 0:
        if (PLAYER(obj->slot)->state_id != PL_STATE_STUN) {
            thunk_math_mat_get_translate(&PLAYER(obj->slot)->mats[PLAYER(obj->slot)->form].m4,
                                         &joint_pos);
            fx_spawn_smoke_and_debris(&joint_pos, obj->slot);
            obj->state++;
        }
        break;
    case 1:
        obj_destroy(obj);
        break;
    }
}
