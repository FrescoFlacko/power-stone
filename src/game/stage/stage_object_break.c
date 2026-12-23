/* @unit 0c0ace1c-0c0ad15c -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
typedef struct {
    char m[4];
} ModelBank;
extern int g_res_stage_c;
extern int math_rand_next(void);
extern void math_vec3_normalize_fast(Vec3 *);
extern void fx_spawn_with_params(Vec3 *, float, float, float, float);
extern void snd_play_stage_obj_se(char, int, int);
void stage_obj_on_break(GameObject *o);
void fx_spawn_debris_sprites(Vec3 *pos, char n);
void fx_update_debris_sprites(GameObject *o);
void stage_obj_play_break_se(GameObject *o);

void fx_spawn_smoke_and_debris(Vec3 *pos, char side)
{
    fx_spawn_with_params(pos, 1.0f, 1.0f, 1.0f, 2.0f);
    fx_spawn_debris_sprites(pos, 2);
    snd_play_stage_obj_se(g_stage_id, side, 3);
}

void stage_obj_on_break(GameObject *o)
{
    fx_spawn_with_params(&o->pos, 1.0f, 1.0f, 1.0f, 2.0f);
    if (o->rec->f3 != -1) {
        fx_spawn_debris_sprites(&o->pos, o->rec->f3);
        stage_obj_play_break_se(o);
    }
}

void fx_spawn_debris_sprites(Vec3 *pos, char n)
{
    GameObject *o;
    ObjPart *p;
    int i;
    int base;

    if ((o = obj_create(5, 1, 5, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->step = 0;
        o->step2 = 0;
        o->timer = 0;
        o->count_a = 0;
        o->pos = *pos;
        o->rot = k_fx_spawn_debris_sprites_rot;
        o->scale = k_fx_spawn_debris_sprites_scale;
        o->attach_mtx = 0;
        o->update = fx_update_debris_sprites;
        i = 0;
        for (base = n * 5; i < 5; i++) {
            p = o->part[i];
            obj_part_set_model(p, &g_res_stage_c, i + base);
            p->active = 1;
            p->flags = 31;
            p->scale.x = 1.5f;
            p->scale.y = 1.5f;
            p->scale.z = 1.5f;
            if (0U) {
                i++;
                i++;
                n = 5;
                p->active = 1;
            }
        }
    }
}

void fx_update_debris_sprites(GameObject *o)
{
    ObjPart *p;
    int i;

    switch (o->state) {
    case 0:
        for (i = 0; i < 5; i++) {
            p = o->part[i];
            p->vel.x = math_rand_next() % 10 - 5;
            p->vel.y = math_rand_next() % 5;
            p->vel.z = math_rand_next() % 10 - 5;
            math_vec3_normalize_fast(&p->vel);
            p->vel.x *= 20.0f;
            p->vel.y *= 20.0f;
            p->vel.z *= 20.0f;
            p->rot = k_fx_spawn_debris_sprites_rot;
            p->rvel.y = 3641;
        }
        o->state++;
        break;
    case 1:
        for (i = 0; i < 5; i++) {
            p = o->part[i];
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            p->rot.y += p->rvel.y;
        }
        if (++o->timer > 15)
            o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void stage_obj_play_break_se(GameObject *o)
{
    signed char s;
    int c;

    if (o->rec->f3 != -1) {
        s = g_stage_id;
        c = g_stage_obj_se_cue_tbl[s][o->rec->f3];
        snd_play_stage_obj_se(s, o->slot, c);
    }
}
