/* ps1_fighter.h: the fighter record (g_players[2]).

   A fighter is a game object followed by its joints, motion, input and power state. The head repeats GameObject field for field
   (cast to GameObject * to hand a fighter to an object function); from 0x2DC on the two differ. */
#ifndef PS1_FIGHTER_H
#define PS1_FIGHTER_H

#include "../include/ps1_object.h"

typedef struct Fighter Fighter;

/* One joint of the skeleton: its matrix in world space, then the animated angles and scale. */
typedef struct Joint Joint;
struct Joint {
    float m[16]; /* 0x000 */
    signed char active; /* 0x040 */
    signed char hidden; /* 0x041 */
    signed char parent_set; /* 0x042 -1: hangs from the fighter itself */
    signed char parent_index; /* 0x043 */
    signed char rest_parent_set; /* 0x044 parent_set and parent_index of the model */
    signed char rest_parent_index; /* 0x045 */
    signed char kind; /* 0x046 */
    signed char sub; /* 0x047 */
    char _pad048[0x54 - 0x48];
    Rot3 rot; /* 0x054 */
    Vec3 rest_scale; /* 0x060 */
    Vec3 scale; /* 0x06C */
    char _pad078[0x90 - 0x78];
    void *node; /* 0x090 */
    char _pad094[0x98 - 0x94];
    Vec3 pos; /* 0x098 in the parent's space */
    Vec3 rest_pos; /* 0x0A4 */
};

/* What an attack does to the fighter it hits. */
typedef struct HitRecord HitRecord;
struct HitRecord {
    unsigned char type; /* 0x000 */
    char _pad001[0x2 - 0x1];
    unsigned char hitstop; /* 0x002 */
    char _pad003[0x4 - 0x3];
    unsigned char kind; /* 0x004 */
    char _pad005[0x6 - 0x5];
    unsigned char reaction; /* 0x006 */
    char _pad007[0xA - 0x7];
    unsigned char f0a; /* 0x00A */
    unsigned char f0b; /* 0x00B */
    char _pad00C[0x10 - 0xC];
    unsigned char flags; /* 0x010 HIT_NO_WALL_BOUNCE */
    unsigned char effects; /* 0x011 0x18 screen flash, 0xE0 status effect */
};

struct Fighter {
    unsigned char active; /* 0x000 0 = free slot */
    unsigned char visible; /* 0x001 */
    unsigned char cls; /* 0x002 list index 0..9 (obj_create's first argument) */
    signed char slot; /* 0x003 owner's player slot 0/1; 2 = none */
    signed char chara; /* 0x004 character id */
    unsigned char prio; /* 0x005 bit mask of the lights (LIGHT*), not a priority */
    short flags; /* 0x006 draw/update mask, 0x80 = skipped by the draw pass */
    signed char state; /* 0x008 every update function switches on it */
    signed char ctrl; /* 0x009 controller kind 0..3; 2 and 3 during throws */
    signed char step; /* 0x00A */
    signed char step2; /* 0x00B */
    signed char
        step3; /* 0x00C third step counter, below step2; cleared with them by pl_change_state */
    signed char work_b; /* 0x00D scratch bytes, as in GameObject */
    signed char work_c; /* 0x00E */
    signed char work_d; /* 0x00F counts the parts of Garuda's attacks */
    void (*update)(Fighter *); /* 0x010 */
    Fighter *prev; /* 0x014 */
    Fighter *next; /* 0x018 */
    Fighter *opponent; /* 0x01C the other fighter */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C rot.y is the heading, 0x10000 = 360 degrees */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    float mtx[16]; /* 0x06C */
    char _pad0AC[0xEC - 0xAC];
    short timer; /* 0x0EC */
    short count_a; /* 0x0EE */
    short count_b; /* 0x0F0 */
    short count_c; /* 0x0F2 */
    void *attack_rec; /* 0x0F4 */
    HitRecord *recv_rec; /* 0x0F8 */
    char _pad0FC[0x100 - 0xFC];
    signed char record_id; /* 0x100 */
    signed char hit_a; /* 0x101 */
    signed char hit_b; /* 0x102 */
    signed char f103; /* 0x103 */
    signed char f104; /* 0x104 */
    signed char hit_on[3]; /* 0x105 nonzero = off, as in GameObject */
    signed char hit_count; /* 0x108 */
    signed char f109; /* 0x109 */
    signed char hit_effect_on; /* 0x10A */
    signed char hitstop; /* 0x10B */
    Vec3 hit_pos; /* 0x10C */
    void *attach_mtx; /* 0x118 */
    Fighter *hits[10]; /* 0x11C */
    signed char nhits; /* 0x144 */
    char _pad145[0x274 - 0x145];
    float ground_contact; /* 0x274 */
    float contact_z; /* 0x278 */
    signed char surface_type; /* 0x27C */
    char _pad27D[0x280 - 0x27D];
    void *contact_vol[5]; /* 0x280 */
    Fighter *contacts[5]; /* 0x294 */
    signed char ncontacts; /* 0x2A8 */
    signed char contact_shape[5]; /* 0x2A9 */
    signed char wall_type[10]; /* 0x2AE */
    signed char wall_shape[8]; /* 0x2B8 */
    void *wall_vol[5]; /* 0x2C0 */
    float ground_height; /* 0x2D4 */
    signed char nwalls; /* 0x2D8 */
    signed char special_flag; /* 0x2D9 2 = special move in progress */
    signed char slide_off; /* 0x2DA as in GameObject */
    signed char f2db; /* 0x2DB */
    int held; /* 0x2DC buttons: 0xF0 directions, 4 = A, 2 = B, 0x400 = X, 0x200 = Y */
    int held_prev; /* 0x2E0 */
    int pressed; /* 0x2E4 buttons pressed this frame */
    int released; /* 0x2E8 */
    char _pad2EC[0x2FC - 0x2EC];
    short stick_angle; /* 0x2FC stick direction (PadButtons.angle) */
    unsigned short
        stick_tilt; /* 0x2FE how far the stick is pushed (PadButtons.magnitude); 16 to 39 walks */
    Joint body[2][20]; /* 0x300 joints by power form */
    Joint face[2][30]; /* 0x1E80 */
    Joint hand_r[2][10]; /* 0x47C0 */
    Joint hand_l[2][10]; /* 0x5580 */
    Joint extra[2][10]; /* 0x6340 */
    signed char nbody[2]; /* 0x7100 joints in use, by power form */
    signed char nface[2]; /* 0x7102 */
    signed char nhand_r[2]; /* 0x7104 */
    signed char nhand_l[2]; /* 0x7106 */
    signed char nextra[2]; /* 0x7108 */
    signed char effect_flag_a; /* 0x710A pl_set_effect_at_frame */
    signed char effect_flag_b; /* 0x710B */
    signed char effect_flag_c; /* 0x710C */
    char _pad710D[0x7110 - 0x710D];
    Vec3 pose_offset; /* 0x7110 .z: hit shake */
    Vec3 root_pos; /* 0x711C */
    char _pad7128[0x7134 - 0x7128];
    Rot3 root_rot; /* 0x7134 */
    char _pad7140[0x718C - 0x7140];
    int key_data; /* 0x718C */
    int key_data_prev; /* 0x7190 */
    int key_data_older; /* 0x7194 */
    unsigned short motion_base; /* 0x7198 */
    unsigned short motion_next; /* 0x719A */
    signed char key_index; /* 0x719C */
    signed char key_index_prev; /* 0x719D */
    unsigned short motion_frame; /* 0x719E */
    unsigned short key_start; /* 0x71A0 */
    unsigned char attack_key; /* 0x71A2 */
    unsigned char attack_key_end; /* 0x71A3 */
    signed char motion_bank; /* 0x71A4 */
    unsigned char motion_id; /* 0x71A5 */
    signed char key_frames_left; /* 0x71A6 */
    signed char key_length; /* 0x71A7 */
    signed char motion_dirty_a; /* 0x71A8 */
    signed char motion_dirty_b; /* 0x71A9 */
    signed char key_flags; /* 0x71AA 0x40 = end of the motion */
    char _pad71AB[0x71B4 - 0x71AB];
    signed char use_owner_motion; /* 0x71B4 plays the motion of the thrower, scaled to this model */
    signed char f71b5; /* 0x71B5 */
    signed char f71b6; /* 0x71B6 */
    char _pad71B7[0x71B8 - 0x71B7];
    unsigned short f71b8; /* 0x71B8 */
    signed char state_id; /* 0x71BA index of the fighter state tables (43 states) */
    signed char state_prev; /* 0x71BB */
    signed char ground_mode; /* 0x71BC 0 ground, 2 air */
    signed char recv_attack_id; /* 0x71BD */
    char _pad71BE[0x71C8 - 0x71BE];
    GameObject *near_obj; /* 0x71C8 item in reach */
    GameObject *held_obj; /* 0x71CC */
    char _pad71D0[0x71D4 - 0x71D0];
    short hp; /* 0x71D4 0xF0 full, below 0 KO */
    short hp_ref; /* 0x71D6 */
    short hp_display; /* 0x71D8 */
    char _pad71DA[0x71DC - 0x71DA];
    signed char f71dc; /* 0x71DC */
    signed char hit_reaction_id; /* 0x71DD */
    signed char prev_hit_reaction_id; /* 0x71DE */
    signed char was_stunned; /* 0x71DF set by PL_STATE_STUN: getting up refills stun_meter */
    float jump_start_y; /* 0x71E0 height at the take-off */
    float gravity; /* 0x71E4 */
    float fall_speed; /* 0x71E8 */
    signed char pad_no; /* 0x71EC */
    signed char cpu_controlled; /* 0x71ED */
    signed char mirror; /* 0x71EE */
    signed char jump_stick_zone; /* 0x71EF pl_stick_zone at the take-off, 4 = straight up */
    signed char f71f0; /* 0x71F0 */
    signed char power_form; /* 0x71F1 0 normal, 1 powered */
    signed char model_form; /* 0x71F2 power form the joints were last posed for */
    signed char power_active; /* 0x71F3 power_form once the change of form is over */
    short power_gauge; /* 0x71F4 2400 when the form starts */
    char _pad71F6[0x71F8 - 0x71F6];
    int buttons_buffered; /* 0x71F8 */
    int buttons_buffered_prev; /* 0x71FC the buttons one frame before those */
    int hitstop_pressed; /* 0x7200 buttons pressed during the hit stop */
    signed char
        shoulder_mode; /* 0x7204 action of the shoulder button pressed: 2 starts PL_STATE_CHAR_ACTION */
    signed char hit_side; /* 0x7205 side the fighter falls on: 0 back, 1 front. HIT_SIDE_* names the
        same values by where the hit came from: a hit from the front (0) lands the fighter on its back. */
    unsigned char state_ticks; /* 0x7206 */
    signed char cmd_a; /* 0x7207 */
    signed char cmd_b; /* 0x7208 */
    signed char special_index; /* 0x7209 */
    signed char
        throw_kind; /* 0x720A 0 move of the character, 1 hold and spin, 2 counter, 3 and 4 escape */
    signed char
        throw_escape_timer; /* 0x720B frames left to escape a throw with both attack buttons */
    short throw_protect_timer; /* 0x720C no throw starts while it runs */
    signed char combo_count; /* 0x720E */
    signed char hp_regen_timer; /* 0x720F */
    signed char hitreact_count; /* 0x7210 hits taken since the last change of state, up to 99 */
    signed char launch_pitch; /* 0x7211 */
    signed char push_angle; /* 0x7212 from the hit record, 32 steps = a turn */
    signed char push_strength; /* 0x7213 index of the push and launch speeds */
    signed char stun_meter; /* 0x7214 stun resistance left, starts at k_pl_stun_limit_by_char */
    unsigned char f7215; /* 0x7215 */
    signed char state_flag; /* 0x7216 */
    signed char recoil_kind; /* 0x7217 which of Wang Tang's recoil motions follows */
    signed char f7218; /* 0x7218 */
    signed char air_jump_count; /* 0x7219 */
    signed char f721a; /* 0x721A */
    signed char jump_kind; /* 0x721B JUMP_* */
    signed char air_attack_count; /* 0x721C one attack per jump */
    signed char power_level; /* 0x721D 0..3 from the gauge */
    signed char attack_button; /* 0x721E ATTACK_BUTTON_* */
    signed char move_class; /* 0x721F 0..15 */
    signed char f7220; /* 0x7220 */
    signed char
        evade_cmd; /* 0x7221 1..8 sidestep direction, 9 counter, 10 and 11 circle, 12 jump away */
    signed char power_attack_cmd; /* 0x7222 the power attack asked for, copied to attack_kind */
    signed char attack_kind; /* 0x7223 */
    signed char power_attack_val; /* 0x7224 value that came with the command */
    signed char push_frame; /* 0x7225 index into the extra push-back table, 0 = off */
    signed char status_effect; /* 0x7226 bits 0xE0 of HitRecord.effects */
    signed char f7227; /* 0x7227 */
    short status_timer; /* 0x7228 */
    char _pad722A[0x722C - 0x722A];
    float opponent_dist; /* 0x722C */
    signed char stones; /* 0x7230 power stones held */
    signed char stone_bits; /* 0x7231 */
    signed char world_freeze; /* 0x7232 makes the match WORLD_FIGHTERS_ONLY */
    char _pad7233[0x7234 - 0x7233];
    signed char state_limit; /* 0x7234 */
    char _pad7235[0x7236 - 0x7235];
    signed char held_kind; /* 0x7236 */
    signed char
        move_dir; /* 0x7237 direction of the walk or climb motion that plays, 99 = none yet */
    signed char move_slot; /* 0x7238 index of the character's move tables */
    signed char queued_move; /* 0x7239 next combo move + 1, waits for the end of the hit stop */
    signed char combo_used; /* 0x723A one combo input per attack */
    signed char aim_timer_on; /* 0x723B */
    short aim_timer; /* 0x723C */
    signed char input_buffer[2]; /* 0x723E */
    signed char f7240; /* 0x7240 */
    signed char input_lock_timer; /* 0x7241 no input while it runs */
    signed char special_cam; /* 0x7242 2 while the camera follows a special move */
    signed char
        step_up_timer; /* 0x7243 frames until a small step is climbed; in a throw, frames left of the turn */
    int aim_angle; /* 0x7244 angle a state or a beam works with */
    int target_yaw; /* 0x7248 stick heading + camera yaw */
    int f724c; /* 0x724C */
    float dash_speed; /* 0x7250 speed of the leap to the opponent (mode 11) */
    float move_speed; /* 0x7254 */
    float step_up_height; /* 0x7258 from hit_calc_step_up_height */
    char _pad725C[0x7264 - 0x725C];
    Vec3 prev_pos; /* 0x7264 */
    Vec3 pos_delta; /* 0x7270 */
    Vec3 work_pos; /* 0x727C scratch: place of a dust effect, or where the opponent stood */
    char _pad7288[0x728C - 0x7288];
    float saved_acc_y; /* 0x728C */
    char _pad7290[0x7294 - 0x7290];
    int attacker; /* 0x7294 GameObject * of the hit, 0 = none */
    float body_scale; /* 0x7298 */
    float hang_y; /* 0x729C height of the edge, 0 = none in reach */
    short hang_xz[2]; /* 0x72A0 its x and z */
    short f72a4; /* 0x72A4 */
    char _pad72A6[0x72A8 - 0x72A6];
    int push_heading; /* 0x72A8 */
    signed char f72ac; /* 0x72AC */
    signed char in_near_range; /* 0x72AD of the opponent, by character */
    signed char in_mid_range; /* 0x72AE */
    signed char in_far_range; /* 0x72AF */
    signed char sfx_off; /* 0x72B0 */
    signed char combo_flag; /* 0x72B1 */
    unsigned char vib_start_delay; /* 0x72B2 */
    unsigned char vib_stop_timer; /* 0x72B3 */
    signed char vib_param[5]; /* 0x72B4 for pdVibStart */
    char _pad72B9[0x72BC - 0x72B9];
    signed char work[20]; /* 0x72BC per-character scratch */
};

GAME_CHECK(check_joint_size, sizeof(Joint) == 0xB0);
GAME_CHECK(check_fighter_size, sizeof(Fighter) == 0x72D0);

#endif
