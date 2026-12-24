/* @unit 0c044e38-0c04512c -macsave=1 -extra=a=400 */
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern int g_res_kyoutsuu;
#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
extern float math_rand_float(void);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int obj_part_change_model(ObjPart *p, void *res, char id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
void fx_tick_joint_glitter(GameObject *o);

/* Spawns eight glitter sprites at random offsets around eight of the player's joints. */
void fx_spawn_joint_glitter(char slot)
{
    Vec3 joint_pos;
    GameObject *obj;
    ObjPart *part;
    signed char i;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 8, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->visible = 1;
    obj->slot = slot;
    obj->flags = DRAW_POS_ROT;
    obj->prio = LIGHT_STEADY;
    obj->update = fx_tick_joint_glitter;
    obj->attach_mtx = 0;
    obj->rot.x = obj->rot.y = obj->rot.z = 0;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    for (i = 0; i < 8; i++) {
        obj_part_set_model(obj->part[i], &g_res_kyoutsuu, 92);
        thunk_math_mat_get_translate(
            &PLAYER(slot)->body[PLAYER(slot)->power_form][k_joint_glitter_parts[i]], &joint_pos);
        joint_pos.x += (float)RAND(30U) - 15.0f;
        joint_pos.y += (float)RAND(30U) - 15.0f;
        joint_pos.z += (float)RAND(30U) - 15.0f;
        part = obj->part[i];
        part->pos = joint_pos;
        part->active = 1;
        part->flags = DRAW_POS | DRAW_BILLBOARD;
    }
}

/* Raises the glitter five units a frame while it plays its four models at four frames each, then
   destroys it. */
void fx_tick_joint_glitter(GameObject *obj)
{
    signed char i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 4;
        obj->count_a = 0;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 4;
            obj->count_a++;
            if (obj->count_a > 3) {
                obj->state++;
            } else {
                for (i = 0; i < 8; i++) {
                    obj_part_change_model(obj->part[i], &g_res_kyoutsuu, obj->count_a + 92);
                }
            }
        }
        for (i = 0; i < 8; i++) {
            obj->part[i]->pos.y += 5.0f;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
