/* @unit 0c02b0dc-0c02b884 -extra=a=400 */
#define OWN_g_game_work
#include "game/globals.h"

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

void logo_spawn_wave_background(void)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 1)) != 0) {
        o->update = logo_tick_wave_background;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = 0.0f;
        o->pos.z = -150.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], g_res_pstone_logo, 2);
        o->part[0]->scale.x = 1.5f;
        o->part[0]->scale.y = 1.5f;
    }
}

void logo_tick_main_logo(register GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = o->count_a = o->count_b = o->count_c = 0;
        break;
    }
    switch (o->sub) {
    case 0:
        o->part[0]->pos.z = 0.0f;
        o->part[1]->pos.x = -264.0f;
        o->part[1]->pos.y = -6.0f;
        o->part[1]->pos.z = 8.0f;
        o->part[1]->scale.x = 1.0f;
        o->part[1]->scale.y = 1.0f;
        o->part[2]->active = 0;
        o->part[2]->pos.x = 0.0f;
        o->part[2]->pos.y = -648.0f;
        o->part[2]->pos.z = 8.0f;
        o->part[2]->scale.x = 3.0f;
        o->part[2]->scale.y = 3.0f;
        o->part[3]->active = 0;
        o->part[3]->pos.x = 0.0f;
        o->part[3]->pos.y = -550.0f;
        o->part[3]->scale.x = 3.0f;
        o->part[3]->scale.y = 3.0f;
        o->pos.x = -559.999939f;
        o->pos.y = 419.999969f;
        o->timer = 60;
        o->sub++;
    case 1:
        o->timer--;
        o->pos.x += 9.33333206f;
        o->pos.y += -6.99999905f;
        o->scale.x = o->scale.y = 0.333333313f + o->timer * 0.049999997f;
        if (o->timer == 1) {
            o->sub++;
            o->step = 0;
            o->timer = 3;
            o->count_a = 2;
            o->pos.x = 0.0f;
            o->pos.y = 0.0f;
            snd_play_se_indexed(31);
            snd_play_se_indexed(32);
        }
        break;
    case 2:
        switch (o->step) {
        case 0:
            o->scale.y = (1.25f - o->timer / 12.0f) * 0.333333313f;
            o->scale.x = (0.75f + o->timer / 12.0f) * 0.333333313f;
            o->timer--;
            if (!o->timer) {
                o->step++;
                o->timer = 3;
            }
            break;
        case 1:
            o->scale.y = (1.0f + o->timer / 12.0f) * 0.333333313f;
            o->scale.x = (1.0f - o->timer / 12.0f) * 0.333333313f;
            o->timer--;
            if (!o->timer) {
                o->step++;
                o->timer = 3;
            }
            break;
        case 2:
            o->scale.y = (0.75f + o->timer / 12.0f) * 0.333333313f;
            o->scale.x = (1.25f - o->timer / 12.0f) * 0.333333313f;
            o->timer--;
            if (!o->timer) {
                o->step++;
                o->timer = 3;
            }
            break;
        case 3:
            o->scale.y = (1.0f - o->timer / 12.0f) * 0.333333313f;
            o->scale.x = (1.0f + o->timer / 12.0f) * 0.333333313f;
            o->timer--;
            if (!o->timer) {
                o->count_a--;
                if (!o->count_a) {
                    o->sub++;
                    o->step = 0;
                    o->timer = 46;
                    o->scale.x = 0.333333313f;
                    o->scale.y = 0.333333313f;
                } else {
                    o->step = 0;
                    o->timer = 3;
                }
            }
            break;
        }
        o->part[1]->rot.z -= 0x20B6;
        break;
    case 3:
        switch (o->step) {
        case 0:
            o->part[1]->rot.z -= (int)(o->timer * 65536.0f / 360.0f);
            o->timer--;
            if (!o->timer) {
                o->step++;
                o->timer = 20;
            }
            break;
        case 1:
            o->part[1]->rot.z += 0x444;
            o->timer--;
            if (!o->timer) {
                o->step++;
                o->timer = 20;
            }
            break;
        case 2:
            o->part[1]->rot.z -= 0x444;
            o->timer--;
            if (!o->timer) {
                o->step = 1;
                o->timer = 20;
            }
            break;
        }
        o->pos.y += 2.0f;
        if (o->pos.y >= 64.0f) {
            o->sub++;
            o->pos.y = 64.0f;
            o->part[2]->active = 1;
            o->part[3]->active = 1;
            o->part[3]->flags = 0x411;
            o->part[3]->color.a = 0.5f;
            o->part[3]->rot.x = 0x4000;
        }
        break;
    case 4:
        switch (o->step) {
        case 0:
            o->part[1]->rot.z -= (int)(o->timer * 65536.0f / 360.0f);
            o->timer--;
            if (!o->timer) {
                o->step++;
                o->timer = 20;
            }
            break;
        case 1:
            o->part[1]->rot.z += 0x444;
            o->timer--;
            if (!o->timer) {
                o->step++;
                o->timer = 20;
            }
            break;
        case 2:
            o->part[1]->rot.z -= 0x444;
            o->timer--;
            if (!o->timer) {
                o->step = 1;
                o->timer = 20;
            }
            break;
        }
        if (g_region_variant == 0 || g_region_variant == 1 || g_region_variant == 2 || g_region_variant == 3) {
            ui_draw_text_stub(k_logo_copyright_lines[0], 86.0f, 432.0f, 0, 0.75f, 1.0f);
        } else {
            ui_draw_text_stub(k_logo_copyright_lines[1], 86.0f, 416.0f, 0, 0.67999995f, 1.0f);
            ui_draw_text_stub(k_txt_copyright_mark_logo, 70.0f, 416.0f, 0, 1.0f, 1.0f);
            ui_draw_text_stub(k_logo_copyright_lines[2], 86.0f, 432.0f, 0, 0.67999995f, 1.0f);
        }
        ui_draw_text_stub(k_txt_copyright_mark_logo, 70.0f, 432.0f, 0, 1.0f, 1.0f);
        o->part[3]->rot.x = (o->part[3]->rot.x + 0x444) & 0xFFFF;
        o->part[3]->color.a = 0.59999996f + math_sin_angle16(o->part[3]->rot.x) * 0.39999998f;
        break;
    }
}

void logo_spawn_main_logo(void)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 4, 0)) != 0) {
        o->update = logo_tick_main_logo;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 31;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < 4; i++) {
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 31;
            obj_part_set_model(o->part[i], g_res_pstone_logo, k_logo_part_models[i]);
        }
    }
}

void logo_set_background_grey(int idx)
{
    g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = k_logo_debug_colors[idx & 7];
}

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
        ui_fade_start(-1, 0, 0, 60);
        break;
    case 1:
        break;
    }
}
