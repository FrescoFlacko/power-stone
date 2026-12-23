/* @unit 0c0a9d9c-0c0aba84 -macsave=1 -extra=a=400 */
/* Character/stage select UI tasks 25-37: cursor icons, map pins, player panels, READY board. */
#include "game/game.h"

typedef struct {
    signed char chara;
    char p01[119];
} SelectSide;
typedef struct {
    int color[5];
    signed char mode; /* 0x14 */
    signed char step; /* 0x15 */
} FadeRgb;
typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model;
} FontBoard;
extern unsigned char g_game_work[16];
extern GameState g_game_state;
extern FadeRgb g_screen_fade_rgb;
extern Fighter g_players[2];
typedef struct {
    unsigned char b[4];
} Bytes;
extern unsigned char g_boot_screen_step[1];
extern unsigned char g_region_variant;
extern SelectSide g_csel_side_chars[2];
extern SelectSide g_7f2e46[2];
extern unsigned char g_select_player_mode;
extern signed char g_stage_id;
extern char g_res_csel_ssel[];
extern Bytes g_res_csel_ksel;
extern char g_res_font[];
extern signed char k_csel_announce_names[];
extern signed char k_cpu_opponent_orders[14][9];
extern Vec3 k_menu_ui_task14_target_pos[2];
extern Vec3 k_menu_ui_task_14_vel[2];
extern Vec3 k_menu_ui_task_26_pos;
extern Vec3 k_menu_ui_task_29_pos;
extern Vec3 k_menu_ui_task_30_pos;
extern float k_menu_ui_task_26_vel[11];
extern Vec3 k_menu_ui_task_23_pos[11];
extern Vec3 k_menu_ui_task_25_pos[10];
extern Vec3 k_menu_ui_spawn_32_scale;
extern Vec3 k_menu_ui_spawn_33_scale;
extern FontBoard k_csel_font_boards[2];
extern Vec3 k_menu_ui_spawn_34_scale;
extern Vec3 k_menu_ui_task_35_pos[3][6];
extern Vec3 k_menu_ui_spawn_35_scale;
extern Vec3 k_menu_ui_spawn_36_scale;
extern Vec3 k_menu_ui_spawn_37_scale;
extern signed char k_menu_ui_task35_models[];
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern GameObject *ui_task_create(void);
extern GameObject *menu_find_cursor_task(void);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void obj_part_set_model_with_pose(ObjPart *p, void *res, int id);
extern int game_play_is_state_07(void);

#define OWNED(o)           \
    if ((o)->owner == 0) { \
        obj_destroy(o);    \
        return;            \
    }
#define ABSDIFF(a, b) ((a) - (b) < 0 ? (b) - (a) : (a) - (b))
#define GROW(v, d) \
    (v).x += (d);  \
    (v).y += (d);  \
    (v).z += (d)
#define SHRINK(v, d) \
    (v).x -= (d);    \
    (v).y -= (d);    \
    (v).z -= (d)

void menu_ui_task_26(GameObject *o);
void menu_ui_spawn_27(GameObject *owner);
void menu_ui_task_27(GameObject *o);
void menu_ui_task_28(GameObject *o);
void menu_ui_spawn_29(GameObject *owner);
void menu_ui_task_29(GameObject *o);
void menu_ui_task_30(GameObject *o);
void menu_ui_task_31(GameObject *o);
void menu_ui_task_32(GameObject *o);
void menu_ui_task_33(GameObject *o);
void menu_ui_task_34(GameObject *o);
void menu_ui_task_35(GameObject *o);
void menu_ui_task_36(GameObject *o);
void menu_ui_spawn_37(void);
void menu_ui_task_37(GameObject *o);

void menu_ui_task_25(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->count_a = o->count_b;
        if (o->count_b >= 7) {
            o->count_b = 7;
        }
        if (o->count_b < 0) {
            o->count_b = 0;
        }
        switch (g_game_work[6]) {
        case 2:
            o->kind = 0;
            break;
        case 3:
        default:
            o->kind = 1;
            break;
        }
        for (i = 0; i < 8; i++) {
            obj_part_set_model_with_pose(o->part[i], &g_res_csel_ksel,
                         k_cpu_opponent_orders[g_csel_side_chars[o->slot].chara][i] + 58);
            if (i < o->count_c) {
                o->part[i]->active = 1;
            }
            o->part[i]->flags = 15;
            o->part[i]->pos = k_menu_ui_task_25_pos[i];
            if (i >= o->count_a) {
                o->part[i]->rot.x += 0x8000;
            }
            if (!o->kind) {
                o->part[o->count_b]->rot.x = -4187;
            }
        }
    case 1:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->pos.y = -100.0f;
        case 1:
            o->pos.y += 10.0f;
            if (o->pos.y > 0.0f) {
                o->sub++;
                o->pos.y = 0.0f;
            }
            break;
        default:
            o->state++;
            o->sub = 0;
            if (!o->kind || o->count_a > 7) {
                o->sub = 2;
            }
            break;
        }
        break;
    case 2:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->timer = 30;
        case 1:
            o->part[o->count_b]->rot.x -= 0x1000;
            if (--o->timer < 0) {
                o->sub++;
            }
            break;
        default:
            o->state++;
            o->sub = 0;
            o->part[o->count_b]->rot.x = -4187;
            break;
        }
        break;
    case 3:
        switch (o->sub) {
        case 0:
            if (g_game_work[7] >= 4) {
                o->sub++;
            }
            break;
        case 1:
            o->pos.y -= 10.0f;
            if (o->pos.y < -100.0f) {
                o->sub++;
            }
            break;
        default:
            o->state++;
            o->sub = 0;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_26(GameObject *owner)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->update = menu_ui_task_26;
        o->owner = owner;
    }
}

void menu_ui_task_26(GameObject *o)
{
    OWNED(o);
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &(*(Bytes *)g_res_csel_ssel), 32);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->part[0]->pos = k_menu_ui_task_26_pos;
        o->pos.y = 120.0f;
        o->rot.x = 1456;
        menu_ui_spawn_29(o);
        menu_ui_spawn_27(o);
    case 1:
        o->kind = k_csel_announce_names[g_game_state.stage];
        if (o->owner->count_a < 180) {
            o->timer = o->owner->count_a / 2;
        } else {
            o->timer = (360 - o->owner->count_a) / 2;
        }
        o->vel.z = (k_menu_ui_task_26_vel[o->kind] - o->part[0]->pos.z) / o->timer;
        if (ABSDIFF(k_menu_ui_task_26_vel[o->kind], o->part[0]->pos.z) > o->vel.z) {
            o->part[0]->pos.z += o->vel.z;
        } else {
            o->state++;
            o->part[0]->pos.z = k_menu_ui_task_26_vel[o->kind];
        }
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] >= 3) {
            o->state = 99;
        }
        break;
    case 2:
        if (o->kind != k_csel_announce_names[g_game_state.stage]) {
            o->state--;
            o->kind = k_csel_announce_names[g_game_state.stage];
        }
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            o->state = 99;
        }
        break;
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_27(GameObject *owner)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->update = menu_ui_task_27;
        o->owner = owner;
    }
}

void menu_ui_task_27(GameObject *o)
{
    OWNED(o);
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &(*(Bytes *)g_res_csel_ssel), 34);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->part[0]->scale.y = 0.0f;
        o->pos.y = 90.0f;
        o->rot.x = 1456;
        o->part[0]->rot.x = 0;
        break;
    case 1:
        if (o->owner->state == 2) {
            o->part[0]->active = 1;
            o->part[0]->scale.y += 0.39999998f;
            if (o->part[0]->scale.y > 2.0f) {
                o->part[0]->scale.y = 2.0f;
            }
        } else {
            o->part[0]->active = 0;
            o->part[0]->scale.y = 0.0f;
        }
        o->part[0]->pos = o->owner->part[0]->pos;
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            o->state++;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_28(void)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->update = menu_ui_task_28;
    }
}

void menu_ui_task_28(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &(*(Bytes *)g_res_csel_ssel), 30);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    case 1:
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            o->state = 99;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_29(GameObject *owner)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->update = menu_ui_task_29;
        o->owner = owner;
    }
}

void menu_ui_task_29(GameObject *o)
{
    OWNED(o);
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model(o->part[0], &(*(Bytes *)g_res_csel_ssel), 33);
        o->part[0]->frame = 0.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->pos = k_menu_ui_task_29_pos;
        o->vel.z = o->owner->part[0]->pos.z;
        break;
    case 1:
        o->acc.z = o->owner->part[0]->pos.z - o->vel.z;
        o->vel.z = o->owner->part[0]->pos.z;
        o->rot.y += o->acc.z * 256.0f;
        o->rot.y &= 0xFFFF;
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            o->state++;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_30(GameObject *owner)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->update = menu_ui_task_30;
        o->owner = owner;
    }
}

void menu_ui_task_30(GameObject *o)
{
    OWNED(o);
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model(o->part[0], &(*(Bytes *)g_res_csel_ssel), 31);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->pos = k_menu_ui_task_30_pos;
        if (0U)
            o->part[0]->rot.y &= 0xFFFF;
        break;
    case 1:
        o->part[0]->rot.y = o->owner->part[0]->rot.y;
        o->part[0]->rot.y &= 0xFFFF;
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            o->state++;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_31(void)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->update = menu_ui_task_31;
        o->owner = menu_find_cursor_task();
    }
}

void menu_ui_task_31(GameObject *o)
{
    OWNED(o);
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &(*(Bytes *)g_res_csel_ssel), g_game_state.area == 8 ? 8 : 0);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->part[0]->pos.x = k_menu_ui_task_23_pos[g_game_state.area].x;
        o->part[0]->pos.y = k_menu_ui_task_23_pos[g_game_state.area].y;
        o->part[0]->pos.z = k_menu_ui_task_23_pos[g_game_state.area].z;
    case 1:
        if (--o->timer <= 0) {
            o->state++;
            o->sub = 0;
            o->timer = 20;
        }
        o->visible ^= 1;
        o->rot.y = o->owner->part[0]->rot.y;
        o->rot.y &= 0xFFFF;
        o->part[0]->rot.y += 256;
        o->part[0]->rot.y &= 0xFFFF;
        break;
    case 2:
        if (--o->timer <= 0) {
            o->state++;
            o->sub = 0;
            o->timer = 20;
        }
        if (o->part[0]->scale.x < 2.0f) {
            GROW(o->part[0]->scale, 0.099999994f);
        }
        if (o->part[0]->scale.x > 2.0f) {
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 2.0f;
        }
        o->rot.y = o->owner->part[0]->rot.y;
        o->rot.y &= 0xFFFF;
        o->part[0]->rot.y += 256;
        o->part[0]->rot.y &= 0xFFFF;
        break;
    case 3:
        if (--o->timer <= 0) {
            o->state++;
            o->sub = 0;
            o->timer = 10;
        }
        o->rot.y = o->owner->part[0]->rot.y;
        o->rot.y &= 0xFFFF;
        o->part[0]->rot.y += 256;
        o->part[0]->rot.y &= 0xFFFF;
        if (o->part[0]->scale.x > 0.0f) {
            SHRINK(o->part[0]->scale, 0.19999999f);
        }
        if (o->part[0]->scale.x < 0.0f) {
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 0.0f;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_stage_select_model9(GameObject *o)
{
    OWNED(o);
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &(*(Bytes *)g_res_csel_ssel), 9);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        break;
    case 1:
        if (o->owner->state == 2 && o->owner->sub == 3) {
            o->state++;
        }
        o->rot.y = o->owner->part[0]->rot.y;
        o->rot.y &= 0xFFFF;
        break;
    case 2:
        o->rot.y = o->owner->part[0]->rot.y;
        o->rot.y &= 0xFFFF;
        break;
    case 3:
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_32(char id)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_32_scale;
    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = id;
        o->scale = scale;
        o->update = menu_ui_task_32;
    }
}

void menu_ui_task_32_layout(GameObject *o)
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
            o->part[i]->pos.y = -80.0f;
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

void menu_ui_task_32(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -30.0f;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        o->vel.x = k_menu_ui_task_14_vel[o->slot].x;
        o->vel.y = 0.0f;
        o->kind = g_players[o->slot].chara;
        menu_ui_task_32_layout(o);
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
            o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
            o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 480.0f;
            break;
        case 1:
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_33(void)
{
    Vec3 scale;
    GameObject *o;
    int i;

    scale = k_menu_ui_spawn_33_scale;
    for (i = 0; i < 2; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->scale = scale;
            o->update = menu_ui_task_33;
            o->kind = i;
        }
    }
}

void menu_ui_task_33(GameObject *o)
{
    int i;

    if (game_play_is_state_07()) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(o->part[i], &(*(Bytes *)g_res_font),
                               k_csel_font_boards[o->kind].model + i);
            o->part[i]->active = 0;
            o->part[i]->pos = k_csel_font_boards[o->kind].pos;
            o->part[i]->scale = k_csel_font_boards[o->kind].scale;
            if (i == 0) {
                o->part[i]->flags = 0x31F;
                o->part[i]->color.r = 1.0f;
                o->part[i]->color.g = 0.0f;
                o->part[i]->color.b = 0.0f;
            } else {
                o->part[i]->flags = 0x31F;
                o->part[i]->color.r = 1.0f;
                o->part[i]->color.g = 0.0f;
                o->part[i]->color.b = 0.0f;
            }
        }
    case 1:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->timer = 1;
        case 1:
            if (--o->timer == 0) {
                o->part[1]->active = 1;
                o->part[1]->scale.z = 1.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.z -= 0.19999999f;
            o->part[1]->pos.z -= 0.19999999f;
            if (o->part[1]->pos.z <= -10.0f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->scale.z -= 0.04f;
            if (o->part[1]->scale.z < 0.0f) {
                o->part[0]->flags = 0x71F;
                o->part[0]->color.a = 1.0f;
                o->timer = 25;
                o->sub++;
                menu_ui_spawn_37();
                g_screen_fade_rgb.mode = 1;
                g_screen_fade_rgb.step = 6;
            }
            break;
        case 4:
            o->part[0]->color.g += 0.04f;
            o->part[0]->color.b += 0.04f;
            if (--o->timer == 0) {
                o->timer = 25;
                o->sub++;
            }
            break;
        case 5:
            if (--o->timer == 0) {
                o->sub++;
            }
            break;
        default:
            break;
        }
        break;
    default:
        obj_destroy(o);
        return;
    }
}

void menu_ui_spawn_34(GameObject *owner)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_34_scale;
    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_34;
        o->owner = owner;
    }
}

void menu_ui_task_34_bind_models(GameObject *o, char n)
{
    if (n == 0) {
        obj_part_set_model(o->part[n], &g_res_csel_ksel, 36);
        o->part[n]->vel.x = 20.0f;
        o->part[n]->vel.y = 120.0f;
    } else {
        obj_part_set_model(o->part[n], &g_res_csel_ksel,
                           g_7f2e46[g_select_player_mode - 1].chara + 38);
        o->part[n]->vel.x = 90.0f;
        o->part[n]->vel.y = 120.0f;
    }
    o->part[n]->active = 1;
    o->part[n]->flags = 0x11F;
    o->part[n]->scale.x = -(o->pos.z * 1.0f) / 640.0f;
    o->part[n]->scale.y = -(o->pos.z * 1.0f) / 480.0f;
    o->part[n]->scale.z = 1.0f;
}

void menu_ui_task_34(GameObject *o)
{
    ObjPart *p;
    int i;

    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->slot = o->owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->kind = g_stage_id;
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -60.0f;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        o->vel.x = 0.0f;
        o->vel.y = 0.0f;
        menu_ui_task_34_bind_models(o, 0);
        menu_ui_task_34_bind_models(o, 1);
        for (i = 0; i < 2; i++) {
            o->part[i]->pos.x = -(o->pos.z * o->part[i]->vel.x * 1.0f) / 640.0f;
            o->part[i]->pos.y = -(o->pos.z * o->part[i]->vel.y * 1.0f) / 480.0f;
        }
        o->pos.x = -(o->pos.z * o->vel.x * 1.0f) / 640.0f;
        o->pos.y = -(o->pos.z * o->vel.y * 1.0f) / 480.0f;
    case 1:
        if (o->owner->sub >= 3) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_35(char id)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_35_scale;
    if ((o = obj_create(5, 1, 6, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_35;
        o->slot = id;
    }
}

void menu_ui_task_35(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 0x1F;
        o->prio = 25;
        o->timer = 10;
        o->count_a = 0;
        o->count_b = 0;
        o->count_c = 0;
        for (i = 0; i < 6; i++) {
            obj_part_set_model_with_pose(o->part[i], &(*(Bytes *)g_res_csel_ssel), k_menu_ui_task35_models[i]);
            o->part[i]->active = 1;
            o->part[i]->flags = 0x1F;
            o->part[i]->pos = k_menu_ui_task_35_pos[o->slot][i];
        }
    case 1:
        if (g_game_work[6] >= 2) {
            o->state++;
        }
        o->count_a++;
        if ((o->count_a % 5) == 0) {
            o->count_b ^= 1;
        }
        if (o->count_b) {
            o->part[1]->active = 0;
            o->part[4]->active = 0;
            o->part[2]->active = 1;
            o->part[3]->active = 1;
        } else {
            o->part[1]->active = 1;
            o->part[4]->active = 1;
            o->part[2]->active = 0;
            o->part[3]->active = 0;
        }
        if ((o->count_a % 10) == 0) {
            o->count_c ^= 1;
        }
        if (o->count_c) {
            o->part[0]->rot.z = -5461;
        } else {
            o->part[0]->rot.z = 5461;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_36(signed char kind)
{
    GameObject *o;
    Vec3 s;

    s = k_menu_ui_spawn_36_scale;
    if ((o = obj_create(5, 1, kind, 0)) != 0) {
        o->active = 1;
        o->scale = s;
        o->update = menu_ui_task_36;
        o->count_b = kind;
    }
}

void menu_ui_task_36(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 0x0F;
        o->prio = 25;
        switch (g_game_work[6]) {
        case 2:
            o->kind = 0;
            break;
        case 3:
        default:
            o->kind = 1;
            break;
        }
        for (i = 0; i < o->count_b; i++) {
            obj_part_set_model_with_pose(o->part[i], &g_res_csel_ksel, 68);
            o->part[i]->active = 1;
            o->part[i]->flags = 0x1F;
            o->part[i]->pos = k_menu_ui_task_25_pos[i];
        }
        if (!o->kind) {
            o->part[o->count_b - 1]->active = 0;
            o->part[o->count_b - 1]->scale.x = 2.0f;
            o->part[o->count_b - 1]->scale.y = 2.0f;
        }
    case 1:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->pos.y = -100.0f;
        case 1:
            o->pos.y += 10.0f;
            if (o->pos.y > 0.0f) {
                o->sub++;
                o->pos.y = 0.0f;
            }
            break;
        default:
            goto next_phase;
        }
        break;
    case 2:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->count_a = 30;
        case 1:
            if (!o->kind) {
                o->part[o->count_b - 1]->active = 1;
                o->part[o->count_b - 1]->scale.x -= 0.099999994f;
                o->part[o->count_b - 1]->scale.y -= 0.099999994f;
                if (o->part[o->count_b - 1]->scale.x <= 1.0f) {
                    o->part[o->count_b - 1]->scale.x = 1.0f;
                }
                if (o->part[o->count_b - 1]->scale.y <= 1.0f) {
                    o->part[o->count_b - 1]->scale.y = 1.0f;
                }
            }
            if (--o->count_a < 0) {
                o->sub++;
            }
            break;
        default:
            o->state++;
            o->sub = 0;
            o->part[o->count_b - 1]->rot.x = -4187;
            break;
        }
        break;
    case 3:
        switch (o->sub) {
        case 0:
            if (g_game_work[7] >= 4) {
                o->sub++;
            }
            break;
        case 1:
            o->pos.y -= 10.0f;
            if (o->pos.y < -100.0f) {
                o->sub++;
            }
            break;
        default:
        next_phase:
            o->state++;
            o->sub = 0;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_37(void)
{
    GameObject *o;
    Vec3 s;

    s = k_menu_ui_spawn_37_scale;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->scale = s;
        o->update = menu_ui_task_37;
    }
}

void menu_ui_task_37(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->flags = 0x1F;
        o->prio = 25;
        obj_part_set_model(o->part[0], &g_res_csel_ksel, 4);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x11F;
        o->part[0]->pos.x = 0.0f;
        o->part[0]->pos.y = 0.0f;
        o->part[0]->pos.z = -20.0000095f;
        o->part[0]->pos.x = -(o->part[0]->pos.z * o->part[0]->pos.x * 1.0f) / 640.0f;
        o->part[0]->pos.y = -(o->part[0]->pos.z * o->part[0]->pos.y * 1.0f) / 480.0f;
        o->part[0]->scale.x = -(o->part[0]->pos.z * 1.0f) / 640.0f;
        o->part[0]->scale.y = -(o->part[0]->pos.z * 1.0f) / 480.0f;
        o->part[0]->scale.z = 1.0f;
        break;
    case 1:
        return;
    default:
        obj_destroy(o);
        return;
    }
}
