/* @unit 0c038418-0c038640 -extra=a=400 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

extern int game_should_end_effects(GameObject *o);
extern void fx_spawn_jack_row_pulse(GameObject *o, int k);

void fx_tick_jack_model_row(GameObject *o)
{
    if (game_should_end_effects(o)) {
        o->state = 6;
    }
    if (((Fighter *)o->owner)->step2 > 2 || ((Fighter *)o->owner)->state_id != 11) {
        o->count_a = 1;
    }
    switch (o->state) {
    case 0:
        fx_spawn_jack_row_pulse(o, 0);
        o->part[0]->color.a = 0.0f;
        o->part[1]->color.a = 0.0f;
        o->timer = 20;
        o->count_a = 0;
        o->state++;
        break;
    case 1:
        if (--o->timer == 0) {
            o->timer = 270;
            o->state++;
        }
        break;
    case 2:
        o->timer += 3;
        o->part[0]->color.a =
            (math_sin_angle16((int)((float)o->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        o->part[1]->color.a =
            (math_sin_angle16((int)((float)o->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        if (o->timer == 450) {
            o->state++;
        }
        break;
    case 3:
        o->timer += 3;
        o->part[0]->color.a =
            (math_sin_angle16((int)((float)o->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 0.7f +
            0.29999998f;
        if (o->timer % 360 == 90 && o->count_a) {
            o->state++;
        }
        break;
    case 4:
        o->timer += 3;
        o->part[0]->color.a =
            (math_sin_angle16((int)((float)o->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        o->part[1]->color.a =
            (math_sin_angle16((int)((float)o->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        if (o->timer % 360 == 270) {
            o->state++;
        }
        break;
    case 5:
        obj_destroy(o);
        break;
    case 6:
        obj_destroy(o);
        break;
    }
}
