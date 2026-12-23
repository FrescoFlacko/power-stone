/* @unit 0c0ba090-0c0bb2e8 @fill 00 -macsave=1 -extra=a=400 */
/* Update of effect 16: a charged energy ball held at the owner's hand, thrown and then faded out. */
#include "game/globals.h"
#include "game/protos.h"

extern void fx_spawn_wangtang_scatter(GameObject *o, int k);
extern void fx_spawn_wangtang_trail_puff(GameObject *o, int k);

#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
#define OWNER(o) ((Fighter *)(o)->owner)
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define JITTER() ((float)RAND(100) / 1000.0f)
#define RAND_DEG(n) ((int)((float)RAND(n) * 65536.0f / 360.0f))
#define SHAKE_PART(o, i)                                             \
    (o)->part[i]->scale.x = (o)->scale.x + JITTER() + -0.049999997f; \
    (o)->part[i]->scale.y = (o)->scale.y + JITTER() + -0.049999997f; \
    (o)->part[i]->scale.z = (o)->scale.z + JITTER() + -0.049999997f
#define THROW(o, spd)                                                           \
    (o)->vel.x = (spd)[(o)->count_c] * math_sin_angle16(0x14000 - (o)->rot.x) * \
                 math_cos_angle16(0x14000 - (o)->rot.y);                        \
    (o)->vel.y = (spd)[(o)->count_c] * math_cos_angle16(0x14000 - (o)->rot.x);  \
    (o)->vel.z = (spd)[(o)->count_c] * math_sin_angle16(0x14000 - (o)->rot.x) * \
                 math_sin_angle16(0x14000 - (o)->rot.y)

void fx_update_16(GameObject *o)
{
    Vec3 v;
    Fighter *pl;
    float dy, dz, dx;
    int a;

    if (game_should_end_effects())
        o->state = 8;
    switch (o->state) {
    case 0:
        o->special_flag = 2;
        o->timer = 30;
        o->state++;
    case 1:
        if (OWNER(o)->state_id != 11) {
            o->state = 8;
            return;
        }
        if (--o->timer == 0) {
            o->visible = 1;
            obj_set_record_char(o, 121);
            snd_play_char_voice(OWNER(o), 48);
            fx_spawn_wangtang_scatter(o, 1);
            fx_spawn_wangtang_scatter(o, 2);
            fx_spawn_wangtang_scatter(o, 3);
            fx_spawn_wangtang_scatter(o, 1);
            fx_spawn_wangtang_scatter(o, 2);
            fx_spawn_wangtang_scatter(o, 3);
            o->timer = 240;
            o->count_a = 50;
            o->count_b = 0;
            o->state++;
        }
        break;
    case 2:
        if (OWNER(o)->state_id != 11) {
            o->state = 6;
            return;
        }
        o->pos.y = OWNER(o)->pos.y + o->scale.y * 1000.0f + 225.0f;
        thunk_math_mat_get_translate(
            &(pl = PLAYER(OWNER(o)->opponent->slot))->body[pl->power_form][4], &v);
        dx = v.x - o->pos.x;
        dy = v.y - o->pos.y;
        dz = v.z - o->pos.z;
        if (dx == 0.0f)
            dx = 9.99999997e-07f;
        if (dy == 0.0f)
            dy = 9.99999997e-07f;
        if (dz == 0.0f)
            dz = 9.99999997e-07f;
        a = math_atan_angle16(-dz / dx);
        if (dx < 0.0f)
            a += 0x8000;
        a += 0x4000;
        a = (unsigned short)a;
        o->rot.y = a;
        a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f)
            a += 0x8000;
        a += 0x4000;
        a = (unsigned short)a;
        o->rot.x = -a;
        o->rot.z += 1820;
        o->scale.x += k_fx_update_16_scale[o->count_c] / 1000.0f / 50.0f;
        o->scale.y += k_fx_update_16_scale[o->count_c] / 1000.0f / 50.0f;
        o->scale.z += k_fx_update_16_scale[o->count_c] / 1000.0f / 50.0f;
        SHAKE_PART(o, 1);
        SHAKE_PART(o, 2);
        o->part[1]->rot.z += RAND_DEG(17);
        o->part[2]->rot.z += RAND_DEG(53);
        if (--o->count_a == 0) {
            THROW(o, k_wt_throw_speeds_a);
            if (o->nwalls)
                o->count_c = 0;
            else
                o->count_c = 1;
            o->hit_count = 0;
            o->state++;
        }
        break;
    case 3:
        o->rot.z += 1820;
        SHAKE_PART(o, 1);
        SHAKE_PART(o, 2);
        o->part[1]->rot.z += RAND_DEG(17);
        o->part[2]->rot.z += RAND_DEG(55);
        if (o->hit_count && pl_get_hit_count_of_opponent(o) == 1) {
            o->hit_count = 0;
            o->count_b++;
            THROW(o, k_wt_throw_speeds_b);
        }
        o->pos.x += o->vel.x;
        o->pos.y -= o->vel.y;
        o->pos.z += o->vel.z;
        if (o->timer % 4 == 0) {
            if (o->count_b < 9) {
                if (o->timer % 8 == 0)
                    obj_set_record_char(o, 115);
                else
                    obj_set_record_char(o, 122);
            } else {
                obj_set_record_char(o, 121);
            }
        }
        if (!o->nwalls)
            o->count_c = 1;
        if (o->count_b == 10 || --o->timer == 0 || (o->nwalls && o->count_c)) {
            snd_play_char_voice(OWNER(o), 49);
            fx_spawn_wangtang_trail_puff(o, 0);
            o->timer = 60;
            o->state++;
        }
        break;
    case 4:
        o->rot.z += 3094;
        o->scale.x = o->scale.y = o->scale.z -= 0.01f;
        o->part[0]->scale.x = JITTER() + -0.049999997f;
        o->part[0]->scale.y = JITTER() + -0.049999997f;
        o->part[0]->scale.z = JITTER() + -0.049999997f;
        SHAKE_PART(o, 1);
        SHAKE_PART(o, 2);
        o->part[1]->rot.z += RAND_DEG(17);
        o->part[2]->rot.z += RAND_DEG(53);
        if (o->scale.x < 0.099999994f) {
            snd_play_char_voice(OWNER(o), 34);
            o->part[1]->active = 0;
            o->part[2]->active = 0;
            o->hit_a = 0;
            o->hit_b = 0;
            o->timer = 30;
            o->state++;
        }
        break;
    case 5:
        o->scale.x += 0.099999994f;
        o->scale.y += 0.099999994f;
        o->scale.z += 0.099999994f;
        o->part[1]->scale.x = o->scale.x;
        o->part[1]->scale.y = o->scale.y;
        o->part[1]->scale.z = o->scale.z;
        o->part[2]->scale.x = o->scale.x;
        o->part[2]->scale.y = o->scale.y;
        o->part[2]->scale.z = o->scale.z;
        o->part[1]->rot.z += RAND_DEG(17);
        o->part[2]->rot.z += RAND_DEG(55);
        if (--o->timer == 0) {
            o->state++;
            o->state++;
            o->state++;
        }
        break;
    case 6:
        o->rot.z += 3094;
        o->scale.x = o->scale.y = o->scale.z -= 0.005f;
        SHAKE_PART(o, 1);
        SHAKE_PART(o, 2);
        o->part[1]->rot.z += RAND_DEG(17);
        o->part[2]->rot.z += RAND_DEG(53);
        if (o->scale.x < 0.0f) {
            o->part[0]->active = 0;
            o->part[1]->active = 0;
            o->part[2]->active = 0;
            o->hit_a = 0;
            o->hit_b = 0;
            o->timer = 90;
            o->state++;
        }
        break;
    case 7:
        if (--o->timer == 0)
            o->state++;
        break;
    case 8:
        snd_play_char_voice(OWNER(o), 49);
        obj_destroy(o);
        break;
    }
}
