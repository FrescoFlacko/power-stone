/* @unit 0c0cc074-0c0ccefc -extra=a=400 -macsave=1 */
/* The item director: decides when, where and what appears on the stage, one item every 300 frames at most. There
   are three spawn spots per stage. Queued power stones come first, otherwise a chest is created with an item from
   the list of the current step. */
#define OWN_g_cam_records
#define OWN_g_game_state
#define OWN_g_item_state
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#define OWN_g_stage_id
#include "game/globals.h"
#include "../include/ps1_constants.h"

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

/* Resets the item director and creates the first power stones */
void item_director_init(void)
{
    int i, j, index;

    g_item_state.active = 1;
    g_item_state.state = 0;
    g_item_state.sub = 0;
    g_item_state.f0a = 0;
    g_item_state.f0b = 0;
    g_item_state.kind_index = 0;
    for (i = 0; i < 3; i++)
        g_item_state.slots[i] = 0;
    g_item_state.spot_used = 0;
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
    index = 0;
    g_item_state.f2e8 = g_res_stage_a.tab[index++];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++)
            g_item_state.f2ec[i][j] = g_res_stage_a.tab[index++];
    }
    g_item_state.f30c = g_res_stage_a.tab[index];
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

/* Number of spawn spots without an item. */
int item_director_count_free_slots(void)
{
    signed char i;
    int count;

    count = 0;
    for (i = 0; i < 3; i++) {
        if (g_item_state.slots[i] == 0)
            count++;
    }
    return count;
}

/* Returns the slot of the fighter with less health (mode 0) or with more (mode 1); chance decides when both are
   equal. */
int item_director_roll_variant(char mode)
{
    int variant;

    if (g_players[0].hp < g_players[1].hp)
        variant = 0;
    else if (g_players[0].hp > g_players[1].hp)
        variant = 1;
    else
        variant = math_rand_next() % 2;
    if (mode == 1)
        variant = 1 - variant;
    return variant;
}

/* Chooses the spawn spot by the number of free ones: the only one, the best of two, or the best of all. */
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

/* First free spot. */
int item_find_empty_spot(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (g_item_state.slots[i] == 0)
            return i;
    }
}

/* With two free spots: the first item goes far away from both, later ones near the weaker fighter. */
int item_pick_free_spot(void)
{
    if (g_item_state.spot_used == 0)
        return item_pick_farthest_free_spot();
    else
        return item_pick_nearest_free_spot();
}

/* Sorts the spots by the sum of the distances to both fighters and takes the farthest free one. */
int item_pick_farthest_free_spot(void)
{
    Rank ranks[3];
    Rank swap;
    int i, j;

    for (i = 0; i < 3; i++) {
        ranks[i].idx = i;
        ranks[i].dist = 0.0f;
        for (j = 0; j < 2; j++)
            ranks[i].dist += math_vec3_distance(&g_players[j].pos,
                                                &k_item_spawn_spots[g_game_state.stage][i].pos);
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (ranks[i].dist < ranks[j].dist) {
                swap = ranks[i];
                ranks[i] = ranks[j];
                ranks[j] = swap;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_item_state.slots[ranks[i].idx] == 0)
            return ranks[i].idx;
    }
}

/* Sorts the spots by the distance to the fighter with less health and takes the nearest free one, but not the one
   that was used last. */
int item_pick_nearest_free_spot(void)
{
    Rank ranks[3];
    Rank swap;
    signed char i, j;
    signed char who;

    who = item_director_roll_variant(0);
    for (i = 0; i < 3; i++) {
        ranks[i].dist =
            math_vec3_distance(&g_players[who].pos, &k_item_spawn_spots[g_game_state.stage][i].pos);
        ranks[i].idx = i;
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (ranks[i].dist > ranks[j].dist) {
                swap = ranks[i];
                ranks[i] = ranks[j];
                ranks[j] = swap;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (!g_item_state.slots[ranks[i].idx] && ranks[i].idx != g_item_state.last_spot)
            return ranks[i].idx;
    }
}

/* The same choice with all spots free. */
int item_pick_spot(void)
{
    if (g_item_state.spot_used == 0)
        return item_pick_farthest_spot();
    else
        return item_pick_nearest_other_spot();
}

/* The spot farthest from both fighters. */
int item_pick_farthest_spot(void)
{
    float dists[3];
    float best;
    int i, j, k;

    for (i = 0; i < 3; i++) {
        dists[i] = 0.0f;
        for (j = 0; j < 2; j++)
            dists[i] += math_vec3_distance(&g_players[j].pos,
                                           &k_item_spawn_spots[g_game_state.stage][i].pos);
    }
    k = 0;
    best = 0.0f;
    for (i = 0; i < 3; i++) {
        if (dists[i] > best) {
            best = dists[i];
            k = i;
        }
    }
    return k;
}

/* Of the two spots that were not used last, the one nearer to the fighter with more health. */
int item_pick_nearest_other_spot(void)
{
    int spot_a, spot_b;
    signed char who;
    float dist_a, dist_b;

    switch (g_item_state.last_spot) {
    case 0:
        spot_a = 1;
        spot_b = 2;
        break;
    case 1:
        spot_a = 0;
        spot_b = 2;
        break;
    case 2:
        spot_a = 0;
        spot_b = 1;
        break;
    }
    who = item_director_roll_variant(1);
    dist_a = math_vec3_distance(&g_players[who].pos,
                                &k_item_spawn_spots[g_game_state.stage][spot_a].pos);
    dist_b = math_vec3_distance(&g_players[who].pos,
                                &k_item_spawn_spots[g_game_state.stage][spot_b].pos);
    if (dist_a < dist_b)
        return spot_a;
    else
        return spot_b;
}

/* Item for step `idx` of the ten-step list. The list names a set, chance names the kind in it; set 3 holds the
   items that must be unlocked and falls back on the pickups 15 to 17. Fights with Kraken have their own sets. */
signed char item_director_pick_kind(char idx)
{
    signed char k;
    KindSet *set;
    signed char roll;
    signed char picked;

    if (g_save_options.f14 == 0)
        k = k_item_kind_set_picks_locked[idx];
    else
        k = k_item_kind_set_picks[idx];
    if (g_players[0].chara == CHARA_KRAKEN || g_players[1].chara == CHARA_KRAKEN)
        set = &k_item_kind_sets_kraken[k];
    else
        set = &k_item_kind_sets[k];
    if (k == 3) {
        roll = math_rand_next() % (g_save_options.f0 + 1);
        if (roll)
            picked = set->kinds[roll - 1];
        else
            picked = math_rand_next() % 3 + 15;
    } else {
        picked = set->kinds[math_rand_next() % set->count];
    }
    return picked;
}

/* Puts an item kind in front of the spawn queue */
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

/* Creates the power stone at the head of the queue, with a column of light, and moves the queue up. */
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

/* Runs once per frame during the fight. The phase sets spawn_now when it is time for something new. Two last bosses get
   nothing. */
void item_director_tick(void)
{
    signed char i;
    int spot;

    if (game_is_battle_active()) {
        if (!g_cam_split_flag)
            item_director_update_spot_order();
        if (g_players[0].chara == CHARA_VALGAS_BOSS && g_players[1].chara == CHARA_VALGAS_BOSS) {
        } else {
            g_item_state.spot_mode = item_director_count_free_slots();
            g_item_state.spawn_now = 0;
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
            if (g_item_state.spawn_now) {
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

/* Phase 0: the first item comes with the start of the fight. */
void item_director_phase0(void)
{
    if (g_game_state.mode[0] == MATCH_FIGHT) {
        g_item_state.state++;
        g_item_state.timer = 0;
        g_item_state.spawn_now = 1;
    }
}

/* Phase 1, after 300 frames: queues the power stones that are still missing. A fight against the last boss gets
   one stone more and the extra phase 2. */
void item_director_phase1(void)
{
    int i;

    if (++g_item_state.timer >= 300) {
        if (g_players[0].chara == CHARA_VALGAS_BOSS || g_players[1].chara == CHARA_VALGAS_BOSS) {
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
        g_item_state.spawn_now = 1;
    }
}

/* Phase 2: one more item, last boss only. */
void item_director_phase2(void)
{
    if (++g_item_state.timer >= 300) {
        g_item_state.state++;
        g_item_state.sub = 0;
        g_item_state.spawn_now = 1;
        g_item_state.timer = 0;
    }
}

/* Phase 3: one more item 300 frames later. */
void item_director_phase3(void)
{
    if (g_players[0].chara == CHARA_VALGAS_BOSS || g_players[1].chara == CHARA_VALGAS_BOSS) {
    }
    if (++g_item_state.timer >= 300) {
        g_item_state.state++;
        g_item_state.sub = 0;
        g_item_state.spawn_now = 1;
        g_item_state.timer = 0;
    }
}

/* Phase 4, for the rest of the round: a new item 300 frames after a spot has become free. */
void item_director_phase4(void)
{
    signed char spot;

    spot = g_item_state.spot_mode;
    switch (g_item_state.sub) {
    case 0:
        if (spot) {
            g_item_state.sub++;
            g_item_state.timer = 0;
        }
        break;
    case 1:
        if (spot) {
            if (++g_item_state.timer >= 300) {
                g_item_state.spawn_now = 1;
                g_item_state.sub = 0;
            }
        } else {
            g_item_state.sub = 0;
        }
        break;
    }
}

/* Returns the stage zone (0-8) of the camera */
int item_director_get_camera_zone(void)
{
    float *eye;
    CamRec *cam;
    float x, z;
    int zone;

    zone = 0;
    cam = (CamRec *)g_cam_records;
    cam = cam + 1;
    eye = &cam->pos.x;
    x = eye[0];
    z = eye[2];
    eye = &k_item_camera_zones[g_stage_id].x0;
    if (x < eye[0]) {
    } else if (x > eye[1]) {
        zone = 2;
    } else {
        zone = 1;
    }
    if (z < eye[2]) {
    } else if (z > eye[3]) {
        zone += 6;
    } else {
        zone += 3;
    }
    return zone;
}

/* Orders the four spawn spots by the camera zone */
void item_director_update_spot_order(void)
{
    int i;

    g_item_state.camera_zone = item_director_get_camera_zone();
    for (i = 0; i < 4; i++) {
        g_item_state.anim[i] = k_item_spot_order_by_zone[g_item_state.camera_zone][i];
    }
}

/* Spawns the two markers of objects in reach */
void item_spawn_target_markers(void)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos = k_item_spawn_target_markers_pos;
        obj->rot = k_item_spawn_target_markers_rot;
        obj->scale = k_item_spawn_target_markers_scale;
        obj->update = item_update_target_markers;
        for (i = 0; i < 2; i++) {
            part = obj->part[i];
            obj_part_set_model(part, &g_res_kyoutsuu, i + 1);
            part->flags = DRAW_POS;
        }
    }
}

/* Places each marker over the object in reach of its fighter */
void item_update_target_markers(GameObject *obj)
{
    GameObject *cur[2];
    int i;
    int k;
    Pair pair;

    pair = k_item_marker_model_pair;
    for (i = 0; i < 2; i++) {
        obj->part[i]->active = 0;
        cur[i] = g_obj_class_head[OBJ_CLASS_STAGE];
        while (cur[i] != 0) {
            if (cur[i]->touched[i] != 0) {
                k = cur[i]->kind;
                if (k == 1 || k == 2 || k == 3) {
                    if (cur[i]->mode == ITEM_MODE_FREE)
                        if (((int)cur[i]->attach_mtx) == 0) {
                            obj->part[i]->active = 1;
                            obj->part[i]->pos = cur[i]->pos;
                            obj->part[i]->pos.y = hit_get_body_top_or_bottom((Fighter *)cur[i], 1) +
                                                  (i ? 1.5f : 2.0f);
                            break;
                        }
                }
            }
            cur[i] = cur[i]->next;
        }
        if (obj->part[i]->active != 0)
            continue;
        cur[i] = g_obj_class_head[OBJ_CLASS_SHOT];
        while (cur[i] != 0) {
            if (cur[i]->touched[i] != 0)
                if (cur[i]->kind == 6)
                    if (cur[i]->mode == ITEM_MODE_FREE)
                        if (((int)cur[i]->attach_mtx) == 0) {
                            obj->part[i]->active = 1;
                            obj->part[i]->pos = cur[i]->pos;
                            obj->part[i]->pos.y = hit_get_body_top_or_bottom((Fighter *)cur[i], 1) +
                                                  (i ? 1.5f : 2.0f);
                            break;
                        }
            cur[i] = cur[i]->next;
        }
    }
    if (obj->part[0]->active && obj->part[1]->active)
        if (cur[0] == cur[1]) {
            obj->part[0]->active = (g_tick_counter / 10) % 2;
            obj->part[1]->active = 1 - obj->part[0]->active;
        }
}
