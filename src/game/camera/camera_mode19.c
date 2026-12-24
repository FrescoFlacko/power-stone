/* @unit 0c0dc9d4-0c0dca60 -macsave=1 */
/* Camera mode 19: the shots of a throw. */
#include "game/camera/camera.h"

extern CamKey g_cam_keys_mode19[18];

/* Arguments 0 to 17 are single keys, from 32 on they name a keyframe script. Either way the throw state decides
   when the camera ends (cam_update_throw_camera). */
void cam_mode_19(CamRecord *cam)
{
    switch (cam->arg) {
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
        cam_compute_follow(cam, &g_cam_keys_mode19[cam->arg]);
        cam_update_throw_camera(cam);
        return;
    default:
        cam_step_keyframe_script(cam, g_cam_scripts_mode19[cam->arg - 32]);
        cam_update_throw_camera(cam);
        return;
    }
}
