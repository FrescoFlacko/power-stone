/* @unit 0c038418-0c038640 -extra=a=400 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern int game_should_end_effects(GameObject *o);
extern void fx_spawn_jack_row_pulse(GameObject *o, int k);

/* Fades the two models in, pulses the first one until the special move is past step 2 or over,
   then fades both out. The timer is a sine angle in degrees and advances three a frame. It also
   spawns the pulse model (fx_spawn_jack_row_pulse). */
void fx_tick_jack_model_row(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj->state = 6;
    }
    if (((Fighter *)obj->owner)->step2 > 2 ||
        ((Fighter *)obj->owner)->state_id != PL_STATE_SPECIAL) {
        obj->count_a = 1;
    }
    switch (obj->state) {
    case 0:
        fx_spawn_jack_row_pulse(obj, 0);
        obj->part[0]->color.a = 0.0f;
        obj->part[1]->color.a = 0.0f;
        obj->timer = 20;
        obj->count_a = 0;
        obj->state++;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 270;
            obj->state++;
        }
        break;
    case 2:
        obj->timer += 3;
        obj->part[0]->color.a =
            (math_sin_angle16((int)((float)obj->timer * ANGLE_TURN / DEGREES_TURN)) + 1.0f) / 2.0f *
            1.0f;
        obj->part[1]->color.a =
            (math_sin_angle16((int)((float)obj->timer * ANGLE_TURN / DEGREES_TURN)) + 1.0f) / 2.0f *
            1.0f;
        if (obj->timer == 450) {
            obj->state++;
        }
        break;
    case 3:
        obj->timer += 3;
        obj->part[0]->color.a =
            (math_sin_angle16((int)((float)obj->timer * ANGLE_TURN / DEGREES_TURN)) + 1.0f) / 2.0f *
                0.7f +
            0.29999998f;
        if (obj->timer % 360 == 90 && obj->count_a) {
            obj->state++;
        }
        break;
    case 4:
        obj->timer += 3;
        obj->part[0]->color.a =
            (math_sin_angle16((int)((float)obj->timer * ANGLE_TURN / DEGREES_TURN)) + 1.0f) / 2.0f *
            1.0f;
        obj->part[1]->color.a =
            (math_sin_angle16((int)((float)obj->timer * ANGLE_TURN / DEGREES_TURN)) + 1.0f) / 2.0f *
            1.0f;
        if (obj->timer % 360 == 270) {
            obj->state++;
        }
        break;
    case 5:
        obj_destroy(obj);
        break;
    case 6:
        obj_destroy(obj);
        break;
    }
}
