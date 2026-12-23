/* @unit 0c0a99d0-0c0a9d9c -extra=a=400 */

#include "game/globals.h"


extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void menu_ui_task_25(GameObject *o);

void menu_ui_task_24_bind_models(GameObject *o, signed char idx)
{
    if (idx == 0) {
        obj_part_set_model(o->part[idx], &g_res_csel_ksel, 36);
        o->part[idx]->vel.x = -600.0f;
        o->part[idx]->vel.y = 50.0f;
    } else {
        obj_part_set_model(o->part[idx], &g_res_csel_ksel, 37);
        o->part[idx]->vel.x = 600.0f;
        o->part[idx]->vel.y = 50.0f;
    }
    o->part[idx]->active = 1;
    o->part[idx]->flags = 0x11F;
    o->part[idx]->scale.x = -(o->pos.z * 0.7f) / 640.0f;
    o->part[idx]->scale.y = -(o->pos.z * 0.7f) / 480.0f;
    o->part[idx]->scale.z = 1.0f;
}

void menu_ui_task_24(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 0x1F;
        o->prio = 25;
        o->kind = k_csel_announce_names[g_stage_id];
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -50.0f;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        o->vel.x = 0.0f;
        o->vel.y = 0.0f;
        menu_ui_task_24_bind_models(o, 0);
        menu_ui_task_24_bind_models(o, 1);
        for (i = 0; i < 2; i++) {
            o->part[i]->pos.x = -(o->pos.z * o->part[i]->vel.x * 1.0f) / 640.0f;
            o->part[i]->pos.y = -(o->pos.z * o->part[i]->vel.y * 1.0f) / 480.0f;
        }
        o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
        o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 480.0f;
    case 1:
        switch (o->sub) {
        case 0:
            o->sub++;
        case 1:
            o->part[0]->vel.x += 50.0f;
            o->part[1]->vel.x -= 50.0f;
            if (o->part[0]->vel.x >= 0.0f) {
                o->sub++;
                o->part[0]->vel.x = 0.0f;
                o->part[1]->vel.x = 0.0f;
            }
            break;
        case 2:
            o->part[0]->vel.y += 20.0f;
            o->part[1]->vel.y += 20.0f;
            if (o->part[0]->vel.y >= 150.0f) {
                o->part[0]->vel.y = 150.0f;
                o->part[1]->vel.y = 150.0f;
                o->sub++;
            }
            break;
        default:
            if (g_game_work.step[1] == 3) {
                o->state++;
                o->sub = 0;
            }
            break;
        }
        for (i = 0; i < 2; i++) {
            o->part[i]->pos.x = -(o->pos.z * o->part[i]->vel.x * 1.0f) / 640.0f;
            o->part[i]->pos.y = -(o->pos.z * o->part[i]->vel.y * 1.0f) / 480.0f;
        }
        o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
        o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 480.0f;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_25(signed char id, signed char a, signed char b)
{
    Vec3 s;
    GameObject *o;

    s = k_menu_ui_spawn_25_scale;
    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        o->active = 1;
        o->scale = s;
        o->update = menu_ui_task_25;
        o->slot = id;
        o->count_b = a;
        o->count_c = b;
    }
}
