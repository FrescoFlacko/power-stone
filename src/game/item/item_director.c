/* @unit 0c0cc074-0c0ccefc -extra=a=400 -macsave=1 */
#define OWN_g_cam_records
#define OWN_g_game_state
#define OWN_g_item_state
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#define OWN_g_stage_id
#include "game/globals.h"

typedef struct {
    Vec3 pos;
    Rot3 rot;
} Spot;
typedef struct {
    signed char f0;
    char p1[4];
    signed char f5; /* 0x05 */
    char p6[0x14 - 6];
    signed char f14; /* 0x14 */
    signed char f15; /* 0x15 */
} SaveOptionsView;
typedef struct {
    signed char *kinds;
    int count;
} KindSet;
typedef struct {
    signed char idx;
    float dist;
} Rank;
typedef struct {
    char p0[0xC];
    Vec3 pos;
    char p18[0xB0 - 0x18];
} CamRec;
typedef struct {
    float x0, x1, z0, z1;
} Area;
typedef struct {
    signed char a, b;
} Pair;
extern Fighter g_players[2];
extern ItemState g_item_state;
extern GameState g_game_state;
extern SaveOptionsView g_save_options;
extern Spot k_item_spawn_spots[11][3];
extern KindSet k_item_kind_sets[4];
extern KindSet k_item_kind_sets_kraken[4];
extern int math_rand_next(void);
extern float math_vec3_distance(Vec3 *a, Vec3 *b);
extern void obj_spawn_power_stone_at(Vec3 *pos, char kind, char slot);
extern void fx_spawn_item_ring_column(Vec3 *pos);
int item_find_empty_spot(void);
int item_pick_free_spot(void);
int item_pick_farthest_free_spot(void);
int item_pick_nearest_free_spot(void);
int item_pick_spot(void);
int item_pick_farthest_spot(void);
int item_pick_nearest_other_spot(void);
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern CamRecord g_cam_records[];
extern signed char g_stage_id;
extern Area k_item_camera_zones[];
extern Pair k_item_marker_model_pair;
extern int g_res_kyoutsuu;
extern float hit_get_body_top_or_bottom(Fighter *, int);
void item_update_target_markers(GameObject *o);
typedef struct {
    char p0[8];
    int *tab;
} StageRes;
extern StageRes g_res_stage_a;
extern GameObject *obj_spawn_power_stone_burst(char);
extern void stage_spawn_layout_objects(void);
extern void fx_spawn_perturbed_rows_both_players(void);
extern void snd_play_stage_obj_se(char stage, int a, int b);
extern int game_is_battle_active(void);
extern void item_create(signed char, signed char);
int item_director_count_free_slots(void);
void item_director_phase0(void);
void item_director_phase1(void);
void item_director_phase2(void);
void item_director_phase3(void);
void item_director_phase4(void);
void item_director_update_spot_order(void);
void item_spawn_target_markers(void);

void item_director_init(void)
{
    int i, j, n;

    g_item_state.active = 1;
    g_item_state.state = 0;
    g_item_state.sub = 0;
    g_item_state.f0a = 0;
    g_item_state.f0b = 0;
    g_item_state.kind_index = 0;
    for (i = 0; i < 3; i++)
        g_item_state.slots[i] = 0;
    g_item_state.f316 = 0;
    g_item_state.queued = 0;
    if (g_save_options.f5 >= 1 && g_save_options.f15 >= 1)
        g_item_state.count = g_save_options.f15 + 3;
    else
        g_item_state.count = 3;
    for (i = 0; i < g_item_state.count; i++) {
        g_item_state.queue[i] = 0;
        g_item_state.items[i] = 0;
    }
    if (g_item_state.count > 3) {
        for (i = 0; i < g_item_state.count; i++)
            g_item_state.items[i] = obj_spawn_power_stone_burst(0);
    } else {
        for (i = 0; i < 3; i++)
            g_item_state.items[i] = obj_spawn_power_stone_burst(i);
    }
    n = 0;
    g_item_state.f2e8 = g_res_stage_a.tab[n++];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++)
            g_item_state.f2ec[i][j] = g_res_stage_a.tab[n++];
    }
    g_item_state.f30c = g_res_stage_a.tab[n];
    item_spawn_target_markers();
    stage_spawn_layout_objects();
    if (g_game_state.stage == 7)
        fx_spawn_perturbed_rows_both_players();
    switch (g_game_state.stage) {
    case 0:
    case 3:
        snd_play_stage_obj_se(g_game_state.stage, 2, 6);
        break;
    case 4:
        snd_play_stage_obj_se(g_game_state.stage, 2, 4);
        snd_play_stage_obj_se(g_game_state.stage, 2, 6);
        break;
    case 7:
        snd_play_stage_obj_se(g_game_state.stage, 2, 2);
        break;
    case 8:
        snd_play_stage_obj_se(g_game_state.stage, 2, 5);
        break;
    }
}

int item_director_count_free_slots(void)
{
    signed char i;
    int n;

    n = 0;
    for (i = 0; i < 3; i++) {
        if (g_item_state.slots[i] == 0)
            n++;
    }
    return n;
}

int item_director_roll_variant(char mode)
{
    int r;

    if (g_players[0].hp < g_players[1].hp)
        r = 0;
    else if (g_players[0].hp > g_players[1].hp)
        r = 1;
    else
        r = math_rand_next() % 2;
    if (mode == 1)
        r = 1 - r;
    return r;
}

int item_director_pick_spot(void)
{
    switch (g_item_state.spot_mode) {
    case 1:
        return item_find_empty_spot();
    case 2:
        return item_pick_free_spot();
    case 3:
        return item_pick_spot();
    }
}

int item_find_empty_spot(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (g_item_state.slots[i] == 0)
            return i;
    }
}

int item_pick_free_spot(void)
{
    if (g_item_state.f316 == 0)
        return item_pick_farthest_free_spot();
    else
        return item_pick_nearest_free_spot();
}

int item_pick_farthest_free_spot(void)
{
    Rank e[3];
    Rank tmp;
    int i, j;

    for (i = 0; i < 3; i++) {
        e[i].idx = i;
        e[i].dist = 0.0f;
        for (j = 0; j < 2; j++)
            e[i].dist += math_vec3_distance(&g_players[j].pos, &k_item_spawn_spots[g_game_state.stage][i].pos);
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (e[i].dist < e[j].dist) {
                tmp = e[i];
                e[i] = e[j];
                e[j] = tmp;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_item_state.slots[e[i].idx] == 0)
            return e[i].idx;
    }
}

int item_pick_nearest_free_spot(void)
{
    Rank e[3];
    Rank tmp;
    signed char i, j;
    signed char who;

    who = item_director_roll_variant(0);
    for (i = 0; i < 3; i++) {
        e[i].dist = math_vec3_distance(&g_players[who].pos, &k_item_spawn_spots[g_game_state.stage][i].pos);
        e[i].idx = i;
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (e[i].dist > e[j].dist) {
                tmp = e[i];
                e[i] = e[j];
                e[j] = tmp;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (!g_item_state.slots[e[i].idx] && e[i].idx != g_item_state.f315)
            return e[i].idx;
    }
}

int item_pick_spot(void)
{
    if (g_item_state.f316 == 0)
        return item_pick_farthest_spot();
    else
        return item_pick_nearest_other_spot();
}

int item_pick_farthest_spot(void)
{
    float d[3];
    float m;
    int i, j, k;

    for (i = 0; i < 3; i++) {
        d[i] = 0.0f;
        for (j = 0; j < 2; j++)
            d[i] += math_vec3_distance(&g_players[j].pos, &k_item_spawn_spots[g_game_state.stage][i].pos);
    }
    k = 0;
    m = 0.0f;
    for (i = 0; i < 3; i++) {
        if (d[i] > m) {
            m = d[i];
            k = i;
        }
    }
    return k;
}

int item_pick_nearest_other_spot(void)
{
    int a, b;
    signed char who;
    float d0, d1;

    switch (g_item_state.f315) {
    case 0:
        a = 1;
        b = 2;
        break;
    case 1:
        a = 0;
        b = 2;
        break;
    case 2:
        a = 0;
        b = 1;
        break;
    }
    who = item_director_roll_variant(1);
    d0 = math_vec3_distance(&g_players[who].pos, &k_item_spawn_spots[g_game_state.stage][a].pos);
    d1 = math_vec3_distance(&g_players[who].pos, &k_item_spawn_spots[g_game_state.stage][b].pos);
    if (d0 < d1)
        return a;
    else
        return b;
}

signed char item_director_pick_kind(char idx)
{
    signed char k;
    KindSet *t;
    signed char r;
    signed char v;

    if (g_save_options.f14 == 0)
        k = k_item_kind_set_picks_locked[idx];
    else
        k = k_item_kind_set_picks[idx];
    if (g_players[0].chara == 8 || g_players[1].chara == 8)
        t = &k_item_kind_sets_kraken[k];
    else
        t = &k_item_kind_sets[k];
    if (k == 3) {
        r = math_rand_next() % (g_save_options.f0 + 1);
        if (r)
            v = t->kinds[r - 1];
        else
            v = math_rand_next() % 3 + 15;
    } else {
        v = t->kinds[math_rand_next() % t->count];
    }
    return v;
}

void item_director_queue_kind(char kind)
{
    g_item_state.timer = 0;
    g_item_state.queued++;
    g_item_state.queue[4] = g_item_state.queue[3];
    g_item_state.queue[3] = g_item_state.queue[2];
    g_item_state.queue[2] = g_item_state.queue[1];
    g_item_state.queue[1] = g_item_state.queue[0];
    g_item_state.queue[0] = kind;
}

void item_director_spawn_queued(char slot)
{
    Vec3 pos;

    pos = k_item_spawn_spots[g_game_state.stage][slot].pos;
    obj_spawn_power_stone_at(&pos, g_item_state.queue[0], slot);
    g_item_state.queued--;
    g_item_state.queue[0] = g_item_state.queue[1];
    g_item_state.queue[1] = g_item_state.queue[2];
    g_item_state.queue[2] = g_item_state.queue[3];
    g_item_state.queue[3] = g_item_state.queue[4];
    pos.y -= 40.0f;
    fx_spawn_item_ring_column(&pos);
}

void item_director_tick(void)
{
    signed char i;
    int spot;

    if (game_is_battle_active()) {
        if (!g_cam_split_flag)
            item_director_update_spot_order();
        if (g_players[0].chara == 10 && g_players[1].chara == 10) {
        } else {
            g_item_state.spot_mode = item_director_count_free_slots();
            g_item_state.f314 = 0;
            switch (g_item_state.state) {
            case 0:
                item_director_phase0();
                break;
            case 1:
                item_director_phase1();
                break;
            case 2:
                item_director_phase2();
                break;
            case 3:
                item_director_phase3();
                break;
            case 4:
                item_director_phase4();
                break;
            }
            if (g_item_state.f314) {
                spot = item_director_pick_spot();
                if (g_item_state.queued) {
                    item_director_spawn_queued(spot);
                } else {
                    item_create(spot, item_director_pick_kind(g_item_state.kind_index));
                    if (++g_item_state.kind_index >= 10)
                        g_item_state.kind_index = 0;
                }
            }
        }
        for (i = 0; i < 3; i++)
            g_item_state.slots[i] = 0;
    }
}

void item_director_phase0(void)
{
    if (g_game_state.mode[0] == 3) {
        g_item_state.state++;
        g_item_state.timer = 0;
        g_item_state.f314 = 1;
    }
}

void item_director_phase1(void)
{
    int i;

    if (++g_item_state.timer >= 300) {
        if (g_players[0].chara == 10 || g_players[1].chara == 10) {
            if (g_item_state.count > 3) {
                for (i = 0; i < g_item_state.count - 1; i++)
                    item_director_queue_kind(0);
            } else {
                item_director_queue_kind(1);
                item_director_queue_kind(2);
            }
            g_item_state.state++;
        } else {
            if (g_item_state.count > 3) {
                for (i = 0; i < g_item_state.count - 2; i++)
                    item_director_queue_kind(0);
            } else {
                item_director_queue_kind(2);
            }
            g_item_state.state += 2;
        }
        g_item_state.f314 = 1;
    }
}

void item_director_phase2(void)
{
    if (++g_item_state.timer >= 300) {
        g_item_state.state++;
        g_item_state.sub = 0;
        g_item_state.f314 = 1;
        g_item_state.timer = 0;
    }
}

void item_director_phase3(void)
{
    if (g_players[0].chara == 10 || g_players[1].chara == 10) {
    }
    if (++g_item_state.timer >= 300) {
        g_item_state.state++;
        g_item_state.sub = 0;
        g_item_state.f314 = 1;
        g_item_state.timer = 0;
    }
}

void item_director_phase4(void)
{
    signed char n;

    n = g_item_state.spot_mode;
    switch (g_item_state.sub) {
    case 0:
        if (n) {
            g_item_state.sub++;
            g_item_state.timer = 0;
        }
        break;
    case 1:
        if (n) {
            if (++g_item_state.timer >= 300) {
                g_item_state.f314 = 1;
                g_item_state.sub = 0;
            }
        } else {
            g_item_state.sub = 0;
        }
        break;
    }
}

int item_director_get_camera_zone(void)
{
    float *q;
    CamRec *c;
    float x, z;
    int n;

    n = 0;
    c = (CamRec *)g_cam_records;
    c = c + 1;
    q = &c->pos.x;
    x = q[0];
    z = q[2];
    q = &k_item_camera_zones[g_stage_id].x0;
    if (x < q[0]) {
    } else if (x > q[1]) {
        n = 2;
    } else {
        n = 1;
    }
    if (z < q[2]) {
    } else if (z > q[3]) {
        n += 6;
    } else {
        n += 3;
    }
    return n;
}

void item_director_update_spot_order(void)
{
    int i;

    g_item_state.f2e1 = item_director_get_camera_zone();
    for (i = 0; i < 4; i++) {
        g_item_state.anim[i] = k_item_spot_order_by_zone[g_item_state.f2e1][i];
    }
}

void item_spawn_target_markers(void)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->pos = k_item_spawn_target_markers_pos;
        o->rot = k_item_spawn_target_markers_rot;
        o->scale = k_item_spawn_target_markers_scale;
        o->update = item_update_target_markers;
        for (i = 0; i < 2; i++) {
            p = o->part[i];
            obj_part_set_model(p, &g_res_kyoutsuu, i + 1);
            p->flags = 1;
        }
    }
}

void item_update_target_markers(GameObject *o)
{
    GameObject *cur[2];
    int i;
    int k;
    Pair pair;

    pair = k_item_marker_model_pair;
    for (i = 0; i < 2; i++) {
        o->part[i]->active = 0;
        cur[i] = g_obj_class_head[2];
        while (cur[i] != 0) {
            if (cur[i]->touched[i] != 0) {
                k = cur[i]->kind;
                if (k == 1 || k == 2 || k == 3) {
                    if (cur[i]->mode == 0)
                        if (((int)cur[i]->attach_mtx) == 0) {
                            o->part[i]->active = 1;
                            o->part[i]->pos = cur[i]->pos;
                            o->part[i]->pos.y =
                                hit_get_body_top_or_bottom((Fighter *)cur[i], 1) + (i ? 1.5f : 2.0f);
                            break;
                        }
                }
            }
            cur[i] = cur[i]->next;
        }
        if (o->part[i]->active != 0)
            continue;
        cur[i] = g_obj_class_head[3];
        while (cur[i] != 0) {
            if (cur[i]->touched[i] != 0)
                if (cur[i]->kind == 6)
                    if (cur[i]->mode == 0)
                        if (((int)cur[i]->attach_mtx) == 0) {
                            o->part[i]->active = 1;
                            o->part[i]->pos = cur[i]->pos;
                            o->part[i]->pos.y =
                                hit_get_body_top_or_bottom((Fighter *)cur[i], 1) + (i ? 1.5f : 2.0f);
                            break;
                        }
            cur[i] = cur[i]->next;
        }
    }
    if (o->part[0]->active && o->part[1]->active)
        if (cur[0] == cur[1]) {
            o->part[0]->active = (g_tick_counter / 10) % 2;
            o->part[1]->active = 1 - o->part[0]->active;
        }
}
