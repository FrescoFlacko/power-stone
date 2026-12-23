/* @unit 0c0a02d4-0c0a0370 */
#include "game/globals.h"
#include "game/protos.h"


int pl_snap_to_climb_obj_kind2(GameObject *o, float dist)
{
    char n;
    if ((n = hit_find_interactable_contact((Fighter *)o, 2)) != 0) {
        o->pos.x = o->contacts[n - 1]->pos.x - math_cos_angle16(-o->rot.y + 0x14000) * dist;
        o->pos.z = o->contacts[n - 1]->pos.z - math_sin_angle16(-o->rot.y + 0x14000) * dist;
        o->rot.y = o->contacts[n - 1]->rot.y;
        return 0;
    }
    return 1;
}
