/* @unit 0c044e38-0c04512c -macsave=1 -extra=a=400 */
#define OWN_g_res_kyoutsuu
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern int g_res_kyoutsuu;
#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
extern float math_rand_float(void);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int obj_part_change_model(ObjPart *p, void *res, char id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
void fx_tick_joint_glitter(GameObject *o);

void fx_spawn_joint_glitter(char id)
{
    Vec3 v;
    GameObject *o;
    ObjPart *p;
    signed char i;

    if ((o = obj_create(6, 1, 8, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->visible = 1;
    o->slot = id;
    o->flags = 15;
    o->prio = 32;
    o->update = fx_tick_joint_glitter;
    o->attach_mtx = 0;
    o->rot.x = o->rot.y = o->rot.z = 0;
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    for (i = 0; i < 8; i++) {
        obj_part_set_model(o->part[i], &g_res_kyoutsuu, 92);
        thunk_math_mat_get_translate(&PLAYER(id)->body[PLAYER(id)->power_form][k_joint_glitter_parts[i]],
                                     &v);
        v.x += (float)RAND(30U) - 15.0f;
        v.y += (float)RAND(30U) - 15.0f;
        v.z += (float)RAND(30U) - 15.0f;
        p = o->part[i];
        p->pos = v;
        p->active = 1;
        p->flags = 33;
    }
}

void fx_tick_joint_glitter(GameObject *o)
{
    signed char i;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 4;
        o->count_a = 0;
    case 1:
        if (--o->timer == 0) {
            o->timer = 4;
            o->count_a++;
            if (o->count_a > 3) {
                o->state++;
            } else {
                for (i = 0; i < 8; i++) {
                    obj_part_change_model(o->part[i], &g_res_kyoutsuu, o->count_a + 92);
                }
            }
        }
        for (i = 0; i < 8; i++) {
            o->part[i]->pos.y += 5.0f;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
