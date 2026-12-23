/* @unit 0c0b30c8-0c0b33fc -macsave=1 -extra=a=400 */
#include "game/game.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
typedef struct {
    char m[4];
} ModelBank;
extern char g_res_stage_b[];
typedef struct {
    signed char type;
    char p1[12];
} SpawnRec;
extern StagePos g_stage_obj_pos_tbl[10];
extern signed char g_stage_id;
extern signed char k_stage_gimmick_27_part_counts[];
extern signed char *k_stage_gimmick_27_part_ids[];
extern Vec3 k_gimmick_27_scale;
extern Vec3 k_gimmick_27_pos;
extern signed char k_stage_gimmick_27_debris_counts[];
extern SpawnRec *k_stage_gimmick_27_debris[];
extern int game_is_any_player_down(void);
extern void stage_obj_load_layout_pos(GameObject *);
extern void snd_play_stage_obj_se(int, int, int);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void fx_spawn_burst_sprites(signed char);
extern void stage_spawn_type01(StageRec *);
extern void stage_spawn_type02(StageRec *);
void stage_gimmick_27_update(GameObject *o);
void stage_gimmick_27_idle_noop(GameObject *o);
void stage_gimmick_27_crack(GameObject *o);
void stage_gimmick_27_break(GameObject *o);

void stage_gimmick_27_spawn(StageRec *rec)
{
    GameObject *o;
    int i;
    char n;

    n = rec->f1;
    if ((o = obj_create(2, 1, k_stage_gimmick_27_part_counts[n], 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_27_update;
        o->kind = 12;
        o->f30e = n;
        o->mode = 0;
        o->rec = rec;
        o->f30e = n;
        o->special_flag = 1;
        o->f2da = 1;
        o->f315 = 3;
        o->hit_b = rec->hit_b;
        o->hit_on[0] = 1;
        stage_obj_load_layout_pos(o);
        o->scale = k_gimmick_27_scale;
        for (i = 0; i < k_stage_gimmick_27_part_counts[n]; i++) {
            obj_part_set_model(o->part[i], &(*(ModelBank *)g_res_stage_b), k_stage_gimmick_27_part_ids[n][i]);
            o->part[i]->active = 1;
            o->part[i]->flags = 5;
            o->part[i]->pos = g_stage_obj_pos_tbl[g_stage_id].pos[k_stage_gimmick_27_part_ids[n][i]];
            o->part[i]->rot = g_stage_obj_pos_tbl[g_stage_id].rot[k_stage_gimmick_27_part_ids[n][i]];
            o->part[i]->pos.x -= o->pos.x;
            o->part[i]->pos.y -= o->pos.y;
            o->part[i]->pos.z -= o->pos.z;
        }
        o->part[2]->active = 0;
        o->part[2]->pos = k_gimmick_27_pos;
    }
}

void stage_gimmick_27_update(GameObject *o)
{
    if (game_is_any_player_down()) {
        obj_destroy(o);
        return;
    }
    switch (o->mode) {
    case 0:
        stage_gimmick_27_idle_noop(o);
        break;
    case 1:
        stage_gimmick_27_crack(o);
        break;
    case 2:
        stage_gimmick_27_break(o);
        break;
    }
}

void stage_gimmick_27_idle_noop(GameObject *o)
{
}

void stage_gimmick_27_crack(GameObject *o)
{
    o->mode = 0;
    o->part[1]->active = 0;
    o->part[2]->active = 1;
    snd_play_stage_obj_se(g_stage_id, o->slot, 2);
    fx_spawn_hit_effect(&o->hit_pos, &o->rot, 2, 1);
}

void stage_gimmick_27_break(GameObject *o)
{
    SpawnRec *r;
    int i;

    fx_spawn_burst_sprites(o->f30e);
    o->hit_on[2] = 1;
    o->hit_on[1] = 1;
    for (i = 0; i < k_stage_gimmick_27_debris_counts[o->f30e]; i++) {
        r = &k_stage_gimmick_27_debris[o->f30e][i];
        switch (r->type) {
        case 1:
            stage_spawn_type01((StageRec *)r);
            break;
        case 2:
            stage_spawn_type02((StageRec *)r);
            break;
        }
    }
    obj_destroy(o);
}
