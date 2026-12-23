/* @unit 0c0d8f10-0c0d9288 -macsave=1 -extra=a=400 */
#define OWN_g_cam_records
#define OWN_g_players
#include "game/globals.h"

extern Fighter g_players[2];
extern float math_rand_float(void);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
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

void cam_force_mode(char mode, char target, char priority)
{
    Cam *c = ((Cam *)g_cam_records);

    c->st[1] = mode;
    c->st[2] = c->st[3] = c->st[4] = 0;
    c->st[5] = 0;
    c->priority = priority;
    c->target = target;
    c->target_a = &g_players[target].pos;
    c->target_b = &g_players[!target].pos;
}

void cam_force_mode_dup(char mode, char target, char priority)
{
    Cam *c = ((Cam *)g_cam_records);

    c->st[1] = mode;
    c->st[2] = c->st[3] = c->st[4] = 0;
    c->st[5] = 0;
    c->priority = priority;
    c->target = target;
    c->target_a = &g_players[target].pos;
    c->target_b = &g_players[!target].pos;
}

int cam_request_mode_with_args(char mode, unsigned char priority, Vec3 *a, Vec3 *b)
{
    Cam *c = ((Cam *)g_cam_records);

    if (priority >= c->priority) {
        c->st[1] = mode;
        c->st[2] = c->st[3] = c->st[4] = 0;
        c->st[5] = 0;
        c->priority = priority;
        c->target_a = a;
        c->target_b = b;
        return 1;
    }
    return 0;
}

void cam_request_mode_25(char target, char arg)
{
    Fighter *pl = g_players;

    if (pl[0].ctrl == 1 && pl[1].ctrl == 1)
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

void cam_start_throw_camera(Cam *c)
{
    Fighter *q;

    if ((g_players[0].ctrl == 2 && g_players[0].special_cam) ||
        (g_players[1].ctrl == 2 && g_players[1].special_cam)) {
        q = g_players[0].ctrl == 2 ? &g_players[0] : &g_players[1];
        if (q->special_cam == 2) {
            if (q->step2 == 3)
                return;
            if (((Cam *)g_cam_records)[0].priority <= 96) {
                c->priority = 96;
                c->st[1] = 3;
                c->st[3] = 0;
                c->st[4] = 0;
                c->st[5] = 0;
                c->target = q->slot;
                c->target_a = &g_players[q->slot].pos;
                c->target_b = &g_players[!q->slot].pos;
                c->st[2] = 16;
            }
        } else if (((Cam *)g_cam_records)[0].priority <= 96) {
            c->priority = 96;
            c->st[1] = 3;
            c->st[3] = 0;
            c->st[4] = 0;
            c->st[5] = 0;
            c->target = q->slot;
            c->target_a = &g_players[q->slot].pos;
            c->target_b = &g_players[!q->slot].pos;
            c->st[2] = g_cam_special_args[q->chara][q->special_index][RAND(4)];
        }
    }
}

void cam_update_throw_camera(Cam *c)
{
    Fighter *q;

    if (g_players[0].ctrl != 2 && g_players[1].ctrl != 2) {
        cam_force_mode(0, 0, 64);
        return;
    }
    q = g_players[0].ctrl == 2 ? &g_players[0] : &g_players[1];
    if (c->st[2] != 17 && q->special_cam == 2 && q->step2 == 3) {
        c->st[2] = 17;
        c->st[3] = c->st[4] = c->st[5] = 0;
        c->target = q->slot;
        c->target_a = &g_players[q->slot].pos;
        c->target_b = &g_players[!q->slot].pos;
    }
}
