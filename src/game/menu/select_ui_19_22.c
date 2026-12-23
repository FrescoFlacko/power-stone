/* @unit 0c0a8600-0c0a8d6c -macsave=1 -extra=a=400 */

#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    char p0[0x64];
    signed char chara[1]; /* 0x64 */
    char p65[0x78 - 0x65];
} WinRecordView;

typedef struct {
    char p0[4];
    signed char kind;
    char p5[0x72D0 - 5];
} PlSlot;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern GameObject *ui_task_create(void);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model_with_pose(ObjPart *part, void *res, int id);
extern void obj_part_change_model(ObjPart *part, void *res, int id);
extern void obj_part_set_model(ObjPart *, void *, int);

extern WinRecordView g_player_win_records[2];
extern PlSlot g_players[2];
extern char g_res_csel_ssel[];

void menu_ui_task_19(GameObject *o);
void menu_ui_task_20(GameObject *o);
void menu_ui_task_21(GameObject *o);
void menu_ui_task_22(GameObject *o);

void menu_ui_spawn_19(void)
{
    GameObject *o;
    Vec3 scale;
    int i;

    scale = k_menu_ui_spawn_19_scale;
    for (i = 0; i < 2; i++) {
        if ((o = obj_create(5, 1, 1, 0)) != 0) {
            o->active = 1;
            o->scale = scale;
            o->update = menu_ui_task_19;
            o->slot = i;
        }
    }
}

void menu_ui_task_19(GameObject *o)
{
    Vec3 tmp;

    tmp = k_menu_ui_task19_scale;
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], g_res_csel_csel, o->slot + 16);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->rot = o->part[0]->rot;
        o->part[0]->rot.x = 0;
        o->part[0]->rot.y = 0;
        o->part[0]->rot.z = 0;
        o->pos = o->part[0]->pos;
        o->part[0]->pos.x = 0.0f;
        o->part[0]->pos.y = 0.0f;
        o->part[0]->pos.z = 0.0f;
        if (!o->slot) {
            o->part[0]->rot.z = 0x1000;
        } else {
            o->part[0]->rot.z = 0xF000;
        }
        o->kind = g_player_win_records[o->slot].chara[0];
    case 1:
        if (g_boot_screen_step[0] >= 3) {
            o->state++;
        }
        switch (o->sub) {
        case 0:
            if (o->kind != g_player_win_records[o->slot].chara[0]) {
                o->kind = g_player_win_records[o->slot].chara[0];
                o->sub++;
            }
            break;
        case 1:
            if (!o->slot) {
                if (o->part[0]->rot.z < 0x7000) {
                    o->part[0]->rot.z += 0x1000;
                    if (o->part[0]->rot.z >= 0x7000) {
                        o->part[0]->rot.z = 0x7000;
                        o->sub++;
                    }
                }
            } else {
                if (o->part[0]->rot.z > 0x9000) {
                    o->part[0]->rot.z -= 0x1000;
                    if (o->part[0]->rot.z <= 0x9000) {
                        o->part[0]->rot.z = 0x9000;
                        o->sub++;
                    }
                }
            }
            o->part[0]->rot.z &= 0xFFFF;
            break;
        case 2:
            if (!o->slot) {
                if (o->part[0]->rot.z > 0x1000) {
                    o->part[0]->rot.z -= 0x1000;
                    if (o->part[0]->rot.z <= 0x1000) {
                        o->part[0]->rot.z = 0x1000;
                        o->sub = 0;
                    }
                }
            } else {
                if (o->part[0]->rot.z < 0xF000) {
                    o->part[0]->rot.z += 0x1000;
                    if (o->part[0]->rot.z >= 0xF000) {
                        o->part[0]->rot.z = 0xF000;
                        o->sub = 0;
                    }
                }
            }
            o->part[0]->rot.z &= 0xFFFF;
            break;
        default:
            o->sub = 0;
            break;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_20(void)
{
    GameObject *o;
    Vec3 scale;

    scale = k_menu_ui_spawn_20_scale;
    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_20;
    }
}

void menu_ui_task_20(GameObject *o)
{
    Vec3 tmp1;
    Vec3 tmp2;
    int i;

    tmp1 = k_menu_ui_task20_pos;
    tmp2 = k_menu_ui_task20_scale;
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        for (i = 0; i < 10; i++) {
            obj_part_set_model_with_pose(o->part[i], g_res_csel_csel, 0);
            if (i != 8 && i != 9) {
                o->part[i]->active = 1;
            }
            o->part[i]->flags = 15;
            o->part[i]->pos.x = k_menu_ui_task_13_pos[k_csel_char_slots[i]].x;
            o->part[i]->pos.y = k_menu_ui_task_13_pos[k_csel_char_slots[i]].y;
            o->part[i]->pos.z = k_menu_ui_task_13_pos[k_csel_char_slots[i]].z + -1.0f;
        }
    case 1:
        if (g_boot_screen_step[0] >= 3) {
            o->state++;
        }
        break;
    case 2:
        o->pos.y -= 4.0f;
        if (o->pos.y == -100.0f) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_21(signed char id)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->slot = id;
        o->update = menu_ui_task_21;
    }
}

void menu_ui_task_21(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->flags = 31;
        o->kind = g_players[o->slot].kind;
        o->prio = 25;
        o->visible = 1;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        obj_part_set_model_with_pose(o->part[0], g_res_csel_csel, !o->slot ? 26 : 20);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        break;
    case 1:
        o->count_b++;
        if (o->count_b >= 5) {
            o->state++;
        }
        obj_part_change_model(o->part[0], g_res_csel_csel, (!o->slot ? 26 : 20) + (signed char)o->count_b);
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_22(void)
{
    GameObject *o;
    Vec3 scale;

    scale = k_menu_ui_spawn_22_scale;
    if ((o = obj_create(5, 1, 4, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_22;
    }
}

void menu_ui_task_22(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        for (i = 0; i < 4; i++) {
            obj_part_set_model(o->part[i], g_res_csel_ssel, (i < 2 ? 1 : 3) + 37);
            o->part[i]->active = 0;
            o->part[i]->flags = 63;
            o->part[i]->pos = k_menu_ui_task_22_pos[i];
            o->part[i]->scale.x = 2.0f;
            o->part[i]->scale.y = 2.0f;
            o->part[i]->scale.z = 2.0f;
        }
        o->timer = 16;
        o->count_a = 0;
    case 1:
        if (o->timer-- == 0) {
            o->timer = 8;
            o->count_a ^= 1;
            if (o->count_a) {
                o->part[0]->active = 0;
                o->part[1]->active = 1;
                o->part[2]->active = 0;
                o->part[3]->active = 1;
            } else {
                o->part[0]->active = 1;
                o->part[1]->active = 0;
                o->part[2]->active = 1;
                o->part[3]->active = 0;
            }
        }
        if (g_boot_screen_step[0] >= 3) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
