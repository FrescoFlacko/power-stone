/* @unit 0c0488b8-0c048aa0 -extra=a=400 */
/* BGM volume fade task */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


void fx_spawn_bgm_volume_fader(char channel, char mode, char time, short delay)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 0;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_bgm_volume_fader;
        obj->attach_mtx = 0;
        channel &= 7;
        obj->work_d = channel;
        obj->state = mode;
        obj->timer = time;
        obj->count_b = delay;
    }
}

/* Changes a music stream's volume after a delay (count_b). State 0 fades out over timer frames,
   state 1 fades in and state 2 sets the volume to timer at once. */
void fx_tick_bgm_volume_fader(GameObject *obj)
{
    float down;
    float volume;

    if (game_play_is_state_07())
        obj->state = 10;
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            if (obj->count_b-- == 0)
                obj->sub++;
            break;
        case 1:
            obj->count_a = obj->timer;
            obj->sub++;
        case 2:
            obj->count_a--;
            down = (float)obj->count_a / (float)obj->timer * 127.0f;
            bgm_set_volume(obj->work_d, (int)down);
            if (obj->count_a == 0)
                obj->state = 10;
            break;
        }
        break;
    case 1:
        switch (obj->sub) {
        case 0:
            if (obj->count_b-- == 0)
                obj->sub++;
            break;
        case 1:
            obj->count_a = 0;
            obj->sub++;
        case 2:
            obj->count_a++;
            volume = (float)obj->count_a / (float)obj->timer * 127.0f;
            bgm_set_volume(obj->work_d, (int)volume);
            if (obj->count_a == obj->timer)
                obj->state = 10;
            break;
        }
        break;
    case 2:
        switch (obj->sub) {
        case 0:
            if (obj->count_b-- == 0)
                obj->sub++;
            break;
        case 1:
            obj->state = 10;
            bgm_set_volume(obj->work_d, obj->timer);
            break;
        }
        break;
    case 10:
    default:
        obj_destroy(obj);
        break;
    }
}
