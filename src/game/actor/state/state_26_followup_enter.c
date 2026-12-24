/* @unit 0c0a02d4-0c0a0370 */
/* Where a fighter stands who climbs a front. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Places and turns a fighter beside a climbable object of kind 2 */
int pl_snap_to_climb_obj_kind2(GameObject *obj, float dist)
{
    char contact;
    if ((contact = hit_find_interactable_contact((Fighter *)obj, INTERACT_CLIMB_FRONT)) != 0) {
        obj->pos.x =
            obj->contacts[contact - 1]->pos.x - math_cos_angle16(-obj->rot.y + HEADING_BASE) * dist;
        obj->pos.z =
            obj->contacts[contact - 1]->pos.z - math_sin_angle16(-obj->rot.y + HEADING_BASE) * dist;
        obj->rot.y = obj->contacts[contact - 1]->rot.y;
        return 0;
    }
    return 1;
}
