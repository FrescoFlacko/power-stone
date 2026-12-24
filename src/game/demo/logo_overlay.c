/* @unit 0c02bb32-0c02ca74 @fill 00 -extra=a=400 -macsave=1 */
/* Option menu objects: the logo frame and the option wheel. */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char p00[3];
    signed char st3[3]; /* 0x03 */
    char p06[3];
    signed char prev; /* 0x09 */
    signed char st[6]; /* 0x0A, [5] wheel ready */
    char p10[4];
    signed char cursor; /* 0x14 */
    signed char reels; /* 0x15 six entries instead of five */
    signed char start; /* 0x16 */
    signed char turn; /* 0x17 1 forward, 2 backward */
} OptionWork;
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern float math_sin_angle16(int a);
extern void snd_play_se_indexed(int n);
extern void title_tick_overlay(GameObject *o);
extern void ui_draw_text_stub(char *text, float x, float y, int mode, float sx, float sy);
extern OptionWork g_menu_option_work;
extern int g_screen_fade_rgb[3];
extern void obj_part_change_model(ObjPart *, void *, int);
extern void title_tick_logo(GameObject *o);
void title_tick_menu_reel(GameObject *o);
extern void ui_fade_start(int, int, int, int);

void logo_spawn_overlay(float alpha)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 1)) != 0) {
        obj->update = title_tick_overlay;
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
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[0], g_res_pstone_logo, 2);
        obj->part[0]->scale.x = 1.5f;
        obj->part[0]->scale.y = 1.5f;
        obj->part[0]->color.a = alpha;
        obj->part[1]->active = 0;
        obj->part[1]->timer = 0;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[1], g_res_pstone_logo, 6);
        obj->part[1]->color.a = 0.0f;
        obj->part[1]->scale.x = 1.5f;
        obj->part[1]->scale.y = 1.5f;
    }
}

/* Swings the second logo part back and forth */
void title_tick_logo_swing(GameObject *obj)
{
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
}

/* Draws the copyright lines for the region */
void title_draw_copyright_text(GameObject *obj)
{
    if (g_region_variant == 0 || g_region_variant == 1 || g_region_variant == 2 ||
        g_region_variant == 3) {
        ui_draw_text_stub(k_title_copyright_lines[0], 86.0f, 432.0f, 0, 0.75f, 1.0f);
    } else {
        ui_draw_text_stub(k_title_copyright_lines[1], 86.0f, 416.0f, 0, 0.67999995f, 1.0f);
        ui_draw_text_stub(k_txt_copyright_mark_title, 70.0f, 416.0f, 0, 1.0f, 1.0f);
        ui_draw_text_stub(k_title_copyright_lines[2], 86.0f, 432.0f, 0, 0.67999995f, 1.0f);
    }
    ui_draw_text_stub(k_txt_copyright_mark_title, 70.0f, 432.0f, 0, 1.0f, 1.0f);
}

/* Animates the title logo: flies in, bounces, moves up for the menu */
void title_tick_logo(GameObject *obj)
{
    float unit;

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
        unit = 1.0f;
        obj->part[1]->scale.x = unit;
        obj->part[1]->scale.y = unit;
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
        obj->pos.x = -559.99994f;
        obj->pos.y = 419.99997f;
        obj->timer = 60;
        obj->sub++;
        if (obj->kind) {
            obj->sub++;
            obj->step = 0;
            obj->timer = 3;
            obj->count_a = 2;
            obj->pos.x = 0.0f;
            obj->pos.y = 0.0f;
            obj->sub++;
            obj->step = 0;
            obj->timer = 1;
            obj->part[1]->rot.z -= (int)(obj->timer * ANGLE_TURN / DEGREES_TURN);
            obj->scale.x = 0.333333313f;
            obj->scale.y = 0.333333313f;
            obj->sub++;
            obj->pos.y = 64.0f;
            obj->part[2]->active = 1;
            obj->sub++;
            obj->pos.y = 96.0f;
            obj->part[2]->pos.y -= 96.0f;
            obj->part[2]->active = 0;
            obj->sub++;
            g_title_logo_done = 1;
            return;
        }
    case 1:
        obj->timer--;
        obj->pos.x += 9.33333206f;
        obj->pos.y += -6.99999905f;
        obj->scale.x = obj->scale.y = obj->timer * 0.049999997f + 0.333333313f;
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
        if (obj->kind) {
            obj->sub++;
            obj->step = 0;
            obj->timer = 46;
            obj->scale.x = 0.333333313f;
            obj->scale.y = 0.333333313f;
            obj->sub++;
            obj->pos.y = 64.0f;
            obj->part[2]->active = 1;
            g_title_logo_done = 1;
        } else {
            switch (obj->step) {
            case 0:
                obj->scale.y = (-(obj->timer / 12.0f) + 1.25f) * 0.333333313f;
                obj->scale.x = (obj->timer / 12.0f + 0.75f) * 0.333333313f;
                obj->timer--;
                if (!obj->timer) {
                    obj->step++;
                    obj->timer = 3;
                }
                break;
            case 1:
                obj->scale.y = (obj->timer / 12.0f + 1.0f) * 0.333333313f;
                obj->scale.x = (-(obj->timer / 12.0f) + 1.0f) * 0.333333313f;
                obj->timer--;
                if (!obj->timer) {
                    obj->step++;
                    obj->timer = 3;
                }
                break;
            case 2:
                obj->scale.y = (obj->timer / 12.0f + 0.75f) * 0.333333313f;
                obj->scale.x = (-(obj->timer / 12.0f) + 1.25f) * 0.333333313f;
                obj->timer--;
                if (!obj->timer) {
                    obj->step++;
                    obj->timer = 3;
                }
                break;
            case 3:
                obj->scale.y = (-(obj->timer / 12.0f) + 1.0f) * 0.333333313f;
                obj->scale.x = (obj->timer / 12.0f + 1.0f) * 0.333333313f;
                obj->timer--;
                if (!obj->timer) {
                    obj->count_a--;
                    if (obj->count_a == 0) {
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
        }
        break;
    case 3:
        title_tick_logo_swing(obj);
        if ((obj->pos.y += 2.0f) >= 64.0f) {
            obj->sub++;
            obj->pos.y = 64.0f;
            obj->part[2]->active = 1;
            obj->part[3]->active = 1;
            obj->part[3]->flags = DRAW_POS | DRAW_SCALE | DRAW_ALPHA;
            obj->part[3]->color.a = 0.5f;
            obj->part[3]->rot.x = ANGLE_90;
            g_title_logo_done = 1;
        }
        break;
    case 4:
        title_tick_logo_swing(obj);
        title_draw_copyright_text(obj);
        obj->part[3]->rot.x = (obj->part[3]->rot.x + 0x444) & ANGLE_MASK;
        obj->part[3]->color.a = math_sin_angle16(obj->part[3]->rot.x) * 0.399999976f + 0.599999964f;
        if (g_title_start_pressed) {
            obj->sub++;
            obj->part[3]->active = 0;
            obj->part[2]->active = 0;
        }
        break;
    case 5:
        title_tick_logo_swing(obj);
        if ((obj->pos.y += 4.0f) >= 96.0f) {
            obj->sub++;
            obj->pos.y = 96.0f;
            g_title_logo_done = 1;
        }
        break;
    case 6:
        title_tick_logo_swing(obj);
        break;
    }
}

/* Spawns the four-part title logo */
void title_spawn_logo(char kind)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 4, 0)) != 0) {
        obj->update = title_tick_logo;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->kind = kind;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            obj->active = 1;
        for (i = 0; i < 4; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(obj->part[i], g_res_pstone_logo, k_title_logo_models[i]);
        }
    }
}

/* Shows the label and icon models of the selected title menu item */
void title_set_menu_item_models(GameObject *obj)
{
    ObjPart *part;

    part = obj->part[3];
    part->flags = DRAW_POS | DRAW_ALPHA;
    part->active = 1;
    obj_part_change_model(part, g_res_pstone_logo, g_menu_option_work.cursor + 12);
    part = obj->part[4];
    part->flags = DRAW_POS | DRAW_ALPHA;
    part->active = 1;
    obj_part_change_model(part, g_res_pstone_logo, g_menu_option_work.cursor + 18);
}

/* Turns the title menu reel to the selected item */
void title_tick_menu_reel(GameObject *obj)
{
    ObjPart *part;

    switch (obj->state) {
    case 0:
        if (!g_menu_option_work.start)
            break;
        obj->state++;
        obj->sub = 0;
        obj->visible = 1;
        obj->part[0]->active = 1;
        obj->part[0]->rot.x = ANGLE_90;
        obj->part[0]->color.a = 1.0f;
        obj->alpha = 0.0f;
        if (!obj->kind)
            break;
        obj->state = 3;
        obj->alpha = 1.0f;
        obj->part[0]->rot.x = 0;
        obj->part[1]->active = 1;
        obj->part[1]->color.a = obj->alpha;
        obj->part[2]->active = 1;
        obj->part[2]->color.a = obj->alpha;
        part = obj->part[5];
        part->active = 1;
        part->color.a = obj->alpha;
        if (g_menu_option_work.reels) {
            obj_part_change_model(part, g_res_pstone_logo, 11);
            part->rot.x = -(g_menu_option_work.cursor * 0x2AAA);
        } else if (g_menu_option_work.cursor < 3) {
            part->rot.x = -(g_menu_option_work.cursor * 0x3333);
        } else {
            part->rot.x = -((g_menu_option_work.cursor - 1) * 0x3333);
        }
        title_set_menu_item_models(obj);
        obj->part[4]->color.a = obj->alpha;
        obj->part[3]->color.a = obj->alpha;
        g_menu_option_work.st[5] = 1;
        break;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->timer = 13;
            obj->count_a = 3;
            obj->part[0]->rvel.x = 1638;
        case 1:
            obj->part[0]->rot.x -= obj->part[0]->rvel.x;
            if (--obj->timer)
                break;
            obj->timer = 3;
            obj->sub++;
            break;
        case 2:
            obj->part[0]->rot.x += obj->part[0]->rvel.x;
            if (--obj->timer)
                break;
            obj->timer = 3;
            obj->sub = 1;
            obj->part[0]->rvel.x /= 2.0f;
            if (--obj->count_a == 0) {
                obj->state++;
                obj->sub = 0;
                obj->part[0]->rot.x = 0;
                obj->part[1]->active = 1;
                obj->part[1]->color.a = obj->alpha;
                obj->part[2]->active = 1;
                obj->part[2]->color.a = obj->alpha;
                part = obj->part[5];
                part->active = 1;
                part->color.a = obj->alpha;
                if (g_menu_option_work.reels) {
                    obj_part_change_model(part, g_res_pstone_logo, 11);
                    part->rot.x = -(g_menu_option_work.cursor * 0x2AAA);
                } else if (g_menu_option_work.cursor < 3) {
                    part->rot.x = -(g_menu_option_work.cursor * 0x3333);
                } else {
                    part->rot.x = -((g_menu_option_work.cursor - 1) * 0x3333);
                }
                title_set_menu_item_models(obj);
                obj->part[4]->color.a = obj->alpha;
                obj->part[3]->color.a = obj->alpha;
            }
            break;
        }
        break;
    case 2:
        obj->alpha += 0.099999994f;
        if (obj->alpha >= 1.0f) {
            obj->alpha = 1.0f;
            obj->state++;
            obj->sub = 0;
            g_menu_option_work.st[5] = 1;
        }
        obj->part[1]->color.a = obj->alpha;
        obj->part[2]->color.a = obj->alpha;
        obj->part[3]->color.a = obj->alpha;
        obj->part[5]->color.a = obj->alpha;
        obj->part[4]->color.a = obj->alpha;
        break;
    case 3:
        switch (obj->sub) {
        case 0:
            if (!g_menu_option_work.turn)
                break;
            obj->sub++;
            obj->step = 0;
            obj->timer = 10;
            obj->count_a = 5;
            part = obj->part[5];
            if (g_menu_option_work.reels) {
                part->rvel.x = 0x444;
                part->rvel.y = -(g_menu_option_work.cursor * 0x2AAA);
            } else {
                part->rvel.x = 0x51E;
                if (g_menu_option_work.cursor < 3)
                    part->rvel.y = -(g_menu_option_work.cursor * 0x3333);
                else
                    part->rvel.y = -((g_menu_option_work.cursor - 1) * 0x3333);
            }
            if (g_menu_option_work.turn == 2)
                part->rvel.x = -part->rvel.x;
        case 1:
            part = obj->part[5];
            part->rot.x += part->rvel.x;
            switch (obj->step) {
            case 0:
                obj->part[3]->color.a -= 0.19999999f;
                obj->part[4]->color.a -= 0.19999999f;
                if (--obj->count_a)
                    break;
                obj->step++;
                title_set_menu_item_models(obj);
                break;
            case 1:
                obj->part[3]->color.a += 0.19999999f;
                if ((obj->part[4]->color.a += 0.19999999f) >= 1.0f)
                    obj->step++;
                break;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                ;
            if (--obj->timer)
                break;
            obj->sub = 0;
            part->rot.x = part->rvel.y;
            g_menu_option_work.prev = g_menu_option_work.turn;
            g_menu_option_work.turn = 0;
            obj->part[3]->color.a = 1.0f;
            obj->part[4]->color.a = 1.0f;
            break;
        }
        break;
    }
}

/* Spawns the six-part title menu reel */
void title_spawn_menu_reel(char kind)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 6, 0)) != 0) {
        obj->update = title_tick_menu_reel;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 0;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->kind = kind;
        for (i = 0; i < 6; i++) {
            obj->part[i]->active = 0;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj_part_set_model(obj->part[i], g_res_pstone_logo, k_title_menu_reel_models[i]);
            obj->part[i]->pos = k_title_spawn_menu_reel_pos[i];
            obj->part[i]->color.a = 1.0f;
        }
    }
}

/* Sets the title background to one of eight grey levels */
void title_set_background_grey(int color)
{
    g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] =
        k_title_debug_colors[color & 7];
}

/* Runs the title screen with the logo animation */
void title_screen_update_intro(void)
{
    switch (g_menu_option_work.st3[0]) {
    case 0:
        g_menu_option_work.st3[0]++;
        g_menu_option_work.st3[1] = 0;
        g_menu_option_work.st3[2] = 0;
        g_menu_option_work.st[3] = 0;
        g_menu_option_work.st[4] = 0;
        g_menu_option_work.st[5] = 0;
        logo_spawn_overlay(1.0f);
        title_spawn_logo(0);
        title_spawn_menu_reel(0);
        title_set_background_grey(0);
        ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_IN, 60);
    case 1:
        if (g_menu_option_work.st[4]) {
            g_menu_option_work.st3[0]++;
            g_menu_option_work.st3[1] = 1;
            g_menu_option_work.st[4] = 0;
        }
        break;
    case 2:
        if (g_menu_option_work.st[4] && g_menu_option_work.st[5]) {
            g_menu_option_work.st3[0]++;
            g_menu_option_work.st3[1] = 1;
            g_menu_option_work.st3[2] = 1;
        }
        break;
    case 3:
        break;
    }
}

/* Runs the title screen with the logo already in place */
void title_screen_update_skip_intro(void)
{
    switch (g_menu_option_work.st3[0]) {
    case 0:
        g_menu_option_work.st3[0]++;
        g_menu_option_work.st3[1] = 0;
        g_menu_option_work.st3[2] = 0;
        g_menu_option_work.st[3] = 1;
        g_menu_option_work.st[4] = 0;
        g_menu_option_work.st[5] = 0;
        logo_spawn_overlay(1.0f);
        title_spawn_logo(1);
        title_spawn_menu_reel(1);
        title_set_background_grey(0);
    case 1:
        if (g_menu_option_work.st[4] && g_menu_option_work.st[5]) {
            g_menu_option_work.st3[0]++;
            g_menu_option_work.st3[1] = 1;
            g_menu_option_work.st3[2] = 1;
        }
        break;
    case 2:
        break;
    }
}
