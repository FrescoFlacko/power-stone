/* @unit 0c02b0dc-0c02b884 -extra=a=400 */
/* Attract sequence: the Power Stone logo screen */
#define OWN_g_game_work
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    int f0;
    unsigned char st[10];
    short w[6];
} GameWorkView;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern void snd_play_se_indexed(int id);
extern void ui_draw_text_stub(char *text, float x, float y, int mode, float sx, float sy);
extern float math_sin_angle16(int a);
extern void ui_fade_start(int a, int b, int c, int d);
extern void logo_tick_wave_background(GameObject *o);
extern unsigned int g_screen_fade_rgb[3];
extern GameWorkView g_game_work;

/* Spawns the waving logo background */
void logo_spawn_wave_background(void)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 1)) != 0) {
        obj->update = logo_tick_wave_background;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = 0.0f;
        obj->pos.z = -150.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0], g_res_pstone_logo, 2);
        obj->part[0]->scale.x = 1.5f;
        obj->part[0]->scale.y = 1.5f;
    }
}

/* Animates the game logo: flies in, bounces, then shows its parts */
void logo_tick_main_logo(register GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = obj->count_a = obj->count_b = obj->count_c = 0;
        break;
    }
    switch (obj->sub) {
    case 0:
        obj->part[0]->pos.z = 0.0f;
        obj->part[1]->pos.x = -264.0f;
        obj->part[1]->pos.y = -6.0f;
        obj->part[1]->pos.z = 8.0f;
        obj->part[1]->scale.x = 1.0f;
        obj->part[1]->scale.y = 1.0f;
        obj->part[2]->active = 0;
        obj->part[2]->pos.x = 0.0f;
        obj->part[2]->pos.y = -648.0f;
        obj->part[2]->pos.z = 8.0f;
        obj->part[2]->scale.x = 3.0f;
        obj->part[2]->scale.y = 3.0f;
        obj->part[3]->active = 0;
        obj->part[3]->pos.x = 0.0f;
        obj->part[3]->pos.y = -550.0f;
        obj->part[3]->scale.x = 3.0f;
        obj->part[3]->scale.y = 3.0f;
        obj->pos.x = -559.999939f;
        obj->pos.y = 419.999969f;
        obj->timer = 60;
        obj->sub++;
    case 1:
        obj->timer--;
        obj->pos.x += 9.33333206f;
        obj->pos.y += -6.99999905f;
        obj->scale.x = obj->scale.y = 0.333333313f + obj->timer * 0.049999997f;
        if (obj->timer == 1) {
            obj->sub++;
            obj->step = 0;
            obj->timer = 3;
            obj->count_a = 2;
            obj->pos.x = 0.0f;
            obj->pos.y = 0.0f;
            snd_play_se_indexed(31);
            snd_play_se_indexed(32);
        }
        break;
    case 2:
        switch (obj->step) {
        case 0:
            obj->scale.y = (1.25f - obj->timer / 12.0f) * 0.333333313f;
            obj->scale.x = (0.75f + obj->timer / 12.0f) * 0.333333313f;
            obj->timer--;
            if (!obj->timer) {
                obj->step++;
                obj->timer = 3;
            }
            break;
        case 1:
            obj->scale.y = (1.0f + obj->timer / 12.0f) * 0.333333313f;
            obj->scale.x = (1.0f - obj->timer / 12.0f) * 0.333333313f;
            obj->timer--;
            if (!obj->timer) {
                obj->step++;
                obj->timer = 3;
            }
            break;
        case 2:
            obj->scale.y = (0.75f + obj->timer / 12.0f) * 0.333333313f;
            obj->scale.x = (1.25f - obj->timer / 12.0f) * 0.333333313f;
            obj->timer--;
            if (!obj->timer) {
                obj->step++;
                obj->timer = 3;
            }
            break;
        case 3:
            obj->scale.y = (1.0f - obj->timer / 12.0f) * 0.333333313f;
            obj->scale.x = (1.0f + obj->timer / 12.0f) * 0.333333313f;
            obj->timer--;
            if (!obj->timer) {
                obj->count_a--;
                if (!obj->count_a) {
                    obj->sub++;
                    obj->step = 0;
                    obj->timer = 46;
                    obj->scale.x = 0.333333313f;
                    obj->scale.y = 0.333333313f;
                } else {
                    obj->step = 0;
                    obj->timer = 3;
                }
            }
            break;
        }
        obj->part[1]->rot.z -= 0x20B6;
        break;
    case 3:
        switch (obj->step) {
        case 0:
            obj->part[1]->rot.z -= (int)(obj->timer * ANGLE_TURN / DEGREES_TURN);
            obj->timer--;
            if (!obj->timer) {
                obj->step++;
                obj->timer = 20;
            }
            break;
        case 1:
            obj->part[1]->rot.z += 0x444;
            obj->timer--;
            if (!obj->timer) {
                obj->step++;
                obj->timer = 20;
            }
            break;
        case 2:
            obj->part[1]->rot.z -= 0x444;
            obj->timer--;
            if (!obj->timer) {
                obj->step = 1;
                obj->timer = 20;
            }
            break;
        }
        obj->pos.y += 2.0f;
        if (obj->pos.y >= 64.0f) {
            obj->sub++;
            obj->pos.y = 64.0f;
            obj->part[2]->active = 1;
            obj->part[3]->active = 1;
            obj->part[3]->flags = DRAW_POS | DRAW_SCALE | DRAW_ALPHA;
            obj->part[3]->color.a = 0.5f;
            obj->part[3]->rot.x = ANGLE_90;
        }
        break;
    case 4:
        switch (obj->step) {
        case 0:
            obj->part[1]->rot.z -= (int)(obj->timer * ANGLE_TURN / DEGREES_TURN);
            obj->timer--;
            if (!obj->timer) {
                obj->step++;
                obj->timer = 20;
            }
            break;
        case 1:
            obj->part[1]->rot.z += 0x444;
            obj->timer--;
            if (!obj->timer) {
                obj->step++;
                obj->timer = 20;
            }
            break;
        case 2:
            obj->part[1]->rot.z -= 0x444;
            obj->timer--;
            if (!obj->timer) {
                obj->step = 1;
                obj->timer = 20;
            }
            break;
        }
        if (g_region_variant == 0 || g_region_variant == 1 || g_region_variant == 2 ||
            g_region_variant == 3) {
            ui_draw_text_stub(k_logo_copyright_lines[0], 86.0f, 432.0f, 0, 0.75f, 1.0f);
        } else {
            ui_draw_text_stub(k_logo_copyright_lines[1], 86.0f, 416.0f, 0, 0.67999995f, 1.0f);
            ui_draw_text_stub(k_txt_copyright_mark_logo, 70.0f, 416.0f, 0, 1.0f, 1.0f);
            ui_draw_text_stub(k_logo_copyright_lines[2], 86.0f, 432.0f, 0, 0.67999995f, 1.0f);
        }
        ui_draw_text_stub(k_txt_copyright_mark_logo, 70.0f, 432.0f, 0, 1.0f, 1.0f);
        obj->part[3]->rot.x = (obj->part[3]->rot.x + 0x444) & ANGLE_MASK;
        obj->part[3]->color.a = 0.59999996f + math_sin_angle16(obj->part[3]->rot.x) * 0.39999998f;
        break;
    }
}

/* Spawns the four-part game logo */
void logo_spawn_main_logo(void)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 4, 0)) != 0) {
        obj->update = logo_tick_main_logo;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < 4; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(obj->part[i], g_res_pstone_logo, k_logo_part_models[i]);
        }
    }
}

/* Sets the logo background to one of eight grey levels */
void logo_set_background_grey(int idx)
{
    g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] =
        k_logo_debug_colors[idx & 7];
}

/* Starts the logo screen objects and the fade-in */
void logo_screen_update(void)
{
    switch (g_game_work.st[4]) {
    case 0:
        g_game_work.st[4]++;
        g_game_work.st[5] = g_game_work.st[6] = 0;
        g_game_work.w[3] = g_game_work.w[4] = g_game_work.w[5] = 0;
        logo_spawn_wave_background();
        logo_spawn_main_logo();
        logo_set_background_grey(0);
        ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_IN, 60);
        break;
    case 1:
        break;
    }
}
