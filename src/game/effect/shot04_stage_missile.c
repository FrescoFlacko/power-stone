/* @unit 0c0b68b4-0c0b6a9c -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, sub, fa, fb, fc;
    char p0d[0x10 - 0x0D];
    void (*update)(Obj *);
    char p14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    char p60[0x6C - 0x60];
    char f6c[0xEC - 0x6C];
    short timer, count_a, ff0, ff2;
    char pf4[0x101 - 0xF4];
    signed char hit_a;
    unsigned char hit_b, f103, f104, hit_on_a, hit_on_b, hit_on_c, f108;
    char p109[0x118 - 0x109];
    int f118;
    char p11c[0x2D9 - 0x11C];
    signed char f2d9, f2da;
    char p2db[0x2E0 - 0x2DB];
    ObjPart *part[10];
    void *cfg;
    char p30c[0x314 - 0x30C];
    signed char f314;
};
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int game_should_end_effects(void);
extern signed char hit_has_any_contact(GameObject *);
extern void fx_spawn_with_params(Vec3 *pos, float a, float b, float c, float d);
extern void fx_spawn_03(Vec3 *, signed char, int, float);
extern void obj_set_record(GameObject *, int);
extern void snd_play_stage_obj_se(int stage, int a, int b);
extern void math_vec3_accumulate(Vec3 *a, Vec3 *b);
void fx_update_04(Obj *o);

/* Fires a missile from the stage (shot 4) with hit record 58. k picks its acceleration from a
   table. */
void fx_spawn_04(Vec3 *pos, char k)
{
    Obj *obj;
    ObjPart *part;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->id = 2;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->phase = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = fx_update_04;
        obj->pos = *pos;
        obj->rot = k_fx_spawn_04_rot;
        obj->scale = k_fx_spawn_04_scale;
        obj->vel.x = -20.0f;
        obj->vel.y = 5.0f;
        obj->vel.z = 0.0f;
        obj->acc = k_fx_spawn_04_acc[k];
        obj->hit_a = 39;
        obj->hit_b = (signed char)161;
        obj->hit_on_a = 1;
        obj->hit_on_b = 1;
        obj_set_record((GameObject *)obj, 58);
        part = obj->part[0];
        obj_part_set_model(part, g_res_stage_b, 7);
        part->active = 1;
        part->flags = DRAW_POS_ROT;
    }
}

/* Flies the missile with its launch flash and sound, and sets off a blast (shot 3) when it hits
   something. */
void fx_update_04(Obj *obj)
{
    if (game_should_end_effects()) {
        obj_destroy((GameObject *)obj);
        return;
    }
    switch (obj->phase) {
    case 0:
        obj->phase++;
        fx_spawn_with_params(&obj->pos, 1.0f, 1.0f, 1.0f, 3.0f);
        snd_play_stage_obj_se(g_stage_id, 2, 2);
        break;
    case 1:
        if (hit_has_any_contact((GameObject *)obj)) {
            fx_spawn_03(&obj->pos, 2, 58, 0.29999998f);
            obj->phase++;
            return;
        }
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}
