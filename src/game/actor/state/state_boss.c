/* @unit 0c09788c-0c097bb0 -macsave=1 -extra=a=400 */
/* Frame update of the last boss, who has his own states instead of the common ones. */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct Pl Pl;
struct Pl {
    signed char active;
    signed char visible;
    signed char cls;
    signed char slot; /* 0x003 */
    signed char chara; /* 0x004 */
    char p5[8 - 5];
    signed char state;
    signed char ctrl;
    signed char step; /* 0x00A */
    signed char step2;
    signed char f0c;
    char p0d[0x1C - 0xD];
    Pl *opponent; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    char p50[0xEC - 0x50];
    short timer;
    short count_a;
    short count_b;
    short count_c;
    char pf4[0x102 - 0xF4];
    signed char hit_b;
    char p103[2];
    signed char f105;
    signed char f106;
    signed char f107;
    signed char hit_count;
    char p109[2];
    signed char hitstop;
    char p10c[0x27C - 0x10C];
    signed char surface_type;
    char p27d[0x2D4 - 0x27D];
    float ground_height;
    signed char nwalls;
    signed char special_flag;
    char p2da[0x2DC - 0x2DA];
    int held;
    int held_prev;
    int pressed;
    char p2e8[0x300 - 0x2E8];
    Joint mats[8][20]; /* 0x300 */
    char p7100[0x710A - 0x300 - 8 * 20 * 0xB0];
    signed char effect_flag_a;
    signed char effect_flag_b;
    signed char effect_flag_c;
    char p710d[0x718C - 0x710D];
    int key_data;
    int key_data_prev;
    int key_data_older;
    char p7198[0x719E - 0x7198];
    unsigned short motion_frame;
    char p71a0[4];
    signed char motion_bank;
    signed char motion_id;
    char p71a6[2];
    signed char motion_dirty_a;
    signed char motion_dirty_b;
    signed char key_flags;
    char p71ab[0x71B5 - 0x71AB];
    signed char sfx_motion_bank;
    signed char sfx_motion_id;
    char p71b7;
    unsigned short sfx_motion_frame;
    signed char state_id; /* 0x71BA */
    char p71bb;
    signed char ground_mode;
    char p71bd[0x71CC - 0x71BD];
    int held_obj;
    char p71d0[0x71DF - 0x71D0];
    signed char f71df;
    char p71e0[0x71F0 - 0x71E0];
    signed char input_lock;
    signed char power_form;
    char p71f2[2];
    short power_gauge;
    char p71f6[2];
    int buttons_buffered;
    int buttons_buffered_prev;
    char p7200[5];
    signed char hit_side;
    char p7206[3];
    signed char special_index;
    signed char throw_kind;
    signed char throw_escape_frames;
    short throw_protect_timer;
    char p720e[0x7214 - 0x720E];
    signed char stun_meter;
    unsigned char stun_refill_timer;
    char p7216[0x7222 - 0x7216];
    signed char next_attack_kind;
    signed char attack_kind;
    char p7224[2];
    signed char status_effect;
    char p7227;
    short status_timer;
    char p722a[2];
    float opponent_dist;
    char p7230[0x723E - 0x7230];
    signed char input_buffer[3];
    signed char f7241;
    char p7242;
    signed char turn_frames;
    char p7244[0x7250 - 0x7244];
    float ground_speed;
    float move_speed;
    float f7258;
    char p725c[0x7264 - 0x725C];
    Vec3 prev_pos;
    char p7270[0x727C - 0x7270];
    Vec3 f727c;
    char p7288[0x72B0 - 0x7288];
    signed char sfx_off;
    char p72b1[0x72BC - 0x72B1];
    char work[0x72D0 - 0x72BC]; /* 0x72BC */
};
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern void pl_start_motion(Pl *, char, char);

extern void (*k_boss_update_state_handlers[])(Pl *);
extern signed char pl_step_extra_pushback(Pl *);
void pl_boss_frame_init(Pl *pl);
void pl_boss_frame_tick(Pl *pl);
void pl_boss_update_state(Pl *pl);

/* Frame update of the boss */
void pl_boss_update_frame(Pl *fighter)
{
    switch (fighter->state) {
    case 0:
        pl_boss_frame_init(fighter);
        break;
    case 1:
        pl_boss_frame_tick(fighter);
        break;
    }
}

/* Sets the boss to idle in his first frame. */
void pl_boss_frame_init(Pl *fighter)
{
    fighter->state++;
    fighter->state_id = PL_STATE_IDLE;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_IDLE);
    fighter->key_data_older = fighter->key_data;
    fighter->key_data_prev = fighter->key_data;
    fighter->stun_meter = k_pl_stun_limit_by_char[fighter->chara];
    pl_boss_frame_tick(fighter);
}

/* One frame of the boss, a shorter version of pl_idle_frame_update: counts down stun, status and protection
   timers, colours him by his status, keeps him inside the arena, then runs what `ctrl` says: own state, hit,
   throwing or thrown. At the end it keeps buttons and motion for the next frame; sfx_off says that the motion
   stands still, so its sound is not repeated. */
void pl_boss_frame_tick(Pl *fighter)
{
    if (!g_boss_timers_frozen) {
        if (fighter->throw_protect_timer)
            fighter->throw_protect_timer--;
        if (fighter->stun_refill_timer) {
            if (--fighter->stun_refill_timer == 0)
                fighter->stun_meter = k_pl_stun_limit_by_char[fighter->chara];
        }
    }
    if (fighter->status_timer || fighter->status_effect) {
        switch (fighter->status_effect) {
        case STATUS_MAGENTA:
            pl_set_tint_magenta((Fighter *)fighter);
            pl_mash_reduce_counter((Fighter *)fighter, (unsigned char *)&fighter->input_buffer[2]);
            if (fighter->input_buffer[2] == 0 && fighter->status_timer > 0) {
                fighter->input_buffer[2] = 20;
                if ((fighter->status_timer -= 30) <= 0)
                    fighter->status_timer = 0;
            }
            break;
        case STATUS_ORANGE:
            pl_set_tint_orange((Fighter *)fighter);
            break;
        case STATUS_CYCLE:
            pl_set_tint_cycle((Fighter *)fighter);
            break;
        case STATUS_CYAN:
            pl_set_tint_cyan((Fighter *)fighter);
            break;
        }
        if (--fighter->status_timer <= 0) {
            fighter->status_effect = 0;
            fighter->status_timer = 0;
        }
    } else {
        pl_clear_tint_flag((Fighter *)fighter);
    }
    pl_update_camera_side_flag((Fighter *)fighter);
    fighter->prev_pos = fighter->pos;
    if (fighter->f105 != 0)
        fighter->f105--;
    if (fighter->f106)
        fighter->f106--;
    if (fighter->f107 != 0)
        fighter->f107--;
    if (fighter->f7241)
        fighter->f7241--;
    fighter->special_flag = PUSH_NORMAL;
    pl_boss_update_limits((Fighter *)fighter);
    switch (fighter->ctrl) {
    case PL_CTRL_SELF:
        pl_boss_update_state(fighter);
        break;
    case PL_CTRL_HIT:
        pl_boss_update_action_f721e((GameObject *)fighter);
        break;
    case PL_CTRL_THROWING:
        pl_state_dispatch_720a((Fighter *)fighter);
        break;
    case PL_CTRL_THROWN:
        pl_state29_update((Fighter *)fighter);
        break;
    }
    fighter->buttons_buffered_prev = fighter->buttons_buffered;
    fighter->buttons_buffered = fighter->pressed;
    fighter->held_obj = 0;
    pl_update_pos_delta((Fighter *)fighter);
    if (fighter->motion_bank == fighter->sfx_motion_bank &&
        fighter->motion_id == fighter->sfx_motion_id &&
        fighter->motion_frame == fighter->sfx_motion_frame)
        fighter->sfx_off = 1;
    else
        fighter->sfx_off = 0;
    fighter->sfx_motion_bank = fighter->motion_bank;
    fighter->sfx_motion_id = fighter->motion_id;
    fighter->sfx_motion_frame = fighter->motion_frame;
}

/* Runs hit stop and the state handler of the boss */
void pl_boss_update_state(Pl *fighter)
{
    int state;

    if (fighter->input_lock && !fighter->hitstop)
        fighter->input_lock--;
    state = fighter->state_id;
    if (state != PL_STATE_ATTACK)
        if (state != PL_STATE_SPECIAL)
            if (pl_tick_hitstop((GameObject *)fighter))
                return;
    if (fighter->power_form && fighter->state_id != PL_STATE_SPECIAL &&
        pl_step_extra_pushback(fighter))
        return;
    k_boss_update_state_handlers[fighter->state_id](fighter);
}
