/* @unit 0c09c974-0c09d544 -extra=a=400 */
/* Player contact helpers: linked-object placement, contact slot lookups, item pickup and step probes. */

#define OWN_hit_find_contact_direction
#define OWN_hit_find_interactable_contact
#define OWN_hit_probe_step_by_velocity
#define OWN_obj_place_linked_ahead
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
typedef struct {
    Vec3 a, b;
} Box;

struct Obj {
    signed char state;
    signed char f1;
    signed char kind; /* 02 */
    signed char id; /* 03 */
    signed char type; /* 04 */
    signed char f5[3];
    signed char hits; /* 08 */
    signed char f9;
    signed char fa[2];
    signed char live; /* 0c */
    signed char fd;
    signed char bit; /* 0e */
    signed char ff[13];
    Obj *link; /* 1c */
    float x, y, z; /* 20 */
    int ax, ay, az; /* 2c */
    float vx, vy, vz; /* 38 */
    int f44[143];
    void *slot_geo[5]; /* 280 */
    Obj *slot_obj[5]; /* 294 */
    signed char slot_count; /* 2a8 */
    signed char slot_kind[5]; /* 2a9 */
    signed char wall_kind[10]; /* 2ae */
    signed char wall_shape[8]; /* 2b8 */
    void *wall_geo[6]; /* 2c0 */
    signed char wall_count; /* 2d8 */
    signed char ghost; /* 2d9 */
    signed char f2da[50];
    signed char item; /* 30c */
    signed char taken; /* 30d */
    signed char f30e[2];
    signed char touched[2]; /* 310 */
    signed char f312[0x71BA - 0x312];
    signed char act; /* 71ba */
    signed char f71bb[0x71D4 - 0x71BB];
    short life; /* 71d4 */
    short life_max; /* 71d6 */
    short life_shown; /* 71d8 */
    signed char f71da[0x71ED - 0x71DA];
    signed char f71ed;
    signed char f71ee[3];
    signed char f71f1;
    signed char f71f2;
    signed char f71f3;
    short f71f4;
    signed char f71f6[0x7230 - 0x71F6];
    signed char gems; /* 7230 */
    signed char gem_bits; /* 7231 */
};


extern char hit_test_part_vs_slot(int a, char kind, float *s, void *geo, Obj *o);
extern char hit_dispatch_shape_pair(int a, char kind, float *s, void *geo);
extern float hit_get_volume_top(char kind, void *geo);

void obj_place_linked_ahead(Obj *o, char side, float d)
{
    if (side == 0) {
        o->link->x = o->x + d * math_cos_angle16(-o->ay + 0x14000);
        o->link->z = o->z + d * math_sin_angle16(-o->ay + 0x14000);
        o->link->y = o->y;
        o->link->ay = (unsigned short)(o->ay + 0x8000);
    } else {
        o->link->x = o->x + d * math_cos_angle16(-o->ay + 0x14000);
        o->link->z = o->z + d * math_sin_angle16(-o->ay + 0x14000);
        o->link->y = o->y;
        o->link->ay = o->ay;
    }
}

char hit_find_interactable_contact(Obj *o, char mode)
{
    signed char i;

    for (i = 0; i < o->slot_count; i++) {
        if (o->slot_obj[i] && o->slot_obj[i]->kind == 2) {
            if (obj_can_interact((GameObject *)o->slot_obj[i], mode, o->id))
                return i + 1;
        }
    }
    return 0;
}

char hit_find_contact_obj_of_type(Obj *o, char type)
{
    signed char i;

    for (i = 0; i < o->slot_count; i++) {
        if (o->slot_obj[i] && (o->slot_obj[i]->kind == 2 || o->slot_obj[i]->kind == 3)) {
            if (o->slot_obj[i]->type == type)
                return i + 1;
        }
    }
    return 0;
}

char hit_find_wall_entry_by_kind(Obj *o, char kind)
{
    signed char i;

    for (i = 0; i < o->wall_count; i++) {
        if (o->wall_kind[i] == kind)
            return i + 1;
    }
    return 0;
}

int pl_check_item_pickup(Obj *pl)
{
    signed char n;
    signed char k;
    Obj *it;
    int gain;

    if (game_is_battle_active() == 0)
        return 0;
    if (pl->type != 10 && !pl->f71f1 && !pl->f71f3 && !pl->f71f4 && pl->act != 23 && pl->gems < 3) {
        if ((n = hit_find_contact_obj_of_type(pl, 5)) != 0)
            if (pl->slot_obj[n - 1]->live)
                if (!pl->slot_obj[n - 1]->touched[1 - pl->id]) {
                    pl->slot_obj[n - 1]->hits++;
                    pl->slot_obj[n - 1]->f9 = 0;
                    pl->slot_obj[n - 1]->touched[pl->id] = 1;
                    pl->gems++;
                    pl->gem_bits |= 1 << pl->slot_obj[n - 1]->bit;
                    if (pl->gems < 3)
                        snd_play_se_indexed(pl->id == 0 ? 22 : 44);
                    if (game_is_battle_active() && pl->f71ed == 0)
                        g_pl_item_pickup_counts[pl->type]++;
                    return 1;
                }
    }
    if ((n = hit_find_contact_obj_of_type(pl, 6)) != 0) {
        it = pl->slot_obj[n - 1];
        if (it && it->taken == 0) {
            if ((k = it->item) == 15 || k == 16 || k == 17) {
                switch (it->item) {
                case 15:
                    gain = 95;
                    item_spawn_pickup_popup((GameObject *)pl, 1);
                    break;
                case 16:
                    gain = 47;
                    item_spawn_pickup_popup((GameObject *)pl, 1);
                    break;
                case 17:
                    gain = 23;
                    item_spawn_pickup_popup((GameObject *)pl, 1);
                    break;
                }
                pl->life += gain;
                if (pl->life > 240)
                    pl->life = 240;
                if (pl->life > pl->life_max)
                    pl->life_max = pl->life;
                if (pl->life > pl->life_shown)
                    pl->life_shown = pl->life;
                snd_play_side_se(pl->id, 54);
                obj_set_mode_owner((GameObject *)it, 21, pl->id);
            }
        }
    }
    return 0;
}

char hit_find_contact_direction(Obj *o)
{
    float s[6];
    int i;
    signed char d;

    hit_build_part_shape((Fighter *)o, &s[0]);
    for (i = 0; i < o->slot_count; i++) {
        if (o->slot_obj[i]->kind == 2)
            if (o->slot_kind[i] == 2)
                if (o->slot_obj[i]->taken == 0)
                    if (o->slot_obj[i]->ghost != 2) {
                        if ((d = hit_test_part_vs_slot(1, o->slot_kind[i], &s[0], o->slot_geo[i],
                                                       o->slot_obj[i])) >= 4)
                            return d;
                    }
    }
    for (i = 0; i < o->wall_count; i++) {
        if ((d = hit_dispatch_shape_pair(1, o->wall_shape[i], &s[0], o->wall_geo[i])) >= 4)
            return d;
    }
    return 0;
}

char hit_find_floor_obj_type1(Obj *o)
{
    float s[6];
    int i;

    hit_build_part_shape((Fighter *)o, &s[0]);
    for (i = 0; i < o->slot_count; i++) {
        if (o->slot_obj[i]->kind == 2 && o->slot_obj[i]->type == 1 && o->slot_obj[i]->ghost != 2) {
            if (hit_test_part_vs_slot(1, o->slot_kind[i], &s[0], o->slot_geo[i], o->slot_obj[i]) ==
                2)
                return i + 1;
        }
    }
    return 0;
}

int hit_is_blocked_behind(Obj *o)
{
    float s[6];
    int i;
    signed char want;

    hit_build_part_shape((Fighter *)o, (float *)&s);
    want = (unsigned short)(o->ay + 0xA000) / 0x4000 + 4;
    for (i = 0; i < o->wall_count; i++) {
        if (hit_dispatch_shape_pair(1, o->wall_shape[i], (float *)&s, o->wall_geo[i]) == want)
            return 1;
    }
    for (i = 0; i < o->slot_count; i++) {
        if (o->slot_obj[i]->kind == 2 && o->slot_obj[i]->ghost != 2) {
            if (hit_test_part_vs_slot(1, o->slot_kind[i], (float *)&s, o->slot_geo[i],
                                      o->slot_obj[i]) == want)
                return 1;
        }
    }
    return 0;
}

int hit_probe_step_two_lists(Obj *o, float limit, float *out)
{
    float s[6];
    int i;
    signed char want;
    signed char d;

    hit_build_part_shape((Fighter *)o, &s[0]);
    want = (unsigned short)(o->ay + 0x2000) / 0x4000 + 4;
    for (i = 0; i < o->wall_count; i++) {
        d = hit_dispatch_shape_pair(1, o->wall_shape[i], &s[0], o->wall_geo[i]);
        if (d == want || d == 8) {
            *out = hit_get_volume_top(o->wall_shape[i], o->wall_geo[i]) - o->y;
            if (*out > limit)
                return 1;
            else
                return 2;
        }
    }
    for (i = 0; i < o->slot_count; i++) {
        if (o->slot_obj[i]->kind == 2 && o->slot_obj[i]->ghost != 2) {
            if (hit_test_part_vs_slot(1, o->slot_kind[i], &s[0], o->slot_geo[i], o->slot_obj[i]) ==
                want) {
                *out = hit_get_body_top_or_bottom((Fighter *)o->slot_obj[i], 0) - o->y;
                if (*out > limit)
                    return 1;
                else
                    return 2;
            }
        }
    }
    return 0;
}

int hit_probe_step_by_velocity(Obj *o, float limit, float *out)
{
    float s[6];
    float best = 0.0f;
    float base;
    int ang;
    int i;
    signed char want;
    signed char d;

    hit_build_part_shape((Fighter *)o, (float *)&s);
    if (!o->vx)
        o->vx = 0.00001f;
    ang = math_atan_angle16(-o->vz / o->vx);
    if (o->vx < 0.0f)
        ang += 0x8000;
    ang = (unsigned short)(ang + 0x4000);
    want = (unsigned short)(ang + 0x2000) / 0x4000 + 4;
    base = s[1] - s[4];
    for (i = 0; i < o->wall_count; i++) {
        d = hit_dispatch_shape_pair(1, o->wall_shape[i], (float *)&s, o->wall_geo[i]);
        if (d == want || d == 8) {
            *out = hit_get_volume_top(o->wall_shape[i], o->wall_geo[i]) - base;
            if (*out > best)
                best = *out;
        }
    }
    for (i = 0; i < o->slot_count; i++) {
        if (o->slot_obj[i]->kind == 2 && o->slot_obj[i]->ghost != 2) {
            if (obj_can_interact((GameObject *)o->slot_obj[i], 0, o->id) == 0)
                return 1;
            else if (hit_test_part_vs_slot(1, o->slot_kind[i], (float *)&s, o->slot_geo[i],
                                           o->slot_obj[i]) == want) {
                *out = hit_get_body_top_or_bottom((Fighter *)o->slot_obj[i], 0) - o->y;
                if (*out > best)
                    best = *out;
            }
        }
    }
    if (best) {
        if (best > limit)
            return 1;
        return 2;
    }
    return 0;
}

int hit_probe_step_list(Obj *o, float limit, float *out)
{
    float s[6];
    int i;
    signed char want;
    signed char d;

    hit_build_part_shape((Fighter *)o, &s[0]);
    want = (unsigned short)(o->ay + 0x2000) / 0x4000 + 4;
    for (i = 0; i < o->wall_count; i++) {
        d = hit_dispatch_shape_pair(1, o->wall_shape[i], &s[0], o->wall_geo[i]);
        if (d == want || d == 8) {
            *out = hit_get_volume_top(o->wall_shape[i], o->wall_geo[i]) - o->y;
            if (*out > limit)
                return 1;
            else
                return 2;
        }
    }
    return 0;
}

int hit_probe_step_first(Obj *o, float limit, float *out)
{
    float s[6];
    int i;
    signed char want;
    signed char d;

    hit_build_part_shape((Fighter *)o, &s[0]);
    want = (unsigned short)(o->ay + 0x2000) / 0x4000 + 4;
    for (i = 0; i < o->wall_count; i++) {
        d = hit_dispatch_shape_pair(1, o->wall_shape[i], &s[0], o->wall_geo[i]);
        if (d == want || d == 8) {
            *out = hit_get_volume_top(o->wall_shape[i], o->wall_geo[i]) - o->y;
            if (*out > limit)
                return 1;
            else
                return 2;
        }
    }
    for (i = 0; i < o->slot_count; i++) {
        if (o->slot_obj[i]->kind == 2) {
            d = hit_test_part_vs_slot(1, o->slot_kind[i], &s[0], o->slot_geo[i], o->slot_obj[i]);
            if (d == want || d == 8) {
                *out = hit_get_body_top_or_bottom((Fighter *)o->slot_obj[i], 0) - o->y;
                if (*out > limit) {
                    if (obj_can_interact((GameObject *)o->slot_obj[i], 9, o->id))
                        return 1;
                } else {
                    if (obj_can_interact((GameObject *)o->slot_obj[i], 9, o->id))
                        return 2;
                }
            }
        }
    }
    return 0;
}
