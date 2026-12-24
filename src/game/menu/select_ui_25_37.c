/* @unit 0c0a9d9c-0c0aba84 -macsave=1 -extra=a=400 */
/* Character/stage select UI tasks 25-37: cursor icons, map pins, player panels, READY board. */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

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

/* Shows the row of opponents in the order this character meets them. The row drops in from above;
   before a fight the next opponent's card spins and turns face up. It leaves when the step ends. */
void menu_ui_task_25(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->count_a = obj->count_b;
        if (obj->count_b >= 7) {
            obj->count_b = 7;
        }
        if (obj->count_b < 0) {
            obj->count_b = 0;
        }
        switch (g_game_work[6]) {
        case 2:
            obj->kind = 0;
            break;
        case 3:
        default:
            obj->kind = 1;
            break;
        }
        for (i = 0; i < 8; i++) {
            obj_part_set_model_with_pose(
                obj->part[i], &g_res_csel_ksel,
                k_cpu_opponent_orders[g_csel_side_chars[obj->slot].chara][i] + 58);
            if (i < obj->count_c) {
                obj->part[i]->active = 1;
            }
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->pos = k_menu_ui_task_25_pos[i];
            if (i >= obj->count_a) {
                obj->part[i]->rot.x += ANGLE_180;
            }
            if (!obj->kind) {
                obj->part[obj->count_b]->rot.x = -4187;
            }
        }
    case 1:
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->pos.y = -100.0f;
        case 1:
            obj->pos.y += 10.0f;
            if (obj->pos.y > 0.0f) {
                obj->sub++;
                obj->pos.y = 0.0f;
            }
            break;
        default:
            obj->state++;
            obj->sub = 0;
            if (!obj->kind || obj->count_a > 7) {
                obj->sub = 2;
            }
            break;
        }
        break;
    case 2:
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->timer = 30;
        case 1:
            obj->part[obj->count_b]->rot.x -= 0x1000;
            if (--obj->timer < 0) {
                obj->sub++;
            }
            break;
        default:
            obj->state++;
            obj->sub = 0;
            obj->part[obj->count_b]->rot.x = -4187;
            break;
        }
        break;
    case 3:
        switch (obj->sub) {
        case 0:
            if (g_game_work[7] >= 4) {
                obj->sub++;
            }
            break;
        case 1:
            obj->pos.y -= 10.0f;
            if (obj->pos.y < -100.0f) {
                obj->sub++;
            }
            break;
        default:
            obj->state++;
            obj->sub = 0;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_26(GameObject *owner)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->update = menu_ui_task_26;
        obj->owner = owner;
    }
}

void menu_ui_task_26(GameObject *obj)
{
    OWNED(obj);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &(*(Bytes *)g_res_csel_ssel), 32);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->part[0]->pos = k_menu_ui_task_26_pos;
        obj->pos.y = 120.0f;
        obj->rot.x = 1456;
        menu_ui_spawn_29(obj);
        menu_ui_spawn_27(obj);
    case 1:
        obj->kind = k_csel_announce_names[g_game_state.stage];
        if (obj->owner->count_a < 180) {
            obj->timer = obj->owner->count_a / 2;
        } else {
            obj->timer = (360 - obj->owner->count_a) / 2;
        }
        obj->vel.z = (k_menu_ui_task_26_vel[obj->kind] - obj->part[0]->pos.z) / obj->timer;
        if (ABSDIFF(k_menu_ui_task_26_vel[obj->kind], obj->part[0]->pos.z) > obj->vel.z) {
            obj->part[0]->pos.z += obj->vel.z;
        } else {
            obj->state++;
            obj->part[0]->pos.z = k_menu_ui_task_26_vel[obj->kind];
        }
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] >= 3) {
            obj->state = 99;
        }
        break;
    case 2:
        if (obj->kind != k_csel_announce_names[g_game_state.stage]) {
            obj->state--;
            obj->kind = k_csel_announce_names[g_game_state.stage];
        }
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            obj->state = 99;
        }
        break;
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_27(GameObject *owner)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->update = menu_ui_task_27;
        obj->owner = owner;
    }
}

void menu_ui_task_27(GameObject *obj)
{
    OWNED(obj);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &(*(Bytes *)g_res_csel_ssel), 34);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->scale.y = 0.0f;
        obj->pos.y = 90.0f;
        obj->rot.x = 1456;
        obj->part[0]->rot.x = 0;
        break;
    case 1:
        if (obj->owner->state == 2) {
            obj->part[0]->active = 1;
            obj->part[0]->scale.y += 0.39999998f;
            if (obj->part[0]->scale.y > 2.0f) {
                obj->part[0]->scale.y = 2.0f;
            }
        } else {
            obj->part[0]->active = 0;
            obj->part[0]->scale.y = 0.0f;
        }
        obj->part[0]->pos = obj->owner->part[0]->pos;
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            obj->state++;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_28(void)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->update = menu_ui_task_28;
    }
}

void menu_ui_task_28(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &(*(Bytes *)g_res_csel_ssel), 30);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    case 1:
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            obj->state = 99;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_29(GameObject *owner)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->update = menu_ui_task_29;
        obj->owner = owner;
    }
}

void menu_ui_task_29(GameObject *obj)
{
    OWNED(obj);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], &(*(Bytes *)g_res_csel_ssel), 33);
        obj->part[0]->frame = 0.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->pos = k_menu_ui_task_29_pos;
        obj->vel.z = obj->owner->part[0]->pos.z;
        break;
    case 1:
        obj->acc.z = obj->owner->part[0]->pos.z - obj->vel.z;
        obj->vel.z = obj->owner->part[0]->pos.z;
        obj->rot.y += obj->acc.z * 256.0f;
        obj->rot.y &= ANGLE_MASK;
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            obj->state++;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_30(GameObject *owner)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->update = menu_ui_task_30;
        obj->owner = owner;
    }
}

void menu_ui_task_30(GameObject *obj)
{
    OWNED(obj);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], &(*(Bytes *)g_res_csel_ssel), 31);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->pos = k_menu_ui_task_30_pos;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            obj->part[0]->rot.y &= ANGLE_MASK;
        break;
    case 1:
        obj->part[0]->rot.y = obj->owner->part[0]->rot.y;
        obj->part[0]->rot.y &= ANGLE_MASK;
        if ((*(Bytes *)g_boot_screen_step).b[2] == 2 && (*(Bytes *)g_boot_screen_step).b[3] == 3) {
            obj->state++;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_31(void)
{
    GameObject *obj;

    if ((obj = ui_task_create()) != 0) {
        obj->update = menu_ui_task_31;
        obj->owner = menu_find_cursor_task();
    }
}

/* Highlights the chosen stage's model on the globe: it blinks for ten frames, grows to double size
   and shrinks away, following the globe's angle. */
void menu_ui_task_31(GameObject *obj)
{
    OWNED(obj);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->timer = 10;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &(*(Bytes *)g_res_csel_ssel),
                                     g_game_state.area == 8 ? 8 : 0);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->pos.x = k_menu_ui_task_23_pos[g_game_state.area].x;
        obj->part[0]->pos.y = k_menu_ui_task_23_pos[g_game_state.area].y;
        obj->part[0]->pos.z = k_menu_ui_task_23_pos[g_game_state.area].z;
    case 1:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->sub = 0;
            obj->timer = 20;
        }
        obj->visible ^= 1;
        obj->rot.y = obj->owner->part[0]->rot.y;
        obj->rot.y &= ANGLE_MASK;
        obj->part[0]->rot.y += 256;
        obj->part[0]->rot.y &= ANGLE_MASK;
        break;
    case 2:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->sub = 0;
            obj->timer = 20;
        }
        if (obj->part[0]->scale.x < 2.0f) {
            GROW(obj->part[0]->scale, 0.099999994f);
        }
        if (obj->part[0]->scale.x > 2.0f) {
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 2.0f;
        }
        obj->rot.y = obj->owner->part[0]->rot.y;
        obj->rot.y &= ANGLE_MASK;
        obj->part[0]->rot.y += 256;
        obj->part[0]->rot.y &= ANGLE_MASK;
        break;
    case 3:
        if (--obj->timer <= 0) {
            obj->state++;
            obj->sub = 0;
            obj->timer = 10;
        }
        obj->rot.y = obj->owner->part[0]->rot.y;
        obj->rot.y &= ANGLE_MASK;
        obj->part[0]->rot.y += 256;
        obj->part[0]->rot.y &= ANGLE_MASK;
        if (obj->part[0]->scale.x > 0.0f) {
            SHRINK(obj->part[0]->scale, 0.19999999f);
        }
        if (obj->part[0]->scale.x < 0.0f) {
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 0.0f;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Menu task: model 9 of the stage select, turns with its owner */
void menu_ui_task_stage_select_model9(GameObject *obj)
{
    OWNED(obj);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model_with_pose(obj->part[0], &(*(Bytes *)g_res_csel_ssel), 9);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        break;
    case 1:
        if (obj->owner->state == 2 && obj->owner->sub == 3) {
            obj->state++;
        }
        obj->rot.y = obj->owner->part[0]->rot.y;
        obj->rot.y &= ANGLE_MASK;
        break;
    case 2:
        obj->rot.y = obj->owner->part[0]->rot.y;
        obj->rot.y &= ANGLE_MASK;
        break;
    case 3:
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_32(char slot)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_32_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = slot;
        obj->scale = scale;
        obj->update = menu_ui_task_32;
    }
}

void menu_ui_task_32_layout(GameObject *obj)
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
            obj->part[i]->pos.y = -80.0f;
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

void menu_ui_task_32(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -30.0f;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->vel.x = k_menu_ui_task_14_vel[obj->slot].x;
        obj->vel.y = 0.0f;
        obj->kind = g_players[obj->slot].chara;
        menu_ui_task_32_layout(obj);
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
            obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
            obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
            break;
        case 1:
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_33(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;

    scale = k_menu_ui_spawn_33_scale;
    for (i = 0; i < 2; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->scale = scale;
            obj->update = menu_ui_task_33;
            obj->kind = i;
        }
    }
}

/* Shows a red message board that flies towards the camera, flashes the background and turns white
   before it disappears. */
void menu_ui_task_33(GameObject *obj)
{
    int i;

    if (game_play_is_state_07()) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(obj->part[i], &(*(Bytes *)g_res_font),
                               k_csel_font_boards[obj->kind].model + i);
            obj->part[i]->active = 0;
            obj->part[i]->pos = k_csel_font_boards[obj->kind].pos;
            obj->part[i]->scale = k_csel_font_boards[obj->kind].scale;
            if (i == 0) {
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
                obj->part[i]->color.r = 1.0f;
                obj->part[i]->color.g = 0.0f;
                obj->part[i]->color.b = 0.0f;
            } else {
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
                obj->part[i]->color.r = 1.0f;
                obj->part[i]->color.g = 0.0f;
                obj->part[i]->color.b = 0.0f;
            }
        }
    case 1:
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->timer = 1;
        case 1:
            if (--obj->timer == 0) {
                obj->part[1]->active = 1;
                obj->part[1]->scale.z = 1.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->pos.z -= 0.19999999f;
            obj->part[1]->pos.z -= 0.19999999f;
            if (obj->part[1]->pos.z <= -10.0f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.04f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT | DRAW_ALPHA;
                obj->part[0]->color.a = 1.0f;
                obj->timer = 25;
                obj->sub++;
                menu_ui_spawn_37();
                g_screen_fade_rgb.mode = 1;
                g_screen_fade_rgb.step = 6;
            }
            break;
        case 4:
            obj->part[0]->color.g += 0.04f;
            obj->part[0]->color.b += 0.04f;
            if (--obj->timer == 0) {
                obj->timer = 25;
                obj->sub++;
            }
            break;
        case 5:
            if (--obj->timer == 0) {
                obj->sub++;
            }
            break;
        default:
            break;
        }
        break;
    default:
        obj_destroy(obj);
        return;
    }
}

void menu_ui_spawn_34(GameObject *owner)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_34_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_34;
        obj->owner = owner;
    }
}

void menu_ui_task_34_bind_models(GameObject *obj, char index)
{
    if (index == 0) {
        obj_part_set_model(obj->part[index], &g_res_csel_ksel, 36);
        obj->part[index]->vel.x = 20.0f;
        obj->part[index]->vel.y = 120.0f;
    } else {
        obj_part_set_model(obj->part[index], &g_res_csel_ksel,
                           g_7f2e46[g_select_player_mode - 1].chara + 38);
        obj->part[index]->vel.x = 90.0f;
        obj->part[index]->vel.y = 120.0f;
    }
    obj->part[index]->active = 1;
    obj->part[index]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
    obj->part[index]->scale.x = -(obj->pos.z * 1.0f) / SCREEN_W;
    obj->part[index]->scale.y = -(obj->pos.z * 1.0f) / SCREEN_H;
    obj->part[index]->scale.z = 1.0f;
}

void menu_ui_task_34(GameObject *obj)
{
    ObjPart *unused_part;
    int i;

    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->slot = obj->owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->kind = g_stage_id;
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -60.0f;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->vel.x = 0.0f;
        obj->vel.y = 0.0f;
        menu_ui_task_34_bind_models(obj, 0);
        menu_ui_task_34_bind_models(obj, 1);
        for (i = 0; i < 2; i++) {
            obj->part[i]->pos.x = -(obj->pos.z * obj->part[i]->vel.x * 1.0f) / SCREEN_W;
            obj->part[i]->pos.y = -(obj->pos.z * obj->part[i]->vel.y * 1.0f) / SCREEN_H;
        }
        obj->pos.x = -(obj->pos.z * obj->vel.x * 1.0f) / SCREEN_W;
        obj->pos.y = -(obj->pos.z * obj->vel.y * 1.0f) / SCREEN_H;
    case 1:
        if (obj->owner->sub >= 3) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_35(char slot)
{
    Vec3 scale;
    GameObject *obj;

    scale = k_menu_ui_spawn_35_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 6, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_35;
        obj->slot = slot;
    }
}

void menu_ui_task_35(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->timer = 10;
        obj->count_a = 0;
        obj->count_b = 0;
        obj->count_c = 0;
        for (i = 0; i < 6; i++) {
            obj_part_set_model_with_pose(obj->part[i], &(*(Bytes *)g_res_csel_ssel),
                                         k_menu_ui_task35_models[i]);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj->part[i]->pos = k_menu_ui_task_35_pos[obj->slot][i];
        }
    case 1:
        if (g_game_work[6] >= 2) {
            obj->state++;
        }
        obj->count_a++;
        if ((obj->count_a % 5) == 0) {
            obj->count_b ^= 1;
        }
        if (obj->count_b) {
            obj->part[1]->active = 0;
            obj->part[4]->active = 0;
            obj->part[2]->active = 1;
            obj->part[3]->active = 1;
        } else {
            obj->part[1]->active = 1;
            obj->part[4]->active = 1;
            obj->part[2]->active = 0;
            obj->part[3]->active = 0;
        }
        if ((obj->count_a % 10) == 0) {
            obj->count_c ^= 1;
        }
        if (obj->count_c) {
            obj->part[0]->rot.z = -5461;
        } else {
            obj->part[0]->rot.z = 5461;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_36(signed char kind)
{
    GameObject *obj;
    Vec3 scale;

    scale = k_menu_ui_spawn_36_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, kind, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_36;
        obj->count_b = kind;
    }
}

/* Puts a mark on each beaten opponent in the row. The newest one shrinks onto its card. It moves
   in and out with the row (menu_ui_task_25). */
void menu_ui_task_36(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        switch (g_game_work[6]) {
        case 2:
            obj->kind = 0;
            break;
        case 3:
        default:
            obj->kind = 1;
            break;
        }
        for (i = 0; i < obj->count_b; i++) {
            obj_part_set_model_with_pose(obj->part[i], &g_res_csel_ksel, 68);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj->part[i]->pos = k_menu_ui_task_25_pos[i];
        }
        if (!obj->kind) {
            obj->part[obj->count_b - 1]->active = 0;
            obj->part[obj->count_b - 1]->scale.x = 2.0f;
            obj->part[obj->count_b - 1]->scale.y = 2.0f;
        }
    case 1:
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->pos.y = -100.0f;
        case 1:
            obj->pos.y += 10.0f;
            if (obj->pos.y > 0.0f) {
                obj->sub++;
                obj->pos.y = 0.0f;
            }
            break;
        default:
            goto next_phase;
        }
        break;
    case 2:
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->count_a = 30;
        case 1:
            if (!obj->kind) {
                obj->part[obj->count_b - 1]->active = 1;
                obj->part[obj->count_b - 1]->scale.x -= 0.099999994f;
                obj->part[obj->count_b - 1]->scale.y -= 0.099999994f;
                if (obj->part[obj->count_b - 1]->scale.x <= 1.0f) {
                    obj->part[obj->count_b - 1]->scale.x = 1.0f;
                }
                if (obj->part[obj->count_b - 1]->scale.y <= 1.0f) {
                    obj->part[obj->count_b - 1]->scale.y = 1.0f;
                }
            }
            if (--obj->count_a < 0) {
                obj->sub++;
            }
            break;
        default:
            obj->state++;
            obj->sub = 0;
            obj->part[obj->count_b - 1]->rot.x = -4187;
            break;
        }
        break;
    case 3:
        switch (obj->sub) {
        case 0:
            if (g_game_work[7] >= 4) {
                obj->sub++;
            }
            break;
        case 1:
            obj->pos.y -= 10.0f;
            if (obj->pos.y < -100.0f) {
                obj->sub++;
            }
            break;
        default:
        next_phase:
            obj->state++;
            obj->sub = 0;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void menu_ui_spawn_37(void)
{
    GameObject *obj;
    Vec3 scale;

    scale = k_menu_ui_spawn_37_scale;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->scale = scale;
        obj->update = menu_ui_task_37;
    }
}

void menu_ui_task_37(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], &g_res_csel_ksel, 4);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        obj->part[0]->pos.x = 0.0f;
        obj->part[0]->pos.y = 0.0f;
        obj->part[0]->pos.z = -20.0000095f;
        obj->part[0]->pos.x = -(obj->part[0]->pos.z * obj->part[0]->pos.x * 1.0f) / SCREEN_W;
        obj->part[0]->pos.y = -(obj->part[0]->pos.z * obj->part[0]->pos.y * 1.0f) / SCREEN_H;
        obj->part[0]->scale.x = -(obj->part[0]->pos.z * 1.0f) / SCREEN_W;
        obj->part[0]->scale.y = -(obj->part[0]->pos.z * 1.0f) / SCREEN_H;
        obj->part[0]->scale.z = 1.0f;
        break;
    case 1:
        return;
    default:
        obj_destroy(obj);
        return;
    }
}
