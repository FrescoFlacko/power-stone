/* @unit 0c0b8b00-0c0b8ddc -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_update_11(GameObject *o)
{
    Vec3 v;

    switch (o->state) {
    case 0:
        o->timer = 3;
        o->part[0]->scale.y = 4.0f;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            o->part[0]->scale.y -= 1.0f;
            if (--o->timer == 0) {
                o->sub++;
                o->part[0]->scale.y = 1.0f;
                o->timer = 120;
                o->count_a = 30;
                o->hit_a = 4;
                o->hit_b = 1;
            }
            break;
        case 1:
            if (o->timer & 4) {
                o->part[1]->scale.x -= 0.12f;
                o->part[0]->scale.x += 0.12f;
            } else {
                o->part[1]->scale.x += 0.12f;
                o->part[0]->scale.x -= 0.12f;
            }
            o->part[0]->rot.z += 0x5B0;
            o->part[1]->rot.z += 0x2D8;
            o->part[0]->scale.y = o->part[0]->scale.z = o->part[0]->scale.x;
            o->part[1]->scale.y = o->part[1]->scale.z = o->part[1]->scale.x;
            if (--o->count_a == 0) {
                o->count_a = 4;
                thunk_math_mat_get_translate(
                    &PLAYER(o->owner->slot)->body[PLAYER(o->owner->slot)->power_form][0], &v);
                math_vec3_sub(&v, &v, &o->pos);
                math_vec3_normalize(&o->vel);
                math_vec3_normalize(&v);
                math_vec3_add(&o->vel, &v, &v);
                math_vec3_normalize(&o->vel);
                math_vec3_mul_xyz(&o->vel, 8.0f, 8.0f, 8.0f);
            }
            math_vec3_add(&o->pos, &o->pos, &o->vel);
            if (--o->timer == 0) {
                o->hit_a = 0;
                o->hit_b = 0;
                o->state = 2;
            }
            if (o->hit_count || o->hit_effect_on) {
                o->state = 3;
                fx_spawn_ryoma_shot_hit_flash(o);
                snd_play_char_voice((Fighter *)o, 50);
            }
            break;
        }
        if (game_should_end_effects())
            o->state = 3;
        break;
    case 2:
        o->timer--;
        if (o->timer & 8)
            o->part[1]->scale.x += 0.04f;
        else
            o->part[1]->scale.x -= 0.04f;
        o->scale.x -= 0.099999994f;
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = o->scale.z = o->scale.y =
            o->scale.x;
        if (o->scale.x <= 0.0f)
            o->state++;
        if (game_should_end_effects())
            o->state = 3;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
