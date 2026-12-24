/* @unit 0c07179a-0c071b2c @fill 00 -extra=a=400 -macsave=1 */
/* Wang Tang: throws. Throw 0 and the start of throw 2. */
#define OWN_snd_play_hit_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_snd_play_char_voice
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char f0[0xdc0];
} Form;
typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xa - 0x4];
    char step;
    char step2;
    char padc[0x1c - 0xc];
    struct Player *opponent;
    Vec3 pos;
    int rx;
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short timer;
    short count_a;
    char padf0[0x300 - 0xf0];
    Form forms[2];
    char pad1e80[0x710a - 0x1e80];
    char effect_flag_a;
    char effect_flag_b;
    char effect_flag_c;
    char pad710d[0x719e - 0x710d];
    unsigned short motion_frame;
    char pad71a0[0x71a8 - 0x71a0];
    char motion_dirty_a;
    char motion_dirty_b;
    char key_flags;
    char pad71ab[0x71f1 - 0x71ab];
    char power_form;
    char pad71f2[0x7209 - 0x71f2];
    char special_index;
    char pad720a[0x720b - 0x720a];
    char throw_escape_frames;
    char pad720c[0x72d0 - 0x720c];
} Player;
typedef void (*PlFunc)(Player *);
extern Fighter g_players[2];
extern PlFunc g_pl_wangtang_special_tbl[];
extern PlFunc k_wangtang_special2_dispatch_handlers[];
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void snd_play_char_voice(Fighter *, int);
extern void snd_play_hit_se(char, int);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void obj_place_linked_ahead(Fighter *, int, float);

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_wangtang_special_move_dispatch(Player *fighter)
{
    g_pl_wangtang_special_tbl[fighter->special_index](fighter);
}

/* Throw 0: grabs the opponent. The opponent can still escape for 10 frames. */
void pl_wangtang_special0_start(Player *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 48);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->throw_escape_frames = 10;
    obj_place_linked_ahead((Fighter *)fighter, 0, 150.0f);
    fighter->timer = fighter->opponent->step2 = 0;
    fighter->count_a = 14;
    fighter->step++;
}

/* Six blows, each with hit record 49, then a last one in frame 121. When the motion of the opponent ends first,
   hit record 48 throws him off. */
void pl_wangtang_special0_update(Player *fighter)
{
    Player *target;
    Vec3 pos;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        return;
    }
    if (fighter->timer == 0) {
        pl_step_motion_owner((Fighter *)fighter->opponent);
        pl_apply_motion_translation((Fighter *)fighter->opponent);
    }
    if (--fighter->count_a == 0 && !fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    if (fighter->opponent->key_flags && fighter->timer == 0) {
        fighter->timer = 1;
        obj_set_owner_hit_record((Fighter *)fighter, 48);
        obj_force_owner_state27((Fighter *)fighter, 48);
    }
    if (fighter->motion_frame == 33 || fighter->motion_frame == 46 || fighter->motion_frame == 58 ||
        fighter->motion_frame == 70 || fighter->motion_frame == 82 || fighter->motion_frame == 94) {
        thunk_math_mat_get_translate(
            (Joint *)(&(target = (Player *)&g_players[fighter->opponent->slot])
                           ->forms[target->power_form]),
            &pos);
        fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
        snd_play_hit_se(1 - fighter->slot, 0);
        if (fighter->motion_frame == 33 || fighter->motion_frame == 58) {
            snd_play_char_voice((Fighter *)fighter->opponent, 10);
        }
        if (fighter->motion_frame == 82) {
            snd_play_char_voice((Fighter *)fighter->opponent, 11);
        }
        obj_set_owner_hit_record((Fighter *)fighter, 49);
    }
    if (fighter->motion_frame == 121) {
        thunk_math_mat_get_translate(
            (Joint *)(&(target = (Player *)&g_players[fighter->opponent->slot])
                           ->forms[target->power_form]),
            &pos);
        fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
        snd_play_hit_se(1 - fighter->slot, 3);
        snd_play_char_voice((Fighter *)fighter->opponent, 12);
    }
}

/* Throw 0: phase dispatcher. */
void pl_wangtang_special0_dispatch(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_wangtang_special0_start(fighter);
        break;
    case 1:
        pl_wangtang_special0_update(fighter);
        break;
    }
}

/* Throw 2: runs the handler of the phase. */
void pl_wangtang_special2_dispatch(Player *fighter)
{
    k_wangtang_special2_dispatch_handlers[fighter->step](fighter);
}

/* Throw 2: grabs the opponent, turned toward him. */
void pl_wangtang_special2_phase0(Player *fighter)
{
    fighter->opponent->angle = (fighter->angle + ANGLE_180) & ANGLE_MASK;
    fighter->opponent->pos = fighter->pos;
    obj_place_linked_ahead((Fighter *)fighter, 0, 100.0f);
    fighter->vel.x = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 0.0f;
    if (fighter->acc.y > -2.0f) {
        fighter->acc.y = -2.0f;
    }
    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 3);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 57);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->step = 1;
    fighter->timer = 20;
    fighter->count_a = 14;
    fighter->step++;
}
