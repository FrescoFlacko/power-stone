/* @unit 0c029660-0c029bc0 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void demo_tick_speed_lines(GameObject *o)
{
    ObjPart *p;
    int i;
    int ang;
    int rz;
    Vec3 *src;
    int n;
    char k;
    Vec3 *pos;
    Vec3 *vel;
    float w, h, ow, oh;

    switch (o->state) {
    case 0:
        o->state++;
        switch (o->kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            o->count_b = 0;
            o->count_a = 0;
            k = o->kind;
            pos = &k_demo_speed_line_pos[k];
            vel = &k_demo_speed_line_vel[k];
            ang = k_demo_speed_line_angles[k];
            if (0U) {
                vel++;
                ang++;
            }
            w = k_demo_speed_line_sizes[k].x;
            h = k_demo_speed_line_sizes[k].y;
            ow = w * 10.0f;
            oh = h * 10.0f;
            for (i = 0; i < o->nparts; i++) {
                p = o->part[i];
                p->pos = *pos;
                p->vel = *vel;
                p->pos.x += (float)RAND(20) * w - ow;
                p->pos.y += (float)RAND(20) * h - oh;
                p->rot.z = ang;
            }
            break;
        case 5:
            o->count_b = 0;
            o->count_a = 0;
            pos = k_demo_speed_line_end_pos;
            for (i = 0; i < o->nparts; i++) {
                p = o->part[i];
                p->pos = *pos;
                ang = RAND(127) * 512;
                p->rot.z = ang;
                p->vel.x = math_cos_angle16(ang) * 36.0f;
                p->vel.y = math_sin_angle16(ang) * 36.0f;
                n = RAND(15) * 2 + 20;
                p->pos.x -= (float)n * p->vel.x;
                p->pos.y -= (float)n * p->vel.y;
                p->scale.x = p->scale.y = (float)n / 50.0f * 7.5f;
            }
            if (0U) {
                math_sin_angle16(0);
            }
            break;
        case 6:
            o->count_b = 0;
            o->count_a = 0;
            pos = &k_demo_speed_line_end_pos[1];
            for (i = 0; i < o->nparts; i++) {
                p = o->part[i];
                p->pos = *pos;
                ang = RAND(127) * 512;
                p->rot.z = ang;
                p->vel.x = math_cos_angle16(ang) * 36.0f;
                p->vel.y = math_sin_angle16(ang) * 36.0f;
                n = RAND(15) * 2;
                p->pos.x = (float)-n * p->vel.x;
                p->pos.y = (float)-n * p->vel.y;
                p->scale.x = p->scale.y = -((float)n / 50.0f * 7.5f);
            }
            break;
        }
        break;
    }
    for (i = 0; i < o->nparts; i++) {
        p = o->part[i];
        math_vec3_add(&p->pos, &p->pos, &p->vel);
        if (o->kind == 5) {
            p->scale.x -= 0.149999991f;
            if (p->scale.x <= 0.0f) {
                p->scale.x = 0.0f;
            }
            p->scale.y = p->scale.x;
        } else if (o->kind == 6) {
            p->scale.x += 0.149999991f;
            if (p->scale.x <= 0.0f) {
                p->active = 0;
            } else {
                p->active = 1;
            }
            p->scale.y = p->scale.x;
        }
    }
    if (--o->timer <= 0) {
        obj_destroy(o);
    }
}

void demo_spawn_speed_lines(int kind, int time)
{
    GameObject *o;
    int i;
    int j;

    if (g_render_frame_skip_on != 0) {
        time = (int)((float)time * 0.833333313f);
    }
    for (j = 0; j < 3; j++) {
        if ((o = obj_create(5, 1, 10, 0)) != 0) {
            o->update = demo_tick_speed_lines;
            o->active = 1;
            o->slot = 2;
            o->visible = 1;
            o->kind = kind;
            o->flags = 15;
            o->prio = 0;
            o->pos.x = o->pos.y = o->pos.z = 0.0f;
            o->rot.x = o->rot.y = o->rot.z = 0;
            for (i = 0; i < 10; i++) {
                o->part[i]->active = 1;
                o->part[i]->f01 = 0;
                o->part[i]->flags = 31;
                obj_part_set_model(o->part[i], g_res_syukyaku, 26);
            }
            o->timer = time;
        }
    }
}
