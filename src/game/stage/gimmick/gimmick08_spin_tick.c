/* @unit 0c0af644-0c0af7e8 -extra=a=400 */
/* Gimmick 8: eight moving parts, movement. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
#define ANG(d) ((int)((d)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xFFFF)

/* Gimmick 8: moves and swings its parts on sine curves */
void stage_gimmick_08_update(GameObject *obj)
{
    obj->timer++;
    obj->part[0]->pos.y = -705.0f + 175.0f * math_sin_angle16(ANG(obj->timer));
    obj->part[1]->rot.z = ANG(1.0f + 22.0f * math_sin_angle16(ANG(obj->timer)));
    obj->part[2]->rot.x = ANG(obj->timer);
    obj->part[4]->rot.z = ANG(-30.0f * math_sin_angle16(ANG(obj->timer * 2)));
    obj->part[5]->pos.y = -235.0f + 75.0f * math_sin_angle16(ANG(obj->timer * 2));
    obj->part[6]->pos.y = -235.0f + -75.0f * math_sin_angle16(ANG(obj->timer * 2));
    obj->part[7]->rot.x += 0x100;
    obj->part[7]->rot.x &= ANGLE_MASK;
}
