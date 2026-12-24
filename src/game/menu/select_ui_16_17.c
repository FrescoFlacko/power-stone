/* @unit 0c0a80c4-0c0a8388 -macsave=1 -extra=a=400 */
/* Update of player select UI task 16 and the spawner of task 17 */
#define OWN_g_player_win_records
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    char p0[0x64];
    signed char chara[1]; /* 0x64 */
    char p65[0x78 - 0x65];
} WinRecordView;
extern WinRecordView g_player_win_records[2];
extern signed char g_select_ready_mask[];
extern void obj_part_set_model_with_pose(ObjPart *part, void *res, int id);
extern void menu_ui_task_17(GameObject *o);
#define CHARA(o) (g_player_win_records[(o)->slot].chara[0])
#define DIFF(a, b) ((a) - (b) < 0 ? (b) - (a) : (a) - (b))

void menu_ui_task_16(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->kind = CHARA(obj);
        obj_part_set_model_with_pose(obj->part[0], g_res_csel_csel, obj->slot * 2 + 11);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->rot.x = obj->part[0]->rot.x;
        obj->part[0]->rot.x = 0;
        obj->pos = obj->part[0]->pos;
        obj->pos.x = k_menu_ui_task_13_pos[obj->kind].x;
        obj->part[0]->pos.x = 0.0f;
        obj->part[0]->pos.y = 0.0f;
        obj->part[0]->pos.z = 0.0f;
    case 1:
        obj->visible = (obj->kind < 1 || obj->kind > 8) ? 0 : 1;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
        }
        if (g_select_ready_mask[0] & (obj->slot + 1))
            obj->state++;
        if (obj->kind != CHARA(obj)) {
            if (DIFF(CHARA(obj), obj->kind) > 1)
                obj->pos.x = k_menu_ui_task_13_pos[CHARA(obj)].x;
            obj->kind = CHARA(obj);
        }
        if (obj->pos.x != k_menu_ui_task_13_pos[obj->kind].x) {
            if (obj->pos.x > k_menu_ui_task_13_pos[obj->kind].x) {
                obj->pos.x -= 10.0f;
                obj->part[0]->rot.z -= 0x1000;
                obj->part[0]->rot.z &= ANGLE_MASK;
                if (obj->pos.x < k_menu_ui_task_13_pos[obj->kind].x)
                    obj->pos.x = k_menu_ui_task_13_pos[obj->kind].x;
            } else {
                obj->pos.x += 10.0f;
                obj->part[0]->rot.z += 0x1000;
                obj->part[0]->rot.z &= ANGLE_MASK;
                if (obj->pos.x > k_menu_ui_task_13_pos[obj->kind].x)
                    obj->pos.x = k_menu_ui_task_13_pos[obj->kind].x;
            }
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_17(void)
{
    GameObject *obj;
    Vec3 scale;

    scale = k_menu_ui_spawn_17_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_17;
    }
}
