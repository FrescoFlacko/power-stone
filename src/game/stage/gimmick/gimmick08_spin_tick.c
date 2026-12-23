/* @unit 0c0af644-0c0af7e8 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
#define ANG(d) ((int)((d)*65536.0f / 360.0f + 0.5f) & 0xFFFF)

void stage_gimmick_08_update(GameObject *o)
{
    o->timer++;
    o->part[0]->pos.y = -705.0f + 175.0f * math_sin_angle16(ANG(o->timer));
    o->part[1]->rot.z = ANG(1.0f + 22.0f * math_sin_angle16(ANG(o->timer)));
    o->part[2]->rot.x = ANG(o->timer);
    o->part[4]->rot.z = ANG(-30.0f * math_sin_angle16(ANG(o->timer * 2)));
    o->part[5]->pos.y = -235.0f + 75.0f * math_sin_angle16(ANG(o->timer * 2));
    o->part[6]->pos.y = -235.0f + -75.0f * math_sin_angle16(ANG(o->timer * 2));
    o->part[7]->rot.x += 0x100;
    o->part[7]->rot.x &= 0xFFFF;
}
