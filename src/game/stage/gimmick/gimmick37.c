/* @unit 0c0b5298-0c0b5420 -macsave=1 -extra=a=400 */

#include "game/game.h"

typedef struct {
    char pad00[12];
    Vec3 pos;
    char pad18[0xb0 - 0x18];
} CamRecordView;

typedef struct {
    char pad00[2];
    signed char f2;
} LayoutEntry;

typedef struct {
    CamRecordView c[2];
} CamWrap;

extern CamRecord g_cam_records[];
extern StagePos g_stage_obj_pos_tbl[16];
extern GameState g_game_state;
extern signed char g_cam_split_flag;
extern char g_res_stage_b[];
extern const Vec3 k_gimmick_37_scale;
extern float math_signed_sqrt(float x);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);

void stage_gimmick_37_update(GameObject *o);

void stage_gimmick_37_fade_near_camera(GameObject *o)
{
    float dx;
    float dz;
    float d;
    CamRecordView *c = &((CamWrap *)g_cam_records)[0].c[1];
    Vec3 *pos = &c->pos;

    dx = pos->x - o->pos.x;
    dz = pos->z - o->pos.z;
    d = math_signed_sqrt(dx * dx + dz * dz);
    if (d < 200.0f) {
        o->visible = 0;
    } else {
        d -= 200.0f;
        if (d < 400.0f) {
            o->flags |= 0x400;
            o->alpha = d / 400.0f;
        } else {
            o->flags &= 0xfbff;
        }
        o->visible = 1;
    }
}

void stage_gimmick_37_spawn(LayoutEntry *e)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->update = stage_gimmick_37_update;
        o->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[e->f2];
        o->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[e->f2];
        o->scale = k_gimmick_37_scale;
        part = o->part[0];
        obj_part_set_model(part, &(*(int *)g_res_stage_b), e->f2);
        part->active = 1;
        part->flags = 1;
    }
}

void stage_gimmick_37_update(GameObject *o)
{
    if (!g_cam_split_flag) {
        stage_gimmick_37_fade_near_camera(o);
    }
}
