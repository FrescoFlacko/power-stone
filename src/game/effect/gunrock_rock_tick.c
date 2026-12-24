/* @unit 0c0bd930-0c0bda68 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void fx_spawn_random_burst_sprites(GameObject *src, int n);

/* Moves Gunrock's rock until it hits or its time ends */
void fx_update_gunrock_rock(GameObject *obj)
{
    Vec3 joint_pos;

    if (game_should_end_effects() == 1)
        obj->state = -1;
    switch (obj->state) {
    case 0:
        obj->pos.y += obj->vel.y;
        obj->vel.y += obj->acc.y;
        if (--obj->timer == 0) {
            obj->state = 1;
            break;
        }
        thunk_math_mat_get_translate(PLAYER(1 - obj->slot)->body[PLAYER(1 - obj->slot)->power_form],
                                     &joint_pos);
        if (obj->pos.y > joint_pos.y + 0.0f)
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
        else
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 0;
        if (hit_has_any_contact(obj)) {
            fx_spawn_random_burst_sprites(obj, 0);
            if ((unsigned int)(math_rand_float() * RAND_SPAN) % 2 == 0)
                snd_play_char_voice(((Fighter *)obj->owner), 50);
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
