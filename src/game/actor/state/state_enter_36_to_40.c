/* @unit 0c0a07e4-0c0a0b78 -extra=a=400 */
/* Start of the states 36 to 40. */

#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    Vec3 pos;
    Vec3 size;
} HitBox;

extern void pl_start_motion(Fighter *p, signed char bank, short id);
extern signed char hit_find_wall_entry_by_kind(Fighter *p, int kind);

/* Hang from an edge; mode 1 comes back from an attack and hangs at once. */
void pl_enter_state_36(Fighter *fighter, signed char mode)
{
    HitBox box;
    signed char idx;

    fighter->state_id = PL_STATE_HANG;
    fighter->ground_mode = GROUND_AIR;
    pl_timer_disable(fighter);
    fighter->vel.y = 0.0f;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    if (mode != 1) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG_GRAB);
        snd_play_char_voice(fighter, VOICE_GRAB);
        snd_play_side_se(fighter->slot, SE_GRAB);
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG);
        fighter->step = 1;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (mode != 2) {
        if ((idx = hit_find_wall_entry_by_kind(fighter, 9)) != 0) {
            box = *((HitBox **)fighter->wall_vol)[idx - 1];
            fighter->pos.y = box.pos.y - box.size.y - hit_get_body_height(fighter) + 3.0f;
        }
    } else {
        fighter->pos.y = fighter->hang_y + 3.0f;
    }
}

/* Throw try. The motion takes 10 frames; against an opponent on the ground, or with a mode, the throw is tested in
   the next frame. */
void pl_enter_state_37(Fighter *fighter, signed char mode)
{
    fighter->state_id = PL_STATE_THROW_TRY;
    fighter->ground_mode = GROUND_STAND;
    pl_timer_disable(fighter);
    fighter->held_kind = 0;
    fighter->aim_angle = pl_angle_to_opponent(fighter);
    if (fighter->opponent->state_id == PL_STATE_DOWN) {
        fighter->timer = 1;
        fighter->throw_kind = THROW_KIND_MOVE;
        return;
    }
    if (!mode) {
        fighter->timer = 10;
        fighter->throw_kind = THROW_KIND_MOVE;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_TRY);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    } else {
        fighter->timer = 1;
        fighter->throw_kind = THROW_KIND_MOVE;
        fighter->cmd_a = 1;
    }
}

/* Wall jump: turns to the wall `dir` for 8 frames. */
void pl_enter_state_38(Fighter *fighter, signed char dir)
{
    fighter->state_id = PL_STATE_WALL_JUMP;
    fighter->ground_mode = GROUND_AIR;
    pl_timer_disable(fighter);
    fighter->f721a++;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_WALL_JUMP);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->rot.y = (dir - 4) * ANGLE_90;
    fighter->timer = 8;
}

/* Hang from a bar; other modes than 0 hang at once. */
void pl_enter_state_39(Fighter *fighter, signed char mode)
{
    HitBox box;
    signed char idx;

    fighter->state_id = PL_STATE_HANG_BAR;
    fighter->ground_mode = GROUND_AIR;
    pl_timer_disable(fighter);
    fighter->air_attack_count = 0;
    fighter->vel.y = 0.0f;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    if (mode == 0) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG_GRAB);
        snd_play_side_se(fighter->slot, SE_GRAB);
        snd_play_char_voice(fighter, VOICE_GRAB);
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG);
        fighter->step = 1;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    idx = hit_find_wall_entry_by_kind(fighter, 10);
    box = *((HitBox **)fighter->wall_vol)[idx - 1];
    if (box.size.x > box.size.z) {
        fighter->pos.z = box.pos.z;
    } else {
        fighter->pos.x = box.pos.x;
    }
    fighter->pos.y = box.pos.y - box.size.y - hit_get_body_height(fighter) + 3.0f;
}

/* State 40: turns on the spot (0) or aims (1). */
void pl_enter_state_40(Fighter *fighter, signed char mode)
{
    fighter->state_id = 40;
    fighter->ground_mode = GROUND_STAND;
    pl_timer_arm_forever(fighter);
    switch (mode) {
    case 0:
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_IDLE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 60;
        break;
    case 1:
    default:
        pl_start_motion(fighter, MOT_BANK_ATTACK, 63);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step = 1;
        break;
    }
}
