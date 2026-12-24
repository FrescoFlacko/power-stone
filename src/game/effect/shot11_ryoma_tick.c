/* @unit 0c0b8b00-0c0b8ddc -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Drops the ball into shape over three frames, then lets it hit for 120 frames while it pulses.
   From frame 30 it bends towards the owner fighter's position every fourth frame. It leaves a
   flash when it hits, and shrinks away when its time is up. */
void fx_update_11(GameObject *obj)
{
    Vec3 to_target;

    switch (obj->state) {
    case 0:
        obj->timer = 3;
        obj->part[0]->scale.y = 4.0f;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->part[0]->scale.y -= 1.0f;
            if (--obj->timer == 0) {
                obj->sub++;
                obj->part[0]->scale.y = 1.0f;
                obj->timer = 120;
                obj->count_a = 30;
                obj->hit_a = 4;
                obj->hit_b = 1;
            }
            break;
        case 1:
            if (obj->timer & 4) {
                obj->part[1]->scale.x -= 0.12f;
                obj->part[0]->scale.x += 0.12f;
            } else {
                obj->part[1]->scale.x += 0.12f;
                obj->part[0]->scale.x -= 0.12f;
            }
            obj->part[0]->rot.z += 0x5B0;
            obj->part[1]->rot.z += 0x2D8;
            obj->part[0]->scale.y = obj->part[0]->scale.z = obj->part[0]->scale.x;
            obj->part[1]->scale.y = obj->part[1]->scale.z = obj->part[1]->scale.x;
            if (--obj->count_a == 0) {
                obj->count_a = 4;
                thunk_math_mat_get_translate(
                    &PLAYER(obj->owner->slot)->body[PLAYER(obj->owner->slot)->power_form][0],
                    &to_target);
                math_vec3_sub(&to_target, &to_target, &obj->pos);
                math_vec3_normalize(&obj->vel);
                math_vec3_normalize(&to_target);
                math_vec3_add(&obj->vel, &to_target, &to_target);
                math_vec3_normalize(&obj->vel);
                math_vec3_mul_xyz(&obj->vel, 8.0f, 8.0f, 8.0f);
            }
            math_vec3_add(&obj->pos, &obj->pos, &obj->vel);
            if (--obj->timer == 0) {
                obj->hit_a = 0;
                obj->hit_b = 0;
                obj->state = 2;
            }
            if (obj->hit_count || obj->hit_effect_on) {
                obj->state = 3;
                fx_spawn_ryoma_shot_hit_flash(obj);
                snd_play_char_voice((Fighter *)obj, 50);
            }
            break;
        }
        if (game_should_end_effects())
            obj->state = 3;
        break;
    case 2:
        obj->timer--;
        if (obj->timer & 8)
            obj->part[1]->scale.x += 0.04f;
        else
            obj->part[1]->scale.x -= 0.04f;
        obj->scale.x -= 0.099999994f;
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = obj->scale.z =
            obj->scale.y = obj->scale.x;
        if (obj->scale.x <= 0.0f)
            obj->state++;
        if (game_should_end_effects())
            obj->state = 3;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
