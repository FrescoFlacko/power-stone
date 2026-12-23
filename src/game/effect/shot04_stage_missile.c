/* @unit 0c0b68b4-0c0b6a9c -extra=a=400 */
#include "game/globals.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, f9, fa, fb, fc;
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
    short fec, fee, ff0, ff2;
    char pf4[0x101 - 0xF4];
    signed char f101;
    unsigned char f102, f103, f104, f105, f106, f107, f108;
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

void fx_spawn_04(Vec3 *pos, char k)
{
    Obj *o;
    ObjPart *p;

    if ((o = (Obj *)obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 1;
        o->prio = 25;
        o->phase = 0;
        o->f9 = 0;
        o->fec = 0;
        o->fee = 0;
        o->update = fx_update_04;
        o->pos = *pos;
        o->rot = k_fx_spawn_04_rot;
        o->scale = k_fx_spawn_04_scale;
        o->vel.x = -20.0f;
        o->vel.y = 5.0f;
        o->vel.z = 0.0f;
        o->acc = k_fx_spawn_04_acc[k];
        o->f101 = 39;
        o->f102 = (signed char)161;
        o->f105 = 1;
        o->f106 = 1;
        obj_set_record((GameObject *)o, 58);
        p = o->part[0];
        obj_part_set_model(p, g_res_stage_b, 7);
        p->active = 1;
        p->flags = 15;
    }
}

void fx_update_04(Obj *o)
{
    if (game_should_end_effects()) {
        obj_destroy((GameObject *)o);
        return;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        fx_spawn_with_params(&o->pos, 1.0f, 1.0f, 1.0f, 3.0f);
        snd_play_stage_obj_se(g_stage_id, 2, 2);
        break;
    case 1:
        if (hit_has_any_contact((GameObject *)o)) {
            fx_spawn_03(&o->pos, 2, 58, 0.29999998f);
            o->phase++;
            return;
        }
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
