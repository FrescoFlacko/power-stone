/* @unit 0c0b4d54-0c0b4dc4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
#define ANG16(d) ((int)((float)(d)*65536.0f / 360.0f + 0.5f) & 0xFFFF)

void stage_gimmick_35_update(GameObject *o)
{
    if (++o->timer >= 360) {
        o->timer = 0;
    }
    o->part[0]->rot.x = ANG16(o->timer);
    o->part[1]->rot.y = ANG16(o->timer);
}
