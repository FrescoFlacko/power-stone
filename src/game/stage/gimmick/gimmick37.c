/* @unit 0c0b5298-0c0b5420 -macsave=1 -extra=a=400 */
/* Gimmick 37: decoration that fades when the camera comes close. */

#include "game/game.h"
#include "../include/ps1_constants.h"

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

/* Gimmick 37: fades when the camera is close */
void stage_gimmick_37_fade_near_camera(GameObject *obj)
{
    float dx;
    float dz;
    float dist;
    CamRecordView *cam = &((CamWrap *)g_cam_records)[0].c[1];
    Vec3 *pos = &cam->pos;

    dx = pos->x - obj->pos.x;
    dz = pos->z - obj->pos.z;
    dist = math_signed_sqrt(dx * dx + dz * dz);
    if (dist < 200.0f) {
        obj->visible = 0;
    } else {
        dist -= 200.0f;
        if (dist < 400.0f) {
            obj->flags |= DRAW_ALPHA;
            obj->alpha = dist / 400.0f;
        } else {
            obj->flags &= DRAW_ALPHA_OFF;
        }
        obj->visible = 1;
    }
}

/* Gimmick 37: creates it. */
void stage_gimmick_37_spawn(LayoutEntry *entry)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->update = stage_gimmick_37_update;
        obj->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[entry->f2];
        obj->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[entry->f2];
        obj->scale = k_gimmick_37_scale;
        part = obj->part[0];
        obj_part_set_model(part, &(*(int *)g_res_stage_b), entry->f2);
        part->active = 1;
        part->flags = DRAW_POS;
    }
}

/* Gimmick 37: fades, but not on a split screen with its two cameras. */
void stage_gimmick_37_update(GameObject *obj)
{
    if (!g_cam_split_flag) {
        stage_gimmick_37_fade_near_camera(obj);
    }
}
