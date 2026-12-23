/* @unit 0c02bb32-0c02ca74 @fill 00 -extra=a=400 -macsave=1 */
/* Option menu objects: the logo frame and the option wheel. */
#include "game/globals.h"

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
    GameObject *o;

    if ((o = obj_create(5, 1, 2, 1)) != 0) {
        o->update = title_tick_overlay;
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
        o->part[0]->flags = 0x41F;
        obj_part_set_model(o->part[0], g_res_pstone_logo, 2);
        o->part[0]->scale.x = 1.5f;
        o->part[0]->scale.y = 1.5f;
        o->part[0]->color.a = alpha;
        o->part[1]->active = 0;
        o->part[1]->f01 = 0;
        o->part[1]->flags = 0x41F;
        obj_part_set_model(o->part[1], g_res_pstone_logo, 6);
        o->part[1]->color.a = 0.0f;
        o->part[1]->scale.x = 1.5f;
        o->part[1]->scale.y = 1.5f;
    }
}

void title_tick_logo_swing(GameObject *o)
{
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
}

void title_draw_copyright_text(GameObject *o)
{
    if (g_region_variant == 0 || g_region_variant == 1 || g_region_variant == 2 || g_region_variant == 3) {
        ui_draw_text_stub(k_title_copyright_lines[0], 86.0f, 432.0f, 0, 0.75f, 1.0f);
    } else {
        ui_draw_text_stub(k_title_copyright_lines[1], 86.0f, 416.0f, 0, 0.67999995f, 1.0f);
        ui_draw_text_stub(k_txt_copyright_mark_title, 70.0f, 416.0f, 0, 1.0f, 1.0f);
        ui_draw_text_stub(k_title_copyright_lines[2], 86.0f, 432.0f, 0, 0.67999995f, 1.0f);
    }
    ui_draw_text_stub(k_txt_copyright_mark_title, 70.0f, 432.0f, 0, 1.0f, 1.0f);
}

void title_tick_logo(GameObject *o)
{
    float u;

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
        u = 1.0f;
        o->part[1]->scale.x = u;
        o->part[1]->scale.y = u;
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
        o->pos.x = -559.99994f;
        o->pos.y = 419.99997f;
        o->timer = 60;
        o->sub++;
        if (o->kind) {
            o->sub++;
            o->step = 0;
            o->timer = 3;
            o->count_a = 2;
            o->pos.x = 0.0f;
            o->pos.y = 0.0f;
            o->sub++;
            o->step = 0;
            o->timer = 1;
            o->part[1]->rot.z -= (int)(o->timer * 65536.0f / 360.0f);
            o->scale.x = 0.333333313f;
            o->scale.y = 0.333333313f;
            o->sub++;
            o->pos.y = 64.0f;
            o->part[2]->active = 1;
            o->sub++;
            o->pos.y = 96.0f;
            o->part[2]->pos.y -= 96.0f;
            o->part[2]->active = 0;
            o->sub++;
            g_title_logo_done = 1;
            return;
        }
    case 1:
        o->timer--;
        o->pos.x += 9.33333206f;
        o->pos.y += -6.99999905f;
        o->scale.x = o->scale.y = o->timer * 0.049999997f + 0.333333313f;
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
        if (o->kind) {
            o->sub++;
            o->step = 0;
            o->timer = 46;
            o->scale.x = 0.333333313f;
            o->scale.y = 0.333333313f;
            o->sub++;
            o->pos.y = 64.0f;
            o->part[2]->active = 1;
            g_title_logo_done = 1;
        } else {
            switch (o->step) {
            case 0:
                o->scale.y = (-(o->timer / 12.0f) + 1.25f) * 0.333333313f;
                o->scale.x = (o->timer / 12.0f + 0.75f) * 0.333333313f;
                o->timer--;
                if (!o->timer) {
                    o->step++;
                    o->timer = 3;
                }
                break;
            case 1:
                o->scale.y = (o->timer / 12.0f + 1.0f) * 0.333333313f;
                o->scale.x = (-(o->timer / 12.0f) + 1.0f) * 0.333333313f;
                o->timer--;
                if (!o->timer) {
                    o->step++;
                    o->timer = 3;
                }
                break;
            case 2:
                o->scale.y = (o->timer / 12.0f + 0.75f) * 0.333333313f;
                o->scale.x = (-(o->timer / 12.0f) + 1.25f) * 0.333333313f;
                o->timer--;
                if (!o->timer) {
                    o->step++;
                    o->timer = 3;
                }
                break;
            case 3:
                o->scale.y = (-(o->timer / 12.0f) + 1.0f) * 0.333333313f;
                o->scale.x = (o->timer / 12.0f + 1.0f) * 0.333333313f;
                o->timer--;
                if (!o->timer) {
                    o->count_a--;
                    if (o->count_a == 0) {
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
        }
        break;
    case 3:
        title_tick_logo_swing(o);
        if ((o->pos.y += 2.0f) >= 64.0f) {
            o->sub++;
            o->pos.y = 64.0f;
            o->part[2]->active = 1;
            o->part[3]->active = 1;
            o->part[3]->flags = 0x411;
            o->part[3]->color.a = 0.5f;
            o->part[3]->rot.x = 0x4000;
            g_title_logo_done = 1;
        }
        break;
    case 4:
        title_tick_logo_swing(o);
        title_draw_copyright_text(o);
        o->part[3]->rot.x = (o->part[3]->rot.x + 0x444) & 0xFFFF;
        o->part[3]->color.a = math_sin_angle16(o->part[3]->rot.x) * 0.399999976f + 0.599999964f;
        if (g_title_start_pressed) {
            o->sub++;
            o->part[3]->active = 0;
            o->part[2]->active = 0;
        }
        break;
    case 5:
        title_tick_logo_swing(o);
        if ((o->pos.y += 4.0f) >= 96.0f) {
            o->sub++;
            o->pos.y = 96.0f;
            g_title_logo_done = 1;
        }
        break;
    case 6:
        title_tick_logo_swing(o);
        break;
    }
}

void title_spawn_logo(char kind)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 4, 0)) != 0) {
        o->update = title_tick_logo;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 31;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->kind = kind;
        if (0U)
            o->active = 1;
        for (i = 0; i < 4; i++) {
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 31;
            obj_part_set_model(o->part[i], g_res_pstone_logo, k_title_logo_models[i]);
        }
    }
}

void title_set_menu_item_models(GameObject *o)
{
    ObjPart *q;

    q = o->part[3];
    q->flags = 0x401;
    q->active = 1;
    obj_part_change_model(q, g_res_pstone_logo, g_menu_option_work.cursor + 12);
    q = o->part[4];
    q->flags = 0x401;
    q->active = 1;
    obj_part_change_model(q, g_res_pstone_logo, g_menu_option_work.cursor + 18);
}

void title_tick_menu_reel(GameObject *o)
{
    ObjPart *q;

    switch (o->state) {
    case 0:
        if (!g_menu_option_work.start)
            break;
        o->state++;
        o->sub = 0;
        o->visible = 1;
        o->part[0]->active = 1;
        o->part[0]->rot.x = 0x4000;
        o->part[0]->color.a = 1.0f;
        o->alpha = 0.0f;
        if (!o->kind)
            break;
        o->state = 3;
        o->alpha = 1.0f;
        o->part[0]->rot.x = 0;
        o->part[1]->active = 1;
        o->part[1]->color.a = o->alpha;
        o->part[2]->active = 1;
        o->part[2]->color.a = o->alpha;
        q = o->part[5];
        q->active = 1;
        q->color.a = o->alpha;
        if (g_menu_option_work.reels) {
            obj_part_change_model(q, g_res_pstone_logo, 11);
            q->rot.x = -(g_menu_option_work.cursor * 0x2AAA);
        } else if (g_menu_option_work.cursor < 3) {
            q->rot.x = -(g_menu_option_work.cursor * 0x3333);
        } else {
            q->rot.x = -((g_menu_option_work.cursor - 1) * 0x3333);
        }
        title_set_menu_item_models(o);
        o->part[4]->color.a = o->alpha;
        o->part[3]->color.a = o->alpha;
        g_menu_option_work.st[5] = 1;
        break;
    case 1:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->timer = 13;
            o->count_a = 3;
            o->part[0]->rvel.x = 1638;
        case 1:
            o->part[0]->rot.x -= o->part[0]->rvel.x;
            if (--o->timer)
                break;
            o->timer = 3;
            o->sub++;
            break;
        case 2:
            o->part[0]->rot.x += o->part[0]->rvel.x;
            if (--o->timer)
                break;
            o->timer = 3;
            o->sub = 1;
            o->part[0]->rvel.x /= 2.0f;
            if (--o->count_a == 0) {
                o->state++;
                o->sub = 0;
                o->part[0]->rot.x = 0;
                o->part[1]->active = 1;
                o->part[1]->color.a = o->alpha;
                o->part[2]->active = 1;
                o->part[2]->color.a = o->alpha;
                q = o->part[5];
                q->active = 1;
                q->color.a = o->alpha;
                if (g_menu_option_work.reels) {
                    obj_part_change_model(q, g_res_pstone_logo, 11);
                    q->rot.x = -(g_menu_option_work.cursor * 0x2AAA);
                } else if (g_menu_option_work.cursor < 3) {
                    q->rot.x = -(g_menu_option_work.cursor * 0x3333);
                } else {
                    q->rot.x = -((g_menu_option_work.cursor - 1) * 0x3333);
                }
                title_set_menu_item_models(o);
                o->part[4]->color.a = o->alpha;
                o->part[3]->color.a = o->alpha;
            }
            break;
        }
        break;
    case 2:
        o->alpha += 0.099999994f;
        if (o->alpha >= 1.0f) {
            o->alpha = 1.0f;
            o->state++;
            o->sub = 0;
            g_menu_option_work.st[5] = 1;
        }
        o->part[1]->color.a = o->alpha;
        o->part[2]->color.a = o->alpha;
        o->part[3]->color.a = o->alpha;
        o->part[5]->color.a = o->alpha;
        o->part[4]->color.a = o->alpha;
        break;
    case 3:
        switch (o->sub) {
        case 0:
            if (!g_menu_option_work.turn)
                break;
            o->sub++;
            o->step = 0;
            o->timer = 10;
            o->count_a = 5;
            q = o->part[5];
            if (g_menu_option_work.reels) {
                q->rvel.x = 0x444;
                q->rvel.y = -(g_menu_option_work.cursor * 0x2AAA);
            } else {
                q->rvel.x = 0x51E;
                if (g_menu_option_work.cursor < 3)
                    q->rvel.y = -(g_menu_option_work.cursor * 0x3333);
                else
                    q->rvel.y = -((g_menu_option_work.cursor - 1) * 0x3333);
            }
            if (g_menu_option_work.turn == 2)
                q->rvel.x = -q->rvel.x;
        case 1:
            q = o->part[5];
            q->rot.x += q->rvel.x;
            switch (o->step) {
            case 0:
                o->part[3]->color.a -= 0.19999999f;
                o->part[4]->color.a -= 0.19999999f;
                if (--o->count_a)
                    break;
                o->step++;
                title_set_menu_item_models(o);
                break;
            case 1:
                o->part[3]->color.a += 0.19999999f;
                if ((o->part[4]->color.a += 0.19999999f) >= 1.0f)
                    o->step++;
                break;
            }
            if (0U)
                ;
            if (--o->timer)
                break;
            o->sub = 0;
            q->rot.x = q->rvel.y;
            g_menu_option_work.prev = g_menu_option_work.turn;
            g_menu_option_work.turn = 0;
            o->part[3]->color.a = 1.0f;
            o->part[4]->color.a = 1.0f;
            break;
        }
        break;
    }
}

void title_spawn_menu_reel(char kind)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 6, 0)) != 0) {
        o->update = title_tick_menu_reel;
        o->active = 1;
        o->slot = 2;
        o->visible = 0;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->kind = kind;
        for (i = 0; i < 6; i++) {
            o->part[i]->active = 0;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 0x41F;
            obj_part_set_model(o->part[i], g_res_pstone_logo, k_title_menu_reel_models[i]);
            o->part[i]->pos = k_title_spawn_menu_reel_pos[i];
            o->part[i]->color.a = 1.0f;
        }
    }
}

void title_set_background_grey(int color)
{
    g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = k_title_debug_colors[color & 7];
}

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
        ui_fade_start(-1, 0, 0, 60);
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
