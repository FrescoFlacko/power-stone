/* @unit 0c0af000-0c0af23c -extra=a=400 */
/* Stage objects of type 4: things that hang above the stage. A fighter can swing on them (OBJ_KIND_SWING). */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
extern void stage_obj_load_layout_pos(GameObject *);
extern void stage_obj_on_break(GameObject *);
extern void fx_spawn_thrown_item_kind(Vec3 *, int);
extern void snd_play_stage_obj_se(int, int, int);

/* Stage object type 4: turns subtype 1 in mode 0 */
void stage_type04_mode_00_spin(GameObject *obj)
{
    switch (obj->variant) {
    case 1:
        obj->rot.y = (unsigned short)(obj->rot.y + 0x16C);
        break;
    }
}

/* Stage object type 4: comes loose. It shakes for 20 frames, falls with an attack and breaks; subtype 2 holds an
   item. */
void stage_type04_mode_19(GameObject *obj)
{
    int stage;

    switch (obj->state) {
    case 0:
        if (obj->timer / 2 % 2)
            obj->pos.x += 5.0f;
        else
            obj->pos.x -= 5.0f;
        if (++obj->timer >= 20) {
            obj->state++;
            obj->timer = 0;
            obj->vel.y = 0.0f;
            obj->acc.y = -1.0f;
            obj->slot = obj->owner->slot;
            obj->hit_on[0] = 0;
            stage = g_stage_id;
            switch (obj->variant) {
            case 1:
                snd_play_stage_obj_se(stage, obj->slot, 2);
                break;
            case 4:
                snd_play_stage_obj_se(stage, obj->slot, 2);
                break;
            }
        }
        break;
    case 1:
        if (obj->nwalls) {
            stage_obj_on_break(obj);
            if (obj->variant == 2)
                fx_spawn_thrown_item_kind(&obj->pos, 1);
            obj->state++;
            return;
        }
        obj->pos.y += obj->vel.y;
        obj->vel.y += obj->acc.y;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Stage object type 4: mode dispatcher. */
void stage_type04_update(GameObject *obj)
{
    switch (obj->mode) {
    case OBJ_MODE_FREE:
        stage_type04_mode_00_spin(obj);
        break;
    case OBJ_MODE_COMES_LOOSE:
        stage_type04_mode_19(obj);
        break;
    }
}

/* Creates one from its layout record. */
void stage_spawn_type04(StageRec *rec)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_Y;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->mode = OBJ_MODE_FREE;
        obj->update = stage_type04_update;
        obj->kind = 4;
        obj->rec = rec;
        obj->variant = rec->variant;
        obj->special_flag = PUSH_OFF;
        obj->slide_off = 1;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->rec_index = rec->rec_index;
        obj_set_record(obj, rec->rec_index);
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        stage_obj_load_layout_pos(obj);
        obj->scale = k_stage_spawn_type04_scale;
        obj_part_set_model(obj->part[0], g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS;
    }
}
