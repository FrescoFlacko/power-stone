/* @unit 0c0a8600-0c0a8d6c -macsave=1 -extra=a=400 */
/* Player select UI tasks 19-22 */

#define OWN_g_player_win_records
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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
    GameObject *obj;
    Vec3 scale;
    int i;

    scale = k_menu_ui_spawn_19_scale;
    for (i = 0; i < 2; i++) {
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
            obj->active = 1;
            obj->scale = scale;
            obj->update = menu_ui_task_19;
            obj->slot = i;
        }
    }
}

/* Turns a player's dial when they change character: it swings to the far end and back. The two
   players' dials turn in opposite directions. */
void menu_ui_task_19(GameObject *obj)
{
    Vec3 scale;

    scale = k_menu_ui_task19_scale;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], g_res_csel_csel, obj->slot + 16);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->rot = obj->part[0]->rot;
        obj->part[0]->rot.x = 0;
        obj->part[0]->rot.y = 0;
        obj->part[0]->rot.z = 0;
        obj->pos = obj->part[0]->pos;
        obj->part[0]->pos.x = 0.0f;
        obj->part[0]->pos.y = 0.0f;
        obj->part[0]->pos.z = 0.0f;
        if (!obj->slot) {
            obj->part[0]->rot.z = 0x1000;
        } else {
            obj->part[0]->rot.z = 0xF000;
        }
        obj->kind = g_player_win_records[obj->slot].chara[0];
    case 1:
        if (g_boot_screen_step[0] >= PLAY_STAGE_SELECT) {
            obj->state++;
        }
        switch (obj->sub) {
        case 0:
            if (obj->kind != g_player_win_records[obj->slot].chara[0]) {
                obj->kind = g_player_win_records[obj->slot].chara[0];
                obj->sub++;
            }
            break;
        case 1:
            if (!obj->slot) {
                if (obj->part[0]->rot.z < 0x7000) {
                    obj->part[0]->rot.z += 0x1000;
                    if (obj->part[0]->rot.z >= 0x7000) {
                        obj->part[0]->rot.z = 0x7000;
                        obj->sub++;
                    }
                }
            } else {
                if (obj->part[0]->rot.z > 0x9000) {
                    obj->part[0]->rot.z -= 0x1000;
                    if (obj->part[0]->rot.z <= 0x9000) {
                        obj->part[0]->rot.z = 0x9000;
                        obj->sub++;
                    }
                }
            }
            obj->part[0]->rot.z &= ANGLE_MASK;
            break;
        case 2:
            if (!obj->slot) {
                if (obj->part[0]->rot.z > 0x1000) {
                    obj->part[0]->rot.z -= 0x1000;
                    if (obj->part[0]->rot.z <= 0x1000) {
                        obj->part[0]->rot.z = 0x1000;
                        obj->sub = 0;
                    }
                }
            } else {
                if (obj->part[0]->rot.z < 0xF000) {
                    obj->part[0]->rot.z += 0x1000;
                    if (obj->part[0]->rot.z >= 0xF000) {
                        obj->part[0]->rot.z = 0xF000;
                        obj->sub = 0;
                    }
                }
            }
            obj->part[0]->rot.z &= ANGLE_MASK;
            break;
        default:
            obj->sub = 0;
            break;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_20(void)
{
    GameObject *obj;
    Vec3 scale;

    scale = k_menu_ui_spawn_20_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_20;
    }
}

void menu_ui_task_20(GameObject *obj)
{
    Vec3 start_pos;
    Vec3 start_scale;
    int i;

    start_pos = k_menu_ui_task20_pos;
    start_scale = k_menu_ui_task20_scale;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        for (i = 0; i < 10; i++) {
            obj_part_set_model_with_pose(obj->part[i], g_res_csel_csel, 0);
            if (i != 8 && i != 9) {
                obj->part[i]->active = 1;
            }
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->pos.x = k_menu_ui_task_13_pos[k_csel_char_slots[i]].x;
            obj->part[i]->pos.y = k_menu_ui_task_13_pos[k_csel_char_slots[i]].y;
            obj->part[i]->pos.z = k_menu_ui_task_13_pos[k_csel_char_slots[i]].z + -1.0f;
        }
    case 1:
        if (g_boot_screen_step[0] >= PLAY_STAGE_SELECT) {
            obj->state++;
        }
        break;
    case 2:
        obj->pos.y -= 4.0f;
        if (obj->pos.y == -100.0f) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_21(signed char slot)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->slot = slot;
        obj->update = menu_ui_task_21;
    }
}

void menu_ui_task_21(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->kind = g_players[obj->slot].kind;
        obj->prio = LIGHTS_DEFAULT;
        obj->visible = 1;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj_part_set_model_with_pose(obj->part[0], g_res_csel_csel, !obj->slot ? 26 : 20);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        break;
    case 1:
        obj->count_b++;
        if (obj->count_b >= 5) {
            obj->state++;
        }
        obj_part_change_model(obj->part[0], g_res_csel_csel,
                              (!obj->slot ? 26 : 20) + (signed char)obj->count_b);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_22(void)
{
    GameObject *obj;
    Vec3 scale;

    scale = k_menu_ui_spawn_22_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_22;
    }
}

void menu_ui_task_22(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        for (i = 0; i < 4; i++) {
            obj_part_set_model(obj->part[i], g_res_csel_ssel, (i < 2 ? 1 : 3) + 37);
            obj->part[i]->active = 0;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
            obj->part[i]->pos = k_menu_ui_task_22_pos[i];
            obj->part[i]->scale.x = 2.0f;
            obj->part[i]->scale.y = 2.0f;
            obj->part[i]->scale.z = 2.0f;
        }
        obj->timer = 16;
        obj->count_a = 0;
    case 1:
        if (obj->timer-- == 0) {
            obj->timer = 8;
            obj->count_a ^= 1;
            if (obj->count_a) {
                obj->part[0]->active = 0;
                obj->part[1]->active = 1;
                obj->part[2]->active = 0;
                obj->part[3]->active = 1;
            } else {
                obj->part[0]->active = 1;
                obj->part[1]->active = 0;
                obj->part[2]->active = 1;
                obj->part[3]->active = 0;
            }
        }
        if (g_boot_screen_step[0] >= PLAY_STAGE_SELECT) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
