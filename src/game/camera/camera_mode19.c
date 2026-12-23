/* @unit 0c0dc9d4-0c0dca60 -macsave=1 */
#include "game/camera/camera.h"

extern CamKey g_cam_keys_mode19[18];

void cam_mode_19(CamRecord *c)
{
    switch (c->arg) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        cam_compute_follow(c, &g_cam_keys_mode19[c->arg]);
        cam_update_throw_camera(c);
        return;
    default:
        cam_step_keyframe_script(c, g_cam_scripts_mode19[c->arg - 32]);
        cam_update_throw_camera(c);
        return;
    }
}
