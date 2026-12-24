/* @unit 0c0a10b6-0c0a11f4 @fill 00 -extra=a=400 */
/* Tests for running into an object. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Tests if a fighter moves toward an object within 40 degrees */
signed char pl_is_moving_toward_obj(Fighter *fighter, Fighter *target)
{
    Vec3 dir;
    float vel_x, vel_z, dir_x, dir_z;
    float cosine;

    dir.x = target->pos.x - fighter->pos.x;
    dir.z = target->pos.z - fighter->pos.z;
    dir.y = 0.0f;
    math_vec3_normalize(&dir);
    cosine = math_signed_sqrt((vel_x = fighter->vel.x) * vel_x + (vel_z = fighter->vel.z) * vel_z) *
             math_signed_sqrt((dir_x = dir.x) * dir_x + (dir_z = dir.z) * dir_z);
    if (cosine == 0.0f)
        cosine = 9.9999994e-8f;
    cosine = (fighter->vel.x * dir.x + fighter->vel.z * dir.z) / cosine;
    return cosine > 0.76604396f;
}

/* Tests if a fighter runs into an object it can vault */
int pl_is_running_at_vault_obj(Fighter *fighter)
{
    signed char hit;
    float height;

    if ((hit = hit_find_interactable_contact(fighter, INTERACT_VAULT)) != 0) {
        height = hit_get_body_top_or_bottom(fighter->contacts[hit - 1], 1) - fighter->pos.y;
        if (height < 8.0f) {
            if (height > -8.0f) {
                if (pl_is_moving_toward_obj(fighter, fighter->contacts[hit - 1]))
                    return 1;
            }
        }
    }
    return 0;
}
