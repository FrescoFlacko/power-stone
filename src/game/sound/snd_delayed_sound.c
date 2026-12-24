/* @unit 0c04571c-0c0457d0 -extra=a=400 */
/* A task that plays a sound after a delay */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct O {
    char c0;
    char c1;
    char p2;
    char c3;
    char p4;
    char c5;
    short s6;
    char st8;
    char p9[6];
    char c15;
    void (*fn)();
    char p20[0xec - 20];
    short s236;
    char p238[0x118 - 0xee];
    int i280;
} O;
void snd_tick_delayed_sound(O *);
void snd_spawn_delayed_sound(char side, char se_id, char delay)
{
    O *obj;
    if ((obj = (O *)obj_create(OBJ_CLASS_DELAYED, 1, 1, 0))) {
        obj->c0 = 1;
        obj->c1 = 0;
        obj->s6 = 33;
        obj->c5 = 1;
        obj->fn = snd_tick_delayed_sound;
        obj->i280 = 0;
        obj->c3 = side;
        obj->s236 = delay;
        obj->c15 = se_id;
    }
}
void snd_tick_delayed_sound(O *obj)
{
    switch (obj->st8) {
    case 0:
        if (!obj->s236) {
            snd_play_side_se(obj->c3, obj->c15);
            obj->st8 = obj->st8 + 1;
        }
        obj->s236 = obj->s236 - 1;
        break;
    case 1:
        obj_destroy((GameObject *)obj);
        break;
    }
}
