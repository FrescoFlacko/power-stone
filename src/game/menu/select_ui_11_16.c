/* @unit 0c0a7320-0c0a80c4 -extra=a=400 -macsave=1 */
/* Player select UI tasks 11-16: the character panels and their models */
#define OWN_g_boot_screen_step
#define OWN_g_game_work
#define OWN_g_player_win_records
#define OWN_g_players
#define OWN_g_res_csel_ksel
#define OWN_g_spr_bank_player_fx
#define OWN_g_stage_id
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
typedef struct {
    char b[4];
} Res;
extern Res g_res_csel_ksel;
extern signed char g_select_ready_mask;
typedef struct {
    char p00[0x64];
    signed char cursor[20]; /* 0x64 */
} WinRecordView;
extern WinRecordView g_player_win_records[2];
extern signed char g_stage_id;
extern unsigned char g_boot_screen_step[];

extern GameWork g_game_work;
extern GameObject *ui_task_create(void);
extern void obj_part_set_model_with_pose(ObjPart *part, void *res, int id);
extern void menu_ui_spawn_21(signed char id);
extern void menu_ui_task_16(GameObject *o);
void menu_ui_spawn_16(signed char id);
void menu_ui_task_14(GameObject *o);

#define ABSD(a, b) ((a) - (b) < 0 ? (b) - (a) : (a) - (b))

/* Menu task: slowly turning models 4 and 5 of the character select */
void menu_ui_task_char_select_spin(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_ksel, obj->kind + 4);
        obj->part[0]->frame = 0.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->pos.y = 0.0f;
        obj->pos.x = 0.0f;
        obj->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        break;
    case 1:
        obj->part[0]->rot.y += obj->kind ? 8 : -8;
        obj->part[0]->rot.y &= ANGLE_MASK;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_task_11(GameObject *o);

void menu_ui_spawn_11(void)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0)
        obj->update = menu_ui_task_11;
}

void menu_ui_task_11(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_ksel, 5);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->pos.y = 0.0f;
        obj->pos.x = 0.0f;
        obj->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        break;
    case 1:
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_task_12(GameObject *o);

void menu_ui_spawn_12(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_12_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_12;
    }
}

void menu_ui_task_12(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &g_res_csel_ksel, 14);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        break;
    case 1:
    case 2:
        break;
    case 3:
        obj->state++;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_task_13(GameObject *o);

void menu_ui_spawn_13(signed char slot)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = slot;
        obj->update = menu_ui_task_13;
    }
    menu_ui_spawn_16(slot);
}

void menu_ui_task_13(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->kind = g_player_win_records[obj->slot].cursor[0];
        obj_part_set_model_with_pose(obj->part[0], g_res_csel_csel, obj->slot * 2 + 10);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->part[0]->pos.x = k_menu_ui_task_13_pos[obj->kind].x;
        obj->pos = obj->part[0]->pos;
        obj->part[0]->pos.x = obj->part[0]->pos.y = obj->part[0]->pos.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    case 1:
        if (g_select_ready_mask & (obj->slot + 1))
            obj->state++;
        obj->visible = (obj->kind < 1 || obj->kind > 8) ? 0 : 1;
        if (obj->kind != g_player_win_records[obj->slot].cursor[0]) {
            if (ABSD(g_player_win_records[obj->slot].cursor[0], obj->kind) > 1) {
                obj->pos.x = k_menu_ui_task_13_pos[g_player_win_records[obj->slot].cursor[0]].x;
                menu_ui_spawn_21(obj->slot);
            }
            obj->kind = g_player_win_records[obj->slot].cursor[0];
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                if (g_player_win_records[obj->slot].cursor[0])
                    obj->kind = 0;
            }
        }
        if (obj->pos.x != k_menu_ui_task_13_pos[obj->kind].x) {
            if (obj->pos.x > k_menu_ui_task_13_pos[obj->kind].x) {
                obj->pos.x -= 10.0f;
                if (obj->pos.x < k_menu_ui_task_13_pos[obj->kind].x) {
                    obj->pos.x = k_menu_ui_task_13_pos[obj->kind].x;
                    menu_ui_spawn_21(obj->slot);
                }
            } else {
                obj->pos.x += 10.0f;
                if (obj->pos.x > k_menu_ui_task_13_pos[obj->kind].x) {
                    obj->pos.x = k_menu_ui_task_13_pos[obj->kind].x;
                    menu_ui_spawn_21(obj->slot);
                }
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

void menu_ui_spawn_14(signed char slot)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = slot;
        obj->update = menu_ui_task_14;
    }
}

void menu_ui_task_14_bind_models(GameObject *obj)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            if (obj->kind == 10) {
                obj_part_set_model(obj->part[i], &g_res_csel_ksel, 71);
            } else {
                obj_part_set_model(obj->part[i], &g_res_csel_ksel,
                                   k_csel_announce_names[obj->kind] + 15);
            }
            obj->part[i]->rot.y = obj->slot ? 0 : ANGLE_180;
            obj->part[i]->pos.x = !obj->slot ? 50 : -50;
            obj->part[i]->pos.y = 50.0f;
            obj->part[i]->pos.x = -(obj->pos.z * obj->part[i]->pos.x * 1.0f) / SCREEN_W;
            obj->part[i]->pos.y = -(obj->pos.z * obj->part[i]->pos.y * 1.0f) / SCREEN_H;
            obj->part[i]->scale.x = -(obj->pos.z * 0.84999996f) / SCREEN_W;
            obj->part[i]->scale.y = -(obj->pos.z * 0.7f) / SCREEN_H;
        } else {
            if (g_region_variant && obj->kind == 0) {
                obj_part_set_model(obj->part[i], &g_res_csel_ksel, 3);
            } else {
                if (obj->kind == 10) {
                    obj_part_set_model(obj->part[i], &g_res_csel_ksel, 70);
                } else {
                    obj_part_set_model(obj->part[i], &g_res_csel_ksel,
                                       k_csel_announce_names[obj->kind] + 25);
                }
            }
            obj->part[i]->pos.x = !obj->slot ? 50 : -50;
            obj->part[i]->pos.y = -40.0f;
            obj->part[i]->pos.x = -(obj->pos.z * obj->part[i]->pos.x * 1.0f) / SCREEN_W;
            obj->part[i]->pos.y = -(obj->pos.z * obj->part[i]->pos.y * 1.0f) / SCREEN_H;
            obj->part[i]->scale.x = -(obj->pos.z * 1.0f) / SCREEN_W;
            obj->part[i]->scale.y = -(obj->pos.z * 1.0f) / SCREEN_H;
        }
        obj->part[i]->active = 1;
        obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        obj->part[i]->scale.z = 1.0f;
    }
}

/* Slides a player's character picture in from their side. When the player picks another character
   the picture slides out and comes back with the new one. It leaves when stage select starts. */
void menu_ui_task_14(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -20.0f;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->vel.x = k_menu_ui_task_14_vel[obj->slot].x;
        obj->vel.y = 0.0f;
        obj->kind = PLAYER(obj->slot)->chara;
        menu_ui_task_14_bind_models(obj);
    case 1:
        switch (obj->sub) {
        case 0:
            if (obj->slot == 0) {
                obj->vel.x += 50.0f;
                if (obj->vel.x >= k_menu_ui_task14_target_pos[obj->slot].x) {
                    obj->sub++;
                    obj->vel.x = k_menu_ui_task14_target_pos[obj->slot].x;
                }
            } else {
                obj->vel.x -= 50.0f;
                if (obj->vel.x <= k_menu_ui_task14_target_pos[obj->slot].x) {
                    obj->sub++;
                    obj->vel.x = k_menu_ui_task14_target_pos[obj->slot].x;
                }
            }
            break;
        case 1:
            if (obj->kind != PLAYER(obj->slot)->chara) {
                obj->sub++;
                obj->kind = PLAYER(obj->slot)->chara;
            }
            if (g_boot_screen_step[0] >= PLAY_STAGE_SELECT) {
                obj->state++;
                obj->sub = 0;
            }
            break;
        case 2:
            if (obj->kind != PLAYER(obj->slot)->chara) {
                obj->kind = PLAYER(obj->slot)->chara;
            } else if (obj->slot == 0) {
                if (obj->vel.x > k_menu_ui_task_14_vel[obj->slot].x) {
                    obj->vel.x -= 50.0f;
                    break;
                }
            } else {
                if (obj->vel.x < k_menu_ui_task_14_vel[obj->slot].x) {
                    obj->vel.x += 50.0f;
                    break;
                }
            }
            obj->sub = 0;
            obj->vel.x = k_menu_ui_task_14_vel[obj->slot].x;
            menu_ui_task_14_bind_models(obj);
            break;
        }
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
        break;
    case 2:
        if (obj->slot == 0) {
            if (obj->vel.x > k_menu_ui_task_14_vel[obj->slot].x) {
                obj->vel.x -= 50.0f;
            } else {
                obj->state++;
            }
        } else {
            if (obj->vel.x < k_menu_ui_task_14_vel[obj->slot].x) {
                obj->vel.x += 50.0f;
            } else {
                obj->state++;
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

void menu_ui_task_15(GameObject *o);

void menu_ui_spawn_15(void)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_15_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_15;
    }
}

void menu_ui_task_15_bind_models(GameObject *obj, signed char idx)
{
    if (idx == 0) {
        obj_part_set_model(obj->part[idx], &g_res_csel_ksel, 35);
        obj->part[idx]->vel.x = -600.0f;
        obj->part[idx]->vel.y = 50.0f;
    } else {
        obj_part_set_model(obj->part[idx], &g_res_csel_ksel, 37);
        obj->part[idx]->vel.x = 600.0f;
        obj->part[idx]->vel.y = 50.0f;
    }
    obj->part[idx]->active = 1;
    obj->part[idx]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
    obj->part[idx]->scale.x = -(obj->pos.z * 0.7f) / SCREEN_W;
    obj->part[idx]->scale.y = -(obj->pos.z * 0.7f) / SCREEN_H;
    obj->part[idx]->scale.z = 1.0f;
}

/* Shows the stage name on the select screen: its two halves meet in the middle from the left and
   right, then move up together. It ends when stage select starts. */
void menu_ui_task_15(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->kind = k_csel_announce_names[g_stage_id];
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -15.0f;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->vel.x = 0.0f;
        obj->vel.y = 0.0f;
        menu_ui_task_15_bind_models(obj, 0);
        menu_ui_task_15_bind_models(obj, 1);
        for (i = 0; i < 2; i++) {
            obj->part[i]->pos.x = -(obj->pos.z * obj->part[i]->vel.x * 1.0f) / SCREEN_W;
            obj->part[i]->pos.y = -(obj->pos.z * obj->part[i]->vel.y * 1.0f) / SCREEN_H;
        }
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->sub++;
        case 1:
            obj->part[0]->vel.x += 50.0f;
            obj->part[1]->vel.x -= 50.0f;
            if (obj->part[0]->vel.x >= 0.0f) {
                obj->sub++;
                obj->part[0]->vel.x = 0.0f;
                obj->part[1]->vel.x = 0.0f;
            }
            break;
        case 2:
            obj->part[0]->vel.y += 20.0f;
            obj->part[1]->vel.y += 20.0f;
            if (obj->part[0]->vel.y >= 150.0f) {
                obj->part[0]->vel.y = 150.0f;
                obj->part[1]->vel.y = 150.0f;
                obj->sub++;
            }
            break;
        default:
            if (g_game_work.step[0] >= PLAY_STAGE_SELECT) {
                obj->state++;
                obj->sub = 0;
            }
            break;
        }
        for (i = 0; i < 2; i++) {
            obj->part[i]->pos.x = -(obj->pos.z * obj->part[i]->vel.x * 1.0f) / SCREEN_W;
            obj->part[i]->pos.y = -(obj->pos.z * obj->part[i]->vel.y * 1.0f) / SCREEN_H;
        }
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_16(signed char slot)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = slot;
        obj->update = menu_ui_task_16;
    }
}
