/* @unit 0c0a80c4-0c0a8388 -macsave=1 -extra=a=400 */
#define OWN_g_player_win_records
#include "game/globals.h"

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

void menu_ui_task_16(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->kind = CHARA(o);
        obj_part_set_model_with_pose(o->part[0], g_res_csel_csel, o->slot * 2 + 11);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->rot.x = o->part[0]->rot.x;
        o->part[0]->rot.x = 0;
        o->pos = o->part[0]->pos;
        o->pos.x = k_menu_ui_task_13_pos[o->kind].x;
        o->part[0]->pos.x = 0.0f;
        o->part[0]->pos.y = 0.0f;
        o->part[0]->pos.z = 0.0f;
    case 1:
        o->visible = (o->kind < 1 || o->kind > 8) ? 0 : 1;
        if (0U) {
        }
        if (g_select_ready_mask[0] & (o->slot + 1))
            o->state++;
        if (o->kind != CHARA(o)) {
            if (DIFF(CHARA(o), o->kind) > 1)
                o->pos.x = k_menu_ui_task_13_pos[CHARA(o)].x;
            o->kind = CHARA(o);
        }
        if (o->pos.x != k_menu_ui_task_13_pos[o->kind].x) {
            if (o->pos.x > k_menu_ui_task_13_pos[o->kind].x) {
                o->pos.x -= 10.0f;
                o->part[0]->rot.z -= 0x1000;
                o->part[0]->rot.z &= 0xFFFF;
                if (o->pos.x < k_menu_ui_task_13_pos[o->kind].x)
                    o->pos.x = k_menu_ui_task_13_pos[o->kind].x;
            } else {
                o->pos.x += 10.0f;
                o->part[0]->rot.z += 0x1000;
                o->part[0]->rot.z &= 0xFFFF;
                if (o->pos.x > k_menu_ui_task_13_pos[o->kind].x)
                    o->pos.x = k_menu_ui_task_13_pos[o->kind].x;
            }
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_17(void)
{
    GameObject *o;
    Vec3 scale;

    scale = k_menu_ui_spawn_17_scale;
    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_17;
    }
}
