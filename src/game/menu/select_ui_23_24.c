/* @unit 0c0a8d6c-0c0a99d0 -macsave=1 -extra=a=400 */
#include "game/game.h"

extern GameWork g_game_work;
extern GameState g_game_state;
typedef struct {
    char p0[0x55];
    signed char f55[1]; /* 0x55 */
    signed char f56; /* 0x56 */
    char p57;
    short f58; /* 0x58 */
    char p5a[0x78 - 0x5A];
} WinRecordView;
extern WinRecordView g_player_win_records[2];
#define REC (g_player_win_records[g_game_state.vs_mode - 1])
typedef struct {
    Vec3 f28;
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
    GameObject *o;

    scale = k_menu_ui_spawn_23_scale;
    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_23;
        o->owner = owner;
    }
}

void menu_ui_task_23(GameObject *o)
{
    Vec3 base;
    Vec3 scale;
    Vec3 *t;
    unsigned char *st;
    int i;

    base = k_menu_ui_task_23_base;
    scale = k_menu_ui_task_23_scale;
    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        for (i = 0; i < 8; i++) {
            obj_part_set_model_with_pose(o->part[i], &g_res_csel_ssel, 0);
            o->part[i]->flags = 15;
            o->part[i]->scale = scale;
            o->part[i]->pos.x = k_menu_ui_task_23_pos[i].x;
            o->part[i]->pos.y = k_menu_ui_task_23_pos[i].y + 650.0f;
            o->part[i]->pos.z = k_menu_ui_task_23_pos[i].z;
        }
        obj_part_set_model_with_pose(o->part[8], &g_res_csel_ssel, 8);
        o->part[8]->flags = 47;
        o->part[8]->scale = scale;
        o->part[8]->pos.y += 650.0f;
        obj_part_set_model_with_pose(o->part[9], &g_res_csel_ssel, 9);
        o->part[9]->flags = 15;
        o->part[9]->scale = scale;
        o->part[9]->pos.x = -485.0f;
        o->part[9]->pos.y = 205.0f;
        o->part[9]->pos.z = -300.0f;
        switch (g_game_state.vs_mode) {
        case 1:
        case 2:
            if (REC.f56 >= 7)
                o->part[9]->active = 0;
            for (i = REC.f56; i < 7; i++)
                o->part[k_cpu_opponent_orders[REC.f55[0]][i]]->active = 1;
            break;
        case 0:
        case 3:
            for (i = 0; i < 8; i++)
                o->part[i]->active = 1;
            switch (g_csel_valgas_unlocked) {
            case 0:
                break;
            case 1:
                o->part[8]->active = 1;
                break;
            case 2:
            case 3:
                o->part[8]->active = 1;
                o->part[9]->active = 1;
                break;
            }
            break;
        }
        break;
    case 1:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->timer = 20;
        case 1:
            if (--o->timer <= 0) {
                o->state++;
                o->sub = 0;
            }
            switch (g_game_state.vs_mode) {
            case 0:
            case 3:
                for (i = 0; i < 8; i++)
                    o->part[i]->pos.y -= 30.0f;
                switch (g_csel_valgas_unlocked) {
                case 0:
                    break;
                case 1:
                case 2:
                case 3:
                    o->part[8]->pos.y -= 30.0f;
                    break;
                }
                break;
            case 1:
            case 2:
                for (i = 0; i < 9; i++) {
                    if (!(REC.f58 & (1 << i)))
                        o->part[i]->pos.y -= 30.0f;
                }
                break;
            }
            break;
        default:
            o->state++;
            o->sub = 0;
            o->timer = 0;
            o->count_a = 0;
            break;
        }
        o->rot.y = o->owner->part[0]->rot.y;
        o->rot.y &= 0xFFFF;
        break;
    case 2: {
        unsigned char *st = g_game_work.step;
        if (st[2] >= 3 && st[3] >= 3) {
            o->state++;
            o->sub = 0;
        }
    }
        for (i = 0; i < 8; i++) {
            o->part[i]->rot.y += 0x100;
            o->part[i]->rot.y &= 0xFFFF;
        }
        o->rot.y = o->owner->part[0]->rot.y;
        o->rot.y &= 0xFFFF;
        st = g_game_work.step;
        if (st[2] >= 3 && st[3] == 2 && st[4] >= 1) {
            o->count_a++;
            if (REC.f56 >= 7) {
                if (o->count_a < 30)
                    o->part[9]->active ^= 1;
                else
                    o->part[9]->active = 1;
            }
        }
        break;
    case 3:
        switch (o->sub) {
        case 0:
            o->timer = 20;
            o->count_a++;
        }
        if (--o->timer <= 0)
            o->state++;
        switch (g_game_state.vs_mode) {
        case 0:
        case 3:
            for (i = 0; i < 10; i++)
                o->part[i]->pos.y -= 30.0f;
            break;
        case 1:
        case 2:
            for (i = 0; i < 9; i++) {
                if (!(REC.f58 & (1 << i)))
                    o->part[i]->pos.y -= 30.0f;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_stage_select_spawn_marker(GameObject *owner)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_stage_select_spawn_marker_scale;
    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_stage_select_marker_task;
        o->owner = owner;
    }
}

void menu_ui_setup_subobject(GameObject *o, int n, int flip)
{
    ObjPart *p;

    if (n < 2)
        obj_part_set_model(o->part[n], &g_res_csel_ssel, o->kind + k_ssel_marker_parts[n].kind);
    else
        obj_part_set_model(o->part[n], &g_res_csel_ssel, 35);
    o->part[n]->active = 1;
    o->part[n]->flags = 287;
    o->part[n]->vel = k_ssel_marker_parts[n].f28;
    if (n == 2) {
        o->part[n]->vel.x *= flip == 0 ? 1 : -1;
        o->part[n]->rot.y = flip == 0 ? 0 : 0x8000;
    }
    p = o->part[n];
    p->pos.x = -(o->pos.z * p->vel.x * 1.0f) / 640.0f;
    o->part[n]->pos.y = -(o->pos.z * o->part[n]->vel.y * 1.0f) / 480.0f;
    if (n == 0) {
        o->part[n]->scale.x = -(o->pos.z * 0.9f) / 640.0f;
        o->part[n]->scale.y = -(o->pos.z * 0.9f) / 480.0f;
    } else {
        o->part[n]->scale.x = -(o->pos.z * 1.0f) / 640.0f;
        o->part[n]->scale.y = -(o->pos.z * 1.0f) / 480.0f;
    }
    o->part[n]->scale.z = 1.0f;
}

void menu_stage_select_marker_task(GameObject *o)
{
    int i;

    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->f0c = g_game_work.step[1] == 1 ? 0 : 1;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->kind = k_csel_announce_names[g_game_state.stage];
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -20.0f;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        o->vel.x = 600.0f;
        o->vel.y = 0.0f;
        menu_ui_setup_subobject(o, 0, o->step);
        menu_ui_setup_subobject(o, 1, o->step);
        menu_ui_setup_subobject(o, 2, o->step);
        o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
        o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 480.0f;
        break;
    case 1:
        if (o->f0c == 0) {
            if (g_game_work.step[2] >= 1 && g_game_work.step[3] >= 1 && g_game_work.step[4] >= 1) {
                o->state++;
                o->sub = 0;
            }
        } else {
            if (g_game_work.step[2] >= 3 && g_game_work.step[3] >= 3) {
                o->state++;
                o->sub = 0;
            }
        }
        break;
    case 2:
        switch (o->sub) {
        case 0:
            if (o->owner->state == 2 && o->owner->sub == 3) {
                o->sub++;
                o->step = (*(signed char *)&o->owner->count_b);
                o->vel.x = (o->step == 0 ? 1 : -1) * 600;
                o->kind = k_csel_announce_names[g_game_state.stage];
                menu_ui_setup_subobject(o, 0, o->step);
                menu_ui_setup_subobject(o, 1, o->step);
                menu_ui_setup_subobject(o, 2, o->step);
            }
            break;
        case 1:
            if (o->step == 0) {
                if (o->vel.x > 0.0f) {
                    o->vel.x -= 50.0f;
                } else {
                    o->vel.x = 0.0f;
                    o->sub++;
                }
            } else {
                if (o->vel.x < 0.0f) {
                    o->vel.x += 50.0f;
                } else {
                    o->vel.x = 0.0f;
                    o->sub++;
                }
            }
            break;
        case 2:
            if (o->kind != k_csel_announce_names[g_game_state.stage]) {
                o->kind = k_csel_announce_names[g_game_state.stage];
                o->sub++;
            }
            break;
        default:
            if (o->step == 0) {
                if (o->vel.x > -600.0f)
                    o->vel.x -= 50.0f;
                else
                    o->sub = 0;
            } else {
                if (o->vel.x < 600.0f)
                    o->vel.x += 50.0f;
                else
                    o->sub = 0;
            }
            break;
        }
        if (o->f0c == 0) {
            if (g_game_work.step[1] == 3) {
                o->state++;
                o->sub = 0;
            }
        } else {
            if (g_game_work.step[4] >= 2) {
                o->state++;
                o->sub = 0;
            }
        }
        o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
        o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 480.0f;
        break;
    case 3:
        if (o->f0c == 0) {
            if (o->step == 0) {
                if (o->vel.x > -400.0f)
                    o->vel.x -= 50.0f;
                else
                    o->state++;
            } else {
                if (o->vel.x < 400.0f)
                    o->vel.x += 50.0f;
                else
                    o->state++;
            }
        } else {
            switch (o->sub) {
            case 0:
                o->sub++;
                o->count_a = 30;
                menu_ui_spawn_34(o);
            case 1:
                if (--o->count_a == 0)
                    o->sub++;
                if (o->part[0]->vel.y > 0.0f) {
                    o->part[0]->vel.y -= 4.0f;
                    o->part[1]->vel.y -= 4.0f;
                }
                if (!o->step) {
                    o->part[2]->vel.x -= 10.0f;
                    if (o->part[2]->vel.x <= -600.0f)
                        o->part[2]->vel.x = -600.0f;
                } else {
                    o->part[2]->vel.x += 10.0f;
                    if (o->part[2]->vel.x >= 600.0f)
                        o->part[2]->vel.x = 600.0f;
                }
                break;
            case 2:
                if (g_game_work.step[3] >= 4) {
                    o->sub++;
                    o->count_a = 30;
                }
                break;
            case 3:
                if (--o->count_a == 0) {
                    o->sub++;
                } else {
                    o->part[0]->vel.y -= 18.0f;
                    o->part[1]->vel.y -= 18.0f;
                }
                break;
            default:
                o->state++;
                break;
            }
            for (i = 0; i < 3; i++) {
                o->part[i]->pos.x = -(o->pos.z * o->part[i]->vel.x * 1.0f) / 640.0f;
                o->part[i]->pos.y = -(o->pos.z * o->part[i]->vel.y * 1.0f) / 480.0f;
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

void menu_ui_spawn_24(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_24_scale;
    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_24;
    }
}
