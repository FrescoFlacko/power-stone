/* @unit 0c0457d0-0c045968 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float scroll;
    unsigned char slot;
    unsigned char timer;
    char pad06[20 - 6];
} Work;

extern int g_res_capcom_logo;

/* Spawns the eight pieces of the Capcom logo animation, all hidden, at their table positions. The
   last two pieces reuse model 3. */
void fx_spawn_capcom_logo_burst(void)
{
    GameObject *obj;
    int i;
    Work *work;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_capcom_logo_burst;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = 0;
        obj->pos = k_capcom_logo_burst_pos_zero;
        for (i = 0; i < 6; i++) {
            obj_part_set_model(obj->part[i], &g_res_capcom_logo, i);
            obj->part[i]->active = 0;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->pos = k_capcom_logo_burst_pos_b[i];
            obj->part[i]->rot = k_capcom_logo_burst_rot[i];
        }
        for (i = 6; i < 8; i++) {
            obj_part_set_model(obj->part[i], &g_res_capcom_logo, 3);
            obj->part[i]->active = 0;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->pos = k_capcom_logo_burst_pos_b[i];
            obj->part[i]->rot = k_capcom_logo_burst_rot[i];
        }
        work = &(*(Work *)&obj->rec);
        memset(work, 0, sizeof(Work));
        work->timer = 1;
        work->scroll = 0.0f;
    }
}
