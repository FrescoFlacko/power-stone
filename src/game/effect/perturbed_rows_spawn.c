/* @unit 0c049288-0c049408 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern float math_rand_float(void);
extern void fx_tick_perturbed_rows(GameObject *o);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
void fx_spawn_perturbed_rows(int k);

void fx_spawn_perturbed_rows_both_players(void)
{
    int i;

    for (i = 0; i < 2; i++)
        fx_spawn_perturbed_rows(i);
}

void fx_spawn_perturbed_rows(int k)
{
    GameObject *o;
    int i;
    Color *c;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->kind = k;
        o->flags = 15;
        o->prio = 1;
        o->update = fx_tick_perturbed_rows;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->attach_mtx = 0;
        if (0U) {
            math_rand_float();
            o->timer = 1593;
        }
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        i = 0;
        for (; i < 10; i++) {
            obj_part_set_model(o->part[i], g_res_kyoutsuu, 33);
            o->part[i]->active = 0;
            o->part[i]->flags = 1593;
            o->part[i]->color = k_perturbed_rows_spawn_color[k];
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 2.0f;
            o->part[i]->rot.z = RAND(16) << 12;
        }
    }
}
