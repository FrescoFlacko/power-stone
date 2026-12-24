/* @unit 0c0b30c8-0c0b33fc -macsave=1 -extra=a=400 */
/* Gimmick 27: walls that crack and break and may hide objects. */
#include "game/game.h"
#include "../include/ps1_constants.h"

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

/* Gimmick 27: creates wall `f1` of the layout record, whole and cracked models as parts. */
void stage_gimmick_27_spawn(StageRec *rec)
{
    GameObject *obj;
    int i;
    char variant;

    variant = rec->variant;
    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, k_stage_gimmick_27_part_counts[variant], 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_27_update;
        obj->kind = 12;
        obj->variant = variant;
        obj->mode = 0;
        obj->rec = rec;
        obj->variant = variant;
        obj->special_flag = PUSH_FIXED;
        obj->slide_off = 1;
        obj->f315 = 3;
        obj->hit_b = rec->hit_b;
        obj->hit_on[0] = 1;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_gimmick_27_scale;
        for (i = 0; i < k_stage_gimmick_27_part_counts[variant]; i++) {
            obj_part_set_model(obj->part[i], &(*(ModelBank *)g_res_stage_b),
                               k_stage_gimmick_27_part_ids[variant][i]);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS | DRAW_ROT_Y;
            obj->part[i]->pos =
                g_stage_obj_pos_tbl[g_stage_id].pos[k_stage_gimmick_27_part_ids[variant][i]];
            obj->part[i]->rot =
                g_stage_obj_pos_tbl[g_stage_id].rot[k_stage_gimmick_27_part_ids[variant][i]];
            obj->part[i]->pos.x -= obj->pos.x;
            obj->part[i]->pos.y -= obj->pos.y;
            obj->part[i]->pos.z -= obj->pos.z;
        }
        obj->part[2]->active = 0;
        obj->part[2]->pos = k_gimmick_27_pos;
    }
}

/* Gimmick 27: mode dispatcher. Disappears when a fighter is defeated. */
void stage_gimmick_27_update(GameObject *obj)
{
    if (game_is_any_player_down()) {
        obj_destroy(obj);
        return;
    }
    switch (obj->mode) {
    case 0:
        stage_gimmick_27_idle_noop(obj);
        break;
    case 1:
        stage_gimmick_27_crack(obj);
        break;
    case 2:
        stage_gimmick_27_break(obj);
        break;
    }
}

/* Gimmick 27: nothing to do. */
void stage_gimmick_27_idle_noop(GameObject *obj)
{
}

/* Gimmick 27: the first hits show the cracked model. */
void stage_gimmick_27_crack(GameObject *obj)
{
    obj->mode = 0;
    obj->part[1]->active = 0;
    obj->part[2]->active = 1;
    snd_play_stage_obj_se(g_stage_id, obj->slot, 2);
    fx_spawn_hit_effect(&obj->hit_pos, &obj->rot, 2, 1);
}

/* Gimmick 27: bursts and leaves the objects of its list on the stage. */
void stage_gimmick_27_break(GameObject *obj)
{
    SpawnRec *rec;
    int i;

    fx_spawn_burst_sprites(obj->variant);
    obj->hit_on[2] = 1;
    obj->hit_on[1] = 1;
    for (i = 0; i < k_stage_gimmick_27_debris_counts[obj->variant]; i++) {
        rec = &k_stage_gimmick_27_debris[obj->variant][i];
        switch (rec->type) {
        case 1:
            stage_spawn_type01((StageRec *)rec);
            break;
        case 2:
            stage_spawn_type02((StageRec *)rec);
            break;
        }
    }
    obj_destroy(obj);
}
