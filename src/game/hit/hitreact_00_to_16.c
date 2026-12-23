/* @unit 0c08d644-0c091028 -extra=a=400 -macsave=1 */
#include "game/game.h"

typedef struct {
    char pad0[4];
    unsigned char kind;
} Owner;
struct Work {
    char pad0[0x720e];
    char combo;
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
    unsigned char f5;
    unsigned char f6;
    unsigned char f7;
    unsigned char f8;
    char p9[3];
    signed char fc;
    signed char fd;
    signed char fe;
    signed char ff;
    unsigned char f10;
    unsigned char f11;
    unsigned char f12;
    signed char f13;
} Rec;
typedef struct Pl Pl;
struct Pl {
    signed char active;
    signed char visible;
    char p2;
    signed char id;
    signed char kind;
    char p5[0x6 - 0x5];
    short f6;
    char p8[0x9 - 0x8];
    signed char f9;
    signed char fa;
    signed char fb;
    signed char fc;
    signed char fd;
    char pe[0x1C - 0xE];
    Pl *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short fec;
    short fee;
    short ff0;
    short ff2;
    Rec *atk;
    Rec *hit;
    Pl *ffc;
    signed char f100;
    signed char f101;
    signed char f102;
    signed char f103;
    char p104[2];
    signed char f106;
    char p107;
    signed char f108;
    char p109[0x10A - 0x109];
    signed char f10a;
    signed char f10b;
    char p10c[0x274 - 0x10C];
    float f274;
    char p278[0x27C - 0x278];
    signed char f27c;
    char p27d[0x2D4 - 0x27D];
    float ground;
    char p2d8[0x2DC - 0x2D8];
    unsigned int held;
    char p2e0[0x300 - 0x2E0];
    Joint mats[8][20];
    char p7100[0x710A - 0x7100];
    signed char f710a;
    signed char f710b;
    signed char f710c;
    char p710d[0x71A6 - 0x710D];
    unsigned char f71a6;
    unsigned char f71a7;
    signed char f71a8;
    signed char f71a9;
    signed char f71aa;
    char p71ab[0x71BA - 0x71AB];
    signed char state;
    signed char prev_state;
    signed char f71bc;
    signed char f71bd;
    char p71be[0x71CC - 0x71BE];
    GameObject *f71cc;
    char p71d0[0x71D4 - 0x71D0];
    short f71d4;
    short f71d6;
    short f71d8;
    char p71da[0x71DC - 0x71DA];
    signed char f71dc;
    signed char f71dd;
    signed char f71de;
    char p71df[0x71E4 - 0x71DF];
    float f71e4;
    float f71e8;
    char p71ec[0x71F1 - 0x71EC];
    signed char f71f1;
    char p71f2[0x71F3 - 0x71F2];
    signed char f71f3;
    short f71f4;
    char p71f6[0x7205 - 0x71F6];
    signed char f7205;
    char p7206[0x720A - 0x7206];
    signed char f720a;
    char p720b[0x720E - 0x720B];
    signed char f720e;
    signed char f720f;
    char p7210[0x7211 - 0x7210];
    signed char f7211;
    signed char f7212;
    signed char f7213;
    signed char f7214;
    unsigned char f7215;
    signed char f7216;
    char p7217[0x721A - 0x7217];
    signed char f721a;
    char p721b[0x721D - 0x721B];
    signed char f721d;
    char p721e[0x7225 - 0x721E];
    signed char f7225;
    signed char f7226;
    char p7227[0x7228 - 0x7227];
    short f7228;
    char p722a[0x7230 - 0x722A];
    signed char f7230;
    char p7231[0x7236 - 0x7231];
    signed char f7236;
    char p7237[0x723E - 0x7237];
    unsigned char f723e[3];
    char p7241[0x7248 - 0x7241];
    int f7248;
    char p724c[0x7254 - 0x724C];
    float f7254;
    float f7258;
    char p725c[0x7294 - 0x725C];
    Pl *f7294;
    char p7298[0x72A4 - 0x7298];
    short f72a4;
    char p72a6[0x72A8 - 0x72A6];
    int f72a8;
    signed char f72ac;
    char p72ad[0x72D0 - 0x72AD];
};
typedef struct {
    char p0[3];
    signed char id;
    signed char kind;
    char p5[0xF8 - 5];
    Rec *hit;
    char pfc[0x30D - 0xFC];
    signed char f30d;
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
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    char p05[4];
    signed char f9, fa, fb, fc;
    char p0d[0x1C - 0x0D];
    Pl_3 *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short fec, fee, ff0, ff2;
    char pf4[4];
    HitRecord *hit;
    char pfc[0x106 - 0xFC];
    signed char f106, f107, f108;
    char p109;
    signed char f10a, f10b;
    char p10c[0x11C - 0x10C];
    Pl_3 *hits[10];
    signed char nhits;
    char p145[0x294 - 0x145];
    Pl_3 *targets[5];
    signed char ntargets;
    char p2a9[0x2D4 - 0x2A9];
    float ground;
    char p2d8[0x2DC - 0x2D8];
    int held;
    int f2e0, pressed, f2e8;
    char p2ec[0x300 - 0x2EC];
    Joint mats[8][20];
    char p6e00[0x710B - 0x7100];
    signed char f710b, f710c;
    char p710d[0x7118 - 0x710D];
    float f7118;
    char p711c[0x719E - 0x711C];
    unsigned short f719e;
    char p71a0[4];
    signed char f71a4;
    unsigned char f71a5;
    char p71a6[2];
    signed char f71a8, f71a9, f71aa;
    char p71ab[0x71BA - 0x71AB];
    signed char state;
    char p71bb;
    signed char f71bc;
    char p71bd[0x71C8 - 0x71BD];
    int f71c8;
    Pl_3 *f71cc;
    char p71d0[0x71DD - 0x71D0];
    signed char f71dd;
    char p71de[0x71F1 - 0x71DE];
    signed char f71f1;
    char p71f2[0x7209 - 0x71F2];
    signed char special, f720a, f720b;
    char p720c[0x720E - 0x720C];
    signed char f720e;
    char p720f[0x7213 - 0x720F];
    signed char f7213;
    char p7214[0x721A - 0x7214];
    signed char f721a;
    char p721b[0x721F - 0x721B];
    signed char f721f;
    char p7220[0x7223 - 0x7220];
    signed char f7223;
    char p7224;
    signed char f7225;
    signed char f7226;
    char p7227;
    short f7228;
    char p722a[0x7236 - 0x722A];
    signed char f7236, f7237, f7238;
    char p7239[0x7240 - 0x7239];
    signed char f7240;
    char p7241;
    signed char f7242;
    char p7243[0x7248 - 0x7243];
    int f7248;
    char p724c[0x728C - 0x724C];
    float f728c;
    char p7290[0x72A4 - 0x7290];
    short f72a4;
    char p72a6[0x72A8 - 0x72A6];
    int f72a8;
    signed char f72ac, f72ad, f72ae, f72af;
    char p72b0[0x72D0 - 0x72B0];
};
typedef struct {
    int r, g, b;
    char p[8];
    signed char f20, f21;
} Fade;
typedef struct Pl_4 {
    char p0[0xA];
    signed char f0a;
    char p0b[0x30 - 0xB];
    int angle;
    char p34[4];
    Vec3 vel;
    Vec3 acc;
    char p50[0x7211 - 0x50];
    signed char f7211;
    signed char f7212;
    signed char f7213;
    char p7214[0x7294 - 0x7214];
    int f7294;
    char p7298[0x72A8 - 0x7298];
    int f72a8;
} Pl_4;
typedef struct {
    unsigned char kind; /* 0x00 */
    char p01[3];
    signed char f04; /* 0x04 */
    char p05[6];
    unsigned char f0b; /* 0x0B */
    char p0c[5];
    unsigned char f11; /* 0x11 */
} HitData;
typedef struct {
    char p0000[0xF8];
    HitData *hit; /* 0x00F8 */
    char p00fc[0x71BB - 0xFC];
    signed char prev_state; /* 0x71BB */
    signed char f71bc; /* 0x71BC */
    char p71bd[0x71D4 - 0x71BD];
    short f71d4; /* 0x71D4 */
    char p71d6[0x71DD - 0x71D6];
    signed char f71dd; /* 0x71DD */
    signed char f71de; /* 0x71DE */
    signed char f71df; /* 0x71DF */
    char p71e0[0x7211 - 0x71E0];
    signed char f7211; /* 0x7211 */
    signed char f7212;
    signed char f7213; /* 0x7213 */
    signed char f7214; /* 0x7214 */
} Pl_5;
typedef struct {
    char p0[9];
    signed char f9, fa;
    char pb[0x30 - 0xB];
    int yaw;
    char p34[0x71BC - 0x34];
    signed char f71bc;
    char p71bd[0x71DD - 0x71BD];
    signed char f71dd;
    char p71de[0x7205 - 0x71DE];
    signed char f7205;
    char p7206[0x7212 - 0x7206];
    signed char f7212;
    char p7213[0x7294 - 0x7213];
    int f7294;
    char p7298[0x72A8 - 0x7298];
    int f72a8;
} Pl_6;
typedef struct {
    char p0[16];
    unsigned char flags;
} HitRec;
typedef struct Player_7 {
    char p0[3];
    signed char id;
    char p4[0x1C - 4];
    struct Player_7 *partner;
    Vec3 pos;
    int rx, ry, rz;
    char p38[0xF8 - 0x38];
    HitRec *rec;
    char pfc[0x71D4 - 0xFC];
    short f71d4;
    char p71d6[0x71F1 - 0x71D6];
    signed char f71f1;
    char p71f2;
    signed char f71f3;
    short f71f4;
    char p71f6[0x7230 - 0x71F6];
    signed char f7230;
    signed char f7231;
    char p7232[0x7294 - 0x7232];
    struct Player_7 *f7294;
    char p7298[0x72A8 - 0x7298];
    int f72a8;
} Player_7;
typedef struct {
    char p0[4];
    signed char f4;
    signed char f5;
    char p6[2];
} MotionKey;
typedef struct {
    char p00000[0xA1234];
    MotionKey *list[(0xB5EC8 - 0xA1234) / 4];
} MotionData;
typedef struct {
    char p0[3];
    unsigned char f3;
    char p4[2];
    unsigned char f6;
} HitRec_9;
typedef struct {
    char p0000[3];
    signed char id; /* 0x0003 */
    char p0004[0x0B - 4];
    signed char phase; /* 0x000B */
    char p000c[0x30 - 0x0C];
    int yaw; /* 0x0030 */
    char p0034[4];
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short fee; /* 0x00EE */
    short ff0; /* 0x00F0 */
    short ff2; /* 0x00F2 */
    char pf4[4];
    HitRec_9 *rec; /* 0x00F8 */
    char p00fc[0x7198 - 0xFC];
    unsigned short f7198; /* 0x7198 */
    char p719a[2];
    signed char f719c; /* 0x719C */
    char p719d[0x71A4 - 0x719D];
    signed char f71a4; /* 0x71A4 */
    char p71a5[3];
    unsigned char f71a8; /* 0x71A8 */
    unsigned char f71a9; /* 0x71A9 */
    char p71aa[0x71BB - 0x71AA];
    signed char f71bb; /* 0x71BB */
    signed char f71bc; /* 0x71BC */
    char p71bd[0x71DC - 0x71BD];
    signed char f71dc; /* 0x71DC */
    char p71dd[0x7205 - 0x71DD];
    signed char f7205; /* 0x7205 */
    char p7206[0x7212 - 0x7206];
    signed char f7212; /* 0x7212 */
    signed char f7213; /* 0x7213 */
    char p7214[0x7248 - 0x7214];
    int f7248; /* 0x7248 */
    char p724c[0x7294 - 0x724C];
    int f7294; /* 0x7294 */
    char p7298[0x72A8 - 0x7298];
    int f72a8; /* 0x72A8 */
} Pl_9;
typedef struct Pl_11 Pl_11;
struct Pl_11 {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    char p05[4];
    signed char f9, fa, fb, fc;
    char p0d[0x1C - 0x0D];
    Pl_11 *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short fec, fee, ff0, ff2;
    char pf4[4];
    HitRecord *hit;
    char pfc[0x106 - 0xFC];
    signed char f106, f107, f108;
    char p109;
    signed char f10a, f10b;
    char p10c[0x11C - 0x10C];
    Pl_11 *hits[10];
    signed char nhits;
    char p145[0x27C - 0x145];
    signed char f27c;
    char p27d[0x294 - 0x27D];
    Pl_11 *targets[5];
    signed char ntargets;
    char p2a9[0x2D4 - 0x2A9];
    float ground;
    char p2d8[0x2DC - 0x2D8];
    int held;
    int f2e0, pressed, f2e8;
    char p2ec[0x300 - 0x2EC];
    Joint mats[8][20];
    char p6e00[0x710B - 0x7100];
    signed char f710b, f710c;
    char p710d[0x7118 - 0x710D];
    float f7118;
    char p711c[0x719E - 0x711C];
    unsigned short f719e;
    char p71a0[4];
    signed char f71a4;
    unsigned char f71a5;
    char p71a6[2];
    signed char f71a8, f71a9, f71aa;
    char p71ab[0x71BA - 0x71AB];
    signed char state;
    char p71bb;
    signed char f71bc;
    char p71bd[0x71C8 - 0x71BD];
    int f71c8;
    Pl_11 *f71cc;
    char p71d0[4];
    short f71d4;
    char p71d6[0x71DD - 0x71D6];
    signed char f71dd;
    char p71de[0x71F1 - 0x71DE];
    signed char f71f1;
    char p71f2;
    signed char f71f3;
    char p71f4[0x7205 - 0x71F4];
    signed char f7205;
    char p7206[0x7209 - 0x7206];
    signed char special, f720a, f720b;
    char p720c[0x720E - 0x720C];
    signed char f720e;
    char p720f[0x7213 - 0x720F];
    signed char f7213;
    char p7214[0x721A - 0x7214];
    signed char f721a;
    char p721b[0x721F - 0x721B];
    signed char f721f;
    char p7220[0x7223 - 0x7220];
    signed char f7223;
    char p7224;
    signed char f7225;
    signed char f7226;
    char p7227;
    short f7228;
    char p722a[0x7230 - 0x722A];
    signed char f7230;
    char p7231[0x7236 - 0x7231];
    signed char f7236, f7237, f7238;
    char p7239[0x7240 - 0x7239];
    signed char f7240;
    char p7241;
    signed char f7242;
    char p7243[0x7248 - 0x7243];
    int f7248;
    char p724c[0x728C - 0x724C];
    float f728c;
    char p7290[4];
    int f7294;
    char p7298[0x72A4 - 0x7298];
    short f72a4;
    char p72a6[0x72A8 - 0x72A6];
    int f72a8;
    signed char f72ac, f72ad, f72ae, f72af;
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
void hit_apply_to_player(Pl *a, Pl *p);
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

void hit_spawn_record_effect(p, id) void *p;
char id;
{
    if ((unsigned char)id != 99) {
        fx_spawn_hit_effect_set(p, id);
    }
}

void hit_block_effect_noop(void *p, char id)
{
    if (id == 99) {
    }
}

int pl_calc_move_heading(Player *p)
{
    int a;
    if (p->vx == 0.0f) {
        p->vx = 1e-6f;
    }
    a = math_atan_angle16(-p->vz / p->vx) & 0xffff;
    if (p->vx < 0.0f) {
        a += 0x8000;
    }
    a += 0x4000;
    return (unsigned short)a;
}

void pl_inc_owner_combo(Player *p)
{
    if (p->owner->kind != 7) {
        if (++p->work->combo > 99) {
            p->work->combo = 99;
        }
    }
}

void hit_apply_to_player(Pl *a, Pl *p)
{
    int i;
    short old;

    i = 0;
    if (!(p->hit = a->atk)) {
        p->hit = g_attack_record_tab[0];
    }
    p->f71dc = a->f103;
    p->f71bd = a->f100;
    p->visible = 1;
    a->f108 = 1;
    p->f10a = 1;
    p->f7294 = p->ffc;
    if (p->hit->f5 == 2) {
        g_players[a->id & 1].f108 = 1;
    }
    if (p->f71cc) {
        if (p->f71cc->kind == 6) {
            if (p->f71cc->item_kind == 11) {
                a->f10b = p->hit->stop;
                a->f108 = 0;
                if (p->hit->f5 == 2) {
                    g_players[a->id & 1].f108 = 0;
                }
                if (p->f7212 < 32) {
                    p->f72a8 = a->rot.y;
                } else {
                    p->f72a8 = pl_calc_move_heading((Player *)a);
                    p->f7212 -= 32;
                }
                hit_spawn_record_effect(p, p->hit->ff);
                pl_change_state(p, 9, 0);
                return;
            }
        }
    }
    p->f10b = a->f10b = p->hit->stop;
    if (p->hit->f5 == 2) {
        g_players[a->id & 1].f10b = p->hit->stop;
    }
    p->f7211 = p->hit->fd;
    p->f7212 = p->hit->fe;
    p->f7213 = p->hit->fc;
    if (p->f7212 == 64) {
        Vec3 v;

        p->f7212 = 0;
        v.x = v.y = v.z = 0.0f;
        p->f72a8 = math_angle_between_points_xz(&p->pos, &v);
    } else if (p->f7212 == 65) {
        p->f7212 = 0;
        p->f72a8 = math_angle_between_points_xz(&a->pos, &p->pos);
    } else if (p->f7212 == 66) {
        p->f7212 = 0;
        p->f72a8 = math_angle_between_points_xz(&g_players[1 - p->id].pos, &p->pos);
    } else if (p->f7212 < 32) {
        p->f72a8 = a->rot.y;
    } else {
        p->f72a8 = pl_calc_move_heading((Player *)a);
        p->f7212 -= 32;
    }
    if (p->kind != 10) {
        pl_inc_owner_combo((Player *)p);
    }
    hit_spawn_record_effect(p, p->hit->ff);
    if (p->hit->f12 != 99) {
        snd_play_hit_se(p->id, p->hit->f12);
    }
    if (p->kind == 10) {
        if (!game_is_battle_active()) {
            return;
        }
        old = p->f71d6;
        hit_apply_damage(p);
        if (p->f71d4 >= 0) {
            p->f7226 = 64;
            p->f7228 = 4;
            for (; k_hit_low_health_marks[i]; i++) {
                if (p->f71d6 <= k_hit_low_health_marks[i] && old > k_hit_low_health_marks[i]) {
                    p->f9 = 1;
                    p->fa = 0;
                    p->fb = p->fc = p->fd = 0;
                    p->prev_state = p->state;
                    p->state = 27;
                    snd_play_char_voice((Fighter *)p, i + 7);
                    pl_vib_start_preset(p, 5);
                    return;
                }
            }
        } else {
            p->f9 = 1;
            p->fa = 0;
            p->fb = p->fc = p->fd = 0;
            p->prev_state = p->state;
            p->state = 27;
            pl_vib_start_preset(p, 5);
        }
        return;
    }
    hit_apply_damage(p);
    if ((p->hit->f10 & 32) != 32 && (p->f71f3 || p->f7230 >= 3) && p->f71dd != 23 &&
        p->f71d4 >= 0) {
        pl_start_extra_pushback((Fighter *)p);
        return;
    }
    p->f7236 = 0;
    p->f71de = p->f71dd;
    p->f71dd = p->hit->type;
    p->f9 = 1;
    p->fa = 0;
    p->fb = p->fc = p->fd = 0;
    p->prev_state = p->state;
    p->state = 27;
    p->f100 = 0;
}

void pl_force_hit_by_record(Pl *p, signed char k)
{
    p->hit = g_attack_record_tab[g_players[1 - p->id].kind] + (unsigned char)k;
    p->f71bd = k;
    p->visible = 1;
    p->f10a = 1;
    p->f7294 = p->owner;
    p->f10b = p->hit->stop;
    p->f71de = p->f71dd;
    p->f71dd = p->hit->type;
    p->f7211 = p->hit->fd;
    p->f7212 = p->hit->fe;
    p->f7213 = p->hit->fc;
    p->f72a8 = p->rot.y;
    p->f7236 = 0;
    if (p->hit->power) {
        pl_inc_owner_combo((Player *)p);
    }
    if (p->hit->f12 != 99) {
        snd_play_hit_se(p->id, p->hit->f12);
    }
    hit_apply_damage(p);
    p->f9 = 1;
    p->fa = 0;
    p->fb = p->fc = p->fd = 0;
    p->prev_state = p->state;
    p->state = 27;
    p->f100 = 0;
}

void hit_apply_hitstop_only(Pl *a, Pl *p)
{
    if (!(p->hit = a->atk)) {
        p->hit = g_attack_record_tab[0];
    }
    a->f108 = p->f10a = 1;
    a->f10b = p->f10b = p->hit->stop;
}

void hit_apply_to_object(Pl *a, Breakable *p)
{
    if (!(p->hit = a->atk)) {
        p->hit = g_attack_record_tab[0];
    }
    if (obj_can_interact(p, 10, *(signed char *)((int)a + 3) & 1)) {
        p->f315--;
        if (p->f315 <= 0) {
            p->f315 = 0;
            if (p->kind == 7) {
                obj_set_mode_owner(p, 1, *(signed char *)((int)a + 3) & 1);
                fx_spawn_hit_effect_set(p, 1);
                return;
            }
            if (p->hit->kind == 3 || p->hit->kind == 4 || p->hit->kind == 5 || p->hit->kind == 1 ||
                (p->hit->f10 & 16) == 16 || p->kind == 12) {
                obj_set_mode_owner(p, 2, *(signed char *)((int)a + 3) & 1);
            } else if (p->hit->kind == 6 && p->kind == 1 &&
                       (p->f30d == 6 || p->f30d == 7 || p->f30d == 8 || p->f30d == 9 ||
                        p->f30d == 10 || p->f30d == 11 || p->f30d == 12)) {
                obj_set_mode_owner(p, 2, *(signed char *)((int)a + 3) & 1);
            }
            if (a->f100 == 47 && p->hit->f5 && p->hit->kind == 7) {
                obj_set_mode_owner(p, 2, *(signed char *)((int)a + 3) & 1);
            }
        } else {
            obj_set_mode_owner(p, 1, *(signed char *)((int)a + 3) & 1);
        }
    }
}

void pl_enter_hit_state_record8(Pl *p)
{
    p->f9 = 1;
    p->fa = 4;
    p->fb = p->fc = p->fd = 0;
    p->visible = 1;
    p->f108 = 1;
    p->f71bd = 8;
    p->hit = g_attack_record_tab[11] + p->f71bd;
    p->f10b = p->hit->stop;
    p->prev_state = p->state;
    p->state = 9;
    p->f71de = p->f71dd;
    p->f71dd = p->hit->type;
    p->f7211 = p->hit->fd;
    p->f7212 = p->hit->fe;
    p->f7213 = p->hit->fc;
    p->f72a8 = (unsigned short)(p->rot.y + 0x8000);
    if (p->f7212 > 32) {
        p->f7212 -= 32;
    }
    p->f7294 = 0;
}

int pl_force_grounded_opponent_hit(Pl *o, signed char k)
{
    Vec3 v;

    if (o->owner->f274 > 0.0f) {
        pl_force_hit_by_record(o->owner, k);
        thunk_math_mat_get_translate(&PLAYER(o->owner->id)->mats[PLAYER(o->owner->id)->f71f1][18],
                                     &v);
        fx_spawn_hit_effect(&v, &o->owner->rot, o->owner->id, 4);
        o->owner->f7214 = 0;
        return 1;
    }
    return 0;
}

void obj_force_owner_state27(Pl *o, signed char k)
{
    Pl *p = o->owner;

    p->f9 = 1;
    p->fa = 2;
    p->fb = p->fc = p->fd = 0;
    p->visible = 1;
    p->prev_state = o->owner->state;
    p->state = 27;
    o->f100 = k;
    p->f71bd = k;
    p->hit = g_attack_record_tab[o->kind] + (unsigned char)k;
    p->f71de = p->f71dd;
    p->f71dd = p->hit->type;
    p->f7211 = p->hit->fd;
    p->f7212 = p->hit->fe;
    p->f7213 = p->hit->fc;
    p->f7225 = 0;
    if (p->f7212 < 32) {
        p->f72a8 = o->rot.y;
    } else {
        p->f72a8 = pl_calc_move_heading((Player *)o);
        p->f7212 -= 32;
    }
}

void hit_apply_damage(void *vp)
{
    register Pl *p;
    SaveOpts *opt;
    float one;
    float dmg;
    float k;
    int n;

    opt = &g_save_options;
    one = 1.0f;
    p = vp;
    if (!game_is_battle_active()) {
        return;
    }
    dmg = hit_calc_damage((Fighter *)p, p->hit->power);
    switch (p->hit->f8) {
    case 1:
        dmg *= k_hit_damage_scale_by_kind[0][p->owner->kind];
        break;
    case 2:
        dmg *= k_hit_damage_scale_by_kind[1][p->owner->kind];
        break;
    case 3:
        dmg *= k_hit_damage_scale_by_strength[p->owner->kind][p->owner->f721d];
        if (0U) {
        }
        break;
    }
    if (p->hit->kind != 2) {
        k = one;
        if (p->f7294 && p->f7294->id != 2 && p->hit->kind != 7) {
            if (p->hit->kind == 3 || p->hit->kind == 4 || p->owner->f71f3) {
                k = 1.19999993f;
            }
            if (p->owner->f7230 == 2) {
                k = 1.0999999f;
            } else if (p->owner->f7230 == 1) {
                k = 1.04999995f;
            }
        }
        dmg *= k;
    }
    if (dmg < one) {
        dmg = one;
    }
    if (p->f71f3) {
        dmg *= 0.5f;
        switch (opt->f1b) {
        case 0:
            dmg = 0.0f;
            break;
        case 1:
            dmg *= one;
            break;
        case 2:
            dmg *= 2.0f;
            break;
        case 3:
            dmg *= 4.0f;
            break;
        }
    }
    if (p->hit->kind != 7 && p->owner->f71f3) {
        switch (opt->f1c) {
        case 0:
            dmg *= 0.5f;
            break;
        case 1:
            dmg *= one;
            break;
        case 2:
            dmg *= 1.5f;
            break;
        case 3:
            dmg *= 2.0f;
            break;
        }
    }
    if (dmg != 0.0f && dmg < 1.0f) {
        dmg = one;
    }
    if (p->f71d4 != p->f71d6 && p->owner->f720e == 1) {
        p->f71d6 = p->f71d8 = p->f71d4;
    }
    if ((n = dmg, k = dmg / 240.0f, p->hit->kind != 0) || g_save_options.f17) {
        if (p->f71d4 >= 0) {
            p->f71d4 -= n;
            if (p->f71d4 < 0) {
                p->f71d4 = -1;
            }
            p->f71d6 = p->f71d8 = p->f71d4;
            if (p->f71d4 < 0) {
                if (p->hit->f10 & 2) {
                    p->f71d4 = p->f71d8 = p->f71d6 = 0;
                } else {
                    p->f71d4 = p->f71d8 = p->f71d6 = -1;
                }
            }
        }
        if (p->f71f3) {
            if ((p->f71f4 -= (int)(k * 5519.99951f)) <= 0) {
                p->f71f4 = 0;
            }
        }
    } else {
        if (p->f71d4 >= 0) {
            p->f71d4 -= n;
            if (p->f71d4 < 0) {
                if (p->hit->f10 & 2) {
                    p->f71d4 = p->f71d8 = p->f71d6 = 0;
                } else {
                    p->f71d4 = p->f71d8 = p->f71d6 = -1;
                }
            }
        }
        p->f71d6 -= (int)(dmg * 0.19999999f);
        if (p->f71d4 > p->f71d6) {
            p->f71d6 = p->f71d4;
        }
        if (p->f71f3) {
            if ((p->f71f4 -= (int)(k * 1800.0f)) <= 0) {
                p->f71f4 = 0;
            }
        }
    }
    p->f720f = 40;
    if (!p->f71f3 || opt->f1b) {
        p->f7214 -= p->hit->f7 & 63;
    }
    if (p->f7214 < 0) {
        p->f7214 = 0;
    }
    p->f7215 = 180;
    if (!g_game_state.f4b) {
        g_game_state.f4b = 2 - p->id;
    }
    if (p->f71d4 < 0) {
        pl_vib_start_preset(p, 9);
    }
}

void pl_reduce_life_clamped(Pl *p, float v)
{
    float d;
    float one = 1.0f;

    if ((short)d == 0) {
        v = one;
    }
    p->f71d4 -= (short)v ? (short)v : 1;
    if (p->f71d4 < 0) {
        p->f71d4 = 0;
    }
}

void pl_clear_status_timer(Pl *p)
{
    if (p->f7226 != 32) {
        p->f7228 = 0;
    }
}

void hit_set_screen_flash(Pl_3 *p, unsigned char k)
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

void pl_set_status_effect(Pl_3 *p, unsigned char k)
{
    k &= 0xE0;
    switch (k) {
    case 32:
        if (p->f7226 != k)
            fx_spawn_joint_rand_flash((GameObject *)p);
        p->f7226 = k;
        p->f7228 = 300;
        p->f7240 = 20;
        break;
    case 64:
        if (p->f7226 != k)
            fx_spawn_joint_rubble_ring((GameObject *)p);
        p->f7226 = k;
        p->f7228 = 180;
        snd_play_side_se(p->id, 40);
        break;
    case 96:
        if (p->f7226 != k)
            fx_spawn_joint_rand_flash((GameObject *)p);
        p->f7226 = k;
        p->f7228 = 180;
        snd_play_side_se(p->id, 39);
        break;
    case 128:
        p->f7226 = k;
        p->f7228 = 180;
        p->f7240 = 60;
        p->fee = 0;
        break;
    }
}

void hit_apply_record_extras(Pl_3 *p)
{
    unsigned char k;

    if (p->hit->kind == 1) {
        if (p->owner->f720e == 1)
            snd_play_se_indexed(p->id ? 21 : 43);
    } else if (p->hit->kind == 6) {
        snd_play_se_indexed(p->id ? 19 : 41);
    } else if (p->hit->kind == 7) {
        if (game_is_battle_active())
            snd_play_se_indexed(p->id ? 18 : 40);
    }
    if (p->hit->f11 & 24)
        hit_set_screen_flash(p, p->hit->f11 & 24);
    if (k = p->hit->f11 & 0xE0)
        pl_set_status_effect(p, k);
    else
        p->f7228 = 0;
}

void pl_update_hitstop_shake(Pl_3 *p, int n)
{
    if (p->f10b) {
        if (p->f10b & 1)
            p->f7118 = 4.0f;
        else
            p->f7118 = 0.0f;
    } else {
        p->f7118 = 0.0f;
    }
}

void pl_hitreact_calc_launch_velocity(Pl_4 *p)
{
    Vec3 v1;
    Vec3 v2;
    int ang;

    nlUnitMatrix();
    v1.x = 0.0f;
    v1.y = 0.0f;
    v1.z = k_hit_launch_speeds[p->f7213];
    nlRotateAX((unsigned short)(int)((32.0f - (float)p->f7211) * 737280.0f / 360.0f));
    nlCalcVector(&v1, &v2);
    nlUnitMatrix();
    if (p->f0a == 2 || p->f0a == 3) {
        ang = (p->f72a8 + (int)((32.0f - (float)p->f7212) * 737280.0f / 360.0f)) & 0xFFFF;
        nlRotateAY(ang);
    } else {
        if (p->f7294) {
            ang = (p->f72a8 + (int)((float)(32 - p->f7212) * 737280.0f / 360.0f)) & 0xFFFF;
        } else {
            ang = (p->angle + (int)((float)(32 - p->f7212) * 737280.0f / 360.0f)) & 0xFFFF;
        }
        nlRotateAY(ang);
    }
    nlCalcVector(&v2, &v1);
    p->vel.x = v1.x;
    p->vel.y = v1.y;
    p->vel.z = v1.z;
    p->acc.x = p->acc.z = 0.0f;
    p->acc.y = -2.0f;
}

void pl_hitreact_resolve_reaction_id(Pl_5 *p)
{
    if (p->hit->kind == 23) {
        return;
    }
    if (p->f71d4 < 0) {
        p->f71de = p->f71dd;
        p->f71dd = 1;
        return;
    }
    switch (p->f71bc) {
    case 0:
    case 1:
        if (p->hit->f0b == 3 && p->prev_state == 9) {
            p->f71dd = 17;
        }
        break;
    case 2:
        switch (p->f71dd) {
        case 0:
        case 4:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 17:
        case 18:
            if (p->hit->f04 == 0) {
                p->f71dd = 1;
            } else {
                p->f71dd = 2;
            }
            break;
        case 24:
            p->f71dd = 3;
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
        case 16:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
            break;
        }
        break;
    case 3:
        p->f71dd = 13;
        break;
    }
    if (p->prev_state == 7) {
        p->f71de = p->f71dd;
        p->f71dd = 3;
    }
    if (p->prev_state == 34) {
        p->f71de = p->f71dd;
        p->f71dd = 19;
    }
    if (p->prev_state == 36) {
        p->f71de = p->f71dd;
        p->f71dd = 20;
    }
    if (p->prev_state == 27 && p->f71de == 11) {
        p->f71de = p->f71dd;
        p->f71dd = 1;
        return;
    }
    if (p->prev_state == 27 && p->f71de == 7) {
        p->f71de = p->f71dd;
        p->f71dd = 1;
        return;
    }
    if ((p->hit->f11 & 0xE0) == 0x80) {
        p->f71de = p->f71dd;
        p->f71dd = 7;
    } else if (p->f7214 == 0) {
        if (p->f71df != 0 || k_hitreact_is_air[p->f71dd] == 0) {
            p->f7211 = 7;
            p->f7213 = 6;
            p->f71de = p->f71dd;
            p->f71dd = 2;
        }
    }
}

int pl_is_in_air_hit_reaction(Pl_6 *p)
{
    if (p->f9 == 1 && p->fa == 1 && p->f71bc == 2 && k_hitreact_is_air[p->f71dd]) {
        return 1;
    }
    return 0;
}

void pl_hitreact_calc_hit_side(Pl_6 *p)
{
    int a;

    if (p->f71bc != 3) {
        p->f7205 = 0;
        if (p->f7294) {
            a = p->f72a8 - (int)(p->f7212 * 737280.0f / 360.0f);
            a = (unsigned short)(a - p->yaw);
            if (a & 0x8000) {
                a |= 0xFFFF0000;
            }
            if (a <= 0x1C71 && a >= -0x1C71) {
                p->f7205 = 1;
            }
            if (a <= 0x638E && a > 0x1C71) {
                p->f7205 = 2;
            }
            if (a < -0x1C71 && a >= -0x638E) {
                p->f7205 = 3;
            }
        }
    }
}

void pl_drop_power_stones_on_hit(Player_7 *p)
{
    char cnt;
    Vec3 pos;
    int ang;
    int n;

    n = 0;
    if (p->f71d4 < 0) {
        return;
    }
    if (p->f71f3) {
        return;
    }
    if (p->f7230 >= 3) {
        return;
    }
    if (!p->f7230) {
        return;
    }
    if (g_save_options.f21 && g_save_options.f5) {
        Player_7 *q = p->partner;

        if (q->f71f1) {
            return;
        }
        if (q->f71f4) {
            return;
        }
    }
    if (!(p->rec->flags & 4) && !(p->rec->flags & 8)) {
        return;
    }
    cnt = 1;
    if (p->rec->flags & 8) {
        cnt = 2;
    }
    pl_angle_to_opponent((Fighter *)p);
    pos = p->pos;
    pos.y += 100.0f;
    ang = (unsigned short)(p->f72a8 + 0x8000);
    if (p->f7294) {
        if (p->pos.x == p->f7294->pos.x && p->pos.z == p->f7294->pos.z) {
            ang = (unsigned short)(p->partner->ry + 0x8000);
        }
    }
    while (cnt) {
        if ((p->f7230 && g_save_options.f21 && g_save_options.f5) || (p->f7231 & 1)) {
            obj_spawn_power_stone_knocked_out(&pos, ang, 1000.0f, 0);
            snd_spawn_delayed_sound(p->id, 17, n);
            n = n + 3;
            p->f7231 &= ~1;
        } else if (p->f7231 & 2) {
            obj_spawn_power_stone_knocked_out(&pos, ang, 1000.0f, 1);
            p->f7231 &= ~2;
            snd_spawn_delayed_sound(p->id, 17, n);
            n += 3;
            if (0U) {
            }
        } else if (p->f7231 & 4) {
            obj_spawn_power_stone_knocked_out(&pos, ang, 1000.0f, 2);
            p->f7231 &= ~4;
            snd_spawn_delayed_sound(p->id, 17, n);
            if (0U) {
            }
        }
        cnt--;
        if (p->f7230 > 0) {
            p->f7230--;
        }
        ang = (unsigned short)(ang + 0x8000);
    }
    snd_play_se_indexed(p->id ? 45 : 23);
}

void obj_set_owner_hit_record(Pl *o, signed char k)
{
    o->owner->f71bd = k;
    o->owner->f7294 = o;
    o->owner->hit = g_attack_record_tab[o->kind] + (unsigned char)k;
    pl_inc_owner_combo((Player *)o->owner);
    hit_apply_damage(o->owner);
    o->owner->f71dd = o->owner->hit->type;
    pl_drop_power_stones_on_hit((Player_7 *)o->owner);
    pl_vib_start_preset(o->owner, 7);
}

void pl_hitreact_step_knockback(Pl *p, short *idx)
{
    float *tab = k_pl_extra_pushback_speeds[p->f7213];
    signed char d;

    if (tab[*idx] < 0.0f) {
        return;
    }
    p->vel.x = math_cos_angle16(-p->f7248 + 0x14000) * tab[*idx];
    p->vel.z = math_sin_angle16(-p->f7248 + 0x14000) * tab[*idx];
    ++*idx;
    d = hit_is_blocked_behind(p);
    if (!p->hit->f5 && d && (float)pl_calc_wall_bounce_angle((Fighter *)p, d) > 0.0f && p->owner->f71bc != 2) {
        p->owner->pos.x -= p->vel.x * 2.0f;
        p->owner->pos.z -= p->vel.z * 2.0f;
    } else {
        pl_apply_velocity((Fighter *)p);
    }
}

void pl_hitreact_start_vibration(Pl *p)
{
    signed char n;

    if (p->f71d4 < 0) {
        return;
    }
    if (p->hit->kind == 3 || p->hit->kind == 4) {
        pl_vib_start_preset(p, 5);
        return;
    }
    if (k_hitreact_is_air[n = p->f71dd] || n >= 27) {
        pl_vib_start_preset(p, 8);
        return;
    }
    pl_vib_start_preset(p, 7);
}

void pl_hitreact_update(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_hitreact_begin(p);
        break;
    case 1:
        pl_hitreact_step(p);
        break;
    case 2:
        pl_hitreact_finish((Fighter *)p);
        break;
    case 3:
        pl_hitreact_run_reaction((Fighter *)p);
        break;
    case 4:
        pl_hitreact_phase4_update((Fighter *)p);
        break;
    }
}

static void pl_hitreact_begin(Pl *p)
{
    p->fa++;
    p->fb = p->fc = p->fd = 0;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->f71e8 = 0.0f;
    p->f72ac = 0;
    p->f72a4 = 20;
    p->f721a = 0;
    pl_reset_pose((Fighter *)p);
    pl_timer_arm_forever((Fighter *)p);
    p->f720a = 0;
    if (!p->f71f1) {
        p->f710a = 1;
    }
    p->f710c = p->f710b = 1;
    pl_hitreact_calc_hit_side((Pl_6 *)p);
    p->f7216 = 0;
    pl_hitreact_resolve_reaction_id((Pl_5 *)p);
    pl_hitreact_start_vibration(p);
    pl_drop_power_stones_on_hit((Player_7 *)p);
    hit_apply_record_extras((Pl_3 *)p);
    if (!p->hit->f5) {
        if (!p->hit->f13) {
            cam_nop(10);
        } else {
            cam_request_mode_04(p->hit->f13, p->id);
        }
    }
    pl_hitreact_step(p);
}

void pl_hitreact_break_out(Pl *p)
{
    pl_clear_status_timer(p);
    if (p->pos.y > p->ground + 100.0f) {
        fx_spawn_falling_sprite_kind84(&p->pos);
        snd_play_high_jump_se(p->id, 0);
        pl_change_state(p, 24, 4);
    } else {
        p->pos.y = p->ground + -1.0f;
        pl_change_state(p, 16, 2);
    }
}

signed char pl_hitreact_escape_input(Pl *p)
{
    int t;
    int i;
    unsigned int bits;
    signed char n;

    n = i = 0;
    bits = p->held & 0x6F4;
    if ((bits & 0xF0) && (bits & 0x604)) {
        return 1;
    }
    bits &= 0x604;
    for (;;) {
        if (0U) {
            i++;
        }
        t = bits;
        if (t & 1) {
            n++;
            if (n >= 2) {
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

void pl_hitreact_step(Pl *p)
{
    if (p->f10b) {
        if (--p->f10b <= 0) {
            p->f6 = 0;
        }
    }
    if (p->f71dd != 23) {
        pl_update_hitstop_shake((Pl_3 *)p, 10);
    }
    pl_setup_return_zero(p);
    if (p->f71bc != 2 && !(p->f274 > 0.0f) && p->f71dd != 23) {
        p->f71e8 += p->f71e4;
        p->pos.y += p->f71e8;
    } else {
        p->f71e8 = 0.0f;
    }
    if (pl_hitreact_escape_input(p)) {
        if (!p->f72ac) {
            p->f72ac = 5;
        }
    }
    g_hit_reaction_tab[p->f71dd]((Fighter *)p);
    if (p->f72a4) {
        p->f72a4--;
    }
}

void pl_hitreact_00_phase0(Pl_9 *p)
{
    int d;
    signed char n;
    int i;
    signed char j;
    signed char sum;
    MotionKey *key;
    signed char *row;

    p->phase++;
    if (0U) {
        p->f71a8 = 1;
        p->ff2 = 0;
    }
    if (p->f71bb == 27 || p->f71bb == 24) {
        d = (unsigned short)(p->yaw - pl_angle_to_opponent((Fighter *)p));
        if (d & 0x8000) {
            d = d | 0xffff0000;
        }
        if (d >= -0x4000 && d <= 0x4000) {
            p->yaw = pl_angle_to_opponent((Fighter *)p);
        } else if (d > 0) {
            p->yaw -= 0x4000;
        } else {
            p->yaw += 0x4000;
        }
    }
    if (p->rec->f6 == 0) {
        if (p->f71dc == 1 || p->f71dc == 2) {
            n = 0;
        } else if (p->f71dc >= 3 && p->f71dc <= 5) {
            n = 1;
        } else {
            n = 2;
        }
        if (p->f7213 >= 4) {
            n += 3;
        }
        if (p->f71bc == 0) {
            p->timer = k_hitreact00_times_ground[p->f7205][n];
        } else {
            p->timer = k_hitreact00_times_heavy[p->f7205][n];
        }
    } else {
        if (p->f71bc == 0) {
            p->timer = k_hitreact00_times_ground[p->f7205][p->rec->f6 - 1];
        } else {
            p->timer = k_hitreact00_times_heavy[p->f7205][p->rec->f6 - 1];
            if (0U) {
                n = 0;
            }
        }
    }
    pl_start_motion((Fighter *)p, 2, p->timer);
    p->f71a8 = p->f71a9 = 1;
    for (i = 0; k_pl_extra_pushback_speeds[p->f7213][i] > 0.0f; i++) {
    }
    j = p->f719c;
    key = &(g_pl_motion_data[p->id].list[p->f71a4] + p->f7198)[j];
    sum = key->f5;
    while (key->f4 == 0) {
        sum += key->f5;
        j++;
        key = &(g_pl_motion_data[p->id].list[p->f71a4] + p->f7198)[j];
    }
    p->fee = i - sum;
    if (p->fee <= 0) {
        p->fee = 1;
    }
    p->ff0 = p->rec->f3;
    if (--p->ff0 <= 0) {
        p->ff0 = 1;
    }
    if (p->f7294 != 0) {
        p->f7248 = p->f72a8 - (int)(737280.0f * (float)p->f7212 / 360.0f);
    } else {
        p->f7248 = p->yaw - (int)(737280.0f * (float)p->f7212 / 360.0f);
    }
    p->f7248 &= 0xffff;
    p->vel.y = p->acc.y = 0.0f;
    p->ff2 = 0;
}

void pl_hitreact_00_phase1(Pl *p)
{
    pl_start_motion((Fighter *)p, 2, *(signed char *)&p->fec + 1);
    p->f71a8 = 0;
    p->f71a9 = *(signed char *)&p->fee;
    p->fb++;
    pl_hitreact_00_phase2(p);
}

void pl_hitreact_00_phase2(Pl *p)
{
    if (--p->fee <= 0) {
        pl_step_motion((Fighter *)p);
    }
    if (!(k_pl_extra_pushback_speeds[p->f7213][p->ff2] < 0.0f)) {
        pl_hitreact_step_knockback(p, &p->ff2);
    } else {
        pl_start_motion((Fighter *)p, 2, *(signed char *)&p->fec + 2);
        if (p->ff0 <= 1) {
            p->ff0++;
        }
        p->f71a6 = p->f71a7 = *(unsigned char *)&p->ff0 - 1;
        p->fb++;
    }
    if (--p->ff0 <= 0) {
        if (!p->f7214) {
            pl_change_state(p, 13, 0);
        } else {
            pl_change_state(p, 24, 0);
        }
    }
}

void pl_hitreact_00_phase3(Pl *p)
{
    pl_step_motion((Fighter *)p);
    if (--p->ff0 <= 0) {
        if (p->f7214 == 0) {
            pl_change_state(p, 13, 0);
        } else {
            pl_change_state(p, 24, 0);
        }
    }
}

void pl_hitreact_00_update(Pl *p)
{
    if (p->fb <= 0 || !p->f10b) {
        switch (p->fb) {
        case 0:
            pl_hitreact_00_phase0((Pl_9 *)p);
            break;
        case 1:
            pl_hitreact_00_phase1(p);
            break;
        case 2:
            pl_hitreact_00_phase2(p);
            break;
        case 3:
            pl_hitreact_00_phase3(p);
            break;
        }
    }
}

int pl_wall_hit_faces_camera(Pl *p, signed char d)
{
    int st = g_stage_id;
    int k = d;

    if (st == 0 && (k == 6 || k == 7)) {
        return 0;
    }
    if (st == 3 && (k == 5 || k == 7)) {
        return 1;
    }
    switch (k) {
    case 4:
        k = 0x4000;
        break;
    case 6:
        k = 0xC000;
        break;
    case 5:
        k = 0x8000;
        break;
    case 7:
        k = 0;
        break;
    }
    k = (unsigned short)(g_cam_yaw16 - k);
    if (k & 0x8000) {
        return 0;
    }
    return 1;
}

signed char pl_start_knockback_reaction(Pl_11 *p)
{
    signed char d;

    if (p->f721a >= 2)
        return 0;
    if ((d = hit_find_contact_direction((Fighter *)p)))
        goto run;
    return 0;
run:
    p->f721a++;
    snd_play_wall_hit_se(p->id);
    pl_vib_start_preset(p, 15);
    if (p->f71dd == 1 && p->f72ac && !p->f72a4 && game_is_battle_active()) {
        pl_clear_status_timer((Pl *)p);
        pl_change_state(p, 38, d);
        return 1;
    }
    if (d != 8 && pl_calc_wall_bounce_angle((Fighter *)p, d) >= 0 && !(p->hit->f10 & 1)) {
        p->f71dd = 22;
        p->fb = 0;
        p->rot.y = (d - 4) * 0x4000 - 0x8000;
        pl_start_motion((Fighter *)p, 2, 152);
        p->f71a8 = p->f71a9 = 1;
        fx_spawn_knockback_sprite(&p->pos, p->rot.y);
        p->pos.y -= mot_get_root_height((Fighter *)p);
        if (p->pos.y < p->ground)
            p->pos.y = p->ground;
        p->fec = 20;
        p->fee = 13;
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->vel.y = -0.0f;
        p->acc.y = -1.0f;
        cam_set_shake_ramp(10, 10);
        pl_reset_combo_counter((Fighter *)p);
    } else {
        switch (d) {
        case 5:
        case 7:
            p->vel.x = -(p->vel.x / 2.0f);
            p->vel.z = p->vel.z / 2.0f;
            break;
        case 4:
        case 6:
            p->vel.x = p->vel.x / 2.0f;
            p->vel.z = -(p->vel.z / 2.0f);
            break;
        }
        goto fail;
    }
    pl_hitreact_check_obj_kind14((Fighter *)p);
    return 1;
fail:
    return 0;
}

signed char pl_hitreact_try_grab_climb_obj(Pl_11 *p)
{
    if (p->f71dd != 2 && p->f72ac && !p->f72a4 && game_is_battle_active() && pl_can_enter_state34_climb(p)) {
        pl_clear_status_timer((Pl *)p);
        pl_change_state(p, 34, 0);
        return 1;
    }
    return 0;
}

void pl_hitreact_start_ground_motion(Pl_11 *p)
{
    switch (p->f7205) {
    case 0:
    case 2:
    case 3:
        pl_start_motion((Fighter *)p, 2, 99);
        p->f7205 = 0;
        break;
    case 1:
        pl_start_motion((Fighter *)p, 2, 131);
        break;
    }
    cam_set_shake_ramp(10, 10);
    p->f71bc = 3;
}

signed char pl_hitreact_return_zero_stub(Pl_11 *p)
{
    return 0;
}

void pl_hitreact_01_phase0(Pl_11 *p)
{
    thunk_math_mat_get_translate(&PLAYER(p->id)->mats[PLAYER(p->id)->f71f1][2], &p->pos);
    pl_hitreact_calc_launch_velocity((Pl_4 *)p);
    p->f71bc = 2;
    p->fec = 0;
    p->ff0 = 3;
    p->fee = FABS(p->vel.y / p->acc.y);
    if (p->f7294) {
        switch (p->f71dd) {
        case 1:
        case 2:
            if (p->hit->type == 1 || p->hit->type == 2) {
                switch (p->hit->reaction) {
                case 1:
                default:
                    switch (p->f7205) {
                    case 0:
                    case 2:
                    case 3:
                        p->ff2 = 96;
                        break;
                    case 1:
                        p->ff2 = 128;
                        break;
                    }
                    break;
                case 2:
                    switch (p->f7205) {
                    case 0:
                    case 2:
                    case 3:
                        p->ff2 = 128;
                        p->f7205 = 1;
                        break;
                    case 1:
                        p->ff2 = 96;
                        p->f7205 = 0;
                        break;
                    }
                    break;
                case 3:
                    p->ff2 = 112;
                    fx_spawn_hitreact_flash(p->id);
                    break;
                case 4:
                    p->ff2 = 112;
                    break;
                }
                break;
            }
        default:
            switch (p->f7205) {
            case 0:
            case 2:
            case 3:
            default:
                p->ff2 = 96;
                break;
            case 1:
                p->ff2 = 128;
                break;
            }
            break;
        }
    } else {
        switch (p->f71dd) {
        case 1:
        case 2:
            if (p->hit->type == 1 || p->hit->type == 2) {
                switch (p->hit->reaction) {
                case 1:
                default:
                    p->ff2 = 96;
                    p->f7205 = 0;
                    break;
                case 2:
                    p->ff2 = 128;
                    p->f7205 = 1;
                    break;
                case 3:
                    p->ff2 = 112;
                    fx_spawn_hitreact_flash(p->id);
                    break;
                case 4:
                    p->ff2 = 112;
                    break;
                }
            }
            break;
        }
        switch (p->f7205) {
        case 0:
        case 2:
        case 3:
        default:
            p->ff2 = 96;
            break;
        case 1:
            p->ff2 = 128;
            break;
        }
    }
    pl_start_motion((Fighter *)p, 2, p->ff2);
    p->f71a8 = p->f71a9 = 1;
    if (p->f71d4 < 0 && p->f71f3) {
        pl_set_power_form_off((Fighter *)p);
        p->f7230 = 0;
    }
    p->fb++;
}

void pl_hitreact_01_phase1(Pl_11 *p)
{
    if (p->ff0 == 0) {
        if (pl_start_knockback_reaction(p)) {
            return;
        }
    } else {
        p->ff0--;
    }
    if (pl_hitreact_try_grab_climb_obj(p)) {
        return;
    }
    if (pl_hitreact_return_zero_stub(p)) {
        return;
    }
    if (p->fee) {
        p->fee--;
    }
    pl_step_motion((Fighter *)p);
    switch (p->ff2) {
    case 96:
    case 128:
        switch (p->fec) {
        case 0:
            if (p->f71aa) {
                pl_start_motion((Fighter *)p, 2, (signed char)p->ff2 + 1);
                p->f71a8 = 0;
                p->f71a9 = p->fee;
                p->fec++;
            }
            break;
        case 1:
            if (p->vel.y < 0.0f) {
                pl_start_motion((Fighter *)p, 2, (signed char)p->ff2 + 2);
                p->fee = p->pos.y * 2.0f / p->acc.y;
                if (p->fee < 0) {
                    p->fee = -p->fee;
                }
                p->fee = math_signed_sqrt(p->fee);
                p->f71a8 = 0;
                p->f71a9 = p->fee;
                p->fec++;
            }
            break;
        }
        break;
    case 112:
        break;
    }
    if (p->vel.y < 0.0f && pl_landed(p)) {
        pl_spawn_floor_impact(p);
        pl_clear_status_timer((Pl *)p);
        if (p->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
        pl_hitreact_start_ground_motion(p);
        p->fb++;
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_hitreact_01_phase2(Pl_11 *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_clear_status_timer((Pl *)p);
        pl_change_state(p, 15, p->f7205 == 1 ? 1 : 0);
    }
}

void pl_hitreact_01_02_update(Pl *p)
{
    if (p->fb <= 0 || !p->f10b) {
        switch (p->fb) {
        case 0:
            pl_hitreact_01_phase0((Pl_11 *)p);
            break;
        case 1:
            pl_hitreact_01_phase1((Pl_11 *)p);
            break;
        case 2:
            pl_hitreact_01_phase2((Pl_11 *)p);
            break;
        }
        if (p->f71dd != 2 && game_is_battle_active() && p->f71d4 >= 0 && p->f72ac && !p->f72a4 &&
            --p->f72ac == 0 && p->fb == 1 && p->f71dd == 1) {
            pl_hitreact_break_out(p);
        }
    }
}

void pl_hitreact_03_phase0(Pl *p)
{
    p->f71bc = 2;
    pl_hitreact_calc_launch_velocity((Pl_4 *)p);
    thunk_math_mat_get_translate(&PLAYER(p->id)->mats[PLAYER(p->id)->f71f1][2], &p->pos);
    pl_start_motion((Fighter *)p, 2, 112);
    p->f71a8 = p->f71a9 = 1;
    fx_spawn_hitreact_flash(p->id);
    p->fb++;
}

void pl_hitreact_03_phase1(Pl *p)
{
    if (pl_start_knockback_reaction((Pl_11 *)p)) {
        return;
    }
    if (p->vel.y < 0.0f && pl_landed(p)) {
        p->vel.x *= 0.5f;
        p->vel.z *= 0.5f;
        p->vel.y = 11.5999994f;
        p->acc.y = -0.96999997f;
        p->fb = 2;
        cam_set_shake_ramp(10, 10);
        pl_start_motion((Fighter *)p, 2, 115);
        p->f71bc = 3;
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
    }
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_hitreact_03_phase2(Pl *p)
{
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed(p)) {
        cam_set_shake_ramp(10, 10);
        pl_change_state(p, 15, 0);
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
        return;
    }
    pl_step_motion((Fighter *)p);
}

void pl_hitreact_03_update(Pl *p)
{
    if (p->fb <= 0 || !p->f10b) {
        switch (p->fb) {
        case 0:
            pl_hitreact_03_phase0(p);
            break;
        case 1:
            pl_hitreact_03_phase1(p);
            break;
        case 2:
            pl_hitreact_03_phase2(p);
            break;
        }
    }
}

void pl_hitreact_04_phase0(Pl *pl)
{
    pl->fb++;
    thunk_math_mat_get_translate(&PLAYER(pl->id)->mats[PLAYER(pl->id)->f71f1][2], &pl->pos);
    pl_hitreact_calc_launch_velocity((Pl_4 *)pl);
    switch (pl->hit->f6) {
    case 0:
    default:
        switch (pl->f7205) {
        case 0:
        case 2:
        case 3:
            pl_start_motion((Fighter *)pl, 2, 173);
            pl->vel.y = 15.0f;
            break;
        case 1:
            pl_start_motion((Fighter *)pl, 2, 171);
            pl->vel.y = 15.0f;
            break;
        }
        pl->f71a8 = pl->f71a9 = 1;
        break;
    case 1:
        pl_start_motion((Fighter *)pl, 2, 173);
        pl->vel.y = 15.0f;
        pl->f71a8 = pl->f71a9 = 1;
        break;
    case 2:
        pl_start_motion((Fighter *)pl, 2, 171);
        pl->vel.y = 15.0f;
        pl->f71a8 = pl->f71a9 = 1;
        break;
    }
    pl->f71bc = 2;
}

void pl_hitreact_04_phase1(Pl *pl)
{
    pl_apply_velocity((Fighter *)pl);
    pl_apply_acceleration((Fighter *)pl);
    if (pl->vel.y < 0.0f && pl_landed(pl)) {
        pl->vel.x *= 0.5f;
        pl->vel.z *= 0.5f;
        pl->vel.y = 11.599999f;
        pl->acc.y = -0.96999997f;
        pl->fb++;
        cam_set_shake_ramp(10, 10);
        pl_start_motion((Fighter *)pl, 2, 99);
        pl->f71bc = 3;
        pl_spawn_floor_impact(pl);
        pl_clear_status_timer(pl);
        if (pl->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&pl->pos, pl->rot.y);
        }
    }
    pl_step_motion((Fighter *)pl);
}

void pl_hitreact_04_phase2(Pl *pl)
{
    if (pl->vel.y < 0.0f && pl_landed(pl)) {
        cam_set_shake_ramp(10, 10);
        pl_change_state(pl, 15, 0);
        pl_spawn_floor_impact(pl);
        pl_clear_status_timer(pl);
        if (pl->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&pl->pos, pl->rot.y);
        }
        return;
    }
    pl_step_motion((Fighter *)pl);
    pl_apply_velocity((Fighter *)pl);
    pl_apply_acceleration((Fighter *)pl);
}

void pl_hitreact_04_update(Pl *pl)
{
    if (pl->fb > 0 && pl->f10b) {
        return;
    }
    switch (pl->fb) {
    case 0:
        pl_hitreact_04_phase0(pl);
        break;
    case 1:
        pl_hitreact_04_phase1(pl);
        break;
    case 2:
        pl_hitreact_04_phase2(pl);
        break;
    }
}

void pl_hitreact_05_phase0(Pl *pl)
{
    pl->rot.y = pl_angle_to_opponent((Fighter *)pl);
    pl_start_motion((Fighter *)pl, 2, 108);
    pl->f71a8 = pl->f71a9 = 1;
    pl->f71bc = 0;
    pl_hitreact_calc_launch_velocity((Pl_4 *)pl);
    pl->vel.y = 16.666666f;
    pl->acc.y = -1.3888888f;
    pl->fb++;
}

void pl_hitreact_05_phase1(Pl *pl)
{
    if (pl_step_motion((Fighter *)pl)) {
        pl->f71bc = 2;
        cam_set_shake_ramp(10, 10);
        pl_start_motion((Fighter *)pl, 2, 111);
        pl_spawn_floor_impact(pl);
        pl_clear_status_timer(pl);
        if (pl->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&pl->pos, pl->rot.y);
        }
        pl->fb++;
    }
}

void pl_hitreact_05_phase2(Pl *pl)
{
    pl_step_motion((Fighter *)pl);
    if (pl->vel.y < 0.0f && pl_landed(pl)) {
        pl->vel.x *= 0.5f;
        pl->vel.z *= 0.5f;
        pl->vel.y = 11.599999f;
        pl->acc.y = -0.96999997f;
        pl_start_motion((Fighter *)pl, 2, 131);
        pl->fb++;
        cam_set_shake_ramp(10, 10);
        pl->f71bc = 3;
        pl_spawn_floor_impact(pl);
        pl_clear_status_timer(pl);
        if (pl->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&pl->pos, pl->rot.y);
        }
    }
    pl_apply_velocity((Fighter *)pl);
    pl_apply_acceleration((Fighter *)pl);
}

void pl_hitreact_05_phase3(Pl *pl)
{
    pl_step_motion((Fighter *)pl);
    if (pl->vel.y < 0.0f && pl_landed(pl)) {
        cam_set_shake_ramp(10, 10);
        pl_change_state(pl, 15, 1);
        pl_spawn_floor_impact(pl);
        pl_clear_status_timer(pl);
        if (pl->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&pl->pos, pl->rot.y);
        }
        return;
    }
    pl_apply_velocity((Fighter *)pl);
    pl_apply_acceleration((Fighter *)pl);
}

void pl_hitreact_05_update(Pl *pl)
{
    if (pl->fb > 0 && pl->f10b) {
        return;
    }
    switch (pl->fb) {
    case 0:
        pl_hitreact_05_phase0(pl);
        break;
    case 1:
        pl_hitreact_05_phase1(pl);
        break;
    case 2:
        pl_hitreact_05_phase2(pl);
        break;
    case 3:
        pl_hitreact_05_phase3(pl);
        break;
    }
}

void pl_hitreact_06_phase0(Pl *pl)
{
    pl->rot.y = pl_angle_to_opponent((Fighter *)pl);
    pl->f71bc = 2;
    pl_hitreact_calc_launch_velocity((Pl_4 *)pl);
    pl_start_motion((Fighter *)pl, 2, 116);
    pl->f71a8 = pl->f71a9 = 1;
    pl->fb++;
}

void pl_hitreact_06_phase1(Pl *pl)
{
    if (pl_step_motion((Fighter *)pl)) {
        thunk_math_mat_get_translate(&PLAYER(pl->id)->mats[PLAYER(pl->id)->f71f1][2], &pl->pos);
        pl_start_motion((Fighter *)pl, 2, 117);
        pl->f71a8 = pl->f71a9 = 1;
        pl->fb++;
    }
}

void pl_hitreact_06_phase2(Pl *p)
{
    if (pl_start_knockback_reaction((Pl_11 *)p)) {
        return;
    }
    if (p->vel.y < 0.0f && pl_landed(p)) {
        p->vel.x *= 0.5f;
        p->vel.z *= 0.5f;
        p->vel.y = 11.599999f;
        p->acc.y = -0.96999997f;
        pl_start_motion((Fighter *)p, 2, 131);
        p->fb++;
        cam_set_shake_ramp(10, 10);
        p->f71bc = 3;
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
    }
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_hitreact_06_phase3(Pl *p)
{
    pl_step_motion((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed(p)) {
        pl_change_state(p, 15, 1);
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_hitreact_06_update(Pl *p)
{
    if (p->fb > 0 && p->f10b) {
        return;
    }
    switch (p->fb) {
    case 0:
        pl_hitreact_06_phase0(p);
        break;
    case 1:
        pl_hitreact_06_phase1(p);
        break;
    case 2:
        pl_hitreact_06_phase2(p);
        break;
    case 3:
        pl_hitreact_06_phase3(p);
        break;
    }
}

void pl_hitreact_07_phase0(Pl *p)
{
    p->fb++;
    p->fec = 120;
    p->fee = 0;
    p->f7254 = p->pos.x;
    p->f7258 = p->pos.z;
    p->f101 = 0;
    p->f102 = 0;
}

void pl_hitreact_07_phase1(Pl *p)
{
    float r;

    if (p->held & 0xF0) {
        r = 4.0f;
    } else {
        r = 2.0f;
    }
    if (p->fec & 2) {
        p->pos.x = p->f7254 + r * math_cos_angle16(0x14000 - p->rot.y);
        p->pos.z = p->f7258 + r * math_sin_angle16(0x14000 - p->rot.y);
    } else {
        p->pos.x = p->f7254 - math_cos_angle16(0x14000 - p->rot.y) * r;
        p->pos.z = p->f7258 - math_sin_angle16(0x14000 - p->rot.y) * r;
    }
    if (p->fec-- <= 0) {
        p->f7228 = 0;
        p->f71dd = 1;
        p->fb = 0;
        p->f7294 = p->owner;
        pl_hitreact_01_02_update(p);
    }
}

void pl_hitreact_07_update(Pl *p)
{
    if (p->fb > 0 && p->f10b) {
        return;
    }
    pl_mash_reduce_counter((Fighter *)p, &p->f723e[2]);
    if (p->f723e[2] == 0) {
        p->f7228 = 0;
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    switch (p->fb) {
    case 0:
        pl_hitreact_07_phase0(p);
        break;
    case 1:
        pl_hitreact_07_phase1(p);
        break;
    }
}

void pl_hitreact_08_step_scale(Pl *p)
{
    signed char i;
    float d;

    for (i = 0; k_hitreact08_scale_keys[i].frame <= p->fec; i++) {
    }
    d = (float)(k_hitreact08_scale_keys[i].frame - p->fec);
    p->mats[p->f71f1][0].scale.x += (k_hitreact08_scale_keys[i].scale.x - p->mats[p->f71f1][0].scale.x) / d;
    p->mats[p->f71f1][0].scale.y += (k_hitreact08_scale_keys[i].scale.y - p->mats[p->f71f1][0].scale.y) / d;
    p->mats[p->f71f1][0].scale.z += (k_hitreact08_scale_keys[i].scale.z - p->mats[p->f71f1][0].scale.z) / d;
}

void pl_hitreact_08_phase0(Pl *p)
{
    pl_start_motion((Fighter *)p, 2, 160);
    p->f71a8 = p->f71a9 = 1;
    p->f71bc = 0;
    p->fec = 0;
    p->mats[p->f71f1][0].scale.x = k_hitreact08_scale_keys[0].scale.x;
    p->mats[p->f71f1][0].scale.y = k_hitreact08_scale_keys[0].scale.y;
    p->mats[p->f71f1][0].scale.z = k_hitreact08_scale_keys[0].scale.z;
    p->fb++;
}

void pl_hitreact_08_phase1(Pl *p)
{
    p->fec++;
    if (p->fec >= 17 && p->fec <= 60) {
        p->rot.y = (p->rot.y + 1489) & 0xFFFF;
        p->pos.x += math_cos_angle16(0x14000 - p->rot.y) * 3.57f;
        p->pos.z += math_sin_angle16(0x14000 - p->rot.y) * 3.57f;
    }
    pl_hitreact_08_step_scale(p);
    if (pl_step_motion((Fighter *)p)) {
        pl_change_state(p, 24, 0);
    }
}

void pl_hitreact_08_update(Pl *p)
{
    if (p->fb > 0 && p->f10b) {
        return;
    }
    switch (p->fb) {
    case 0:
        pl_hitreact_08_phase0(p);
        break;
    case 1:
        pl_hitreact_08_phase1(p);
        break;
    }
}

void pl_hitreact_09_phase0(Pl *p)
{
    pl_start_motion((Fighter *)p, 2, 161);
    p->f71a8 = p->f71a9 = 1;
    p->f71bc = 0;
    p->fec = 180;
    p->fb++;
}

void pl_hitreact_09_phase1(Pl *p)
{
    pl_step_motion((Fighter *)p);
    if (--p->fec == 0) {
        pl_change_state(p, 24, 0);
    }
}

void pl_hitreact_09_update(Pl *p)
{
    switch (p->fb) {
    case 0:
        pl_hitreact_09_phase0(p);
        break;
    case 1:
        pl_hitreact_09_phase1(p);
        break;
    }
}

void pl_hitreact_10_phase0(Pl *p)
{
    pl_start_motion((Fighter *)p, 2, 174);
    p->f71a8 = p->f71a9 = 1;
    p->f71bc = 0;
    p->fec = 180;
    p->f723e[0] = 30;
    p->fb++;
    fx_spawn_joint_marker((GameObject *)p);
}

void pl_hitreact_10_phase1(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_mash_reduce_counter((Fighter *)p, &p->f723e[0]);
    if (--p->fec == 0 || p->f723e[0] <= 0) {
        p->rot.y = pl_angle_to_opponent((Fighter *)p);
        pl_change_state(p, 24, 3);
    }
}

void pl_hitreact_10_update(Pl *p)
{
    pl_change_state(p, 13, 96);
}

void pl_hitreact_11_phase0(Pl *p)
{
    pl_start_motion((Fighter *)p, 2, 149);
    p->f71a8 = p->f71a9 = 1;
    p->f102 = 64;
    p->f71bc = 0;
    p->fec = 180;
    p->f723e[0] = 30;
    p->pos.y -= 100.0f;
    p->fb++;
}

void pl_hitreact_11_phase1(Pl *p)
{
    pl_step_motion((Fighter *)p);
    p->f102 = 64;
    pl_mash_reduce_counter((Fighter *)p, &p->f723e[0]);
    if (p->f723e[0] <= 0) {
        p->pos.y += 100.0f;
        p->rot.y = pl_angle_to_opponent((Fighter *)p);
        pl_change_state(p, 16, 2);
        p->pos.y += 50.0f;
        return;
    }
    if (--p->fec == 0) {
        pl_change_state(p, 16, 2);
        p->pos.y += 50.0f;
    }
}

void pl_hitreact_11_update(Pl *p)
{
    switch (p->fb) {
    case 0:
        pl_hitreact_11_phase0(p);
        break;
    case 1:
        pl_hitreact_11_phase1(p);
        break;
    }
}

void pl_hitreact_13_phase0(Pl *p)
{
    pl_hitreact_calc_launch_velocity((Pl_4 *)p);
    p->vel.y = 16.0f;
    p->acc.y = -2.0f;
    if (p->f7205) {
        pl_start_motion((Fighter *)p, 2, 185);
    } else {
        pl_start_motion((Fighter *)p, 2, 163);
    }
    p->f71a8 = p->f71a9 = 1;
    p->f71bc = 2;
    p->fb++;
}

void pl_hitreact_13_phase1(Pl *p)
{
    pl_step_motion((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed(p)) {
        cam_set_shake_ramp(10, 10);
        p->f71bc = 3;
        p->fb++;
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_hitreact_13_phase2(Pl *p)
{
    if (pl_step_motion((Fighter *)p)) {
        if (p->f71d4 >= 0) {
            pl_change_state(p, 16, 0);
        } else {
            pl_change_state(p, 15, p->f7205);
        }
    }
}

void pl_hitreact_13_update(Pl *p)
{
    p->f106 = 1;
    switch (p->fb) {
    case 0:
        pl_hitreact_13_phase0(p);
        break;
    case 1:
        pl_hitreact_13_phase1(p);
        break;
    case 2:
        pl_hitreact_13_phase2(p);
        break;
    }
}

void pl_hitreact_14_phase0(Pl *p)
{
    if (p->hit->f6) {
        pl_start_motion((Fighter *)p, 2, 191);
    } else {
        pl_start_motion((Fighter *)p, 2, 162);
    }
    p->f71a8 = p->f71a9 = 1;
    fx_spawn_hitreact_flash(p->id);
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    p->fb++;
}

void pl_hitreact_14_phase1(Pl *p)
{
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_change_state(p, 24, 0);
    }
}

void pl_hitreact_14_update(Pl *p)
{
    if (p->fb > 0 && p->f10b) {
        return;
    }
    switch (p->fb) {
    case 0:
        pl_hitreact_14_phase0(p);
        break;
    case 1:
        pl_hitreact_14_phase1(p);
        break;
    }
}

void pl_hitreact_15_phase0(Pl *p)
{
    pl_start_motion((Fighter *)p, 2, 167);
    p->f71a8 = p->f71a9 = 1;
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    p->fee = 50;
    p->ff0 = 0;
    p->fb++;
}

void pl_hitreact_15_phase1(Pl *p)
{
    if (hit_find_contact_direction((Fighter *)((Pl_11 *)p))) {
        p->ff0++;
    }
    if (!--p->fee && !p->ff0) {
        pl_start_motion((Fighter *)p, 2, 172);
        p->fb++;
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_change_state(p, 13, 0);
    }
}

void pl_hitreact_15_phase2(Pl *p)
{
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_change_state(p, 15, 0);
    }
}

void pl_hitreact_15_update(Pl *p)
{
    if (p->fb > 0 && p->f10b) {
        return;
    }
    switch (p->fb) {
    case 0:
        pl_hitreact_15_phase0(p);
        break;
    case 1:
        pl_hitreact_15_phase1(p);
        break;
    case 2:
        pl_hitreact_15_phase2(p);
        break;
    }
}

void pl_hitreact_16_phase0(Pl *p)
{
    int ang;

    p->f71bc = 2;
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    ang = (p->rot.y + 0x8000) & 0xFFFF;
    pl_start_motion((Fighter *)p, 2, 177);
    p->f71a8 = p->f71a9 = 1;
    p->vel.y = 60.8f;
    p->acc.y = -2.6f;
    p->vel.x = math_cos_angle16(0x14000 - ang) * 150.0f / 46.0f;
    p->vel.z = math_sin_angle16(0x14000 - ang) * 150.0f / 46.0f;
    p->acc.x = p->acc.z = 0.0f;
    p->fb++;
}

void pl_hitreact_16_phase1(Pl *p)
{
    if (p->vel.y < 0.0f && pl_landed(p)) {
        cam_set_shake_ramp(10, 10);
        p->f71dd = 18;
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->f27c != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
        p->fb = 0;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    pl_step_motion((Fighter *)p);
}

void pl_hitreact_16_phase2(Pl *p)
{
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion((Fighter *)p);
    if (p->f71aa) {
        pl_change_state(p, 15, 1);
    }
}

void pl_hitreact_16_update(Pl *p)
{
    if (p->fb > 0 && p->f10b) {
        return;
    }
    switch (p->fb) {
    case 0:
        pl_hitreact_16_phase0(p);
        break;
    case 1:
        pl_hitreact_16_phase1(p);
        break;
    case 2:
        pl_hitreact_16_phase2(p);
        break;
    }
}
