/* @unit 0c0d8f10-0c0d9288 -macsave=1 -extra=a=400 */
/* Camera requests: how game code changes the camera mode, and the throw camera. A request only wins against a mode
   of the same or a lower priority; the force functions always win. */
#define OWN_g_cam_records
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern Fighter g_players[2];
extern float math_rand_float(void);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
typedef struct {
    signed char index;
    signed char st[6];
    char p07[0xAC - 7];
    unsigned char priority;
    char pad[0x184 - 0xAD];
    signed char target;
    char p185[0x1A0 - 0x185];
    Vec3 *target_a, *target_b;
} Cam;
extern CamRecord g_cam_records[];

/* Starts a mode whatever runs now. The camera then follows `target` and the other fighter. */
void cam_force_mode(char mode, char target, char priority)
{
    Cam *cam = ((Cam *)g_cam_records);

    cam->st[1] = mode;
    cam->st[2] = cam->st[3] = cam->st[4] = 0;
    cam->st[5] = 0;
    cam->priority = priority;
    cam->target = target;
    cam->target_a = &g_players[target].pos;
    cam->target_b = &g_players[!target].pos;
}

/* A second copy of cam_force_mode. */
void cam_force_mode_dup(char mode, char target, char priority)
{
    Cam *cam = ((Cam *)g_cam_records);

    cam->st[1] = mode;
    cam->st[2] = cam->st[3] = cam->st[4] = 0;
    cam->st[5] = 0;
    cam->priority = priority;
    cam->target = target;
    cam->target_a = &g_players[target].pos;
    cam->target_b = &g_players[!target].pos;
}

/* Requests a mode for two given points instead of the fighters; returns 1 when it was accepted. */
int cam_request_mode_with_args(char mode, unsigned char priority, Vec3 *target_a, Vec3 *target_b)
{
    Cam *cam = ((Cam *)g_cam_records);

    if (priority >= cam->priority) {
        cam->st[1] = mode;
        cam->st[2] = cam->st[3] = cam->st[4] = 0;
        cam->st[5] = 0;
        cam->priority = priority;
        cam->target_a = target_a;
        cam->target_b = target_b;
        return 1;
    }
    return 0;
}

/* Requests the script `arg` of mode 25, but not while both fighters are being hit. */
void cam_request_mode_25(char target, char arg)
{
    Fighter *fighter = g_players;

    if (fighter[0].ctrl == PL_CTRL_HIT && fighter[1].ctrl == PL_CTRL_HIT)
        return;
    if (((Cam *)g_cam_records)[0].priority <= 80) {
        ((Cam *)g_cam_records)[0].st[1] = 25;
        ((Cam *)g_cam_records)[0].st[2] = ((Cam *)g_cam_records)[0].st[3] = arg;
        ((Cam *)g_cam_records)[0].st[4] = 0;
        ((Cam *)g_cam_records)[0].st[5] = 0;
        ((Cam *)g_cam_records)[0].priority = 80;
        ((Cam *)g_cam_records)[0].target = target;
        ((Cam *)g_cam_records)[0].target_a = &g_players[target].pos;
        ((Cam *)g_cam_records)[0].target_b = &g_players[!target].pos;
    }
}

void cam_nop(void)
{
}

/* Starts the throw camera of the throwing fighter */
void cam_start_throw_camera(Cam *cam)
{
    Fighter *thrower;

    if ((g_players[0].ctrl == PL_CTRL_THROWING && g_players[0].special_cam) ||
        (g_players[1].ctrl == PL_CTRL_THROWING && g_players[1].special_cam)) {
        thrower = g_players[0].ctrl == PL_CTRL_THROWING ? &g_players[0] : &g_players[1];
        if (thrower->special_cam == 2) {
            if (thrower->step2 == 3)
                return;
            if (((Cam *)g_cam_records)[0].priority <= 96) {
                cam->priority = 96;
                cam->st[1] = 3;
                cam->st[3] = 0;
                cam->st[4] = 0;
                cam->st[5] = 0;
                cam->target = thrower->slot;
                cam->target_a = &g_players[thrower->slot].pos;
                cam->target_b = &g_players[!thrower->slot].pos;
                cam->st[2] = 16;
            }
        } else if (((Cam *)g_cam_records)[0].priority <= 96) {
            cam->priority = 96;
            cam->st[1] = 3;
            cam->st[3] = 0;
            cam->st[4] = 0;
            cam->st[5] = 0;
            cam->target = thrower->slot;
            cam->target_a = &g_players[thrower->slot].pos;
            cam->target_b = &g_players[!thrower->slot].pos;
            cam->st[2] = g_cam_special_args[thrower->chara][thrower->special_index][RAND(4)];
        }
    }
}

/* Ends the throw camera or switches its step */
void cam_update_throw_camera(Cam *cam)
{
    Fighter *thrower;

    if (g_players[0].ctrl != PL_CTRL_THROWING && g_players[1].ctrl != PL_CTRL_THROWING) {
        cam_force_mode(0, 0, 64);
        return;
    }
    thrower = g_players[0].ctrl == PL_CTRL_THROWING ? &g_players[0] : &g_players[1];
    if (cam->st[2] != 17 && thrower->special_cam == 2 && thrower->step2 == 3) {
        cam->st[2] = 17;
        cam->st[3] = cam->st[4] = cam->st[5] = 0;
        cam->target = thrower->slot;
        cam->target_a = &g_players[thrower->slot].pos;
        cam->target_b = &g_players[!thrower->slot].pos;
    }
}
