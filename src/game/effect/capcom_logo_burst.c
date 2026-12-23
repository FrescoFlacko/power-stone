/* @unit 0c0457d0-0c045968 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    float f0;
    unsigned char f4;
    unsigned char f5;
    char pad06[20 - 6];
} Work;

extern int g_res_capcom_logo;

void fx_spawn_capcom_logo_burst(void)
{
    GameObject *o;
    int i;
    Work *w;

    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = fx_tick_capcom_logo_burst;
        o->attach_mtx = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = 0;
        o->pos = k_capcom_logo_burst_pos_zero;
        for (i = 0; i < 6; i++) {
            obj_part_set_model(o->part[i], &g_res_capcom_logo, i);
            o->part[i]->active = 0;
            o->part[i]->flags = 15;
            o->part[i]->pos = k_capcom_logo_burst_pos_b[i];
            o->part[i]->rot = k_capcom_logo_burst_rot[i];
        }
        for (i = 6; i < 8; i++) {
            obj_part_set_model(o->part[i], &g_res_capcom_logo, 3);
            o->part[i]->active = 0;
            o->part[i]->flags = 15;
            o->part[i]->pos = k_capcom_logo_burst_pos_b[i];
            o->part[i]->rot = k_capcom_logo_burst_rot[i];
        }
        w = &(*(Work *)&o->rec);
        memset(w, 0, sizeof(Work));
        w->f5 = 1;
        w->f0 = 0.0f;
    }
}
