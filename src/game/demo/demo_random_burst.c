/* @unit 0c029660-0c029bc0 -extra=a=400 */
/* Attract demo: the speed lines */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Moves the ten streak sprites of the demo for each streak kind */
void demo_tick_speed_lines(GameObject *obj)
{
    ObjPart *part;
    int i;
    int ang;
    int unused_rot;
    Vec3 *unused_src;
    int advance;
    char k;
    Vec3 *pos;
    Vec3 *vel;
    float width, height, width_ofs, height_ofs;

    switch (obj->state) {
    case 0:
        obj->state++;
        switch (obj->kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            obj->count_b = 0;
            obj->count_a = 0;
            k = obj->kind;
            pos = &k_demo_speed_line_pos[k];
            vel = &k_demo_speed_line_vel[k];
            ang = k_demo_speed_line_angles[k];
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                vel++;
                ang++;
            }
            width = k_demo_speed_line_sizes[k].x;
            height = k_demo_speed_line_sizes[k].y;
            width_ofs = width * 10.0f;
            height_ofs = height * 10.0f;
            for (i = 0; i < obj->nparts; i++) {
                part = obj->part[i];
                part->pos = *pos;
                part->vel = *vel;
                part->pos.x += (float)RAND(20) * width - width_ofs;
                part->pos.y += (float)RAND(20) * height - height_ofs;
                part->rot.z = ang;
            }
            break;
        case 5:
            obj->count_b = 0;
            obj->count_a = 0;
            pos = k_demo_speed_line_end_pos;
            for (i = 0; i < obj->nparts; i++) {
                part = obj->part[i];
                part->pos = *pos;
                ang = RAND(127) * 512;
                part->rot.z = ang;
                part->vel.x = math_cos_angle16(ang) * 36.0f;
                part->vel.y = math_sin_angle16(ang) * 36.0f;
                advance = RAND(15) * 2 + 20;
                part->pos.x -= (float)advance * part->vel.x;
                part->pos.y -= (float)advance * part->vel.y;
                part->scale.x = part->scale.y = (float)advance / 50.0f * 7.5f;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                math_sin_angle16(0);
            }
            break;
        case 6:
            obj->count_b = 0;
            obj->count_a = 0;
            pos = &k_demo_speed_line_end_pos[1];
            for (i = 0; i < obj->nparts; i++) {
                part = obj->part[i];
                part->pos = *pos;
                ang = RAND(127) * 512;
                part->rot.z = ang;
                part->vel.x = math_cos_angle16(ang) * 36.0f;
                part->vel.y = math_sin_angle16(ang) * 36.0f;
                advance = RAND(15) * 2;
                part->pos.x = (float)-advance * part->vel.x;
                part->pos.y = (float)-advance * part->vel.y;
                part->scale.x = part->scale.y = -((float)advance / 50.0f * 7.5f);
            }
            break;
        }
        break;
    }
    for (i = 0; i < obj->nparts; i++) {
        part = obj->part[i];
        math_vec3_add(&part->pos, &part->pos, &part->vel);
        if (obj->kind == 5) {
            part->scale.x -= 0.149999991f;
            if (part->scale.x <= 0.0f) {
                part->scale.x = 0.0f;
            }
            part->scale.y = part->scale.x;
        } else if (obj->kind == 6) {
            part->scale.x += 0.149999991f;
            if (part->scale.x <= 0.0f) {
                part->active = 0;
            } else {
                part->active = 1;
            }
            part->scale.y = part->scale.x;
        }
    }
    if (--obj->timer <= 0) {
        obj_destroy(obj);
    }
}

/* Spawns three groups of streak sprites */
void demo_spawn_speed_lines(int kind, int time)
{
    GameObject *obj;
    int i;
    int j;

    if (g_render_frame_skip_on != 0) {
        time = (int)((float)time * 0.833333313f);
    }
    for (j = 0; j < 3; j++) {
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
            obj->update = demo_tick_speed_lines;
            obj->active = 1;
            obj->slot = 2;
            obj->visible = 1;
            obj->kind = kind;
            obj->flags = DRAW_POS_ROT;
            obj->prio = 0;
            obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
            obj->rot.x = obj->rot.y = obj->rot.z = 0;
            for (i = 0; i < 10; i++) {
                obj->part[i]->active = 1;
                obj->part[i]->timer = 0;
                obj->part[i]->flags = DRAW_POS_ROT_SCALE;
                obj_part_set_model(obj->part[i], g_res_syukyaku, 26);
            }
            obj->timer = time;
        }
    }
}
