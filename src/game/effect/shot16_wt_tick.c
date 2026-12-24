/* @unit 0c0ba090-0c0bb2e8 @fill 00 -macsave=1 -extra=a=400 */
/* Update of effect 16: a charged energy ball held at the owner's hand, thrown and then faded out. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void fx_spawn_wangtang_scatter(GameObject *o, int k);
extern void fx_spawn_wangtang_trail_puff(GameObject *o, int k);

#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
#define OWNER(o) ((Fighter *)(o)->owner)
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define JITTER() ((float)RAND(100) / 1000.0f)
#define RAND_DEG(n) ((int)((float)RAND(n) * ANGLE_TURN / DEGREES_TURN))
#define SHAKE_PART(o, i)                                             \
    (o)->part[i]->scale.x = (o)->scale.x + JITTER() + -0.049999997f; \
    (o)->part[i]->scale.y = (o)->scale.y + JITTER() + -0.049999997f; \
    (o)->part[i]->scale.z = (o)->scale.z + JITTER() + -0.049999997f
#define THROW(o, spd)                                                                \
    (o)->vel.x = (spd)[(o)->count_c] * math_sin_angle16(HEADING_BASE - (o)->rot.x) * \
                 math_cos_angle16(HEADING_BASE - (o)->rot.y);                        \
    (o)->vel.y = (spd)[(o)->count_c] * math_cos_angle16(HEADING_BASE - (o)->rot.x);  \
    (o)->vel.z = (spd)[(o)->count_c] * math_sin_angle16(HEADING_BASE - (o)->rot.x) * \
                 math_sin_angle16(HEADING_BASE - (o)->rot.y)

/* Runs Wang-Tang's giant energy ball. It appears after 30 frames, grows above him for 50 while it
   aims at the opponent, and is thrown. While it flies it changes attack records every fourth
   frame, slows down after each hit, and after ten hits, 240 frames or a wall it shrinks and
   bursts. If Wang-Tang is interrupted while it grows, it shrinks away (state 6). */
void fx_update_16(GameObject *obj)
{
    Vec3 target;
    Fighter *fighter;
    float dy, dz, dx;
    int angle;

    if (game_should_end_effects())
        obj->state = 8;
    switch (obj->state) {
    case 0:
        obj->special_flag = 2;
        obj->timer = 30;
        obj->state++;
    case 1:
        if (OWNER(obj)->state_id != PL_STATE_SPECIAL) {
            obj->state = 8;
            return;
        }
        if (--obj->timer == 0) {
            obj->visible = 1;
            obj_set_record_char(obj, 121);
            snd_play_char_voice(OWNER(obj), 48);
            fx_spawn_wangtang_scatter(obj, 1);
            fx_spawn_wangtang_scatter(obj, 2);
            fx_spawn_wangtang_scatter(obj, 3);
            fx_spawn_wangtang_scatter(obj, 1);
            fx_spawn_wangtang_scatter(obj, 2);
            fx_spawn_wangtang_scatter(obj, 3);
            obj->timer = 240;
            obj->count_a = 50;
            obj->count_b = 0;
            obj->state++;
        }
        break;
    case 2:
        if (OWNER(obj)->state_id != PL_STATE_SPECIAL) {
            obj->state = 6;
            return;
        }
        obj->pos.y = OWNER(obj)->pos.y + obj->scale.y * 1000.0f + 225.0f;
        thunk_math_mat_get_translate(
            &(fighter = PLAYER(OWNER(obj)->opponent->slot))->body[fighter->power_form][4], &target);
        dx = target.x - obj->pos.x;
        dy = target.y - obj->pos.y;
        dz = target.z - obj->pos.z;
        if (dx == 0.0f)
            dx = 9.99999997e-07f;
        if (dy == 0.0f)
            dy = 9.99999997e-07f;
        if (dz == 0.0f)
            dz = 9.99999997e-07f;
        angle = math_atan_angle16(-dz / dx);
        if (dx < 0.0f)
            angle += ANGLE_180;
        angle += ANGLE_90;
        angle = (unsigned short)angle;
        obj->rot.y = angle;
        angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f)
            angle += ANGLE_180;
        angle += ANGLE_90;
        angle = (unsigned short)angle;
        obj->rot.x = -angle;
        obj->rot.z += 1820;
        obj->scale.x += k_fx_update_16_scale[obj->count_c] / 1000.0f / 50.0f;
        obj->scale.y += k_fx_update_16_scale[obj->count_c] / 1000.0f / 50.0f;
        obj->scale.z += k_fx_update_16_scale[obj->count_c] / 1000.0f / 50.0f;
        SHAKE_PART(obj, 1);
        SHAKE_PART(obj, 2);
        obj->part[1]->rot.z += RAND_DEG(17);
        obj->part[2]->rot.z += RAND_DEG(53);
        if (--obj->count_a == 0) {
            THROW(obj, k_wt_throw_speeds_a);
            if (obj->nwalls)
                obj->count_c = 0;
            else
                obj->count_c = 1;
            obj->hit_count = 0;
            obj->state++;
        }
        break;
    case 3:
        obj->rot.z += 1820;
        SHAKE_PART(obj, 1);
        SHAKE_PART(obj, 2);
        obj->part[1]->rot.z += RAND_DEG(17);
        obj->part[2]->rot.z += RAND_DEG(55);
        if (obj->hit_count && pl_get_hit_count_of_opponent(obj) == 1) {
            obj->hit_count = 0;
            obj->count_b++;
            THROW(obj, k_wt_throw_speeds_b);
        }
        obj->pos.x += obj->vel.x;
        obj->pos.y -= obj->vel.y;
        obj->pos.z += obj->vel.z;
        if (obj->timer % 4 == 0) {
            if (obj->count_b < 9) {
                if (obj->timer % 8 == 0)
                    obj_set_record_char(obj, 115);
                else
                    obj_set_record_char(obj, 122);
            } else {
                obj_set_record_char(obj, 121);
            }
        }
        if (!obj->nwalls)
            obj->count_c = 1;
        if (obj->count_b == 10 || --obj->timer == 0 || (obj->nwalls && obj->count_c)) {
            snd_play_char_voice(OWNER(obj), 49);
            fx_spawn_wangtang_trail_puff(obj, 0);
            obj->timer = 60;
            obj->state++;
        }
        break;
    case 4:
        obj->rot.z += 3094;
        obj->scale.x = obj->scale.y = obj->scale.z -= 0.01f;
        obj->part[0]->scale.x = JITTER() + -0.049999997f;
        obj->part[0]->scale.y = JITTER() + -0.049999997f;
        obj->part[0]->scale.z = JITTER() + -0.049999997f;
        SHAKE_PART(obj, 1);
        SHAKE_PART(obj, 2);
        obj->part[1]->rot.z += RAND_DEG(17);
        obj->part[2]->rot.z += RAND_DEG(53);
        if (obj->scale.x < 0.099999994f) {
            snd_play_char_voice(OWNER(obj), 34);
            obj->part[1]->active = 0;
            obj->part[2]->active = 0;
            obj->hit_a = 0;
            obj->hit_b = 0;
            obj->timer = 30;
            obj->state++;
        }
        break;
    case 5:
        obj->scale.x += 0.099999994f;
        obj->scale.y += 0.099999994f;
        obj->scale.z += 0.099999994f;
        obj->part[1]->scale.x = obj->scale.x;
        obj->part[1]->scale.y = obj->scale.y;
        obj->part[1]->scale.z = obj->scale.z;
        obj->part[2]->scale.x = obj->scale.x;
        obj->part[2]->scale.y = obj->scale.y;
        obj->part[2]->scale.z = obj->scale.z;
        obj->part[1]->rot.z += RAND_DEG(17);
        obj->part[2]->rot.z += RAND_DEG(55);
        if (--obj->timer == 0) {
            obj->state++;
            obj->state++;
            obj->state++;
        }
        break;
    case 6:
        obj->rot.z += 3094;
        obj->scale.x = obj->scale.y = obj->scale.z -= 0.005f;
        SHAKE_PART(obj, 1);
        SHAKE_PART(obj, 2);
        obj->part[1]->rot.z += RAND_DEG(17);
        obj->part[2]->rot.z += RAND_DEG(53);
        if (obj->scale.x < 0.0f) {
            obj->part[0]->active = 0;
            obj->part[1]->active = 0;
            obj->part[2]->active = 0;
            obj->hit_a = 0;
            obj->hit_b = 0;
            obj->timer = 90;
            obj->state++;
        }
        break;
    case 7:
        if (--obj->timer == 0)
            obj->state++;
        break;
    case 8:
        snd_play_char_voice(OWNER(obj), 49);
        obj_destroy(obj);
        break;
    }
}
