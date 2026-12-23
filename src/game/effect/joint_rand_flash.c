/* @unit 0c0485f8-0c0488b8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
typedef struct {
    signed char f0, f1, f2, f3;
} Anim;
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
void fx_tick_joint_rand_flash(GameObject *o);

void fx_spawn_joint_rand_flash(GameObject *owner)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 33;
        o->prio = 1;
        o->update = fx_tick_joint_rand_flash;
        o->attach_mtx = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = owner;
        for (i = 0; i < 1; i++) {
            obj_part_set_model(o->part[i], g_res_kyoutsuu, 66);
            o->part[i]->active = 1;
            o->part[i]->flags = 25;
            o->part[i]->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 16) << 12;
        }
    }
}

void fx_tick_joint_rand_flash(register GameObject *o)
{
    Fighter *q = (Fighter *)o->owner;
    ObjPart *p;
    Anim *a;
    int i;
    int n;
    int old;

    if (q->f7228 == 0 || q->f7226 != 96) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->state++;
        for (i = 0; i < 1; i++) {
            p = o->part[i];
            a = (Anim *)&p->vel;
            p->pos.z = 50.0f;
            a->f1 = 0;
            a->f0 = 2;
            a->f2 = k_joint_flash_parts[0];
            a->f3 = 8;
            p->scale.x = p->scale.y = p->scale.z = 2.0f;
        }
    case 1:
        n = 0;
        for (i = 0; i < 1; i++) {
            if (o->part[i]->active) {
                n++;
                p = o->part[i];
                a = (Anim *)&p->vel;
                thunk_math_mat_get_translate(
                    &PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][a->f2], &o->pos);
                if (--a->f0 == 0) {
                    a->f0 = 2;
                    if (++a->f1 < 4) {
                        obj_part_change_model(p, g_res_kyoutsuu, a->f1 + 66);
                    } else if (--a->f3 != 0) {
                        a->f1 = 0;
                        obj_part_change_model(p, g_res_kyoutsuu, a->f1 + 66);
                        old = p->rot.z;
                        p->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 16) << 12;
                        if (p->rot.z == old) {
                            p->rot.z = (p->rot.z + 0x4000) & 0xF000;
                        }
                    } else {
                        p->active = 0;
                    }
                }
            }
        }
        if (n == 0) {
            o->state++;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
