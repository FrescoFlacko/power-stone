/* @unit 0c0b4d54-0c0b4dc4 -extra=a=400 */
/* Gimmick 35: two turning decorations. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
#define ANG16(d) ((int)((float)(d)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xFFFF)

/* Gimmick 35: turns two parts by one degree per frame */
void stage_gimmick_35_update(GameObject *obj)
{
    if (++obj->timer >= 360) {
        obj->timer = 0;
    }
    obj->part[0]->rot.x = ANG16(obj->timer);
    obj->part[1]->rot.y = ANG16(obj->timer);
}
