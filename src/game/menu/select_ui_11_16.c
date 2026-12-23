/* @unit 0c0a7320-0c0a80c4 -extra=a=400 -macsave=1 */
#define OWN_g_boot_screen_step
#define OWN_g_game_work
#define OWN_g_player_win_records
#define OWN_g_players
#define OWN_g_res_csel_ksel
#define OWN_g_spr_bank_player_fx
#define OWN_g_stage_id
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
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

void menu_ui_task_char_select_spin(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_ksel, o->kind + 4);
        o->part[0]->frame = 0.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->pos.y = 0.0f;
        o->pos.x = 0.0f;
        o->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        break;
    case 1:
        o->part[0]->rot.y += o->kind ? 8 : -8;
        o->part[0]->rot.y &= 0xFFFF;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_11(GameObject *o);

void menu_ui_spawn_11(void)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0)
        o->update = menu_ui_task_11;
}

void menu_ui_task_11(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_ksel, 5);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->pos.y = 0.0f;
        o->pos.x = 0.0f;
        o->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        break;
    case 1:
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_12(GameObject *o);

void menu_ui_spawn_12(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_12_scale;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_12;
    }
}

void menu_ui_task_12(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_ksel, 14);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        break;
    case 1:
    case 2:
        break;
    case 3:
        o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_13(GameObject *o);

void menu_ui_spawn_13(signed char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = id;
        o->update = menu_ui_task_13;
    }
    menu_ui_spawn_16(id);
}

void menu_ui_task_13(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->kind = g_player_win_records[o->slot].cursor[0];
        obj_part_set_model_with_pose(o->part[0], g_res_csel_csel, o->slot * 2 + 10);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->part[0]->pos.x = k_menu_ui_task_13_pos[o->kind].x;
        o->pos = o->part[0]->pos;
        o->part[0]->pos.x = o->part[0]->pos.y = o->part[0]->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
    case 1:
        if (g_select_ready_mask & (o->slot + 1))
            o->state++;
        o->visible = (o->kind < 1 || o->kind > 8) ? 0 : 1;
        if (o->kind != g_player_win_records[o->slot].cursor[0]) {
            if (ABSD(g_player_win_records[o->slot].cursor[0], o->kind) > 1) {
                o->pos.x = k_menu_ui_task_13_pos[g_player_win_records[o->slot].cursor[0]].x;
                menu_ui_spawn_21(o->slot);
            }
            o->kind = g_player_win_records[o->slot].cursor[0];
            if (0U) {
                if (g_player_win_records[o->slot].cursor[0])
                    o->kind = 0;
            }
        }
        if (o->pos.x != k_menu_ui_task_13_pos[o->kind].x) {
            if (o->pos.x > k_menu_ui_task_13_pos[o->kind].x) {
                o->pos.x -= 10.0f;
                if (o->pos.x < k_menu_ui_task_13_pos[o->kind].x) {
                    o->pos.x = k_menu_ui_task_13_pos[o->kind].x;
                    menu_ui_spawn_21(o->slot);
                }
            } else {
                o->pos.x += 10.0f;
                if (o->pos.x > k_menu_ui_task_13_pos[o->kind].x) {
                    o->pos.x = k_menu_ui_task_13_pos[o->kind].x;
                    menu_ui_spawn_21(o->slot);
                }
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

void menu_ui_spawn_14(signed char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = id;
        o->update = menu_ui_task_14;
    }
}

void menu_ui_task_14_bind_models(GameObject *o)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            if (o->kind == 10) {
                obj_part_set_model(o->part[i], &g_res_csel_ksel, 71);
            } else {
                obj_part_set_model(o->part[i], &g_res_csel_ksel, k_csel_announce_names[o->kind] + 15);
            }
            o->part[i]->rot.y = o->slot ? 0 : 0x8000;
            o->part[i]->pos.x = !o->slot ? 50 : -50;
            o->part[i]->pos.y = 50.0f;
            o->part[i]->pos.x = -(o->pos.z * o->part[i]->pos.x * 1.0f) / 640.0f;
            o->part[i]->pos.y = -(o->pos.z * o->part[i]->pos.y * 1.0f) / 480.0f;
            o->part[i]->scale.x = -(o->pos.z * 0.84999996f) / 640.0f;
            o->part[i]->scale.y = -(o->pos.z * 0.7f) / 480.0f;
        } else {
            if (g_region_variant && o->kind == 0) {
                obj_part_set_model(o->part[i], &g_res_csel_ksel, 3);
            } else {
                if (o->kind == 10) {
                    obj_part_set_model(o->part[i], &g_res_csel_ksel, 70);
                } else {
                    obj_part_set_model(o->part[i], &g_res_csel_ksel, k_csel_announce_names[o->kind] + 25);
                }
            }
            o->part[i]->pos.x = !o->slot ? 50 : -50;
            o->part[i]->pos.y = -40.0f;
            o->part[i]->pos.x = -(o->pos.z * o->part[i]->pos.x * 1.0f) / 640.0f;
            o->part[i]->pos.y = -(o->pos.z * o->part[i]->pos.y * 1.0f) / 480.0f;
            o->part[i]->scale.x = -(o->pos.z * 1.0f) / 640.0f;
            o->part[i]->scale.y = -(o->pos.z * 1.0f) / 480.0f;
        }
        o->part[i]->active = 1;
        o->part[i]->flags = 0x11F;
        o->part[i]->scale.z = 1.0f;
    }
}

void menu_ui_task_14(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -20.0f;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        o->vel.x = k_menu_ui_task_14_vel[o->slot].x;
        o->vel.y = 0.0f;
        o->kind = PLAYER(o->slot)->chara;
        menu_ui_task_14_bind_models(o);
    case 1:
        switch (o->sub) {
        case 0:
            if (o->slot == 0) {
                o->vel.x += 50.0f;
                if (o->vel.x >= k_menu_ui_task14_target_pos[o->slot].x) {
                    o->sub++;
                    o->vel.x = k_menu_ui_task14_target_pos[o->slot].x;
                }
            } else {
                o->vel.x -= 50.0f;
                if (o->vel.x <= k_menu_ui_task14_target_pos[o->slot].x) {
                    o->sub++;
                    o->vel.x = k_menu_ui_task14_target_pos[o->slot].x;
                }
            }
            break;
        case 1:
            if (o->kind != PLAYER(o->slot)->chara) {
                o->sub++;
                o->kind = PLAYER(o->slot)->chara;
            }
            if (g_boot_screen_step[0] >= 3) {
                o->state++;
                o->sub = 0;
            }
            break;
        case 2:
            if (o->kind != PLAYER(o->slot)->chara) {
                o->kind = PLAYER(o->slot)->chara;
            } else if (o->slot == 0) {
                if (o->vel.x > k_menu_ui_task_14_vel[o->slot].x) {
                    o->vel.x -= 50.0f;
                    break;
                }
            } else {
                if (o->vel.x < k_menu_ui_task_14_vel[o->slot].x) {
                    o->vel.x += 50.0f;
                    break;
                }
            }
            o->sub = 0;
            o->vel.x = k_menu_ui_task_14_vel[o->slot].x;
            menu_ui_task_14_bind_models(o);
            break;
        }
        o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
        o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 480.0f;
        break;
    case 2:
        if (o->slot == 0) {
            if (o->vel.x > k_menu_ui_task_14_vel[o->slot].x) {
                o->vel.x -= 50.0f;
            } else {
                o->state++;
            }
        } else {
            if (o->vel.x < k_menu_ui_task_14_vel[o->slot].x) {
                o->vel.x += 50.0f;
            } else {
                o->state++;
            }
        }
        o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
        o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 480.0f;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_15(GameObject *o);

void menu_ui_spawn_15(void)
{
    Vec3 s;
    GameObject *o;

    s = k_menu_ui_spawn_15_scale;
    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->scale = s;
        o->update = menu_ui_task_15;
    }
}

void menu_ui_task_15_bind_models(GameObject *o, signed char idx)
{
    if (idx == 0) {
        obj_part_set_model(o->part[idx], &g_res_csel_ksel, 35);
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

void menu_ui_task_15(GameObject *o)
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
        o->pos.z = -15.0f;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        o->vel.x = 0.0f;
        o->vel.y = 0.0f;
        menu_ui_task_15_bind_models(o, 0);
        menu_ui_task_15_bind_models(o, 1);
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
            if (g_game_work.step[0] >= 3) {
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

void menu_ui_spawn_16(signed char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = id;
        o->update = menu_ui_task_16;
    }
}
