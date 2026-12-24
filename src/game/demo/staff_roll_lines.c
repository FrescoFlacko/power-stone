/* @unit 0c0172e0-0c017a24 -extra=a=400 */
/* Staff roll: the task and its lines of text */

#include "game/game.h"
#include "../include/ps1_ui_constants.h"

extern char *k_staffroll_lines[][2];
extern float k_staffroll_spawn_line_color[5][3];
extern short k_staffroll_glyph_models[128];
extern float k_staffroll_glyph_left_widths[128];
extern float k_staffroll_glyph_right_widths[128];
extern int g_staffroll_idx;
extern int g_res_ending_b;
extern int g_res_font;

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void ending_fade_obj_update(GameObject *o);

/* Spawns one line of the staff roll. Types 125 to 127 are logo pictures; any other type is text,
   built from one model per letter with proportional spacing and the colour of that type. An object
   holds ten letters, so a longer line uses a second object. */
void staffroll_spawn_line(GameObject *parent, int idx)
{
    GameObject *obj;
    char *text;
    char glyph;
    int nparts, i, len;
    float x, prev_l, prev_r;

    switch (*k_staffroll_lines[idx][1]) {
    case 127:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
            return;
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHT_STEADY;
        obj->update = ending_fade_obj_update;
        obj->alpha = 0.0f;
        obj->pos.x = -1.0f;
        obj->pos.y = -2.0f;
        obj->pos.z = -5.0f;
        obj->scale.x = 0.0078125f;
        obj->scale.y = 0.0078125f;
        obj->scale.z = 0.0078125f;
        obj_part_set_model(obj->part[0], &g_res_ending_b, 28);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_IN_VIEW;
        obj->part[0]->pos.x = 0.0f;
        obj->part[0]->pos.y = 0.0f;
        obj->part[0]->pos.z = 0.0f;
        break;
    case 126:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
            return;
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHT_STEADY;
        obj->update = ending_fade_obj_update;
        obj->alpha = 0.0f;
        obj->pos.x = -0.5f;
        obj->pos.y = -2.0f;
        obj->pos.z = -5.0f;
        obj->scale.x = 0.0078125f;
        obj->scale.y = 0.0078125f;
        obj->scale.z = 0.0078125f;
        obj_part_set_model(obj->part[0], &g_res_ending_b, 29);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_IN_VIEW;
        obj->part[0]->pos.x = 0.0f;
        obj->part[0]->pos.y = 0.0f;
        obj->part[0]->pos.z = 0.0f;
        break;
    case 125:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
            return;
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHT_STEADY;
        obj->update = ending_fade_obj_update;
        obj->alpha = 0.0f;
        obj->pos.x = -0.0f;
        obj->pos.y = -2.0f;
        obj->pos.z = -5.0f;
        obj->scale.x = 0.0078125f;
        obj->scale.y = 0.0078125f;
        obj->scale.z = 0.0078125f;
        obj_part_set_model(obj->part[0], &g_res_ending_b, 30);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_IN_VIEW;
        obj->part[0]->pos.x = 0.0f;
        obj->part[0]->pos.y = 0.0f;
        obj->part[0]->pos.z = 0.0f;
        break;
    default:
        x = 0.0f;
        prev_l = 0.0f;
        prev_r = 0.0f;
        text = k_staffroll_lines[idx][0];
        if (!*text)
            return;
        for (len = 0; *text++; len++)
            ;
        text = k_staffroll_lines[idx][0];
        if (len > 10) {
            nparts = 10;
            len -= 10;
        } else {
            nparts = len;
            len = 0;
        }
        if ((obj = obj_create(OBJ_CLASS_FX, 1, nparts, 0)) != 0) {
            obj->active = 1;
            obj->visible = 1;
            obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->prio = LIGHT_STEADY;
            obj->update = ending_fade_obj_update;
            obj->alpha = 0.0f;
            obj->pos.x = -2.0f;
            obj->pos.y = -2.0f;
            obj->pos.z = -5.0f;
            obj->scale.x = 0.02f;
            obj->scale.y = 0.02f;
            obj->scale.z = 0.02f;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                obj->part[0]->active = 1;
                obj->part[1]->active = 1;
            }
            i = 0;
            for (; i < nparts; i++) {
                glyph = *text++;
                if (glyph != ' ')
                    obj->part[i]->active = 1;
                else
                    obj->part[i]->active = 0;
                if (k_staffroll_glyph_left_widths[glyph] + prev_l >
                    k_staffroll_glyph_right_widths[glyph] + prev_r)
                    x += (k_staffroll_glyph_left_widths[glyph] + prev_l) / 2.0f;
                else
                    x += (k_staffroll_glyph_right_widths[glyph] + prev_r) / 2.0f;
                prev_l = k_staffroll_glyph_left_widths[glyph];
                prev_r = k_staffroll_glyph_right_widths[glyph];
                obj_part_set_model(obj->part[i], &g_res_font, k_staffroll_glyph_models[glyph]);
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
                obj->part[i]->pos.x = x;
                obj->part[i]->pos.y = 0.0f;
                obj->part[i]->pos.z = 0.0f;
                obj->part[i]->scale.x = 1.0f;
                obj->part[i]->scale.y = 1.0f;
                obj->part[i]->scale.z = 1.0f;
                obj->part[i]->color.r = k_staffroll_spawn_line_color[*k_staffroll_lines[idx][1]][0];
                obj->part[i]->color.g = k_staffroll_spawn_line_color[*k_staffroll_lines[idx][1]][1];
                obj->part[i]->color.b = k_staffroll_spawn_line_color[*k_staffroll_lines[idx][1]][2];
            }
        }
        if (len) {
            if ((obj = obj_create(OBJ_CLASS_FX, 1, len, 0)) != 0) {
                obj->active = 1;
                obj->visible = 1;
                obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
                obj->prio = LIGHT_STEADY;
                obj->update = ending_fade_obj_update;
                obj->alpha = 0.0f;
                obj->pos.x = -2.0f;
                obj->pos.y = -2.0f;
                obj->pos.z = -5.0f;
                obj->scale.x = 0.02f;
                obj->scale.y = 0.02f;
                obj->scale.z = 0.02f;
                for (i = 0; i < len; i++) {
                    glyph = *text++;
                    if (glyph != ' ')
                        obj->part[i]->active = 1;
                    else
                        obj->part[i]->active = 0;
                    if (k_staffroll_glyph_left_widths[glyph] + prev_l >
                        k_staffroll_glyph_right_widths[glyph] + prev_r)
                        x += (k_staffroll_glyph_left_widths[glyph] + prev_l) / 2.0f;
                    else
                        x += (k_staffroll_glyph_right_widths[glyph] + prev_r) / 2.0f;
                    prev_l = k_staffroll_glyph_left_widths[glyph];
                    prev_r = k_staffroll_glyph_right_widths[glyph];
                    obj_part_set_model(obj->part[i], &g_res_font, k_staffroll_glyph_models[glyph]);
                    obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
                    obj->part[i]->pos.x = x;
                    obj->part[i]->pos.y = 0.0f;
                    obj->part[i]->pos.z = 0.0f;
                    obj->part[i]->scale.x = 1.0f;
                    obj->part[i]->scale.y = 1.0f;
                    obj->part[i]->scale.z = 1.0f;
                    obj->part[i]->color.r =
                        k_staffroll_spawn_line_color[*k_staffroll_lines[idx][1]][0];
                    obj->part[i]->color.g =
                        k_staffroll_spawn_line_color[*k_staffroll_lines[idx][1]][1];
                    obj->part[i]->color.b =
                        k_staffroll_spawn_line_color[*k_staffroll_lines[idx][1]][2];
                }
            }
        }
        break;
    }
}

void staffroll_task_update(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        g_staffroll_idx = 0;
        obj->timer = 1140;
        obj->state++;
    case 1:
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        switch (obj->sub) {
        case 0:
            obj->timer = 20;
            obj->sub++;
            break;
        case 1:
            if (k_staffroll_lines[g_staffroll_idx][0] == 0) {
                obj->sub++;
                return;
            }
            if (--obj->timer == 0) {
                staffroll_spawn_line(obj, g_staffroll_idx++);
                obj->sub = 0;
            }
            break;
        default:
            obj->state++;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void staffroll_create(void)
{
    GameObject *obj;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->update = staffroll_task_update;
    }
}
