/* @unit 0c0bd930-0c0bda68 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void fx_spawn_random_burst_sprites(GameObject *src, int n);

void fx_update_gunrock_rock(GameObject *o)
{
    Vec3 v;

    if (game_should_end_effects() == 1)
        o->state = -1;
    switch (o->state) {
    case 0:
        o->pos.y += o->vel.y;
        o->vel.y += o->acc.y;
        if (--o->timer == 0) {
            o->state = 1;
            break;
        }
        thunk_math_mat_get_translate(PLAYER(1 - o->slot)->body[PLAYER(1 - o->slot)->power_form],
                                     &v);
        if (o->pos.y > v.y + 0.0f)
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
        else
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 0;
        if (hit_has_any_contact(o)) {
            fx_spawn_random_burst_sprites(o, 0);
            if ((unsigned int)(math_rand_float() * 255.0f) % 2 == 0)
                snd_play_char_voice(((Fighter *)o->owner), 50);
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
