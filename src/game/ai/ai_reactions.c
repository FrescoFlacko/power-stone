/* @unit 0c08c864-0c08d644 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char st[4]; /* 0x00: state, phase, step, unused */
    signed char id; /* 0x04 */
    signed char mode; /* 0x05 */
    signed char prev_mode; /* 0x06 */
    signed char entry; /* 0x07 */
    signed char row; /* 0x08 */
    signed char dist; /* 0x09 */
    signed char target_dist; /* 0x0A */
    signed char dir_row; /* 0x0B */
    short timer; /* 0x0C */
    short range; /* 0x0E */
    signed char *script; /* 0x10 */
    int pad1; /* 0x14 */
    int pad2; /* 0x18 */
    signed char count; /* 0x1C */
    signed char flags; /* 0x1D */
    signed char busy; /* 0x1E */
    signed char reaction; /* 0x1F */
    short health; /* 0x20 */
    short f22;
} React;
extern React g_ai_react_slots[2];
extern void (*k_ai_slot_state0_handlers[])(React *s, Fighter *p);
extern void (*k_ai_slot_update_handlers[])(React *s, Fighter *p);
extern int pl_rel_angle_to_linked(Fighter *p);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define SET_MODE(s, m)          \
    (s)->prev_mode = (s)->mode; \
    (s)->mode = (m);            \
    (s)->st[2] = 0;             \
    (s)->st[3] = 0

void pl_boss_play_motion_sounds(Fighter *p)
{
    if (p->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(p);
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x100:
    case 0x101:
        pl_play_side_se_at_frame(p, 7, 11);
        break;
    case 0x10E:
        pl_play_side_se_at_frame(p, 9, 11);
        break;
    case 0x10F:
        pl_play_side_se_at_frame(p, 9, 11);
        break;
    case 0x102:
        pl_play_side_se_at_frame(p, 23, 12);
        break;
    case 0x103:
        pl_play_side_se_at_frame(p, 16, 12);
        break;
    case 0x110:
        pl_play_side_se_at_frame(p, 2, 12);
        break;
    case 0x111:
        pl_play_side_se_at_frame(p, 9, 12);
        break;
    case 0x107:
        pl_play_side_se_at_frame(p, 0, 11);
        break;
    case 0x108:
        pl_play_side_se_at_frame(p, 0, 11);
        break;
    case 0x109:
        pl_play_side_se_at_frame(p, 0, 11);
        break;
    case 0x10B:
        pl_play_side_se_at_frame(p, 0, 11);
        break;
    case 0x10C:
        pl_play_side_se_at_frame(p, 0, 11);
        break;
    case 0x10D:
        pl_play_side_se_at_frame(p, 0, 11);
        break;
    case 0x401:
        pl_play_side_se_at_frame(p, 54, 11);
        pl_play_side_se_at_frame(p, 114, 11);
        break;
    case 0x405:
        pl_play_side_se_at_frame(p, 15, 11);
        pl_play_side_se_at_frame(p, 100, 12);
        break;
    case 0x402:
        pl_play_side_se_at_frame(p, 20, 10);
        break;
    case 0x403:
        pl_play_side_se_at_frame(p, 20, 10);
        break;
    case 0x404:
        pl_play_side_se_at_frame(p, 35, 11);
        pl_play_side_se_at_frame(p, 62, 11);
        pl_play_side_se_at_frame(p, 94, 12);
        break;
    }
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x100:
    case 0x101:
    case 0x10E:
        pl_play_voice_at_frame(p, 0, 4);
        break;
    case 0x10F:
        pl_play_voice_at_frame(p, 0, 4);
        break;
    case 0x108:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 0x109:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 0x10B:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 0x10C:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 0x10D:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 0x160:
        pl_play_voice_at_frame(p, 40, 53);
        break;
    case 0x163:
        pl_play_voice_at_frame(p, 0, 48);
        break;
    case 0x166:
        pl_play_voice_at_frame(p, 24, 51);
        pl_play_voice_at_frame(p, 58, 52);
        break;
    case 0x400:
        pl_play_voice_at_frame(p, 42, 6);
        break;
    case 0x401:
        pl_play_voice_at_frame(p, 54, 5);
        pl_play_voice_at_frame(p, 114, 5);
        break;
    case 0x405:
        pl_play_voice_at_frame(p, 15, 5);
        pl_play_voice_at_frame(p, 100, 6);
        break;
    case 0x402:
        pl_play_voice_at_frame(p, 0, 3);
        break;
    case 0x403:
        pl_play_voice_at_frame(p, 0, 3);
        break;
    case 0x404:
        pl_play_voice_at_frame(p, 94, 5);
        break;
    }
}

void ai_reset_slot(Fighter *p)
{
    React *s;

    s = &g_ai_react_slots[p->slot];
    memset(s, 0, sizeof(React));
    s->prev_mode = 99;
    s->id = p->slot;
    s->mode = 0;
}

signed char ai_difficulty_tier(void)
{
    signed char v;

    v = g_ai_difficulty_level[0] - 20;
    if (v < 0) {
        v = 0;
    }
    if (v > 11) {
        v = 11;
    }
    v = (v >> 2) & 3;
    return v;
}

float ai_dist_to_opponent(Fighter *p)
{
    Vec3 d;
    float x, z;

    math_vec3_sub(&d, &p->pos, &p->opponent->pos);
    return math_signed_sqrt((x = d.x) * x + (z = d.z) * z);
}

signed char ai_dist_class(Fighter *p)
{
    int ang;
    float d;
    Vec3 unused;

    ang = pl_rel_angle_to_linked(p);
    d = ai_dist_to_opponent(p);
    if ((unsigned short)(ang + 0x271C) > 0x4E38) {
        if (d < 700.0f) {
            return 4;
        }
    } else {
        if (d < 400.0f) {
            return 0;
        }
        if (d < 600.0f) {
            return 1;
        }
        if (d < 900.0f) {
            return 2;
        }
        if (d < 1500.0f) {
            return 3;
        }
    }
    return 5;
}

void ai_select_variant_script(React *s, Fighter *p)
{
    signed char(*rows)[16];
    signed char **scripts;

    s->dist = ai_dist_class(p);
    rows = k_ai_variant_rows_by_dist[s->dist];
    s->entry = rows[s->row][RAND(16)];
    scripts = k_ai_variant_scripts_by_dist[s->dist];
    s->script = scripts[s->entry];
}

signed char ai_roll_chance(React *s, unsigned char *tbl)
{
    unsigned char r;

    r = RAND(32);
    if (r < tbl[(g_ai_difficulty_level[0] - 20) % 12]) {
        return 1;
    }
    return 0;
}

signed char ai_select_script_row_by_health(React *s, Fighter *p)
{
    signed char a, b, old;
    short diff;

    if (s->busy == 0) {
        a = k_ai_script_row_by_health[-(g_7f304d[0] / 10)];
        diff = p->hp - p->opponent->hp + 240;
        b = k_ai_script_row_by_health_gap[20 - diff / 24];
        if (a < b) {
            a = b;
        }
        old = s->row;
        s->row = a % 4;
        if (s->row != old) {
            return 1;
        }
    }
    return 0;
}

int ai_lookup_dir_sector(Fighter *p, signed char row)
{
    Vec3 d;
    int ang;

    math_vec3_sub(&d, &p->opponent->pos, &p->pos);
    if (d.z == 0.0f) {
        d.z = 0.0001f;
    }
    ang = math_atan_angle16(d.x / d.z);
    if (d.z < 0.0f) {
        ang += 0x8000;
    }
    ang = (unsigned short)ang - g_cam_yaw16;
    ang = (unsigned short)(ang + 0x1000) / 0x2000 & 7;
    return k_ai_dir_sector_angles[row][ang];
}

signed char ai_reaction_check_0(React *s, Fighter *p)
{
    if (p->opponent->chara == 6) {
        if (!(s->flags & 1)) {
            if (p->opponent->state_id == 33) {
                s->flags |= 1;
                s->st[0] = 2;
                s->st[1] = 0;
                s->st[2] = 0;
                s->st[3] = 0;
                s->reaction = 0;
                if (++s->count <= 3) {
                    s->script = k_ai_reaction0_script_first;
                } else {
                    s->script = k_ai_reaction0_script_repeat;
                }
                return 1;
            }
        }
    }
    return 0;
}

int ai_reaction_check_1(React *s, Fighter *p)
{
    if (!(s->flags & 2) && p->opponent->state_id == 13) {
        s->flags |= 2;
        if (ai_roll_chance(s, k_ai_reaction1_chances)) {
            s->st[0] = 2;
            s->st[1] = 0;
            s->st[2] = 0;
            s->st[3] = 0;
            s->reaction = 1;
            s->busy = 1;
            s->script = k_ai_reaction1_scripts_by_dist[ai_dist_class(p)];
            return 1;
        }
    }
    return 0;
}

signed char ai_reaction_check_2(React *s, Fighter *p)
{
    Fighter *opp;

    if (!(s->flags & 4)) {
        opp = p->opponent;
        if (opp->state_id == 23 && opp->step) {
            s->flags |= 4;
            if (ai_roll_chance(s, k_ai_reaction2_chances)) {
                s->st[0] = 2;
                s->st[1] = 0;
                s->st[2] = 0;
                s->st[3] = 0;
                s->reaction = 2;
                s->busy = 1;
                s->script = k_ai_reaction2_scripts_by_dist[ai_dist_class(p)];
                return 1;
            }
        }
    }
    return 0;
}

signed char ai_reaction_check_3(React *s, Fighter *p)
{
    short old;

    old = s->health;
    s->health = p->hp;
    if (s->flags & 8) {
        return 0;
    }
    if (ai_dist_class(p) != 5) {
        return 0;
    }
    if (old == p->hp) {
        return 0;
    }
    {
        s->flags |= 8;
        if (ai_roll_chance(s, k_ai_reaction3_chances)) {
            s->st[0] = 2;
            s->st[1] = 0;
            s->st[2] = 0;
            s->st[3] = 0;
            s->reaction = 3;
            s->busy = 1;
            s->script = k_ai_reaction3_scripts[RAND(4)];
            return 1;
        }
    }
    return 0;
}

void ai_pick_reaction(React *s, Fighter *p)
{
    int st;

    if (s->busy) {
        return;
    }
    st = p->state_id;
    if (st == 0 || st == 2) {
        if (ai_reaction_check_0(s, p)) {
            return;
        }
        if (ai_reaction_check_1(s, p)) {
            return;
        }
        if (ai_reaction_check_2(s, p)) {
            return;
        }
        if (ai_reaction_check_3(s, p)) {
            return;
        }
    }
}

void ai_reaction_mode0(React *s, Fighter *p)
{
    switch (s->st[2]) {
    case 0:
        p->held = 0;
        s->st[2]++;
        if (!s->timer) {
            s->timer = k_ai_reaction_mode0_timers[ai_difficulty_tier()][RAND(16)];
        }
        s->target_dist = ai_dist_class(p);
    case 1:
        if (--s->timer == 0 || s->target_dist != ai_dist_class(p)) {
            s->st[1] = 1;
        }
        break;
    }
}

void ai_reaction_mode1(React *s, Fighter *p)
{
    switch (s->st[2]) {
    case 0:
        s->st[2]++;
        if (!s->timer) {
            s->timer = k_ai_reaction_mode1_timers[ai_dist_class(p)][RAND(16)];
        }
        s->target_dist = k_ai_reaction1_target_dists[RAND(16)];
        break;
    case 1:
        if (--s->timer == 0 || s->target_dist >= ai_dist_class(p)) {
            s->st[1] = 1;
        } else {
            p->held = ai_lookup_dir_sector(p, s->dir_row);
        }
        break;
    }
}

void ai_reaction_mode2(React *s, Fighter *p)
{
    switch (s->st[2]) {
    case 0:
        s->st[2]++;
        p->pressed = s->pad1;
        p->held = s->pad1;
        break;
    case 1:
        if (s->timer != 0) {
            if (--s->timer == 0) {
                p->pressed = s->pad2;
                p->held = s->pad2;
            }
        }
        if (p->state_id != 11) {
            s->st[1] = 1;
        }
        break;
    }
}

void ai_reaction_mode3(React *s, Fighter *p)
{
    switch (s->st[2]) {
    case 0:
        s->st[2]++;
        s->timer += RAND(s->range) + k_ai_reaction3_timers[s->row] + 1;
        break;
    case 1:
        if (--s->timer == 0) {
            s->st[1] = 1;
        }
        break;
    }
}

void ai_reaction_mode4(React *s, Fighter *p)
{
    switch (s->st[2]) {
    case 0:
        s->st[2]++;
        p->f7204 = 2;
        break;
    case 1:
        if (p->state_id != 33) {
            s->st[1] = 1;
        }
        break;
    }
}

void ai_run_reaction_script(React *s)
{
    signed char *sc;
    signed char more;

    sc = s->script;
    do {
        more = 0;
        switch (*sc++) {
        case 0:
            s->timer = (sc[0] << 8) | sc[1];
            sc += 2;
            SET_MODE(s, 0);
            break;
        case 1:
            s->timer = (sc[0] << 8) | sc[1];
            sc += 2;
            s->dir_row = 0;
            SET_MODE(s, 1);
            break;
        case 10:
            s->timer = (sc[0] << 8) | sc[1];
            sc += 2;
            s->dir_row = 1;
            SET_MODE(s, 1);
            break;
        case 2:
            s->pad1 = k_ai_reaction_pad_masks[*sc++];
            s->timer = (sc[0] << 8) | sc[1];
            sc += 2;
            s->pad2 = k_ai_reaction_pad_masks[*sc++];
            SET_MODE(s, 2);
            break;
        case 3:
            if (ai_roll_chance(s, k_ai_reaction_script_chances)) {
                s->st[0] = 1;
                s->st[1] = 0;
                s->st[2] = 0;
                s->st[3] = 0;
            } else {
                more = 1;
            }
            break;
        case 5:
            if (ai_roll_chance(s, k_ai_reaction_chances_by_dist[s->dist])) {
                s->st[0] = 1;
                s->st[1] = 0;
                s->st[2] = 0;
                s->st[3] = 0;
            } else {
                s->st[0] = 0;
                s->st[1] = 0;
                s->st[2] = 0;
                s->st[3] = 0;
                s->flags = 0;
                s->busy = 0;
            }
            break;
        case 4:
            s->timer = *sc++;
            s->range = *sc++;
            SET_MODE(s, 3);
            break;
        case 6:
            SET_MODE(s, 4);
            break;
        case 7:
            s->busy = 1;
            more = 1;
            break;
        case 8:
            s->busy = 0;
            more = 1;
            break;
        case 9:
            s->flags = 0;
            s->busy = 0;
            more = 1;
            break;
        default:
            s->st[0] = 0;
            s->st[1] = 0;
            s->st[2] = 0;
            s->st[3] = 0;
            s->flags = 0;
            s->busy = 0;
            break;
        }
    } while (more);
    s->script = sc;
}

void ai_slot_state0_update(React *s, Fighter *p)
{
    switch (s->st[1]) {
    case 0:
        s->st[1]++;
        s->script = k_ai_state0_script_wait;
    case 1:
        s->st[1]++;
        if (ai_select_script_row_by_health(s, p)) {
            s->script = k_ai_state0_script_wait;
        }
        ai_run_reaction_script(s);
        break;
    case 2:
        k_ai_slot_state0_handlers[s->mode](s, p);
        break;
    }
}

void ai_slot_state1_update(React *s, Fighter *p)
{
    signed char d;

    switch (s->st[1]) {
    case 0:
        s->st[1]++;
        ai_select_variant_script(s, p);
    case 1:
        s->st[1]++;
        if (ai_select_script_row_by_health(s, p)) {
            ai_select_variant_script(s, p);
        }
        d = ai_dist_class(p);
        if (s->dist == 4) {
            if (d < 4) {
                ai_select_variant_script(s, p);
            }
        } else if (s->dist == 5) {
            if (d < 5) {
                ai_select_variant_script(s, p);
            }
        } else if (s->dist < d) {
            ai_select_variant_script(s, p);
        }
        ai_run_reaction_script(s);
        break;
    case 2:
        k_ai_slot_state0_handlers[s->mode](s, p);
        break;
    }
}

void ai_slot_state2_update(React *s, Fighter *p)
{
    switch (s->st[1]) {
    case 0:
        s->st[1]++;
    case 1:
        s->st[1]++;
        ai_run_reaction_script(s);
        break;
    case 2:
        k_ai_slot_state0_handlers[s->mode](s, p);
        break;
    }
}

void ai_update_slot(Fighter *p)
{
    React *s;

    if (game_is_battle_active() && p->hitstop == 0) {
        s = &g_ai_react_slots[p->slot];
        p->held = 0;
        p->pressed = 0;
        p->f7204 = 0;
        ai_pick_reaction(s, p);
        if (0U) {
            p = 0;
        }
        k_ai_slot_update_handlers[s->st[0]](s, p);
    }
}
