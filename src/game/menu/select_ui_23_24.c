/* @unit 0c0a8d6c-0c0a99d0 -macsave=1 -extra=a=400 */
/* Stage select UI task 23, the stage markers and the spawner of task 24 */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

extern GameWork g_game_work;
extern GameState g_game_state;
typedef struct {
    char p0[0x55];
    signed char chara[1]; /* 0x55 */
    signed char level; /* 0x56 */
    char p57;
    short beaten; /* 0x58 */
    char p5a[0x78 - 0x5A];
} WinRecordView;
extern WinRecordView g_player_win_records[2];
#define REC (g_player_win_records[g_game_state.vs_mode - 1])
typedef struct {
    Vec3 vel;
    signed char kind; /* 0x0C */
    char p0d[3];
} MarkerPart;
extern ResModel g_res_csel_ssel;
extern Vec3 k_menu_ui_spawn_23_scale;
extern Vec3 k_menu_ui_task_23_base;
extern Vec3 k_menu_ui_task_23_scale;
extern Vec3 k_menu_stage_select_spawn_marker_scale;
extern Vec3 k_menu_ui_spawn_24_scale;
extern Vec3 k_menu_ui_task_23_pos[16];
extern signed char k_cpu_opponent_orders[8][9];
extern signed char k_csel_announce_names[];
extern MarkerPart k_ssel_marker_parts[];
extern signed char g_csel_valgas_unlocked;
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_set_model_with_pose(ObjPart *, void *, int);
extern void menu_ui_spawn_34(GameObject *o);
extern void menu_ui_task_24(GameObject *o);
void menu_ui_task_23(GameObject *o);
void menu_stage_select_marker_task(GameObject *o);

void menu_ui_spawn_23(GameObject *owner)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_23_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_23;
        obj->owner = owner;
    }
}

/* Shows the stage models around the globe. In one-player games only the opponents still to be
   beaten appear; in versus all eight, plus the locked ones that are open. The models drop in,
   turn, follow the globe's angle and drop out at the end; the last boss blinks when it is next. */
void menu_ui_task_23(GameObject *obj)
{
    Vec3 base;
    Vec3 scale;
    Vec3 *unused_pos;
    unsigned char *step;
    int i;

    base = k_menu_ui_task_23_base;
    scale = k_menu_ui_task_23_scale;
    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        for (i = 0; i < 8; i++) {
            obj_part_set_model_with_pose(obj->part[i], &g_res_csel_ssel, 0);
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->scale = scale;
            obj->part[i]->pos.x = k_menu_ui_task_23_pos[i].x;
            obj->part[i]->pos.y = k_menu_ui_task_23_pos[i].y + 650.0f;
            obj->part[i]->pos.z = k_menu_ui_task_23_pos[i].z;
        }
        obj_part_set_model_with_pose(obj->part[8], &g_res_csel_ssel, 8);
        obj->part[8]->flags = DRAW_POS_ROT | DRAW_BILLBOARD;
        obj->part[8]->scale = scale;
        obj->part[8]->pos.y += 650.0f;
        obj_part_set_model_with_pose(obj->part[9], &g_res_csel_ssel, 9);
        obj->part[9]->flags = DRAW_POS_ROT;
        obj->part[9]->scale = scale;
        obj->part[9]->pos.x = -485.0f;
        obj->part[9]->pos.y = 205.0f;
        obj->part[9]->pos.z = -300.0f;
        switch (g_game_state.vs_mode) {
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            if (REC.level >= 7)
                obj->part[9]->active = 0;
            for (i = REC.level; i < 7; i++)
                obj->part[k_cpu_opponent_orders[REC.chara[0]][i]]->active = 1;
            break;
        case SLOT_MASK_NONE:
        case SLOT_MASK_BOTH:
            for (i = 0; i < 8; i++)
                obj->part[i]->active = 1;
            switch (g_csel_valgas_unlocked) {
            case 0:
                break;
            case 1:
                obj->part[8]->active = 1;
                break;
            case 2:
            case 3:
                obj->part[8]->active = 1;
                obj->part[9]->active = 1;
                break;
            }
            break;
        }
        break;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->timer = 20;
        case 1:
            if (--obj->timer <= 0) {
                obj->state++;
                obj->sub = 0;
            }
            switch (g_game_state.vs_mode) {
            case SLOT_MASK_NONE:
            case SLOT_MASK_BOTH:
                for (i = 0; i < 8; i++)
                    obj->part[i]->pos.y -= 30.0f;
                switch (g_csel_valgas_unlocked) {
                case 0:
                    break;
                case 1:
                case 2:
                case 3:
                    obj->part[8]->pos.y -= 30.0f;
                    break;
                }
                break;
            case SLOT_MASK_P1:
            case SLOT_MASK_P2:
                for (i = 0; i < 9; i++) {
                    if (!(REC.beaten & (1 << i)))
                        obj->part[i]->pos.y -= 30.0f;
                }
                break;
            }
            break;
        default:
            obj->state++;
            obj->sub = 0;
            obj->timer = 0;
            obj->count_a = 0;
            break;
        }
        obj->rot.y = obj->owner->part[0]->rot.y;
        obj->rot.y &= ANGLE_MASK;
        break;
    case 2: {
        unsigned char *step = g_game_work.step;
        if (step[2] >= 3 && step[3] >= 3) {
            obj->state++;
            obj->sub = 0;
        }
    }
        for (i = 0; i < 8; i++) {
            obj->part[i]->rot.y += 0x100;
            obj->part[i]->rot.y &= ANGLE_MASK;
        }
        obj->rot.y = obj->owner->part[0]->rot.y;
        obj->rot.y &= ANGLE_MASK;
        step = g_game_work.step;
        if (step[2] >= 3 && step[3] == 2 && step[4] >= 1) {
            obj->count_a++;
            if (REC.level >= 7) {
                if (obj->count_a < 30)
                    obj->part[9]->active ^= 1;
                else
                    obj->part[9]->active = 1;
            }
        }
        break;
    case 3:
        switch (obj->sub) {
        case 0:
            obj->timer = 20;
            obj->count_a++;
        }
        if (--obj->timer <= 0)
            obj->state++;
        switch (g_game_state.vs_mode) {
        case SLOT_MASK_NONE:
        case SLOT_MASK_BOTH:
            for (i = 0; i < 10; i++)
                obj->part[i]->pos.y -= 30.0f;
            break;
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            for (i = 0; i < 9; i++) {
                if (!(REC.beaten & (1 << i)))
                    obj->part[i]->pos.y -= 30.0f;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_stage_select_spawn_marker(GameObject *owner)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_stage_select_spawn_marker_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_stage_select_marker_task;
        obj->owner = owner;
    }
}

void menu_ui_setup_subobject(GameObject *obj, int index, int flip)
{
    ObjPart *part;

    if (index < 2)
        obj_part_set_model(obj->part[index], &g_res_csel_ssel,
                           obj->kind + k_ssel_marker_parts[index].kind);
    else
        obj_part_set_model(obj->part[index], &g_res_csel_ssel, 35);
    obj->part[index]->active = 1;
    obj->part[index]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
    obj->part[index]->vel = k_ssel_marker_parts[index].vel;
    if (index == 2) {
        obj->part[index]->vel.x *= flip == 0 ? 1 : -1;
        obj->part[index]->rot.y = flip == 0 ? 0 : ANGLE_180;
    }
    part = obj->part[index];
    part->pos.x = -(obj->pos.z * part->vel.x * 1.0f) / SCREEN_W;
    obj->part[index]->pos.y = -(obj->pos.z * obj->part[index]->vel.y * 1.0f) / SCREEN_H;
    if (index == 0) {
        obj->part[index]->scale.x = -(obj->pos.z * 0.9f) / SCREEN_W;
        obj->part[index]->scale.y = -(obj->pos.z * 0.9f) / SCREEN_H;
    } else {
        obj->part[index]->scale.x = -(obj->pos.z * 1.0f) / SCREEN_W;
        obj->part[index]->scale.y = -(obj->pos.z * 1.0f) / SCREEN_H;
    }
    obj->part[index]->scale.z = 1.0f;
}

/* Menu task: marker of the chosen stage */
void menu_stage_select_marker_task(GameObject *obj)
{
    int i;

    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->work_a = g_game_work.step[1] == 1 ? 0 : 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->kind = k_csel_announce_names[g_game_state.stage];
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -20.0f;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->vel.x = 600.0f;
        obj->vel.y = 0.0f;
        menu_ui_setup_subobject(obj, 0, obj->step);
        menu_ui_setup_subobject(obj, 1, obj->step);
        menu_ui_setup_subobject(obj, 2, obj->step);
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
        break;
    case 1:
        if (obj->work_a == 0) {
            if (g_game_work.step[2] >= 1 && g_game_work.step[3] >= 1 && g_game_work.step[4] >= 1) {
                obj->state++;
                obj->sub = 0;
            }
        } else {
            if (g_game_work.step[2] >= 3 && g_game_work.step[3] >= 3) {
                obj->state++;
                obj->sub = 0;
            }
        }
        break;
    case 2:
        switch (obj->sub) {
        case 0:
            if (obj->owner->state == 2 && obj->owner->sub == 3) {
                obj->sub++;
                obj->step = (*(signed char *)&obj->owner->count_b);
                obj->vel.x = (obj->step == 0 ? 1 : -1) * 600;
                obj->kind = k_csel_announce_names[g_game_state.stage];
                menu_ui_setup_subobject(obj, 0, obj->step);
                menu_ui_setup_subobject(obj, 1, obj->step);
                menu_ui_setup_subobject(obj, 2, obj->step);
            }
            break;
        case 1:
            if (obj->step == 0) {
                if (obj->vel.x > 0.0f) {
                    obj->vel.x -= 50.0f;
                } else {
                    obj->vel.x = 0.0f;
                    obj->sub++;
                }
            } else {
                if (obj->vel.x < 0.0f) {
                    obj->vel.x += 50.0f;
                } else {
                    obj->vel.x = 0.0f;
                    obj->sub++;
                }
            }
            break;
        case 2:
            if (obj->kind != k_csel_announce_names[g_game_state.stage]) {
                obj->kind = k_csel_announce_names[g_game_state.stage];
                obj->sub++;
            }
            break;
        default:
            if (obj->step == 0) {
                if (obj->vel.x > -600.0f)
                    obj->vel.x -= 50.0f;
                else
                    obj->sub = 0;
            } else {
                if (obj->vel.x < 600.0f)
                    obj->vel.x += 50.0f;
                else
                    obj->sub = 0;
            }
            break;
        }
        if (obj->work_a == 0) {
            if (g_game_work.step[1] == 3) {
                obj->state++;
                obj->sub = 0;
            }
        } else {
            if (g_game_work.step[4] >= 2) {
                obj->state++;
                obj->sub = 0;
            }
        }
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
        break;
    case 3:
        if (obj->work_a == 0) {
            if (obj->step == 0) {
                if (obj->vel.x > -400.0f)
                    obj->vel.x -= 50.0f;
                else
                    obj->state++;
            } else {
                if (obj->vel.x < 400.0f)
                    obj->vel.x += 50.0f;
                else
                    obj->state++;
            }
        } else {
            switch (obj->sub) {
            case 0:
                obj->sub++;
                obj->count_a = 30;
                menu_ui_spawn_34(obj);
            case 1:
                if (--obj->count_a == 0)
                    obj->sub++;
                if (obj->part[0]->vel.y > 0.0f) {
                    obj->part[0]->vel.y -= 4.0f;
                    obj->part[1]->vel.y -= 4.0f;
                }
                if (!obj->step) {
                    obj->part[2]->vel.x -= 10.0f;
                    if (obj->part[2]->vel.x <= -600.0f)
                        obj->part[2]->vel.x = -600.0f;
                } else {
                    obj->part[2]->vel.x += 10.0f;
                    if (obj->part[2]->vel.x >= 600.0f)
                        obj->part[2]->vel.x = 600.0f;
                }
                break;
            case 2:
                if (g_game_work.step[3] >= 4) {
                    obj->sub++;
                    obj->count_a = 30;
                }
                break;
            case 3:
                if (--obj->count_a == 0) {
                    obj->sub++;
                } else {
                    obj->part[0]->vel.y -= 18.0f;
                    obj->part[1]->vel.y -= 18.0f;
                }
                break;
            default:
                obj->state++;
                break;
            }
            for (i = 0; i < 3; i++) {
                obj->part[i]->pos.x = -(obj->pos.z * obj->part[i]->vel.x * 1.0f) / SCREEN_W;
                obj->part[i]->pos.y = -(obj->pos.z * obj->part[i]->vel.y * 1.0f) / SCREEN_H;
            }
        }
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_24(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_24_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_24;
    }
}
