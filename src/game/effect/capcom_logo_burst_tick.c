/* @unit 0c045968-0c045f9c -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float scroll;
    signed char slot;
    signed char timer;
} Work;

extern int g_screen_fade_rgb[3];
extern int g_res_capcom_logo;
extern void math_vec3_add(Vec3 *d, Vec3 *a, Vec3 *b);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern void obj_destroy(GameObject *o);
extern void mdl_vtx_iter_begin(void *, void *);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_uv(float *, float *);
extern void mdl_vtx_set_uv(float *, float *);

/* Scrolls the texture of the model of this effect */
void fx_scroll_model_uv_capcom_logo_burst(GameObject *obj)
{
    ObjPart **part_slot;
    Work *work = &(*(Work *)&obj->rec);
    float tex_u, tex_v;

    mdl_vtx_iter_begin(((void *)part_slot[5]->model), ((void *)(part_slot = obj->part)[0]->model));
    work->scroll -= 0.0666666552f;
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&tex_u, &tex_v);
        tex_u += work->scroll;
        mdl_vtx_set_uv(&tex_u, &tex_v);
    }
}

/* Emits the next trail part of this effect */
void fx_emit_trail_part_capcom_logo_burst(GameObject *obj)
{
    Work *work = &(*(Work *)&obj->rec);
    ObjPart *part;
    ObjPart *source_part;

    if (--work->timer == 0) {
        part = obj->part[work->slot + 6];
        if (part->active) {
            work->timer = 1;
        } else {
            work->timer = 2;
            work->slot = (work->slot + 1) % 2;
            source_part = obj->part[3];
            part->active = 1;
            part->pos = source_part->pos;
            part->rot = source_part->rot;
            part->flags |= DRAW_ALPHA;
            part->color.a = 1.0f;
        }
    }
}

/* Fades the trail parts of this effect */
void fx_fade_trail_parts_capcom_logo_burst(GameObject *obj)
{
    ObjPart *part;
    int i;

    for (i = 6; i < 8; i++) {
        part = obj->part[i];
        if (part->active) {
            if ((part->color.a -= 0.099999994f) <= 0.0f) {
                part->active = 0;
            }
        }
    }
}

/* Plays the Capcom logo: the shiny shape slides in, turns round and changes into the logo, the
   lettering drops with a shake and shoots away leaving a trail, and the screen flashes to white
   before the final logo appears. State numbers 0 to 10 follow that order. */
void fx_tick_capcom_logo_burst(GameObject *obj)
{
    ObjPart *part;
    float shake;
    int *fade;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 20;
        part = obj->part[0];
        part->active = 1;
        part->flags |= DRAW_ALPHA | DRAW_ENV_MAP;
        part->vel.x = -19.5f;
        part->vel.z = 19.5499992f;
        part->vel.y = 0.0f;
        part->color.a = 1.0f;
        break;
    case 1:
        part = obj->part[0];
        math_vec3_add(&part->pos, &part->pos, &part->vel);
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 10;
            part->rvel.y = -1638;
        }
        fx_scroll_model_uv_capcom_logo_burst(obj);
        break;
    case 2:
        part = obj->part[0];
        part->rot.y += part->rvel.y;
        part->pos.x += math_sin_angle16(part->rot.y - ANGLE_90) * 10.0f;
        part->pos.z += math_cos_angle16(part->rot.y - ANGLE_90) * 10.0f;
        if (part->pos.z >= 500.0f)
            part->pos.z = 500.0f;
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 30;
            part->vel.x = -(part->pos.x / 30.0f);
            part->vel.z = -(part->pos.z / 30.0f);
            part->vel.y = 0.0f;
            part->rvel.y = -1911;
        }
        fx_scroll_model_uv_capcom_logo_burst(obj);
        break;
    case 3:
        part = obj->part[0];
        math_vec3_add(&part->pos, &part->pos, &part->vel);
        part->rot.y += part->rvel.y;
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 20;
            part->pos = k_capcom_logo_burst_pos_zero;
            part->pos.z = 0.0f;
            part->rot = k_capcom_logo_burst_tick_rot;
            obj->part[2]->active = 1;
            obj->part[2]->flags |= DRAW_ALPHA;
            obj->part[2]->color.a = 0.0f;
        }
        fx_scroll_model_uv_capcom_logo_burst(obj);
        break;
    case 4:
        obj->part[0]->color.a -= 0.049999997f;
        obj->part[2]->color.a += 0.049999997f;
        if (--obj->timer == 0) {
            obj->state++;
            obj->part[0]->active = 0;
            obj->part[2]->color.a = 1.0f;
            obj->part[3]->active = 1;
            obj->part[3]->vel.y = -20.0f;
            obj->timer = 10;
        }
        break;
    case 5:
        part = obj->part[3];
        part->pos.y += part->vel.y;
        if (--obj->timer == 0) {
            obj->state++;
            part->pos.y = 0.0f;
            obj->timer = 0;
        }
        break;
    case 6:
        shake = k_capcom_burst_shake[obj->timer];
        obj->part[2]->pos.y -= shake;
        obj->part[3]->pos.y += shake * 2.0f;
        obj->timer++;
        if (!shake) {
            obj->state++;
            obj->part[2]->pos.y = 0.0f;
            obj->part[3]->pos.y = 0.0f;
            obj->part[3]->vel.z = -49.8999977f;
            obj->timer = 10;
        }
        break;
    case 7:
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 10;
        }
        break;
    case 8:
        part = obj->part[3];
        part->pos.z += part->vel.z;
        fx_emit_trail_part_capcom_logo_burst(obj);
        fx_fade_trail_parts_capcom_logo_burst(obj);
        if (--obj->timer == 0) {
            obj->state++;
            part->pos.z = 0.099999994f;
            obj->part[1]->active = 1;
            obj->part[1]->scale.z = 1.0f;
            obj->part[1]->vel.z = -0.0166666657f;
            obj->part[1]->flags |= DRAW_SCALE | DRAW_ALPHA;
            obj->part[1]->color.a = 0.0f;
            obj->part[1]->pos.z = 41.0f;
            obj->part[4]->active = 1;
            obj->part[4]->flags |= DRAW_ALPHA;
            obj->part[4]->color.a = 1.0f;
            obj->count_a = 40;
            obj->part[3]->active = 0;
        }
        break;
    case 9:
        fx_fade_trail_parts_capcom_logo_burst(obj);
        fade = g_screen_fade_rgb;
        if (fade[0] != -1) {
            fade[0] += 0x11111111;
            g_screen_fade_rgb[1] += 0x11111111;
            g_screen_fade_rgb[2] += 0x11111111;
            if (g_screen_fade_rgb[0] == -1) {
                obj->part[3]->active = 1;
                obj_part_change_model(obj->part[3], &g_res_capcom_logo, 6);
                obj->part[2]->active = 0;
            }
        }
        if (obj->part[1]->color.a != 1.0f) {
            if ((obj->part[1]->color.a += 0.0625f) >= 1.0f)
                obj->part[1]->color.a = 1.0f;
        }
        if (obj->count_a) {
            obj->count_a--;
        } else if (obj->part[4]->color.a > 0.0f) {
            if ((obj->part[4]->color.a -= 0.0625f) <= 0.0f)
                obj->part[4]->color.a = 0.0f;
        }
        part = obj->part[1];
        if ((part->scale.z += part->vel.z) <= 0.0f) {
            obj->state++;
            part->active = 0;
        }
        break;
    case 10:
        break;
    case 11:
        obj_destroy(obj);
        break;
    }
}
