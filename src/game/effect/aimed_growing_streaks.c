/* @unit 0c04512c-0c0454b4 -extra=a=400 */

#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern char g_res_kyoutsuu;

extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern float math_vec3_length(Vec3 *v);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *p, void *res, signed char id);
extern float math_rand_float(void);

void fx_tick_aimed_growing_streaks(GameObject *o);

/* Spawns a streak burst at pos, turned to rot, unless the camera is within 300 units of it. Kind 0
   is one randomly rolled streak model; any other kind adds two more streaks that face opposite
   ways. */
void fx_spawn_aimed_growing_streaks(Vec3 *pos, Rot3 *rot, signed char kind)
{
    Vec3 to_eye;
    GameObject *obj;
    ObjPart *part;
    signed char nparts;
    signed char i;

    math_vec3_sub(&to_eye, &g_cam_records[0].eye[1], pos);
    if (math_vec3_length(&to_eye) <= 300.0f) {
        return;
    }
    if (!kind) {
        nparts = 1;
    } else {
        nparts = 3;
    }
    if ((obj = obj_create(OBJ_CLASS_FX, 1, nparts, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->visible = 1;
    obj->slot = 2;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = LIGHT_SCENE;
    obj->update = fx_tick_aimed_growing_streaks;
    obj->attach_mtx = 0;
    obj->rot = *rot;
    obj->pos = *pos;
    obj->scale = k_aimed_growing_streaks_scale_one;
    part = obj->part[0];
    obj_part_set_model(part, &g_res_kyoutsuu, 105);
    part->active = 1;
    part->flags = DRAW_ROT_Z | DRAW_SCALE | DRAW_TINT;
    part->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 32) << 11;
    part->scale.z = (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 6 + 5) / 10.0f;
    (*(Vec3 *)&part->color.r) = k_aimed_growing_streaks_scale_one;
    if ((obj->step2 = kind) != 0) {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.199999928f;
        for (i = 1; i < 3; i++) {
            part = obj->part[i];
            obj_part_set_model(part, &g_res_kyoutsuu, 122);
            part->active = 1;
            part->flags = DRAW_ROT_Y | DRAW_ROT_Z | DRAW_SCALE | DRAW_TINT;
            part->rot.y = i * ANGLE_180;
            part->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 32) << 11;
            part->scale = k_aimed_growing_streaks_scale_zero;
            (*(Vec3 *)&part->color.r) = k_aimed_growing_streaks_scale_one;
        }
    }
}

/* Grows every streak each frame, holds full brightness for eight frames, then darkens the tint to
   black and destroys the effect. The extra pair alternates between two models. */
void fx_tick_aimed_growing_streaks(GameObject *obj)
{
    ObjPart *part;
    signed char i;
    signed char flicker;

    if (obj->step2) {
        flicker = g_frame_counter & 1;
        for (i = 1; i < 3; i++) {
            part = obj->part[i];
            part->scale.x += 0.3999999762f;
            part->scale.y += 0.3999999762f;
            part->scale.z += 0.3999999762f;
            obj_part_change_model(part, &g_res_kyoutsuu, flicker + 122);
            switch (obj->state) {
            case 2:
                part->color.r -= 0.09999999404f;
                part->color.g -= 0.09999999404f;
                part->color.b -= 0.09999999404f;
                break;
            }
        }
    }
    part = obj->part[0];
    part->scale.x += 0.01999999955f;
    part->scale.y += 0.01999999955f;
    part->scale.z += 0.01999999955f;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 8;
    case 1:
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        part->color.r -= 0.09999999404f;
        part->color.g -= 0.09999999404f;
        part->color.b -= 0.09999999404f;
        if (part->color.r <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
