/* @unit 0c0b4010-0c0b4494 -macsave=1 -extra=a=400 */
/* Gimmick 31: waving surfaces, such as cloth and water. */
#include "game/game.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
typedef struct {
    char m[4];
} ModelBank;
extern char g_res_stage_b[];
#define RND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
extern float math_rand_float(void);
extern StagePos g_stage_obj_pos_tbl[10];
extern GameState g_game_state;
#define ANG(d) ((int)((float)(d)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xFFFF)
extern void mdl_vtx_iter_begin(void *, void *);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_pos(Vec3 *v);
extern void mdl_vtx_set_pos(Vec3 *v);
extern float math_sin_angle16(int a);

/* Gimmick 31: moves the vertices of the model on a sine wave whose phase steps 30 degrees per vertex. The subtype
   sets axis and speed: 0 waves in height, 1 and 3 along Z, wider toward the free end, 2 along X. The first frame
   flattens that axis. */
void stage_gimmick_31_update(GameObject *obj)
{
    void *model;
    Vec3 vertex;

    switch (obj->work_a) {
    case 0:
        switch (obj->state) {
        case 0:
            obj->state++;
            obj->timer = 0;
            mdl_vtx_iter_begin(model, model = ((void *)obj->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&vertex);
                vertex.y = 0.0f;
                mdl_vtx_set_pos(&vertex);
            }
            break;
        case 1:
            obj->count_a = 0;
            mdl_vtx_iter_begin(model, model = ((void *)obj->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&vertex);
                vertex.y = math_sin_angle16(ANG(obj->timer + obj->count_a)) * 25.0f;
                mdl_vtx_set_pos(&vertex);
                obj->count_a += 30;
            }
            obj->timer += 2;
            if (obj->timer >= 360)
                obj->timer = 0;
            break;
        }
        break;
    case 1:
        switch (obj->state) {
        case 0:
            obj->state++;
            obj->timer = 0;
            mdl_vtx_iter_begin(model, model = ((void *)obj->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&vertex);
                vertex.z = 0.0f;
                mdl_vtx_set_pos(&vertex);
            }
            break;
        case 1:
            obj->count_a = 0;
            mdl_vtx_iter_begin(model, model = ((void *)obj->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&vertex);
                vertex.z =
                    vertex.x * math_sin_angle16(ANG(obj->timer + obj->count_a)) * 0.049999997f;
                mdl_vtx_set_pos(&vertex);
                obj->count_a += 30;
            }
            obj->timer += 30;
            if (obj->timer >= 360)
                obj->timer = 0;
            break;
        }
        break;
    case 2:
        switch (obj->state) {
        case 0:
            obj->state++;
            obj->timer = 0;
            mdl_vtx_iter_begin(model, model = ((void *)obj->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&vertex);
                vertex.x = 0.0f;
                mdl_vtx_set_pos(&vertex);
            }
            break;
        case 1:
            obj->count_a = 0;
            mdl_vtx_iter_begin(model, model = ((void *)obj->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&vertex);
                vertex.x =
                    vertex.y * (math_sin_angle16(ANG(obj->timer + obj->count_a)) + 1.0f) * 0.01f;
                mdl_vtx_set_pos(&vertex);
                obj->count_a += 30;
            }
            obj->timer += 2;
            if (obj->timer >= 360)
                obj->timer = 0;
            break;
        }
        break;
    case 3:
        switch (obj->state) {
        case 0:
            obj->state++;
            obj->timer = 0;
            mdl_vtx_iter_begin(model, model = ((void *)obj->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&vertex);
                vertex.z = 0.0f;
                mdl_vtx_set_pos(&vertex);
            }
            break;
        case 1:
            obj->count_a = 0;
            mdl_vtx_iter_begin(model, model = ((void *)obj->part[0]->model));
            while (!mdl_vtx_iter_next()) {
                mdl_vtx_get_pos(&vertex);
                vertex.z = vertex.x * math_sin_angle16(ANG(obj->timer + obj->count_a)) * 0.03f;
                mdl_vtx_set_pos(&vertex);
                obj->count_a += 30;
            }
            obj->timer += 5;
            if (obj->timer >= 360)
                obj->timer = 0;
            break;
        }
        break;
    }
}

/* Gimmick 31: creates it. */
void stage_gimmick_31_spawn(StageRec *rec)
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
        obj->sub = 0;
        obj->work_a = rec->variant;
        obj->timer = 0;
        obj->count_a = 0;
        obj->count_b = 0;
        obj->update = stage_gimmick_31_update;
        obj->kind = 13;
        obj->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[rec->model];
        obj->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[rec->model];
        part = obj->part[0];
        obj_part_set_model(part, &g_res_stage_b, rec->model);
        part->active = 1;
        part->flags = DRAW_POS;
    }
}
