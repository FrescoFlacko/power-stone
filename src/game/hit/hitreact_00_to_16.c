/* @unit 0c08d644-0c091028 -extra=a=400 -macsave=1 */
/* What happens to a fighter who is hit. hit_apply_to_player copies the attack record and switches to the hit
   state; pl_hitreact_update then runs the reaction (HITREACT_*) from its table. `step` tells how the state was
   entered: 0 and 1 a normal hit, 2 and 3 a hit forced by a throw or a special, 4 a blocked one. `step2` is the
   phase within the reaction. This file holds the way in, the damage, the knock-back and the reactions 0 to 16. */
#include "game/game.h"
#include "../include/ps1_constants.h"

/* AttackRecord.flags */
#define HIT_NO_WALL_BOUNCE 1
#define HIT_CANNOT_KILL 2
#define HIT_DROP_STONE_1 4
#define HIT_DROP_STONE_2 8
#define HIT_BREAKS_OBJECT 16
#define HIT_THROUGH_POWER 32 /* the power form does not hide the reaction */

typedef struct {
    char pad0[4];
    unsigned char kind;
} Owner;
struct Work {
    char pad0[0x720e];
    char combo_count;
};
typedef struct {
    char pad0[0x1c];
    struct Work *work;
    char pad20[0x38 - 0x20];
    float vx;
    float vy;
    float vz;
    char pad44[0xf8 - 0x44];
    Owner *owner;
} Player;
typedef struct {
    short frame;
    short pad;
    Vec3 scale;
} ScaleKey;
typedef struct {
    unsigned char type;
    unsigned char power;
    signed char stop;
    char p3;
    unsigned char kind;
    unsigned char source;
    unsigned char motion_choice;
    unsigned char stun_damage;
    unsigned char damage_kind;
    char p9[3];
    signed char push_strength;
    signed char launch_pitch;
    signed char push_angle;
    signed char hit_effect_id;
    unsigned char flags;
    unsigned char status_flags;
    unsigned char hit_sound_id;
    signed char hit_cam_id;
} Rec;
typedef struct Pl Pl;
struct Pl {
    signed char active;
    signed char visible;
    char p2;
    signed char slot;
    signed char chara;
    char p5[0x6 - 0x5];
    short flags;
    char p8[0x9 - 0x8];
    signed char ctrl;
    signed char step;
    signed char step2;
    signed char f0c;
    signed char f0d;
    char pe[0x1C - 0xE];
    Pl *opponent;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short timer;
    short count_a;
    short count_b;
    short count_c;
    Rec *attack_rec;
    Rec *recv_rec;
    Pl *ffc;
    signed char record_id;
    signed char hit_a;
    signed char hit_b;
    signed char f103;
    char p104[2];
    signed char f106;
    char p107;
    signed char hit_count;
    char p109[0x10A - 0x109];
    signed char hit_effect_on;
    signed char hitstop;
    char p10c[0x274 - 0x10C];
    float ground_contact;
    char p278[0x27C - 0x278];
    signed char surface_type;
    char p27d[0x2D4 - 0x27D];
    float ground_height;
    char p2d8[0x2DC - 0x2D8];
    unsigned int held;
    char p2e0[0x300 - 0x2E0];
    Joint mats[8][20];
    char p7100[0x710A - 0x7100];
    signed char effect_flag_a;
    signed char effect_flag_b;
    signed char effect_flag_c;
    char p710d[0x71A6 - 0x710D];
    unsigned char key_frames_left;
    unsigned char key_length;
    signed char motion_dirty_a;
    signed char motion_dirty_b;
    signed char key_flags;
    char p71ab[0x71BA - 0x71AB];
    signed char state_id;
    signed char state_prev;
    signed char ground_mode;
    signed char recv_attack_id;
    char p71be[0x71CC - 0x71BE];
    GameObject *held_obj;
    char p71d0[0x71D4 - 0x71D0];
    short hp;
    short hp_ref;
    short hp_display;
    char p71da[0x71DC - 0x71DA];
    signed char f71dc;
    signed char hit_reaction_id;
    signed char prev_hit_reaction_id;
    char p71df[0x71E4 - 0x71DF];
    float gravity;
    float fall_speed;
    char p71ec[0x71F1 - 0x71EC];
    signed char power_form;
    char p71f2[0x71F3 - 0x71F2];
    signed char power_active;
    short power_gauge;
    char p71f6[0x7205 - 0x71F6];
    signed char hit_side;
    char p7206[0x720A - 0x7206];
    signed char throw_kind;
    char p720b[0x720E - 0x720B];
    signed char combo_count;
    signed char hp_regen_timer;
    char p7210[0x7211 - 0x7210];
    signed char launch_pitch;
    signed char push_angle;
    signed char push_strength;
    signed char stun_meter;
    unsigned char stun_refill_timer;
    signed char state_flag;
    char p7217[0x721A - 0x7217];
    signed char wall_hit_count;
    char p721b[0x721D - 0x721B];
    signed char power_level;
    char p721e[0x7225 - 0x721E];
    signed char extra_push;
    signed char status_effect;
    char p7227[0x7228 - 0x7227];
    short status_timer;
    char p722a[0x7230 - 0x722A];
    signed char stones;
    char p7231[0x7236 - 0x7231];
    signed char held_kind;
    char p7237[0x723E - 0x7237];
    unsigned char input_buffer[3];
    char p7241[0x7248 - 0x7241];
    int target_yaw;
    char p724c[0x7254 - 0x724C];
    float move_speed;
    float f7258;
    char p725c[0x7294 - 0x725C];
    Pl *attacker;
    char p7298[0x72A4 - 0x7298];
    short recover_lock;
    char p72a6[0x72A8 - 0x72A6];
    int push_heading;
    signed char recover_input_timer;
    char p72ad[0x72D0 - 0x72AD];
};
typedef struct {
    char p0[3];
    signed char slot;
    signed char kind;
    char p5[0xF8 - 5];
    Rec *recv_rec;
    char pfc[0x30D - 0xFC];
    signed char mode;
    char p30e[0x315 - 0x30E];
    signed char f315;
} Breakable;
typedef struct {
    char p0[5];
    signed char f5;
    char p6[0x15 - 6];
    signed char f21;
    char p16;
    signed char f17;
    char p18[3];
    signed char f1b;
    signed char f1c;
} SaveOpts;
#define PLAYER(n) (&g_players[n])
typedef struct Pl_3 Pl_3;
struct Pl_3 {
    unsigned char active, visible, cls;
    signed char slot;
    signed char chara;
    char p05[4];
    signed char ctrl, step, step2, f0c;
    char p0d[0x1C - 0x0D];
    Pl_3 *opponent;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short timer, count_a, count_b, count_c;
    char pf4[4];
    HitRecord *recv_rec;
    char pfc[0x106 - 0xFC];
    signed char f106, f107, hit_count;
    char p109;
    signed char hit_effect_on, hitstop;
    char p10c[0x11C - 0x10C];
    Pl_3 *hits[10];
    signed char nhits;
    char p145[0x294 - 0x145];
    Pl_3 *contacts[5];
    signed char ncontacts;
    char p2a9[0x2D4 - 0x2A9];
    float ground_height;
    char p2d8[0x2DC - 0x2D8];
    int held;
    int held_prev, pressed, released;
    char p2ec[0x300 - 0x2EC];
    Joint mats[8][20];
    char p6e00[0x710B - 0x7100];
    signed char effect_flag_b, effect_flag_c;
    char p710d[0x7118 - 0x710D];
    float f7118;
    char p711c[0x719E - 0x711C];
    unsigned short motion_frame;
    char p71a0[4];
    signed char motion_bank;
    unsigned char motion_id;
    char p71a6[2];
    signed char motion_dirty_a, motion_dirty_b, key_flags;
    char p71ab[0x71BA - 0x71AB];
    signed char state_id;
    char p71bb;
    signed char ground_mode;
    char p71bd[0x71C8 - 0x71BD];
    int near_obj;
    Pl_3 *held_obj;
    char p71d0[0x71DD - 0x71D0];
    signed char hit_reaction_id;
    char p71de[0x71F1 - 0x71DE];
    signed char power_form;
    char p71f2[0x7209 - 0x71F2];
    signed char special_index, throw_kind, throw_escape_frames;
    char p720c[0x720E - 0x720C];
    signed char combo_count;
    char p720f[0x7213 - 0x720F];
    signed char push_strength;
    char p7214[0x721A - 0x7214];
    signed char wall_hit_count;
    char p721b[0x721F - 0x721B];
    signed char move_class;
    char p7220[0x7223 - 0x7220];
    signed char attack_kind;
    char p7224;
    signed char extra_push;
    signed char status_effect;
    char p7227;
    short status_timer;
    char p722a[0x7236 - 0x722A];
    signed char held_kind, f7237, move_slot;
    char p7239[0x7240 - 0x7239];
    signed char status_tick;
    char p7241;
    signed char special_cam;
    char p7243[0x7248 - 0x7243];
    int target_yaw;
    char p724c[0x728C - 0x724C];
    float saved_acc_y;
    char p7290[0x72A4 - 0x7290];
    short recover_lock;
    char p72a6[0x72A8 - 0x72A6];
    int push_heading;
    signed char recover_input_timer, f72ad, f72ae, f72af;
    char p72b0[0x72D0 - 0x72B0];
};
typedef struct {
    int r, g, b;
    char p[8];
    signed char f20, f21;
} Fade;
typedef struct Pl_4 {
    char p0[0xA];
    signed char step;
    char p0b[0x30 - 0xB];
    int angle;
    char p34[4];
    Vec3 vel;
    Vec3 acc;
    char p50[0x7211 - 0x50];
    signed char launch_pitch;
    signed char push_angle;
    signed char push_strength;
    char p7214[0x7294 - 0x7214];
    int attacker;
    char p7298[0x72A8 - 0x7298];
    int push_heading;
} Pl_4;
typedef struct {
    unsigned char type; /* 0x00 */
    char p01[3];
    signed char kind; /* 0x04 */
    char p05[6];
    unsigned char block_kind; /* 0x0B */
    char p0c[5];
    unsigned char status_flags; /* 0x11 */
} HitData;
typedef struct {
    char p0000[0xF8];
    HitData *recv_rec; /* 0x00F8 */
    char p00fc[0x71BB - 0xFC];
    signed char state_prev; /* 0x71BB */
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x71D4 - 0x71BD];
    short hp; /* 0x71D4 */
    char p71d6[0x71DD - 0x71D6];
    signed char hit_reaction_id; /* 0x71DD */
    signed char prev_hit_reaction_id; /* 0x71DE */
    signed char f71df; /* 0x71DF */
    char p71e0[0x7211 - 0x71E0];
    signed char launch_pitch; /* 0x7211 */
    signed char push_angle;
    signed char push_strength; /* 0x7213 */
    signed char stun_meter; /* 0x7214 */
} Pl_5;
typedef struct {
    char p0[9];
    signed char ctrl, step;
    char pb[0x30 - 0xB];
    int yaw;
    char p34[0x71BC - 0x34];
    signed char ground_mode;
    char p71bd[0x71DD - 0x71BD];
    signed char hit_reaction_id;
    char p71de[0x7205 - 0x71DE];
    signed char hit_side;
    char p7206[0x7212 - 0x7206];
    signed char push_angle;
    char p7213[0x7294 - 0x7213];
    int attacker;
    char p7298[0x72A8 - 0x7298];
    int push_heading;
} Pl_6;
typedef struct {
    char p0[16];
    unsigned char flags;
} HitRec;
typedef struct Player_7 {
    char p0[3];
    signed char slot;
    char p4[0x1C - 4];
    struct Player_7 *opponent;
    Vec3 pos;
    int rx, ry, rz;
    char p38[0xF8 - 0x38];
    HitRec *recv_rec;
    char pfc[0x71D4 - 0xFC];
    short hp;
    char p71d6[0x71F1 - 0x71D6];
    signed char power_form;
    char p71f2;
    signed char power_active;
    short power_gauge;
    char p71f6[0x7230 - 0x71F6];
    signed char stones;
    signed char stone_bits;
    char p7232[0x7294 - 0x7232];
    struct Player_7 *attacker;
    char p7298[0x72A8 - 0x7298];
    int push_heading;
} Player_7;
typedef struct {
    char p0[4];
    signed char flags;
    signed char frames;
    char p6[2];
} MotionKey;
typedef struct {
    char p00000[0xA1234];
    MotionKey *list[(0xB5EC8 - 0xA1234) / 4];
} MotionData;
typedef struct {
    char p0[3];
    unsigned char extra_push_time;
    char p4[2];
    unsigned char motion_choice;
} HitRec_9;
typedef struct {
    char p0000[3];
    signed char slot; /* 0x0003 */
    char p0004[0x0B - 4];
    signed char step2; /* 0x000B */
    char p000c[0x30 - 0x0C];
    int yaw; /* 0x0030 */
    char p0034[4];
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short count_a; /* 0x00EE */
    short count_b; /* 0x00F0 */
    short count_c; /* 0x00F2 */
    char pf4[4];
    HitRec_9 *recv_rec; /* 0x00F8 */
    char p00fc[0x7198 - 0xFC];
    unsigned short motion_base; /* 0x7198 */
    char p719a[2];
    signed char key_index; /* 0x719C */
    char p719d[0x71A4 - 0x719D];
    signed char motion_bank; /* 0x71A4 */
    char p71a5[3];
    unsigned char motion_dirty_a; /* 0x71A8 */
    unsigned char motion_dirty_b; /* 0x71A9 */
    char p71aa[0x71BB - 0x71AA];
    signed char state_prev; /* 0x71BB */
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x71DC - 0x71BD];
    signed char f71dc; /* 0x71DC */
    char p71dd[0x7205 - 0x71DD];
    signed char hit_side; /* 0x7205 */
    char p7206[0x7212 - 0x7206];
    signed char push_angle; /* 0x7212 */
    signed char push_strength; /* 0x7213 */
    char p7214[0x7248 - 0x7214];
    int target_yaw; /* 0x7248 */
    char p724c[0x7294 - 0x724C];
    int attacker; /* 0x7294 */
    char p7298[0x72A8 - 0x7298];
    int push_heading; /* 0x72A8 */
} Pl_9;
typedef struct Pl_11 Pl_11;
struct Pl_11 {
    unsigned char active, visible, cls;
    signed char slot;
    signed char chara;
    char p05[4];
    signed char ctrl, step, step2, f0c;
    char p0d[0x1C - 0x0D];
    Pl_11 *opponent;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short timer, count_a, count_b, count_c;
    char pf4[4];
    HitRecord *recv_rec;
    char pfc[0x106 - 0xFC];
    signed char f106, f107, hit_count;
    char p109;
    signed char hit_effect_on, hitstop;
    char p10c[0x11C - 0x10C];
    Pl_11 *hits[10];
    signed char nhits;
    char p145[0x27C - 0x145];
    signed char surface_type;
    char p27d[0x294 - 0x27D];
    Pl_11 *contacts[5];
    signed char ncontacts;
    char p2a9[0x2D4 - 0x2A9];
    float ground_height;
    char p2d8[0x2DC - 0x2D8];
    int held;
    int held_prev, pressed, released;
    char p2ec[0x300 - 0x2EC];
    Joint mats[8][20];
    char p6e00[0x710B - 0x7100];
    signed char effect_flag_b, effect_flag_c;
    char p710d[0x7118 - 0x710D];
    float f7118;
    char p711c[0x719E - 0x711C];
    unsigned short motion_frame;
    char p71a0[4];
    signed char motion_bank;
    unsigned char motion_id;
    char p71a6[2];
    signed char motion_dirty_a, motion_dirty_b, key_flags;
    char p71ab[0x71BA - 0x71AB];
    signed char state_id;
    char p71bb;
    signed char ground_mode;
    char p71bd[0x71C8 - 0x71BD];
    int near_obj;
    Pl_11 *held_obj;
    char p71d0[4];
    short hp;
    char p71d6[0x71DD - 0x71D6];
    signed char hit_reaction_id;
    char p71de[0x71F1 - 0x71DE];
    signed char power_form;
    char p71f2;
    signed char power_active;
    char p71f4[0x7205 - 0x71F4];
    signed char hit_side;
    char p7206[0x7209 - 0x7206];
    signed char special_index, throw_kind, throw_escape_frames;
    char p720c[0x720E - 0x720C];
    signed char combo_count;
    char p720f[0x7213 - 0x720F];
    signed char push_strength;
    char p7214[0x721A - 0x7214];
    signed char wall_hit_count;
    char p721b[0x721F - 0x721B];
    signed char move_class;
    char p7220[0x7223 - 0x7220];
    signed char attack_kind;
    char p7224;
    signed char extra_push;
    signed char status_effect;
    char p7227;
    short status_timer;
    char p722a[0x7230 - 0x722A];
    signed char stones;
    char p7231[0x7236 - 0x7231];
    signed char held_kind, f7237, move_slot;
    char p7239[0x7240 - 0x7239];
    signed char status_tick;
    char p7241;
    signed char special_cam;
    char p7243[0x7248 - 0x7243];
    int target_yaw;
    char p724c[0x728C - 0x724C];
    float saved_acc_y;
    char p7290[4];
    int attacker;
    char p7298[0x72A4 - 0x7298];
    short recover_lock;
    char p72a6[0x72A8 - 0x72A6];
    int push_heading;
    signed char recover_input_timer, f72ad, f72ae, f72af;
    char p72b0[0x72D0 - 0x72B0];
};
#define FABS(x) ((x) < 0.0f ? -(x) : (x))
extern void fx_spawn_hit_effect_set(void *, int);
extern int math_atan_angle16(float);
extern Pl g_players[2];
extern Rec *g_attack_record_tab[];
extern SaveOpts g_save_options;
extern GameState g_game_state;
extern short k_hit_low_health_marks[];
extern float k_hit_damage_scale_by_kind[2][11];
extern float k_hit_damage_scale_by_strength[][4];
extern signed char k_hitreact_is_air[];
extern float *k_pl_extra_pushback_speeds[];
extern void (*g_hit_reaction_tab[])(Fighter *);
extern int game_is_battle_active(void);
extern signed char g_stage_id;
extern short g_cam_yaw16;
extern void pl_change_state(void *, int, char);
extern int math_angle_between_points_xz(Vec3 *a, Vec3 *b);
extern void snd_play_hit_se(int id, signed char n);
extern void snd_play_char_voice(Fighter *, int);
extern void pl_vib_start_preset(void *, int);
extern void pl_start_extra_pushback(Fighter *);
extern int obj_can_interact(Breakable *o, int mode, signed char id);
extern void obj_set_mode_owner(Breakable *o, int mode, signed char id);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int kind);
extern float hit_calc_damage(Fighter *, float);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern signed char hit_is_blocked_behind(Pl *p);
extern int pl_calc_wall_bounce_angle(Fighter *, signed char);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_hitreact_finish(Fighter *);
extern void pl_hitreact_run_reaction(Fighter *);
extern void pl_hitreact_phase4_update(Fighter *);
extern void pl_reset_pose(Fighter *);
extern void pl_timer_arm_forever(Fighter *);
extern void cam_nop(int n);
extern void cam_request_mode_04(int, signed char);
extern void fx_spawn_falling_sprite_kind84(Vec3 *pos);
extern void snd_play_high_jump_se(int id, int n);
extern void pl_setup_return_zero(Pl *p);
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void fx_spawn_hitreact_flash(char);
extern char pl_landed(void *);
extern void cam_set_shake_ramp(int, int);
extern void pl_spawn_floor_impact(void *);
extern void fx_spawn_falling_sprite_kind85(Vec3 *, int);
extern Fade g_screen_fade_rgb;
extern void fx_spawn_joint_rand_flash(GameObject *);
extern void fx_spawn_joint_rubble_ring(GameObject *);
extern void snd_play_side_se(int id, int n);
extern void snd_play_se_indexed(int);
extern void nlUnitMatrix(void);
extern void nlRotateAX(int a);
extern void nlRotateAY(int a);
extern void nlCalcVector(Vec3 *in, Vec3 *out);
extern float k_hit_launch_speeds[];
extern int pl_angle_to_opponent(Fighter *);
extern void obj_spawn_power_stone_knocked_out(Vec3 *pos, int ang, float r, int k);
extern void snd_spawn_delayed_sound(int side, int id, int delay);
extern MotionData g_pl_motion_data[];
extern signed char k_hitreact00_times_ground[4][6];
extern signed char k_hitreact00_times_heavy[4][6];
extern signed char hit_find_contact_direction(Fighter *);
extern void snd_play_wall_hit_se(char);
extern void fx_spawn_knockback_sprite(Vec3 *pos, int a);
extern float mot_get_root_height(Fighter *);
extern void pl_reset_combo_counter(Fighter *);
extern int pl_hitreact_check_obj_kind14(Fighter *);
extern char pl_can_enter_state34_climb(void *);
extern void pl_set_power_form_off(Fighter *);
extern float math_signed_sqrt(float x);
void hit_block_effect_noop(void *p, char id);
int pl_calc_move_heading(Player *p);
void pl_inc_owner_combo(Player *p);
void hit_apply_to_player(Pl *attacker, Pl *p);
void pl_force_hit_by_record(Pl *p, signed char k);
void hit_apply_hitstop_only(Pl *a, Pl *p);
void hit_apply_to_object(Pl *a, Breakable *p);
void pl_enter_hit_state_record8(Pl *p);
int pl_force_grounded_opponent_hit(Pl *o, signed char k);
void obj_force_owner_state27(Pl *o, signed char k);
void hit_apply_damage(void *vp);
void pl_reduce_life_clamped(Pl *p, float v);
void pl_clear_status_timer(Pl *p);
void hit_set_screen_flash(Pl_3 *p, unsigned char k);
void pl_set_status_effect(Pl_3 *p, unsigned char k);
void hit_apply_record_extras(Pl_3 *p);
void pl_update_hitstop_shake(Pl_3 *p, int n);
void pl_hitreact_calc_launch_velocity(Pl_4 *p);
void pl_hitreact_resolve_reaction_id(Pl_5 *p);
int pl_is_in_air_hit_reaction(Pl_6 *p);
void pl_hitreact_calc_hit_side(Pl_6 *p);
void pl_drop_power_stones_on_hit(Player_7 *p);
void obj_set_owner_hit_record(Pl *o, signed char k);
void pl_hitreact_step_knockback(Pl *p, short *idx);
void pl_hitreact_start_vibration(Pl *p);
void pl_hitreact_update(Pl *p);
static void pl_hitreact_begin(Pl *p);
void pl_hitreact_break_out(Pl *p);
signed char pl_hitreact_escape_input(Pl *p);
void pl_hitreact_step(Pl *p);
void pl_hitreact_00_phase0(Pl_9 *p);
void pl_hitreact_00_phase1(Pl *p);
void pl_hitreact_00_phase2(Pl *p);
void pl_hitreact_00_phase3(Pl *p);
void pl_hitreact_00_update(Pl *p);
int pl_wall_hit_faces_camera(Pl *p, signed char d);
signed char pl_start_knockback_reaction(Pl_11 *p);
signed char pl_hitreact_try_grab_climb_obj(Pl_11 *p);
void pl_hitreact_start_ground_motion(Pl_11 *p);
signed char pl_hitreact_return_zero_stub(Pl_11 *p);
void pl_hitreact_01_phase0(Pl_11 *p);
void pl_hitreact_01_phase1(Pl_11 *p);
void pl_hitreact_01_phase2(Pl_11 *p);
void pl_hitreact_01_02_update(Pl *p);
void pl_hitreact_03_phase0(Pl *p);
void pl_hitreact_03_phase1(Pl *p);
void pl_hitreact_03_phase2(Pl *p);
void pl_hitreact_03_update(Pl *p);
extern ScaleKey k_hitreact08_scale_keys[];
extern void pl_mash_reduce_counter(Fighter *, unsigned char *);
extern void pl_end_action_choose_state(Fighter *);
extern void fx_spawn_joint_marker(GameObject *);
extern void pl_apply_motion_translation(Fighter *);
void pl_hitreact_04_phase0(Pl *pl);
void pl_hitreact_04_phase1(Pl *pl);
void pl_hitreact_04_phase2(Pl *pl);
void pl_hitreact_04_update(Pl *pl);
void pl_hitreact_05_phase0(Pl *pl);
void pl_hitreact_05_phase1(Pl *pl);
void pl_hitreact_05_phase2(Pl *pl);
void pl_hitreact_05_phase3(Pl *pl);
void pl_hitreact_05_update(Pl *pl);
void pl_hitreact_06_phase0(Pl *pl);
void pl_hitreact_06_phase1(Pl *pl);
void pl_hitreact_06_phase2(Pl *p);
void pl_hitreact_06_phase3(Pl *p);
void pl_hitreact_06_update(Pl *p);
void pl_hitreact_07_phase0(Pl *p);
void pl_hitreact_07_phase1(Pl *p);
void pl_hitreact_07_update(Pl *p);
void pl_hitreact_08_step_scale(Pl *p);
void pl_hitreact_08_phase0(Pl *p);
void pl_hitreact_08_phase1(Pl *p);
void pl_hitreact_08_update(Pl *p);
void pl_hitreact_09_phase0(Pl *p);
void pl_hitreact_09_phase1(Pl *p);
void pl_hitreact_09_update(Pl *p);
void pl_hitreact_10_phase0(Pl *p);
void pl_hitreact_10_phase1(Pl *p);
void pl_hitreact_10_update(Pl *p);
void pl_hitreact_11_phase0(Pl *p);
void pl_hitreact_11_phase1(Pl *p);
void pl_hitreact_11_update(Pl *p);
void pl_hitreact_13_phase0(Pl *p);
void pl_hitreact_13_phase1(Pl *p);
void pl_hitreact_13_phase2(Pl *p);
void pl_hitreact_13_update(Pl *p);
void pl_hitreact_14_phase0(Pl *p);
void pl_hitreact_14_phase1(Pl *p);
void pl_hitreact_14_update(Pl *p);
void pl_hitreact_15_phase0(Pl *p);
void pl_hitreact_15_phase1(Pl *p);
void pl_hitreact_15_phase2(Pl *p);
void pl_hitreact_15_update(Pl *p);
void pl_hitreact_16_phase0(Pl *p);
void pl_hitreact_16_phase1(Pl *p);
void pl_hitreact_16_phase2(Pl *p);
void pl_hitreact_16_update(Pl *p);

/* Spawns the effect of a hit record unless it is 99 */
void hit_spawn_record_effect(void *obj, char id)
{
    if ((unsigned char)id != 99) {
        fx_spawn_hit_effect_set(obj, id);
    }
}

/* Empty effect hook of a blocked hit */
void hit_block_effect_noop(void *obj, char id)
{
    if (id == 99) {
    }
}

/* Returns the heading of the fighter velocity */
int pl_calc_move_heading(Player *fighter)
{
    int angle;
    if (fighter->vx == 0.0f) {
        fighter->vx = 1e-6f;
    }
    angle = math_atan_angle16(-fighter->vz / fighter->vx) & ANGLE_MASK;
    if (fighter->vx < 0.0f) {
        angle += ANGLE_180;
    }
    angle += ANGLE_90;
    return (unsigned short)angle;
}

/* Counts a hit of the attacker's combo, up to 99. */
void pl_inc_owner_combo(Player *fighter)
{
    if (fighter->owner->kind != 7) {
        if (++fighter->work->combo_count > 99) {
            fighter->work->combo_count = 99;
        }
    }
}

/* Applies a hit to a fighter: record, hit stop, push direction, effect, damage and reaction.
   A held item of kind 11 blocks the hit. The last boss only reacts at the health marks, and a fighter
   in the power form or with three stones takes the damage without the reaction. */
void hit_apply_to_player(Pl *attacker, Pl *fighter)
{
    int mark;
    short old_hp;

    mark = 0;
    if (!(fighter->recv_rec = attacker->attack_rec)) {
        fighter->recv_rec = g_attack_record_tab[0];
    }
    fighter->f71dc = attacker->f103;
    fighter->recv_attack_id = attacker->record_id;
    fighter->visible = 1;
    attacker->hit_count = 1;
    fighter->hit_effect_on = 1;
    fighter->attacker = fighter->ffc;
    if (fighter->recv_rec->source == 2) {
        g_players[attacker->slot & 1].hit_count = 1;
    }
    if (fighter->held_obj) {
        if (fighter->held_obj->kind == OBJ_KIND_ITEM) {
            if (fighter->held_obj->item_kind == ITEM_KIND_GUARD) {
                attacker->hitstop = fighter->recv_rec->stop;
                attacker->hit_count = 0;
                if (fighter->recv_rec->source == 2) {
                    g_players[attacker->slot & 1].hit_count = 0;
                }
                if (fighter->push_angle < 32) {
                    fighter->push_heading = attacker->rot.y;
                } else {
                    fighter->push_heading = pl_calc_move_heading((Player *)attacker);
                    fighter->push_angle -= 32;
                }
                hit_spawn_record_effect(fighter, fighter->recv_rec->hit_effect_id);
                pl_change_state(fighter, PL_STATE_ITEM_GUARD, 0);
                return;
            }
        }
    }
    fighter->hitstop = attacker->hitstop = fighter->recv_rec->stop;
    if (fighter->recv_rec->source == 2) {
        g_players[attacker->slot & 1].hitstop = fighter->recv_rec->stop;
    }
    fighter->launch_pitch = fighter->recv_rec->launch_pitch;
    fighter->push_angle = fighter->recv_rec->push_angle;
    fighter->push_strength = fighter->recv_rec->push_strength;
    if (fighter->push_angle == 64) {
        Vec3 centre;

        fighter->push_angle = 0;
        centre.x = centre.y = centre.z = 0.0f;
        fighter->push_heading = math_angle_between_points_xz(&fighter->pos, &centre);
    } else if (fighter->push_angle == 65) {
        fighter->push_angle = 0;
        fighter->push_heading = math_angle_between_points_xz(&attacker->pos, &fighter->pos);
    } else if (fighter->push_angle == 66) {
        fighter->push_angle = 0;
        fighter->push_heading =
            math_angle_between_points_xz(&g_players[1 - fighter->slot].pos, &fighter->pos);
    } else if (fighter->push_angle < 32) {
        fighter->push_heading = attacker->rot.y;
    } else {
        fighter->push_heading = pl_calc_move_heading((Player *)attacker);
        fighter->push_angle -= 32;
    }
    if (fighter->chara != CHARA_VALGAS_BOSS) {
        pl_inc_owner_combo((Player *)fighter);
    }
    hit_spawn_record_effect(fighter, fighter->recv_rec->hit_effect_id);
    if (fighter->recv_rec->hit_sound_id != 99) {
        snd_play_hit_se(fighter->slot, fighter->recv_rec->hit_sound_id);
    }
    if (fighter->chara == CHARA_VALGAS_BOSS) {
        if (!game_is_battle_active()) {
            return;
        }
        old_hp = fighter->hp_ref;
        hit_apply_damage(fighter);
        if (fighter->hp >= 0) {
            fighter->status_effect = 64;
            fighter->status_timer = 4;
            for (; k_hit_low_health_marks[mark]; mark++) {
                if (fighter->hp_ref <= k_hit_low_health_marks[mark] &&
                    old_hp > k_hit_low_health_marks[mark]) {
                    fighter->ctrl = PL_CTRL_HIT;
                    fighter->step = 0;
                    fighter->step2 = fighter->f0c = fighter->f0d = 0;
                    fighter->state_prev = fighter->state_id;
                    fighter->state_id = PL_STATE_HIT;
                    snd_play_char_voice((Fighter *)fighter, mark + 7);
                    pl_vib_start_preset(fighter, 5);
                    return;
                }
            }
        } else {
            fighter->ctrl = PL_CTRL_HIT;
            fighter->step = 0;
            fighter->step2 = fighter->f0c = fighter->f0d = 0;
            fighter->state_prev = fighter->state_id;
            fighter->state_id = PL_STATE_HIT;
            pl_vib_start_preset(fighter, 5);
        }
        return;
    }
    hit_apply_damage(fighter);
    if ((fighter->recv_rec->flags & HIT_THROUGH_POWER) != HIT_THROUGH_POWER &&
        (fighter->power_active || fighter->stones >= 3) &&
        fighter->hit_reaction_id != HITREACT_SPECIAL_HOLD && fighter->hp >= 0) {
        pl_start_extra_pushback((Fighter *)fighter);
        return;
    }
    fighter->held_kind = 0;
    fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
    fighter->hit_reaction_id = fighter->recv_rec->type;
    fighter->ctrl = PL_CTRL_HIT;
    fighter->step = 0;
    fighter->step2 = fighter->f0c = fighter->f0d = 0;
    fighter->state_prev = fighter->state_id;
    fighter->state_id = PL_STATE_HIT;
    fighter->record_id = 0;
}

/* Puts a fighter in the hit state with a given record */
void pl_force_hit_by_record(Pl *fighter, signed char k)
{
    fighter->recv_rec = g_attack_record_tab[g_players[1 - fighter->slot].chara] + (unsigned char)k;
    fighter->recv_attack_id = k;
    fighter->visible = 1;
    fighter->hit_effect_on = 1;
    fighter->attacker = fighter->opponent;
    fighter->hitstop = fighter->recv_rec->stop;
    fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
    fighter->hit_reaction_id = fighter->recv_rec->type;
    fighter->launch_pitch = fighter->recv_rec->launch_pitch;
    fighter->push_angle = fighter->recv_rec->push_angle;
    fighter->push_strength = fighter->recv_rec->push_strength;
    fighter->push_heading = fighter->rot.y;
    fighter->held_kind = 0;
    if (fighter->recv_rec->power) {
        pl_inc_owner_combo((Player *)fighter);
    }
    if (fighter->recv_rec->hit_sound_id != 99) {
        snd_play_hit_se(fighter->slot, fighter->recv_rec->hit_sound_id);
    }
    hit_apply_damage(fighter);
    fighter->ctrl = PL_CTRL_HIT;
    fighter->step = 0;
    fighter->step2 = fighter->f0c = fighter->f0d = 0;
    fighter->state_prev = fighter->state_id;
    fighter->state_id = PL_STATE_HIT;
    fighter->record_id = 0;
}

/* Applies only the hit stop of a hit */
void hit_apply_hitstop_only(Pl *attacker, Pl *fighter)
{
    if (!(fighter->recv_rec = attacker->attack_rec)) {
        fighter->recv_rec = g_attack_record_tab[0];
    }
    attacker->hit_count = fighter->hit_effect_on = 1;
    attacker->hitstop = fighter->hitstop = fighter->recv_rec->stop;
}

/* Applies a hit to a breakable stage object */
void hit_apply_to_object(Pl *attacker, Breakable *target)
{
    if (!(target->recv_rec = attacker->attack_rec)) {
        target->recv_rec = g_attack_record_tab[0];
    }
    if (obj_can_interact(target, INTERACT_ANY, *(signed char *)((int)attacker + 3) & 1)) {
        target->f315--;
        if (target->f315 <= 0) {
            target->f315 = 0;
            if (target->kind == 7) {
                obj_set_mode_owner(target, OBJ_MODE_SHAKE, *(signed char *)((int)attacker + 3) & 1);
                fx_spawn_hit_effect_set(target, 1);
                return;
            }
            if (target->recv_rec->kind == 3 || target->recv_rec->kind == 4 ||
                target->recv_rec->kind == 5 || target->recv_rec->kind == 1 ||
                (target->recv_rec->flags & HIT_BREAKS_OBJECT) == HIT_BREAKS_OBJECT ||
                target->kind == 12) {
                obj_set_mode_owner(target, OBJ_MODE_BREAK, *(signed char *)((int)attacker + 3) & 1);
            } else if (target->recv_rec->kind == 6 && target->kind == OBJ_KIND_CARRY &&
                       (target->mode == OBJ_MODE_THROWN_GROUND_X ||
                        target->mode == OBJ_MODE_THROWN_GROUND_Y ||
                        target->mode == OBJ_MODE_THROWN_AIR_X ||
                        target->mode == OBJ_MODE_THROWN_AIR_Y || target->mode == OBJ_MODE_KICKED ||
                        target->mode == OBJ_MODE_KICKED_BACK || target->mode == OBJ_MODE_SLIDING)) {
                obj_set_mode_owner(target, OBJ_MODE_BREAK, *(signed char *)((int)attacker + 3) & 1);
            }
            if (attacker->record_id == 47 && target->recv_rec->source &&
                target->recv_rec->kind == 7) {
                obj_set_mode_owner(target, OBJ_MODE_BREAK, *(signed char *)((int)attacker + 3) & 1);
            }
        } else {
            obj_set_mode_owner(target, OBJ_MODE_SHAKE, *(signed char *)((int)attacker + 3) & 1);
        }
    }
}

/* Pushes a fighter back as if a held item had blocked record 8 of the common table, without an attacker. */
void pl_enter_hit_state_record8(Pl *fighter)
{
    fighter->ctrl = PL_CTRL_HIT;
    fighter->step = 4;
    fighter->step2 = fighter->f0c = fighter->f0d = 0;
    fighter->visible = 1;
    fighter->hit_count = 1;
    fighter->recv_attack_id = 8;
    fighter->recv_rec = g_attack_record_tab[11] + fighter->recv_attack_id;
    fighter->hitstop = fighter->recv_rec->stop;
    fighter->state_prev = fighter->state_id;
    fighter->state_id = PL_STATE_ITEM_GUARD;
    fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
    fighter->hit_reaction_id = fighter->recv_rec->type;
    fighter->launch_pitch = fighter->recv_rec->launch_pitch;
    fighter->push_angle = fighter->recv_rec->push_angle;
    fighter->push_strength = fighter->recv_rec->push_strength;
    fighter->push_heading = (unsigned short)(fighter->rot.y + ANGLE_180);
    if (fighter->push_angle > 32) {
        fighter->push_angle -= 32;
    }
    fighter->attacker = 0;
}

/* Forces a hit on the opponent when it stands on the ground */
int pl_force_grounded_opponent_hit(Pl *fighter, signed char k)
{
    Vec3 pos;

    if (fighter->opponent->ground_contact > 0.0f) {
        pl_force_hit_by_record(fighter->opponent, k);
        thunk_math_mat_get_translate(
            &PLAYER(fighter->opponent->slot)->mats[PLAYER(fighter->opponent->slot)->power_form][18],
            &pos);
        fx_spawn_hit_effect(&pos, &fighter->opponent->rot, fighter->opponent->slot, 4);
        fighter->opponent->stun_meter = 0;
        return 1;
    }
    return 0;
}

/* Puts the opponent in the hit state with record `k` of the character. There is no hit stop and no damage here;
   the reaction starts with step 2. */
void obj_force_owner_state27(Pl *attacker, signed char k)
{
    Pl *fighter = attacker->opponent;

    fighter->ctrl = PL_CTRL_HIT;
    fighter->step = 2;
    fighter->step2 = fighter->f0c = fighter->f0d = 0;
    fighter->visible = 1;
    fighter->state_prev = attacker->opponent->state_id;
    fighter->state_id = PL_STATE_HIT;
    attacker->record_id = k;
    fighter->recv_attack_id = k;
    fighter->recv_rec = g_attack_record_tab[attacker->chara] + (unsigned char)k;
    fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
    fighter->hit_reaction_id = fighter->recv_rec->type;
    fighter->launch_pitch = fighter->recv_rec->launch_pitch;
    fighter->push_angle = fighter->recv_rec->push_angle;
    fighter->push_strength = fighter->recv_rec->push_strength;
    fighter->extra_push = 0;
    if (fighter->push_angle < 32) {
        fighter->push_heading = attacker->rot.y;
    } else {
        fighter->push_heading = pl_calc_move_heading((Player *)attacker);
        fighter->push_angle -= 32;
    }
}

/* Computes and applies the damage of the current hit record */
void hit_apply_damage(void *target)
{
    register Pl *fighter;
    SaveOpts *opt;
    float one;
    float damage;
    float k;
    int amount;

    opt = &g_save_options;
    one = 1.0f;
    fighter = target;
    if (!game_is_battle_active()) {
        return;
    }
    damage = hit_calc_damage((Fighter *)fighter, fighter->recv_rec->power);
    switch (fighter->recv_rec->damage_kind) {
    case 1:
        damage *= k_hit_damage_scale_by_kind[0][fighter->opponent->chara];
        break;
    case 2:
        damage *= k_hit_damage_scale_by_kind[1][fighter->opponent->chara];
        break;
    case 3:
        damage *= k_hit_damage_scale_by_strength[fighter->opponent->chara]
                                                [fighter->opponent->power_level];
        if (0U) { /* no effect: steers SHC's registers */
        }
        break;
    }
    if (fighter->recv_rec->kind != 2) {
        k = one;
        if (fighter->attacker && fighter->attacker->slot != SLOT_NONE &&
            fighter->recv_rec->kind != 7) {
            if (fighter->recv_rec->kind == 3 || fighter->recv_rec->kind == 4 ||
                fighter->opponent->power_active) {
                k = 1.19999993f;
            }
            if (fighter->opponent->stones == 2) {
                k = 1.0999999f;
            } else if (fighter->opponent->stones == 1) {
                k = 1.04999995f;
            }
        }
        damage *= k;
    }
    if (damage < one) {
        damage = one;
    }
    if (fighter->power_active) {
        damage *= 0.5f;
        switch (opt->f1b) {
        case 0:
            damage = 0.0f;
            break;
        case 1:
            damage *= one;
            break;
        case 2:
            damage *= 2.0f;
            break;
        case 3:
            damage *= 4.0f;
            break;
        }
    }
    if (fighter->recv_rec->kind != 7 && fighter->opponent->power_active) {
        switch (opt->f1c) {
        case 0:
            damage *= 0.5f;
            break;
        case 1:
            damage *= one;
            break;
        case 2:
            damage *= 1.5f;
            break;
        case 3:
            damage *= 2.0f;
            break;
        }
    }
    if (damage != 0.0f && damage < 1.0f) {
        damage = one;
    }
    if (fighter->hp != fighter->hp_ref && fighter->opponent->combo_count == 1) {
        fighter->hp_ref = fighter->hp_display = fighter->hp;
    }
    if ((amount = damage, k = damage / 240.0f, fighter->recv_rec->kind != 0) ||
        g_save_options.f17) {
        if (fighter->hp >= 0) {
            fighter->hp -= amount;
            if (fighter->hp < 0) {
                fighter->hp = -1;
            }
            fighter->hp_ref = fighter->hp_display = fighter->hp;
            if (fighter->hp < 0) {
                if (fighter->recv_rec->flags & HIT_CANNOT_KILL) {
                    fighter->hp = fighter->hp_display = fighter->hp_ref = 0;
                } else {
                    fighter->hp = fighter->hp_display = fighter->hp_ref = -1;
                }
            }
        }
        if (fighter->power_active) {
            if ((fighter->power_gauge -= (int)(k * 5519.99951f)) <= 0) {
                fighter->power_gauge = 0;
            }
        }
    } else {
        if (fighter->hp >= 0) {
            fighter->hp -= amount;
            if (fighter->hp < 0) {
                if (fighter->recv_rec->flags & HIT_CANNOT_KILL) {
                    fighter->hp = fighter->hp_display = fighter->hp_ref = 0;
                } else {
                    fighter->hp = fighter->hp_display = fighter->hp_ref = -1;
                }
            }
        }
        fighter->hp_ref -= (int)(damage * 0.19999999f);
        if (fighter->hp > fighter->hp_ref) {
            fighter->hp_ref = fighter->hp;
        }
        if (fighter->power_active) {
            if ((fighter->power_gauge -= (int)(k * 1800.0f)) <= 0) {
                fighter->power_gauge = 0;
            }
        }
    }
    fighter->hp_regen_timer = 40;
    if (!fighter->power_active || opt->f1b) {
        fighter->stun_meter -= fighter->recv_rec->stun_damage & 63;
    }
    if (fighter->stun_meter < 0) {
        fighter->stun_meter = 0;
    }
    fighter->stun_refill_timer = 180;
    if (!g_game_state.first_hit_side) {
        g_game_state.first_hit_side = 2 - fighter->slot;
    }
    if (fighter->hp < 0) {
        pl_vib_start_preset(fighter, 9);
    }
}

/* Takes `amount` points of health, at least 1 and not below 0. */
void pl_reduce_life_clamped(Pl *fighter, float amount)
{
    float d;
    float one = 1.0f;

    if ((short)d == 0) {
        amount = one;
    }
    fighter->hp -= (short)amount ? (short)amount : 1;
    if (fighter->hp < 0) {
        fighter->hp = 0;
    }
}

/* Clears the status timer unless the status is 32 */
void pl_clear_status_timer(Pl *fighter)
{
    if (fighter->status_effect != 32) {
        fighter->status_timer = 0;
    }
}

/* Starts the screen flash of a hit record */
void hit_set_screen_flash(Pl_3 *fighter, unsigned char k)
{
    switch (k) {
    case 8:
        g_screen_fade_rgb.f20 = 1;
        g_screen_fade_rgb.f21 = 2;
        break;
    case 16:
        g_screen_fade_rgb.f20 = 2;
        g_screen_fade_rgb.f21 = 3;
        break;
    case 24:
        g_screen_fade_rgb.f20 = 1;
        g_screen_fade_rgb.f21 = 3;
        break;
    }
}

/* Starts a status effect (STATUS_*) with its timer */
void pl_set_status_effect(Pl_3 *fighter, unsigned char k)
{
    k &= 0xE0;
    switch (k) {
    case STATUS_MAGENTA:
        if (fighter->status_effect != k)
            fx_spawn_joint_rand_flash((GameObject *)fighter);
        fighter->status_effect = k;
        fighter->status_timer = 300;
        fighter->status_tick = 20;
        break;
    case STATUS_ORANGE:
        if (fighter->status_effect != k)
            fx_spawn_joint_rubble_ring((GameObject *)fighter);
        fighter->status_effect = k;
        fighter->status_timer = 180;
        snd_play_side_se(fighter->slot, 40);
        break;
    case STATUS_CYCLE:
        if (fighter->status_effect != k)
            fx_spawn_joint_rand_flash((GameObject *)fighter);
        fighter->status_effect = k;
        fighter->status_timer = 180;
        snd_play_side_se(fighter->slot, 39);
        break;
    case STATUS_CYAN:
        fighter->status_effect = k;
        fighter->status_timer = 180;
        fighter->status_tick = 60;
        fighter->count_a = 0;
        break;
    }
}

/* Plays the hit sound and applies flash and status of a hit record */
void hit_apply_record_extras(Pl_3 *fighter)
{
    unsigned char k;

    if (fighter->recv_rec->kind == 1) {
        if (fighter->opponent->combo_count == 1)
            snd_play_se_indexed(fighter->slot ? 21 : 43);
    } else if (fighter->recv_rec->kind == 6) {
        snd_play_se_indexed(fighter->slot ? 19 : 41);
    } else if (fighter->recv_rec->kind == 7) {
        if (game_is_battle_active())
            snd_play_se_indexed(fighter->slot ? 18 : 40);
    }
    if (fighter->recv_rec->effects & 24)
        hit_set_screen_flash(fighter, fighter->recv_rec->effects & 24);
    if (k = fighter->recv_rec->effects & 0xE0)
        pl_set_status_effect(fighter, k);
    else
        fighter->status_timer = 0;
}

/* Shakes the model by 4 units every other frame while the hit stop lasts. */
void pl_update_hitstop_shake(Pl_3 *fighter, int unused_arg)
{
    if (fighter->hitstop) {
        if (fighter->hitstop & 1)
            fighter->f7118 = 4.0f;
        else
            fighter->f7118 = 0.0f;
    } else {
        fighter->f7118 = 0.0f;
    }
}

/* Computes the launch velocity from the angles of the hit record */
void pl_hitreact_calc_launch_velocity(Pl_4 *fighter)
{
    Vec3 local;
    Vec3 turned;
    int angle;

    nlUnitMatrix();
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = k_hit_launch_speeds[fighter->push_strength];
    nlRotateAX((unsigned short)(int)((32.0f - (float)fighter->launch_pitch) * ANGLE_TURN_32 /
                                     DEGREES_TURN));
    nlCalcVector(&local, &turned);
    nlUnitMatrix();
    if (fighter->step == 2 || fighter->step == 3) {
        angle = (fighter->push_heading +
                 (int)((32.0f - (float)fighter->push_angle) * ANGLE_TURN_32 / DEGREES_TURN)) &
                ANGLE_MASK;
        nlRotateAY(angle);
    } else {
        if (fighter->attacker) {
            angle = (fighter->push_heading +
                     (int)((float)(32 - fighter->push_angle) * ANGLE_TURN_32 / DEGREES_TURN)) &
                    ANGLE_MASK;
        } else {
            angle = (fighter->angle +
                     (int)((float)(32 - fighter->push_angle) * ANGLE_TURN_32 / DEGREES_TURN)) &
                    ANGLE_MASK;
        }
        nlRotateAY(angle);
    }
    nlCalcVector(&turned, &local);
    fighter->vel.x = local.x;
    fighter->vel.y = local.y;
    fighter->vel.z = local.z;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->acc.y = -2.0f;
}

/* Adjusts the reaction id to health, ground mode and previous state */
void pl_hitreact_resolve_reaction_id(Pl_5 *fighter)
{
    if (fighter->recv_rec->type == HITREACT_SPECIAL_HOLD) {
        return;
    }
    if (fighter->hp < 0) {
        fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
        fighter->hit_reaction_id = HITREACT_LAUNCH;
        return;
    }
    switch (fighter->ground_mode) {
    case GROUND_STAND:
    case GROUND_RISE:
        if (fighter->recv_rec->block_kind == 3 && fighter->state_prev == PL_STATE_ITEM_GUARD) {
            fighter->hit_reaction_id = HITREACT_GUARD_PUSHED;
        }
        break;
    case GROUND_AIR:
        switch (fighter->hit_reaction_id) {
        case HITREACT_FLINCH:
        case HITREACT_LAUNCH_UP:
        case HITREACT_SQUASHED:
        case HITREACT_DAZED:
        case HITREACT_MASH_HOLD:
        case HITREACT_BURIED:
        case HITREACT_OBJECT_HOLD:
        case HITREACT_HIT_LYING:
        case HITREACT_STAGGER:
        case HITREACT_PUSHED:
        case HITREACT_GUARD_PUSHED:
        case HITREACT_STUCK:
            if (fighter->recv_rec->kind == 0) {
                fighter->hit_reaction_id = HITREACT_LAUNCH;
            } else {
                fighter->hit_reaction_id = HITREACT_LAUNCH_HARD;
            }
            break;
        case 24:
            fighter->hit_reaction_id = HITREACT_LAUNCH_SPIN;
            break;
        case HITREACT_LAUNCH:
        case HITREACT_LAUNCH_HARD:
        case HITREACT_LAUNCH_SPIN:
        case HITREACT_CRUMPLE:
        case HITREACT_LAUNCH_TURNED:
        case HITREACT_SHAKEN:
        case HITREACT_LAUNCH_HIGH:
        case HITREACT_OFF_CLIMB:
        case HITREACT_OFF_HANG:
        case HITREACT_RUBBLE:
        case HITREACT_WALL_BOUNCE:
        case HITREACT_SPECIAL_HOLD:
            break;
        }
        break;
    case GROUND_LYING:
        fighter->hit_reaction_id = HITREACT_HIT_LYING;
        break;
    }
    if (fighter->state_prev == PL_STATE_SIDESTEP) {
        fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
        fighter->hit_reaction_id = HITREACT_LAUNCH_SPIN;
    }
    if (fighter->state_prev == PL_STATE_CLIMB) {
        fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
        fighter->hit_reaction_id = HITREACT_OFF_CLIMB;
    }
    if (fighter->state_prev == PL_STATE_HANG) {
        fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
        fighter->hit_reaction_id = HITREACT_OFF_HANG;
    }
    if (fighter->state_prev == PL_STATE_HIT && fighter->prev_hit_reaction_id == HITREACT_BURIED) {
        fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
        fighter->hit_reaction_id = HITREACT_LAUNCH;
        return;
    }
    if (fighter->state_prev == PL_STATE_HIT && fighter->prev_hit_reaction_id == HITREACT_SHAKEN) {
        fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
        fighter->hit_reaction_id = HITREACT_LAUNCH;
        return;
    }
    if ((fighter->recv_rec->status_flags & 0xE0) == 0x80) {
        fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
        fighter->hit_reaction_id = HITREACT_SHAKEN;
    } else if (fighter->stun_meter == 0) {
        if (fighter->f71df != 0 || k_hitreact_is_air[fighter->hit_reaction_id] == 0) {
            fighter->launch_pitch = 7;
            fighter->push_strength = 6;
            fighter->prev_hit_reaction_id = fighter->hit_reaction_id;
            fighter->hit_reaction_id = HITREACT_LAUNCH_HARD;
        }
    }
}

/* Tests if a fighter is in a launched hit reaction */
int pl_is_in_air_hit_reaction(Pl_6 *fighter)
{
    if (fighter->ctrl == PL_CTRL_HIT && fighter->step == 1 && fighter->ground_mode == GROUND_AIR &&
        k_hitreact_is_air[fighter->hit_reaction_id]) {
        return 1;
    }
    return 0;
}

/* From where a standing fighter was hit: 0 the front, 1 the back (the push goes the way it looks), 2 and 3 for the two sides. */
void pl_hitreact_calc_hit_side(Pl_6 *fighter)
{
    int angle;

    if (fighter->ground_mode != GROUND_LYING) {
        fighter->hit_side = HIT_SIDE_FRONT;
        if (fighter->attacker) {
            angle =
                fighter->push_heading - (int)(fighter->push_angle * ANGLE_TURN_32 / DEGREES_TURN);
            angle = (unsigned short)(angle - fighter->yaw);
            if (angle & ANGLE_SIGN) {
                angle |= ANGLE_SIGN_EXT;
            }
            if (angle <= 0x1C71 && angle >= -0x1C71) {
                fighter->hit_side = HIT_SIDE_BACK;
            }
            if (angle <= 0x638E && angle > 0x1C71) {
                fighter->hit_side = HIT_SIDE_FLANK_A;
            }
            if (angle < -0x1C71 && angle >= -0x638E) {
                fighter->hit_side = HIT_SIDE_FLANK_B;
            }
        }
    }
}

/* Makes a hit fighter drop power stones */
void pl_drop_power_stones_on_hit(Player_7 *fighter)
{
    char drops;
    Vec3 pos;
    int angle;
    int delay;

    delay = 0;
    if (fighter->hp < 0) {
        return;
    }
    if (fighter->power_active) {
        return;
    }
    if (fighter->stones >= 3) {
        return;
    }
    if (!fighter->stones) {
        return;
    }
    if (g_save_options.f21 && g_save_options.f5) {
        Player_7 *opponent = fighter->opponent;

        if (opponent->power_form) {
            return;
        }
        if (opponent->power_gauge) {
            return;
        }
    }
    if (!(fighter->recv_rec->flags & HIT_DROP_STONE_1) &&
        !(fighter->recv_rec->flags & HIT_DROP_STONE_2)) {
        return;
    }
    drops = 1;
    if (fighter->recv_rec->flags & HIT_DROP_STONE_2) {
        drops = 2;
    }
    pl_angle_to_opponent((Fighter *)fighter);
    pos = fighter->pos;
    pos.y += 100.0f;
    angle = (unsigned short)(fighter->push_heading + ANGLE_180);
    if (fighter->attacker) {
        if (fighter->pos.x == fighter->attacker->pos.x &&
            fighter->pos.z == fighter->attacker->pos.z) {
            angle = (unsigned short)(fighter->opponent->ry + ANGLE_180);
        }
    }
    while (drops) {
        if ((fighter->stones && g_save_options.f21 && g_save_options.f5) ||
            (fighter->stone_bits & 1)) {
            obj_spawn_power_stone_knocked_out(&pos, angle, 1000.0f, 0);
            snd_spawn_delayed_sound(fighter->slot, 17, delay);
            delay = delay + 3;
            fighter->stone_bits &= ~1;
        } else if (fighter->stone_bits & 2) {
            obj_spawn_power_stone_knocked_out(&pos, angle, 1000.0f, 1);
            fighter->stone_bits &= ~2;
            snd_spawn_delayed_sound(fighter->slot, 17, delay);
            delay += 3;
            if (0U) { /* no effect: steers SHC's registers */
            }
        } else if (fighter->stone_bits & 4) {
            obj_spawn_power_stone_knocked_out(&pos, angle, 1000.0f, 2);
            fighter->stone_bits &= ~4;
            snd_spawn_delayed_sound(fighter->slot, 17, delay);
            if (0U) { /* no effect: steers SHC's registers */
            }
        }
        drops--;
        if (fighter->stones > 0) {
            fighter->stones--;
        }
        angle = (unsigned short)(angle + ANGLE_180);
    }
    snd_play_se_indexed(fighter->slot ? 45 : 23);
}

/* Applies record `k` to the opponent in the middle of a throw: combo, damage, lost power stones and vibration, but
   no new state. */
void obj_set_owner_hit_record(Pl *fighter, signed char k)
{
    fighter->opponent->recv_attack_id = k;
    fighter->opponent->attacker = fighter;
    fighter->opponent->recv_rec = g_attack_record_tab[fighter->chara] + (unsigned char)k;
    pl_inc_owner_combo((Player *)fighter->opponent);
    hit_apply_damage(fighter->opponent);
    fighter->opponent->hit_reaction_id = fighter->opponent->recv_rec->type;
    pl_drop_power_stones_on_hit((Player_7 *)fighter->opponent);
    pl_vib_start_preset(fighter->opponent, 7);
}

/* Moves a fighter along the knock-back table, pushes back the attacker at walls */
void pl_hitreact_step_knockback(Pl *fighter, short *idx)
{
    float *tab = k_pl_extra_pushback_speeds[fighter->push_strength];
    signed char side;

    if (tab[*idx] < 0.0f) {
        return;
    }
    fighter->vel.x = math_cos_angle16(-fighter->target_yaw + HEADING_BASE) * tab[*idx];
    fighter->vel.z = math_sin_angle16(-fighter->target_yaw + HEADING_BASE) * tab[*idx];
    ++*idx;
    side = hit_is_blocked_behind(fighter);
    if (!fighter->recv_rec->source && side &&
        (float)pl_calc_wall_bounce_angle((Fighter *)fighter, side) > 0.0f &&
        fighter->opponent->ground_mode != GROUND_AIR) {
        fighter->opponent->pos.x -= fighter->vel.x * 2.0f;
        fighter->opponent->pos.z -= fighter->vel.z * 2.0f;
    } else {
        pl_apply_velocity((Fighter *)fighter);
    }
}

/* Vibration by the strength of the hit; launches and records of kind 3 and 4 are stronger. */
void pl_hitreact_start_vibration(Pl *fighter)
{
    signed char reaction;

    if (fighter->hp < 0) {
        return;
    }
    if (fighter->recv_rec->kind == 3 || fighter->recv_rec->kind == 4) {
        pl_vib_start_preset(fighter, 5);
        return;
    }
    if (k_hitreact_is_air[reaction = fighter->hit_reaction_id] || reaction >= 27) {
        pl_vib_start_preset(fighter, 8);
        return;
    }
    pl_vib_start_preset(fighter, 7);
}

/* Hit state: dispatcher over `step`. */
void pl_hitreact_update(Pl *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_hitreact_begin(fighter);
        break;
    case 1:
        pl_hitreact_step(fighter);
        break;
    case 2:
        pl_hitreact_finish((Fighter *)fighter);
        break;
    case 3:
        pl_hitreact_run_reaction((Fighter *)fighter);
        break;
    case 4:
        pl_hitreact_phase4_update((Fighter *)fighter);
        break;
    }
}

/* Hit state, first frame: stops the fighter, chooses the reaction, drops power stones and starts sound, vibration
   and the hit camera. */
static void pl_hitreact_begin(Pl *fighter)
{
    fighter->step++;
    fighter->step2 = fighter->f0c = fighter->f0d = 0;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->fall_speed = 0.0f;
    fighter->recover_input_timer = 0;
    fighter->recover_lock = 20;
    fighter->wall_hit_count = 0;
    pl_reset_pose((Fighter *)fighter);
    pl_timer_arm_forever((Fighter *)fighter);
    fighter->throw_kind = THROW_KIND_MOVE;
    if (!fighter->power_form) {
        fighter->effect_flag_a = 1;
    }
    fighter->effect_flag_c = fighter->effect_flag_b = 1;
    pl_hitreact_calc_hit_side((Pl_6 *)fighter);
    fighter->state_flag = 0;
    pl_hitreact_resolve_reaction_id((Pl_5 *)fighter);
    pl_hitreact_start_vibration(fighter);
    pl_drop_power_stones_on_hit((Player_7 *)fighter);
    hit_apply_record_extras((Pl_3 *)fighter);
    if (!fighter->recv_rec->source) {
        if (!fighter->recv_rec->hit_cam_id) {
            cam_nop(10);
        } else {
            cam_request_mode_04(fighter->recv_rec->hit_cam_id, fighter->slot);
        }
    }
    pl_hitreact_step(fighter);
}

/* Leaves a knock-back: high jump recovery in the air or getting up on the ground */
void pl_hitreact_break_out(Pl *fighter)
{
    pl_clear_status_timer(fighter);
    if (fighter->pos.y > fighter->ground_height + 100.0f) {
        fx_spawn_falling_sprite_kind84(&fighter->pos);
        snd_play_high_jump_se(fighter->slot, 0);
        pl_change_state(fighter, PL_STATE_RECOVER, 4);
    } else {
        fighter->pos.y = fighter->ground_height + -1.0f;
        pl_change_state(fighter, PL_STATE_GET_UP, 2);
    }
}

/* Tests for the input that breaks out of a knock-back: a direction together with a button, or two buttons. */
signed char pl_hitreact_escape_input(Pl *fighter)
{
    int bits_left;
    int i;
    unsigned int bits;
    signed char count;

    count = i = 0;
    bits = fighter->held & (BTN_XY | BTN_DIRS | BTN_A);
    if ((bits & 0xF0) && (bits & 0x604)) {
        return 1;
    }
    bits &= 0x604;
    for (;;) {
        if (0U) { /* no effect: steers SHC's registers */
            i++;
        }
        bits_left = bits;
        if (bits_left & 1) {
            count++;
            if (count >= 2) {
                return 1;
            }
        }
        bits >>= 1;
        i++;
        if (i > 31) {
            break;
        }
    }
    return 0;
}

/* Hit state, every frame: hit stop with shaking, falling, the break-out input, then the reaction. During the first
   20 frames nobody can break out. */
void pl_hitreact_step(Pl *fighter)
{
    if (fighter->hitstop) {
        if (--fighter->hitstop <= 0) {
            fighter->flags = 0;
        }
    }
    if (fighter->hit_reaction_id != HITREACT_SPECIAL_HOLD) {
        pl_update_hitstop_shake((Pl_3 *)fighter, 10);
    }
    pl_setup_return_zero(fighter);
    if (fighter->ground_mode != GROUND_AIR && !(fighter->ground_contact > 0.0f) &&
        fighter->hit_reaction_id != HITREACT_SPECIAL_HOLD) {
        fighter->fall_speed += fighter->gravity;
        fighter->pos.y += fighter->fall_speed;
    } else {
        fighter->fall_speed = 0.0f;
    }
    if (pl_hitreact_escape_input(fighter)) {
        if (!fighter->recover_input_timer) {
            fighter->recover_input_timer = 5;
        }
    }
    g_hit_reaction_tab[fighter->hit_reaction_id]((Fighter *)fighter);
    if (fighter->recover_lock) {
        fighter->recover_lock--;
    }
}

/* Flinch, phase 0. In a series of hits the fighter turns toward the opponent, or by a quarter. The motion comes
   from the record, or else from the height of the hit and its strength. The start is then delayed so that the
   motion ends together with the push along k_pl_extra_pushback_speeds. */
void pl_hitreact_00_phase0(Pl_9 *fighter)
{
    int diff;
    signed char strength;
    int i;
    signed char j;
    signed char sum;
    MotionKey *key;
    signed char *row;

    fighter->step2++;
    if (0U) { /* no effect: steers SHC's registers */
        fighter->motion_dirty_a = 1;
        fighter->count_c = 0;
    }
    if (fighter->state_prev == PL_STATE_HIT || fighter->state_prev == PL_STATE_RECOVER) {
        diff = (unsigned short)(fighter->yaw - pl_angle_to_opponent((Fighter *)fighter));
        if (diff & ANGLE_SIGN) {
            diff = diff | ANGLE_SIGN_EXT;
        }
        if (diff >= -ANGLE_90 && diff <= ANGLE_90) {
            fighter->yaw = pl_angle_to_opponent((Fighter *)fighter);
        } else if (diff > 0) {
            fighter->yaw -= ANGLE_90;
        } else {
            fighter->yaw += ANGLE_90;
        }
    }
    if (fighter->recv_rec->motion_choice == 0) {
        if (fighter->f71dc == 1 || fighter->f71dc == 2) {
            strength = 0;
        } else if (fighter->f71dc >= 3 && fighter->f71dc <= 5) {
            strength = 1;
        } else {
            strength = 2;
        }
        if (fighter->push_strength >= 4) {
            strength += 3;
        }
        if (fighter->ground_mode == GROUND_STAND) {
            fighter->timer = k_hitreact00_times_ground[fighter->hit_side][strength];
        } else {
            fighter->timer = k_hitreact00_times_heavy[fighter->hit_side][strength];
        }
    } else {
        if (fighter->ground_mode == GROUND_STAND) {
            fighter->timer =
                k_hitreact00_times_ground[fighter->hit_side][fighter->recv_rec->motion_choice - 1];
        } else {
            fighter->timer =
                k_hitreact00_times_heavy[fighter->hit_side][fighter->recv_rec->motion_choice - 1];
            if (0U) { /* no effect: steers SHC's registers */
                strength = 0;
            }
        }
    }
    pl_start_motion((Fighter *)fighter, 2, fighter->timer);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    for (i = 0; k_pl_extra_pushback_speeds[fighter->push_strength][i] > 0.0f; i++) {
    }
    j = fighter->key_index;
    key = &(g_pl_motion_data[fighter->slot].list[fighter->motion_bank] + fighter->motion_base)[j];
    sum = key->frames;
    while (key->flags == 0) {
        sum += key->frames;
        j++;
        key =
            &(g_pl_motion_data[fighter->slot].list[fighter->motion_bank] + fighter->motion_base)[j];
    }
    fighter->count_a = i - sum;
    if (fighter->count_a <= 0) {
        fighter->count_a = 1;
    }
    fighter->count_b = fighter->recv_rec->extra_push_time;
    if (--fighter->count_b <= 0) {
        fighter->count_b = 1;
    }
    if (fighter->attacker != 0) {
        fighter->target_yaw = fighter->push_heading -
                              (int)(ANGLE_TURN_32 * (float)fighter->push_angle / DEGREES_TURN);
    } else {
        fighter->target_yaw =
            fighter->yaw - (int)(ANGLE_TURN_32 * (float)fighter->push_angle / DEGREES_TURN);
    }
    fighter->target_yaw &= ANGLE_MASK;
    fighter->vel.y = fighter->acc.y = 0.0f;
    fighter->count_c = 0;
}

/* Hit reaction 0, phase 1: starts the slide motion */
void pl_hitreact_00_phase1(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, 2, *(signed char *)&fighter->timer + 1);
    fighter->motion_dirty_a = 0;
    fighter->motion_dirty_b = *(signed char *)&fighter->count_a;
    fighter->step2++;
    pl_hitreact_00_phase2(fighter);
}

/* Hit reaction 0, phase 2: slides back until the table ends */
void pl_hitreact_00_phase2(Pl *fighter)
{
    if (--fighter->count_a <= 0) {
        pl_step_motion((Fighter *)fighter);
    }
    if (!(k_pl_extra_pushback_speeds[fighter->push_strength][fighter->count_c] < 0.0f)) {
        pl_hitreact_step_knockback(fighter, &fighter->count_c);
    } else {
        pl_start_motion((Fighter *)fighter, 2, *(signed char *)&fighter->timer + 2);
        if (fighter->count_b <= 1) {
            fighter->count_b++;
        }
        fighter->key_frames_left = fighter->key_length = *(unsigned char *)&fighter->count_b - 1;
        fighter->step2++;
    }
    if (--fighter->count_b <= 0) {
        if (!fighter->stun_meter) {
            pl_change_state(fighter, PL_STATE_STUN, 0);
        } else {
            pl_change_state(fighter, PL_STATE_RECOVER, 0);
        }
    }
}

/* Flinch, phase 3: waits the extra time of the record, then recovers, or is stunned when the stun meter is empty. */
void pl_hitreact_00_phase3(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (--fighter->count_b <= 0) {
        if (fighter->stun_meter == 0) {
            pl_change_state(fighter, PL_STATE_STUN, 0);
        } else {
            pl_change_state(fighter, PL_STATE_RECOVER, 0);
        }
    }
}

/* Flinch: phase dispatcher. After phase 0 it waits for the end of the hit stop. */
void pl_hitreact_00_update(Pl *fighter)
{
    if (fighter->step2 <= 0 || !fighter->hitstop) {
        switch (fighter->step2) {
        case 0:
            pl_hitreact_00_phase0((Pl_9 *)fighter);
            break;
        case 1:
            pl_hitreact_00_phase1(fighter);
            break;
        case 2:
            pl_hitreact_00_phase2(fighter);
            break;
        case 3:
            pl_hitreact_00_phase3(fighter);
            break;
        }
    }
}

/* Tests whether the wall on side `side` faces the camera; two stages have fixed answers. */
int pl_wall_hit_faces_camera(Pl *fighter, signed char side)
{
    int stage = g_stage_id;
    int k = side;

    if (stage == 0 && (k == 6 || k == 7)) {
        return 0;
    }
    if (stage == 3 && (k == 5 || k == 7)) {
        return 1;
    }
    switch (k) {
    case 4:
        k = ANGLE_90;
        break;
    case 6:
        k = ANGLE_270;
        break;
    case 5:
        k = ANGLE_180;
        break;
    case 7:
        k = 0;
        break;
    }
    k = (unsigned short)(g_cam_yaw16 - k);
    if (k & ANGLE_SIGN) {
        return 0;
    }
    return 1;
}

/* A flying fighter meets a wall. With the break-out input it jumps off the wall. Otherwise a hard enough hit
   sticks to the wall for 20 frames and falls (HITREACT_WALL_BOUNCE), and a weak one bounces back at half the
   speed. Returns 1 when the reaction has changed; the third wall in a row is ignored. */
signed char pl_start_knockback_reaction(Pl_11 *fighter)
{
    signed char side;

    if (fighter->wall_hit_count >= 2)
        return 0;
    if ((side = hit_find_contact_direction((Fighter *)fighter)))
        goto run;
    return 0;
run:
    fighter->wall_hit_count++;
    snd_play_wall_hit_se(fighter->slot);
    pl_vib_start_preset(fighter, 15);
    if (fighter->hit_reaction_id == HITREACT_LAUNCH && fighter->recover_input_timer &&
        !fighter->recover_lock && game_is_battle_active()) {
        pl_clear_status_timer((Pl *)fighter);
        pl_change_state(fighter, PL_STATE_WALL_JUMP, side);
        return 1;
    }
    if (side != 8 && pl_calc_wall_bounce_angle((Fighter *)fighter, side) >= 0 &&
        !(fighter->recv_rec->flags & HIT_NO_WALL_BOUNCE)) {
        fighter->hit_reaction_id = HITREACT_WALL_BOUNCE;
        fighter->step2 = 0;
        fighter->rot.y = (side - 4) * ANGLE_90 - ANGLE_180;
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_KNOCKBACK);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fx_spawn_knockback_sprite(&fighter->pos, fighter->rot.y);
        fighter->pos.y -= mot_get_root_height((Fighter *)fighter);
        if (fighter->pos.y < fighter->ground_height)
            fighter->pos.y = fighter->ground_height;
        fighter->timer = 20;
        fighter->count_a = 13;
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -0.0f;
        fighter->acc.y = -1.0f;
        cam_set_shake_ramp(10, 10);
        pl_reset_combo_counter((Fighter *)fighter);
    } else {
        switch (side) {
        case 5:
        case 7:
            fighter->vel.x = -(fighter->vel.x / 2.0f);
            fighter->vel.z = fighter->vel.z / 2.0f;
            break;
        case 4:
        case 6:
            fighter->vel.x = fighter->vel.x / 2.0f;
            fighter->vel.z = -(fighter->vel.z / 2.0f);
            break;
        }
        goto fail;
    }
    pl_hitreact_check_obj_kind14((Fighter *)fighter);
    return 1;
fail:
    return 0;
}

/* Lets a launched fighter grab a climbable object */
signed char pl_hitreact_try_grab_climb_obj(Pl_11 *fighter)
{
    if (fighter->hit_reaction_id != HITREACT_LAUNCH_HARD && fighter->recover_input_timer &&
        !fighter->recover_lock && game_is_battle_active() && pl_can_enter_state34_climb(fighter)) {
        pl_clear_status_timer((Pl *)fighter);
        pl_change_state(fighter, PL_STATE_CLIMB, 0);
        return 1;
    }
    return 0;
}

/* Starts the ground motion after a launch */
void pl_hitreact_start_ground_motion(Pl_11 *fighter)
{
    switch (fighter->hit_side) {
    case HIT_SIDE_FRONT:
    case HIT_SIDE_FLANK_A:
    case HIT_SIDE_FLANK_B:
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_BOUNCE_BACK);
        fighter->hit_side = 0;
        break;
    case HIT_SIDE_BACK:
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_BOUNCE_FRONT);
        break;
    }
    cam_set_shake_ramp(10, 10);
    fighter->ground_mode = GROUND_LYING;
}

/* Always returns 0 */
signed char pl_hitreact_return_zero_stub(Pl_11 *fighter)
{
    return 0;
}

/* Launch, phase 0: takes off from the hip joint with the speed of the record and picks the flight motion: 96 on
   the back, 128 on the front, 112 spinning. The record can force one, otherwise the side of the hit decides. A
   defeated fighter loses the power form. */
void pl_hitreact_01_phase0(Pl_11 *fighter)
{
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->mats[PLAYER(fighter->slot)->power_form][2],
                                 &fighter->pos);
    pl_hitreact_calc_launch_velocity((Pl_4 *)fighter);
    fighter->ground_mode = GROUND_AIR;
    fighter->timer = 0;
    fighter->count_b = 3;
    fighter->count_a = FABS(fighter->vel.y / fighter->acc.y);
    if (fighter->attacker) {
        switch (fighter->hit_reaction_id) {
        case HITREACT_LAUNCH:
        case HITREACT_LAUNCH_HARD:
            if (fighter->recv_rec->type == 1 || fighter->recv_rec->type == 2) {
                switch (fighter->recv_rec->reaction) {
                case 1:
                default:
                    switch (fighter->hit_side) {
                    case HIT_SIDE_FRONT:
                    case HIT_SIDE_FLANK_A:
                    case HIT_SIDE_FLANK_B:
                        fighter->count_c = 96;
                        break;
                    case HIT_SIDE_BACK:
                        fighter->count_c = 128;
                        break;
                    }
                    break;
                case 2:
                    switch (fighter->hit_side) {
                    case HIT_SIDE_FRONT:
                    case HIT_SIDE_FLANK_A:
                    case HIT_SIDE_FLANK_B:
                        fighter->count_c = 128;
                        fighter->hit_side = 1;
                        break;
                    case HIT_SIDE_BACK:
                        fighter->count_c = 96;
                        fighter->hit_side = 0;
                        break;
                    }
                    break;
                case 3:
                    fighter->count_c = 112;
                    fx_spawn_hitreact_flash(fighter->slot);
                    break;
                case 4:
                    fighter->count_c = 112;
                    break;
                }
                break;
            }
        default:
            switch (fighter->hit_side) {
            case HIT_SIDE_FRONT:
            case HIT_SIDE_FLANK_A:
            case HIT_SIDE_FLANK_B:
            default:
                fighter->count_c = 96;
                break;
            case HIT_SIDE_BACK:
                fighter->count_c = 128;
                break;
            }
            break;
        }
    } else {
        switch (fighter->hit_reaction_id) {
        case HITREACT_LAUNCH:
        case HITREACT_LAUNCH_HARD:
            if (fighter->recv_rec->type == 1 || fighter->recv_rec->type == 2) {
                switch (fighter->recv_rec->reaction) {
                case 1:
                default:
                    fighter->count_c = 96;
                    fighter->hit_side = 0;
                    break;
                case 2:
                    fighter->count_c = 128;
                    fighter->hit_side = 1;
                    break;
                case 3:
                    fighter->count_c = 112;
                    fx_spawn_hitreact_flash(fighter->slot);
                    break;
                case 4:
                    fighter->count_c = 112;
                    break;
                }
            }
            break;
        }
        switch (fighter->hit_side) {
        case HIT_SIDE_FRONT:
        case HIT_SIDE_FLANK_A:
        case HIT_SIDE_FLANK_B:
        default:
            fighter->count_c = 96;
            break;
        case HIT_SIDE_BACK:
            fighter->count_c = 128;
            break;
        }
    }
    pl_start_motion((Fighter *)fighter, 2, fighter->count_c);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->hp < 0 && fighter->power_active) {
        pl_set_power_form_off((Fighter *)fighter);
        fighter->stones = 0;
    }
    fighter->step2++;
}

/* Launch, phase 1: flies until it lands. On the way it can meet a wall, or grab something to climb. Motions 96 and
   128 have a second part for the top of the flight and a third for the fall, stretched to the time that is left. */
void pl_hitreact_01_phase1(Pl_11 *fighter)
{
    if (fighter->count_b == 0) {
        if (pl_start_knockback_reaction(fighter)) {
            return;
        }
    } else {
        fighter->count_b--;
    }
    if (pl_hitreact_try_grab_climb_obj(fighter)) {
        return;
    }
    if (pl_hitreact_return_zero_stub(fighter)) {
        return;
    }
    if (fighter->count_a) {
        fighter->count_a--;
    }
    pl_step_motion((Fighter *)fighter);
    switch (fighter->count_c) {
    case 96:
    case 128:
        switch (fighter->timer) {
        case 0:
            if (fighter->key_flags) {
                pl_start_motion((Fighter *)fighter, 2, (signed char)fighter->count_c + 1);
                fighter->motion_dirty_a = 0;
                fighter->motion_dirty_b = fighter->count_a;
                fighter->timer++;
            }
            break;
        case 1:
            if (fighter->vel.y < 0.0f) {
                pl_start_motion((Fighter *)fighter, 2, (signed char)fighter->count_c + 2);
                fighter->count_a = fighter->pos.y * 2.0f / fighter->acc.y;
                if (fighter->count_a < 0) {
                    fighter->count_a = -fighter->count_a;
                }
                fighter->count_a = math_signed_sqrt(fighter->count_a);
                fighter->motion_dirty_a = 0;
                fighter->motion_dirty_b = fighter->count_a;
                fighter->timer++;
            }
            break;
        }
        break;
    case 112:
        break;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer((Pl *)fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        pl_hitreact_start_ground_motion(fighter);
        fighter->step2++;
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Launch, phase 2: lies down when the landing motion ends. */
void pl_hitreact_01_phase2(Pl_11 *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_clear_status_timer((Pl *)fighter);
        pl_change_state(fighter, PL_STATE_DOWN, fighter->hit_side == 1 ? 1 : 0);
    }
}

/* Launch (reactions 1 and 2): phase dispatcher. In reaction 1 the break-out input leads to a recovery in the air. */
void pl_hitreact_01_02_update(Pl *fighter)
{
    if (fighter->step2 <= 0 || !fighter->hitstop) {
        switch (fighter->step2) {
        case 0:
            pl_hitreact_01_phase0((Pl_11 *)fighter);
            break;
        case 1:
            pl_hitreact_01_phase1((Pl_11 *)fighter);
            break;
        case 2:
            pl_hitreact_01_phase2((Pl_11 *)fighter);
            break;
        }
        if (fighter->hit_reaction_id != HITREACT_LAUNCH_HARD && game_is_battle_active() &&
            fighter->hp >= 0 && fighter->recover_input_timer && !fighter->recover_lock &&
            --fighter->recover_input_timer == 0 && fighter->step2 == 1 &&
            fighter->hit_reaction_id == HITREACT_LAUNCH) {
            pl_hitreact_break_out(fighter);
        }
    }
}

/* Hit reaction 3, phase 0: launch */
void pl_hitreact_03_phase0(Pl *fighter)
{
    fighter->ground_mode = GROUND_AIR;
    pl_hitreact_calc_launch_velocity((Pl_4 *)fighter);
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->mats[PLAYER(fighter->slot)->power_form][2],
                                 &fighter->pos);
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_SPIN);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fx_spawn_hitreact_flash(fighter->slot);
    fighter->step2++;
}

/* Hit reaction 3, phase 1: flight and first bounce */
void pl_hitreact_03_phase1(Pl *fighter)
{
    if (pl_start_knockback_reaction((Pl_11 *)fighter)) {
        return;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        fighter->vel.x *= 0.5f;
        fighter->vel.z *= 0.5f;
        fighter->vel.y = 11.5999994f;
        fighter->acc.y = -0.96999997f;
        fighter->step2 = 2;
        cam_set_shake_ramp(10, 10);
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_SPIN_BOUNCE);
        fighter->ground_mode = GROUND_LYING;
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Hit reaction 3, phase 2: second landing */
void pl_hitreact_03_phase2(Pl *fighter)
{
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(10, 10);
        pl_change_state(fighter, PL_STATE_DOWN, 0);
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        return;
    }
    pl_step_motion((Fighter *)fighter);
}

/* Hit reaction 3: phase dispatcher. */
void pl_hitreact_03_update(Pl *fighter)
{
    if (fighter->step2 <= 0 || !fighter->hitstop) {
        switch (fighter->step2) {
        case 0:
            pl_hitreact_03_phase0(fighter);
            break;
        case 1:
            pl_hitreact_03_phase1(fighter);
            break;
        case 2:
            pl_hitreact_03_phase2(fighter);
            break;
        }
    }
}

/* Hit reaction 4, phase 0: launch upwards */
void pl_hitreact_04_phase0(Pl *fighter)
{
    fighter->step2++;
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->mats[PLAYER(fighter->slot)->power_form][2],
                                 &fighter->pos);
    pl_hitreact_calc_launch_velocity((Pl_4 *)fighter);
    switch (fighter->recv_rec->motion_choice) {
    case 0:
    default:
        switch (fighter->hit_side) {
        case HIT_SIDE_FRONT:
        case HIT_SIDE_FLANK_A:
        case HIT_SIDE_FLANK_B:
            pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_UP_FRONT);
            fighter->vel.y = 15.0f;
            break;
        case HIT_SIDE_BACK:
            pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_UP_BACK);
            fighter->vel.y = 15.0f;
            break;
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        break;
    case 1:
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_UP_FRONT);
        fighter->vel.y = 15.0f;
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        break;
    case 2:
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_UP_BACK);
        fighter->vel.y = 15.0f;
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        break;
    }
    fighter->ground_mode = GROUND_AIR;
}

/* Hit reaction 4, phase 1: flight and first bounce */
void pl_hitreact_04_phase1(Pl *fighter)
{
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        fighter->vel.x *= 0.5f;
        fighter->vel.z *= 0.5f;
        fighter->vel.y = 11.599999f;
        fighter->acc.y = -0.96999997f;
        fighter->step2++;
        cam_set_shake_ramp(10, 10);
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_BOUNCE_BACK);
        fighter->ground_mode = GROUND_LYING;
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
    }
    pl_step_motion((Fighter *)fighter);
}

/* Hit reaction 4, phase 2: second landing */
void pl_hitreact_04_phase2(Pl *fighter)
{
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(10, 10);
        pl_change_state(fighter, PL_STATE_DOWN, 0);
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        return;
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Hit reaction 4: phase dispatcher */
void pl_hitreact_04_update(Pl *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_04_phase0(fighter);
        break;
    case 1:
        pl_hitreact_04_phase1(fighter);
        break;
    case 2:
        pl_hitreact_04_phase2(fighter);
        break;
    }
}

/* Hit reaction 5, phase 0: turns to the opponent and is launched */
void pl_hitreact_05_phase0(Pl *fighter)
{
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_CRUMPLE);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_STAND;
    pl_hitreact_calc_launch_velocity((Pl_4 *)fighter);
    fighter->vel.y = 16.666666f;
    fighter->acc.y = -1.3888888f;
    fighter->step2++;
}

/* Hit reaction 5, phase 1: waits for the crumple motion */
void pl_hitreact_05_phase1(Pl *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->ground_mode = GROUND_AIR;
        cam_set_shake_ramp(10, 10);
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_CRUMPLE_FLIGHT);
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        fighter->step2++;
    }
}

/* Hit reaction 5, phase 2: flight and first bounce */
void pl_hitreact_05_phase2(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        fighter->vel.x *= 0.5f;
        fighter->vel.z *= 0.5f;
        fighter->vel.y = 11.599999f;
        fighter->acc.y = -0.96999997f;
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_BOUNCE_FRONT);
        fighter->step2++;
        cam_set_shake_ramp(10, 10);
        fighter->ground_mode = GROUND_LYING;
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Hit reaction 5, phase 3: second landing */
void pl_hitreact_05_phase3(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(10, 10);
        pl_change_state(fighter, PL_STATE_DOWN, 1);
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Hit reaction 5: phase dispatcher */
void pl_hitreact_05_update(Pl *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_05_phase0(fighter);
        break;
    case 1:
        pl_hitreact_05_phase1(fighter);
        break;
    case 2:
        pl_hitreact_05_phase2(fighter);
        break;
    case 3:
        pl_hitreact_05_phase3(fighter);
        break;
    }
}

/* Hit reaction 6, phase 0: turns to the opponent and is launched */
void pl_hitreact_06_phase0(Pl *fighter)
{
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    fighter->ground_mode = GROUND_AIR;
    pl_hitreact_calc_launch_velocity((Pl_4 *)fighter);
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_TURNED);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Hit reaction 6, phase 1: waits, then starts the flight motion */
void pl_hitreact_06_phase1(Pl *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->mats[PLAYER(fighter->slot)->power_form][2], &fighter->pos);
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_TURNED_FLIGHT);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
    }
}

/* Hit reaction 6, phase 2: flight and first bounce */
void pl_hitreact_06_phase2(Pl *fighter)
{
    if (pl_start_knockback_reaction((Pl_11 *)fighter)) {
        return;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        fighter->vel.x *= 0.5f;
        fighter->vel.z *= 0.5f;
        fighter->vel.y = 11.599999f;
        fighter->acc.y = -0.96999997f;
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_BOUNCE_FRONT);
        fighter->step2++;
        cam_set_shake_ramp(10, 10);
        fighter->ground_mode = GROUND_LYING;
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Hit reaction 6, phase 3: second landing */
void pl_hitreact_06_phase3(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        pl_change_state(fighter, PL_STATE_DOWN, 1);
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Hit reaction 6: phase dispatcher */
void pl_hitreact_06_update(Pl *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_06_phase0(fighter);
        break;
    case 1:
        pl_hitreact_06_phase1(fighter);
        break;
    case 2:
        pl_hitreact_06_phase2(fighter);
        break;
    case 3:
        pl_hitreact_06_phase3(fighter);
        break;
    }
}

/* Hit reaction 7, phase 0: saves the position */
void pl_hitreact_07_phase0(Pl *fighter)
{
    fighter->step2++;
    fighter->timer = 120;
    fighter->count_a = 0;
    fighter->move_speed = fighter->pos.x;
    fighter->f7258 = fighter->pos.z;
    fighter->hit_a = 0;
    fighter->hit_b = 0;
}

/* Hit reaction 7, phase 1: shakes for 120 frames, then reaction 1 */
void pl_hitreact_07_phase1(Pl *fighter)
{
    float shake;

    if (fighter->held & BTN_DIRS) {
        shake = 4.0f;
    } else {
        shake = 2.0f;
    }
    if (fighter->timer & 2) {
        fighter->pos.x =
            fighter->move_speed + shake * math_cos_angle16(HEADING_BASE - fighter->rot.y);
        fighter->pos.z = fighter->f7258 + shake * math_sin_angle16(HEADING_BASE - fighter->rot.y);
    } else {
        fighter->pos.x =
            fighter->move_speed - math_cos_angle16(HEADING_BASE - fighter->rot.y) * shake;
        fighter->pos.z = fighter->f7258 - math_sin_angle16(HEADING_BASE - fighter->rot.y) * shake;
    }
    if (fighter->timer-- <= 0) {
        fighter->status_timer = 0;
        fighter->hit_reaction_id = HITREACT_LAUNCH;
        fighter->step2 = 0;
        fighter->attacker = fighter->opponent;
        pl_hitreact_01_02_update(fighter);
    }
}

/* Hit reaction 7: phase dispatcher; mashing shortens it. */
void pl_hitreact_07_update(Pl *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    pl_mash_reduce_counter((Fighter *)fighter, &fighter->input_buffer[2]);
    if (fighter->input_buffer[2] == 0) {
        fighter->status_timer = 0;
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_07_phase0(fighter);
        break;
    case 1:
        pl_hitreact_07_phase1(fighter);
        break;
    }
}

/* Hit reaction 8: squashes the model along a scale table */
void pl_hitreact_08_step_scale(Pl *fighter)
{
    signed char i;
    float frames;

    for (i = 0; k_hitreact08_scale_keys[i].frame <= fighter->timer; i++) {
    }
    frames = (float)(k_hitreact08_scale_keys[i].frame - fighter->timer);
    fighter->mats[fighter->power_form][0].scale.x +=
        (k_hitreact08_scale_keys[i].scale.x - fighter->mats[fighter->power_form][0].scale.x) /
        frames;
    fighter->mats[fighter->power_form][0].scale.y +=
        (k_hitreact08_scale_keys[i].scale.y - fighter->mats[fighter->power_form][0].scale.y) /
        frames;
    fighter->mats[fighter->power_form][0].scale.z +=
        (k_hitreact08_scale_keys[i].scale.z - fighter->mats[fighter->power_form][0].scale.z) /
        frames;
}

/* Hit reaction 8, phase 0: starts motion 160 with the first scale */
void pl_hitreact_08_phase0(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_SQUASHED);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_STAND;
    fighter->timer = 0;
    fighter->mats[fighter->power_form][0].scale.x = k_hitreact08_scale_keys[0].scale.x;
    fighter->mats[fighter->power_form][0].scale.y = k_hitreact08_scale_keys[0].scale.y;
    fighter->mats[fighter->power_form][0].scale.z = k_hitreact08_scale_keys[0].scale.z;
    fighter->step2++;
}

/* Hit reaction 8, phase 1: staggers in a circle */
void pl_hitreact_08_phase1(Pl *fighter)
{
    fighter->timer++;
    if (fighter->timer >= 17 && fighter->timer <= 60) {
        fighter->rot.y = (fighter->rot.y + 1489) & ANGLE_MASK;
        fighter->pos.x += math_cos_angle16(HEADING_BASE - fighter->rot.y) * 3.57f;
        fighter->pos.z += math_sin_angle16(HEADING_BASE - fighter->rot.y) * 3.57f;
    }
    pl_hitreact_08_step_scale(fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_change_state(fighter, PL_STATE_RECOVER, 0);
    }
}

/* Hit reaction 8: phase dispatcher. */
void pl_hitreact_08_update(Pl *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_08_phase0(fighter);
        break;
    case 1:
        pl_hitreact_08_phase1(fighter);
        break;
    }
}

/* Hit reaction 9, phase 0: starts motion 161 */
void pl_hitreact_09_phase0(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_DAZED);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_STAND;
    fighter->timer = 180;
    fighter->step2++;
}

/* Hit reaction 9, phase 1: waits 180 frames */
void pl_hitreact_09_phase1(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer == 0) {
        pl_change_state(fighter, PL_STATE_RECOVER, 0);
    }
}

/* Hit reaction 9: phase dispatcher. */
void pl_hitreact_09_update(Pl *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_hitreact_09_phase0(fighter);
        break;
    case 1:
        pl_hitreact_09_phase1(fighter);
        break;
    }
}

/* Unused hit reaction 10, phase 0: starts the button mash hold with effect 048aa0 */
void pl_hitreact_10_phase0(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_MASH_HOLD);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_STAND;
    fighter->timer = 180;
    fighter->input_buffer[0] = 30;
    fighter->step2++;
    fx_spawn_joint_marker((GameObject *)fighter);
}

/* Unused hit reaction 10, phase 1: waits until mashed free or time-out */
void pl_hitreact_10_phase1(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_mash_reduce_counter((Fighter *)fighter, &fighter->input_buffer[0]);
    if (--fighter->timer == 0 || fighter->input_buffer[0] <= 0) {
        fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
        pl_change_state(fighter, PL_STATE_RECOVER, 3);
    }
}

/* Hit reaction 10 is replaced by the stun state. */
void pl_hitreact_10_update(Pl *fighter)
{
    pl_change_state(fighter, PL_STATE_STUN, 96);
}

/* Hit reaction 11, phase 0: sinks 100 units into the ground */
void pl_hitreact_11_phase0(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_BURIED);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->hit_b = 64;
    fighter->ground_mode = GROUND_STAND;
    fighter->timer = 180;
    fighter->input_buffer[0] = 30;
    fighter->pos.y -= 100.0f;
    fighter->step2++;
}

/* Hit reaction 11, phase 1: waits until mashed free or time-out */
void pl_hitreact_11_phase1(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    fighter->hit_b = 64;
    pl_mash_reduce_counter((Fighter *)fighter, &fighter->input_buffer[0]);
    if (fighter->input_buffer[0] <= 0) {
        fighter->pos.y += 100.0f;
        fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
        pl_change_state(fighter, PL_STATE_GET_UP, 2);
        fighter->pos.y += 50.0f;
        return;
    }
    if (--fighter->timer == 0) {
        pl_change_state(fighter, PL_STATE_GET_UP, 2);
        fighter->pos.y += 50.0f;
    }
}

/* Hit reaction 11: phase dispatcher. */
void pl_hitreact_11_update(Pl *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_hitreact_11_phase0(fighter);
        break;
    case 1:
        pl_hitreact_11_phase1(fighter);
        break;
    }
}

/* Hit reaction 13, phase 0: short hop */
void pl_hitreact_13_phase0(Pl *fighter)
{
    pl_hitreact_calc_launch_velocity((Pl_4 *)fighter);
    fighter->vel.y = 16.0f;
    fighter->acc.y = -2.0f;
    if (fighter->hit_side) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_HIT_LYING_FRONT);
    } else {
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_HIT_LYING_BACK);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_AIR;
    fighter->step2++;
}

/* Hit reaction 13, phase 1: flight and landing */
void pl_hitreact_13_phase1(Pl *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(10, 10);
        fighter->ground_mode = GROUND_LYING;
        fighter->step2++;
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Hit reaction 13, phase 2: gets up or stays down */
void pl_hitreact_13_phase2(Pl *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        if (fighter->hp >= 0) {
            pl_change_state(fighter, PL_STATE_GET_UP, 0);
        } else {
            pl_change_state(fighter, PL_STATE_DOWN, fighter->hit_side);
        }
    }
}

/* Hit reaction 13: phase dispatcher; the fighter cannot be hit meanwhile. */
void pl_hitreact_13_update(Pl *fighter)
{
    fighter->f106 = 1;
    switch (fighter->step2) {
    case 0:
        pl_hitreact_13_phase0(fighter);
        break;
    case 1:
        pl_hitreact_13_phase1(fighter);
        break;
    case 2:
        pl_hitreact_13_phase2(fighter);
        break;
    }
}

/* Hit reaction 14, phase 0: starts the stagger motion */
void pl_hitreact_14_phase0(Pl *fighter)
{
    if (fighter->recv_rec->motion_choice) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_STAGGER_B);
    } else {
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_STAGGER_A);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fx_spawn_hitreact_flash(fighter->slot);
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    fighter->step2++;
}

/* Hit reaction 14, phase 1: waits for the end of the motion */
void pl_hitreact_14_phase1(Pl *fighter)
{
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_change_state(fighter, PL_STATE_RECOVER, 0);
    }
}

/* Hit reaction 14: phase dispatcher. */
void pl_hitreact_14_update(Pl *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_14_phase0(fighter);
        break;
    case 1:
        pl_hitreact_14_phase1(fighter);
        break;
    }
}

/* Hit reaction 15, phase 0: starts motion 167 toward the opponent */
void pl_hitreact_15_phase0(Pl *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_PUSHED);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    fighter->count_a = 50;
    fighter->count_b = 0;
    fighter->step2++;
}

/* Hit reaction 15, phase 1: moves, falls over when nothing is touched */
void pl_hitreact_15_phase1(Pl *fighter)
{
    if (hit_find_contact_direction((Fighter *)((Pl_11 *)fighter))) {
        fighter->count_b++;
    }
    if (!--fighter->count_a && !fighter->count_b) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_PUSHED_FALL);
        fighter->step2++;
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_change_state(fighter, PL_STATE_STUN, 0);
    }
}

/* Hit reaction 15, phase 2: waits, then lies down */
void pl_hitreact_15_phase2(Pl *fighter)
{
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_change_state(fighter, PL_STATE_DOWN, 0);
    }
}

/* Hit reaction 15: phase dispatcher. */
void pl_hitreact_15_update(Pl *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_15_phase0(fighter);
        break;
    case 1:
        pl_hitreact_15_phase1(fighter);
        break;
    case 2:
        pl_hitreact_15_phase2(fighter);
        break;
    }
}

/* Hit reaction 16, phase 0: launched high */
void pl_hitreact_16_phase0(Pl *fighter)
{
    int angle;

    fighter->ground_mode = GROUND_AIR;
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    angle = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_LAUNCH_HIGH);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->vel.y = 60.8f;
    fighter->acc.y = -2.6f;
    fighter->vel.x = math_cos_angle16(HEADING_BASE - angle) * 150.0f / 46.0f;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - angle) * 150.0f / 46.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->step2++;
}

/* Hit reaction 16, phase 1: falls and continues as reaction 18 */
void pl_hitreact_16_phase1(Pl *fighter)
{
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        cam_set_shake_ramp(10, 10);
        fighter->hit_reaction_id = HITREACT_STUCK;
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        fighter->step2 = 0;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    pl_step_motion((Fighter *)fighter);
}

/* Hit reaction 16, phase 2: waits, then lies down */
void pl_hitreact_16_phase2(Pl *fighter)
{
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_change_state(fighter, PL_STATE_DOWN, 1);
    }
}

/* Hit reaction 16: phase dispatcher. */
void pl_hitreact_16_update(Pl *fighter)
{
    if (fighter->step2 > 0 && fighter->hitstop) {
        return;
    }
    switch (fighter->step2) {
    case 0:
        pl_hitreact_16_phase0(fighter);
        break;
    case 1:
        pl_hitreact_16_phase1(fighter);
        break;
    case 2:
        pl_hitreact_16_phase2(fighter);
        break;
    }
}
