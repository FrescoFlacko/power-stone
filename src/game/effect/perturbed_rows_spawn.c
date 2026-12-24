/* @unit 0c049288-0c049408 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern float math_rand_float(void);
extern void fx_tick_perturbed_rows(GameObject *o);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
void fx_spawn_perturbed_rows(int k);

/* Spawns this effect for both players */
void fx_spawn_perturbed_rows_both_players(void)
{
    int i;

    for (i = 0; i < 2; i++)
        fx_spawn_perturbed_rows(i);
}

void fx_spawn_perturbed_rows(int k)
{
    GameObject *obj;
    int i;
    Color *unused_color;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->kind = k;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_perturbed_rows;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->attach_mtx = 0;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            math_rand_float();
            obj->timer = 1593;
        }
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        i = 0;
        for (; i < 10; i++) {
            obj_part_set_model(obj->part[i], g_res_kyoutsuu, 33);
            obj->part[i]->active = 0;
            obj->part[i]->flags =
                DRAW_POS | DRAW_ROT_Z | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT | DRAW_ALPHA;
            obj->part[i]->color = k_perturbed_rows_spawn_color[k];
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 2.0f;
            obj->part[i]->rot.z = RAND(16) << 12;
        }
    }
}
