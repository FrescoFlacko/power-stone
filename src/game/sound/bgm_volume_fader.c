/* @unit 0c0488b8-0c048aa0 -extra=a=400 */
/* BGM volume fade task */
#include "game/globals.h"
#include "game/protos.h"


void fx_spawn_bgm_volume_fader(char channel, char mode, char time, short delay)
{
    GameObject *o;

    if ((o = obj_create(6, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 0;
        o->flags = 33;
        o->prio = 1;
        o->update = fx_tick_bgm_volume_fader;
        o->attach_mtx = 0;
        channel &= 7;
        o->f0f = channel;
        o->state = mode;
        o->timer = time;
        o->count_b = delay;
    }
}

void fx_tick_bgm_volume_fader(GameObject *o)
{
    float down;
    float up;

    if (game_play_is_state_07())
        o->state = 10;
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            if (o->count_b-- == 0)
                o->sub++;
            break;
        case 1:
            o->count_a = o->timer;
            o->sub++;
        case 2:
            o->count_a--;
            down = (float)o->count_a / (float)o->timer * 127.0f;
            bgm_set_volume(o->f0f, (int)down);
            if (o->count_a == 0)
                o->state = 10;
            break;
        }
        break;
    case 1:
        switch (o->sub) {
        case 0:
            if (o->count_b-- == 0)
                o->sub++;
            break;
        case 1:
            o->count_a = 0;
            o->sub++;
        case 2:
            o->count_a++;
            up = (float)o->count_a / (float)o->timer * 127.0f;
            bgm_set_volume(o->f0f, (int)up);
            if (o->count_a == o->timer)
                o->state = 10;
            break;
        }
        break;
    case 2:
        switch (o->sub) {
        case 0:
            if (o->count_b-- == 0)
                o->sub++;
            break;
        case 1:
            o->state = 10;
            bgm_set_volume(o->f0f, o->timer);
            break;
        }
        break;
    case 10:
    default:
        obj_destroy(o);
        break;
    }
}
