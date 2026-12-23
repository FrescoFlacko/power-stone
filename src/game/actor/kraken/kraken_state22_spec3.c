/* @unit 0c086d98-0c08759a -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

typedef struct {
    short frame;
    short kind;
    float dist;
    float y;
} Key;
typedef struct {
    void *motion;
    Key *keys;
} KrakenWork;
extern Key k_kraken_special3_move_keys[];
extern void pl_kraken_step_joint_keyframes(Fighter *);
#define WORK(p) ((KrakenWork *)&(p)->work[0])

void pl_kraken_play_attached_keyframes(Fighter *pl)
{
    KrakenWork *w = WORK(pl);
    Fighter *t = pl->opponent;
    Key *k = w->keys;
    Key *prev;
    float f;

    while (pl->motion_frame > k->frame)
        k++;
    switch (k->kind) {
    case 1:
        t->body[t->power_form][3].scale.x = t->body[t->power_form][3].scale.y =
            t->body[t->power_form][3].scale.z = 0.0f;
        t->body[t->power_form][10].scale.x = t->body[t->power_form][10].scale.y =
            t->body[t->power_form][10].scale.z = 0.0f;
        t->body[t->power_form][6].scale.x = t->body[t->power_form][6].scale.y =
            t->body[t->power_form][6].scale.z = 0.0f;
        break;
    case 2:
        t->body[t->power_form][1].scale.x = t->body[t->power_form][1].scale.y =
            t->body[t->power_form][1].scale.z = 0.0f;
        break;
    case 3:
        t->body[t->power_form][0].scale.x = t->body[t->power_form][0].scale.y =
            t->body[t->power_form][0].scale.z = 0.0f;
        break;
    }
    if (pl->motion_frame == k->frame) {
        t->pos.x = pl->pos.x + math_sin_angle16(pl->rot.y) * k->dist;
        t->pos.y = pl->pos.y + k->y;
        t->pos.z = pl->pos.z + math_cos_angle16(pl->rot.y) * k->dist;
    } else {
        f = k->dist + (k->dist - (prev = k - 1)->dist) / (k->frame - prev->frame);
        t->pos.x = pl->pos.x + f * math_sin_angle16(pl->rot.y);
        t->pos.z = pl->pos.z + f * math_cos_angle16(pl->rot.y);
        f = k->y + (k->y - prev->y) / (k->frame - prev->frame);
        t->pos.y = pl->pos.y + f;
    }
}

void pl_kraken_special_id3_phase0(Fighter *pl)
{
    KrakenWork *w = WORK(pl);

    pl_start_motion(pl, 4, 3);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 51);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    w->motion = k_kraken_special3_motion_keys;
    pl_kraken_step_joint_keyframes(pl);
    pl->opponent->step2 = 3;
    pl->opponent->f0c = 0;
    pl->timer = 14;
    pl->step++;
}

void pl_kraken_special_id3_phase1(Fighter *pl)
{
    KrakenWork *w = WORK(pl);
    Vec3 v;

    pl_step_motion(pl);
    pl_kraken_step_joint_keyframes(pl);
    pl_apply_motion_translation(pl);
    if (--pl->timer == 0) {
        pl->step++;
        pl->opponent->f0c = 2;
        pl->timer = 82;
        pl_start_motion_owner(pl->opponent, 4, 51);
        pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
        w->motion = k_kraken_special3_motion_keys;
        pl_kraken_step_joint_keyframes(pl);
        pl->opponent->rot.y = (unsigned short)(pl->rot.y + 0x8000);
        w->keys = k_kraken_special3_move_keys;
        pl_kraken_play_attached_keyframes(pl);
        snd_play_char_voice(pl, 53);
    }
}

void pl_kraken_special_id3_phase2(Fighter *pl)
{
    KrakenWork *w = WORK(pl);
    Vec3 v;

    pl_step_motion(pl);
    pl_kraken_step_joint_keyframes(pl);
    pl_kraken_play_attached_keyframes(pl);
    pl_apply_motion_translation(pl);
    if (pl->timer == 30) {
        thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][4], &v);
        v.x += 30.0f * math_sin_angle16(pl->rot.y);
        v.y -= 60.0f;
        v.z += 30.0f * math_cos_angle16(pl->rot.y);
        fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 6);
        snd_play_hit_se(1 - pl->slot, 0);
        snd_play_char_voice(pl, 53);
        obj_set_owner_hit_record(pl, 52);
    }
    if (pl->timer == 58) {
        thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][4], &v);
        v.x += 30.0f * math_sin_angle16(pl->rot.y);
        v.y -= 60.0f;
        v.z += 30.0f * math_cos_angle16(pl->rot.y);
        fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 7);
        snd_play_hit_se(1 - pl->slot, 0);
        snd_play_char_voice(pl, 53);
        obj_set_owner_hit_record(pl, 53);
    }
    if (--pl->timer == 0) {
        pl->step++;
        pl->timer = 28;
        pl_start_motion(pl, 4, 4);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        w->motion = k_kraken_dive_end_keys;
        pl_kraken_step_joint_keyframes(pl);
        thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][4], &v);
        v.x += 30.0f * math_sin_angle16(pl->rot.y);
        v.y -= 60.0f;
        v.z += 30.0f * math_cos_angle16(pl->rot.y);
        fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 8);
        snd_play_hit_se(1 - pl->slot, 0);
        snd_play_char_voice(pl, 53);
        obj_set_owner_hit_record(pl, 54);
    }
    if (0U) {
        snd_play_hit_se(0, 0x2C0);
        snd_play_hit_se(0, 0x2C0);
        snd_play_hit_se(0, 0);
        obj_set_owner_hit_record(0, 0);
        obj_set_owner_hit_record(0, 0);
        obj_set_owner_hit_record(0, 0);
        snd_play_char_voice(0, 0);
        snd_play_char_voice(0, 0);
        snd_play_char_voice(0, 0);
        thunk_math_mat_get_translate((Joint *)g_players, 0);
        *(float *)0 = 60.0f;
        *(float *)0 = 60.0f;
        *(float *)0 = 30.0f;
    }
}

void pl_kraken_special_id3_phase3(Fighter *pl)
{
    pl_step_motion(pl);
    pl_kraken_step_joint_keyframes(pl);
    pl_apply_motion_translation(pl);
    if (--pl->timer == 0) {
        pl->step++;
        obj_set_owner_hit_record(pl, 49);
        obj_force_owner_state27(pl, 49);
    }
}

void pl_kraken_special_id3_phase4(Fighter *pl)
{
    Joint *m = &pl->body[1][4];
    float s;

    s = m->scale.x;
    s -= 0.28571427f;
    if (s < 1.0f) {
        s = 1.0f;
    }
    m->scale.x = m->scale.y = m->scale.z = s;
    pl_step_motion(pl);
    pl_kraken_step_joint_keyframes(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags) {
        pl->step++;
        m = &pl->body[1][4];
        m->scale.x = m->scale.y = m->scale.z = 1.0f;
    }
}

void pl_kraken_special_id3_phase5(Fighter *pl)
{
    pl_end_action_choose_state(pl);
}

void pl_kraken_special_id3(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_kraken_special_id3_phase0(pl);
        break;
    case 1:
        pl_kraken_special_id3_phase1(pl);
        break;
    case 2:
        pl_kraken_special_id3_phase2(pl);
        break;
    case 3:
        pl_kraken_special_id3_phase3(pl);
        break;
    case 4:
        pl_kraken_special_id3_phase4(pl);
        break;
    case 5:
        pl_kraken_special_id3_phase5(pl);
        break;
    }
}

void pl_kraken_victim_phase3(Fighter *pl)
{
    Joint *m;

    pl->hit_on[2] = 1;
    switch (pl->f0c) {
    case 0:
        pl->f0c++;
        break;
        if (0U) {
        }
    case 1:
        break;
    case 2:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags) {
            m = pl->body[pl->power_form];
            m->scale.x = m->scale.y = m->scale.z = 0.0f;
            pl->visible = 0;
            pl->f0c++;
        }
        break;
    }
}

void pl_kraken_victim_dispatch(Fighter *pl)
{
    switch (pl->step2) {
    case 3:
        pl_kraken_victim_phase3(pl);
        break;
    }
}

void pl_kraken_state21_update(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        switch (pl->step2) {
        case 0:
            pl_start_motion(pl, 3, 2);
            break;
        case 1:
            pl_start_motion(pl, 3, 3);
            break;
        case 2:
            pl_start_motion(pl, 3, 5);
            break;
        case 3:
            pl_start_motion(pl, 3, 6);
            break;
        }
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->step++;
        break;
    case 1:
        pl_step_motion(pl);
        break;
    }
}

void pl_kraken_state22_phase0(Fighter *pl)
{
    pl_start_motion(pl, 3, pl->step2 == 0 ? 1 : 0);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->step++;
}

void pl_kraken_state22_phase1(Fighter *pl)
{
    if (pl_step_motion(pl)) {
        pl_end_action_choose_state(pl);
        pl_timer_arm_forever(pl);
    }
}

void pl_kraken_state22_update(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_kraken_state22_phase0(pl);
        break;
    case 1:
        pl_kraken_state22_phase1(pl);
        break;
    }
}
