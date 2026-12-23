/* @unit 0c046360-0c046798 -macsave=1 -extra=a=400 */
#define OWN_g_cam_records
#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
typedef struct {
    float f0;
    signed char f4;
    signed char f5;
    signed char f6;
    signed char f7;
    signed char f8;
    signed char f9;
} Work;
extern CamRecord g_cam_records[];
extern char g_res_kyoutsuu[];
extern int g_frame_counter;
extern void *memset(void *, int, unsigned int);
extern float math_rand_float(void);
extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);
extern void math_vec3_normalize_fast(Vec3 *);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void fx_spawn_dark_smoke_puff(int id, Vec3 *pos);
extern void fx_tick_hitreact_rubble(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_spawn_hitreact_rubble(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;
    Work *w;
    ObjPart **q;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 15;
        o->prio = 1;
        o->update = fx_tick_hitreact_rubble;
        o->pos = k_hitreact_rubble_pos;
        o->attach_mtx = 0;
        o->rot = k_hitreact_rubble_rot;
        o->scale = k_hitreact_rubble_scale;
        q = o->part;
        p = q[0];
        w = (Work *)&p->rvel.x;
        memset(w, 0, 12);
        obj_part_set_model(p, g_res_kyoutsuu, w->f6 + 117);
        p->active = 1;
        p->flags = 49;
        p->scale.x = p->scale.y = p->scale.z = (float)(RAND(10) + 1) / 10.0f + 1.0f;
        w->f0 = p->scale.x / 8.0f;
        w->f4 = 1;
        w->f5 = RAND(3) + 1;
        w->f6 = RAND(4);
        w->f7 = RAND(8) + 1;
        o->timer = 120;
        o->count_a = 0;
        o->count_b = 1;
        o->count_c = 0;
        o->owner = owner;
    }
}

void fx_tick_hitreact_rubble(GameObject *o)
{
    Fighter *pl;
    ObjPart *p;
    Work *w;
    Vec3 v;
    ObjPart **q;

    pl = (Fighter *)o->owner;
    if (pl->hit_reaction_id != 21 || pl->ctrl != 1) {
        o->state = 2;
    } else {
        thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][2],
                                     &o->part[0]->pos);
        math_vec3_sub(&v, &o->part[0]->pos, &g_cam_records->eye[1]);
        math_vec3_normalize_fast(&v);
        v.x *= 30.0f;
        v.y *= 30.0f;
        v.z *= 30.0f;
        math_vec3_sub(&o->part[0]->pos, &o->part[0]->pos, &v);
        if (!(g_frame_counter & 7)) {
            fx_spawn_dark_smoke_puff(o->slot, &o->part[o->count_c]->pos);
            o->count_c = 0;
        }
    }
    if (--o->timer == 0 && o->count_a == 0) {
        o->count_a = 1;
    }
    switch (o->state) {
    case 0:
        q = o->part;
        p = q[0];
        w = (Work *)&p->rvel.x;
        if (w->f4) {
            if (--w->f5 == 0) {
                w->f5 = 2;
                w->f6 = (w->f6 + 1) % 4;
                obj_part_change_model(p, g_res_kyoutsuu, w->f6 + 117);
            }
            if (o->count_a) {
                if (w->f9 == 0) {
                    if (--w->f7 == 0) {
                        w->f7 = k_rubble_blink_times[w->f8][0];
                        w->f9++;
                        p->active = 0;
                        p->scale.x -= w->f0;
                        p->scale.y -= w->f0;
                        p->scale.z -= w->f0;
                    }
                } else {
                    if (--w->f7 == 0) {
                        w->f7 = k_rubble_blink_times[w->f8][1];
                        w->f8++;
                        w->f9 = 0;
                        p->active = 1;
                        if (w->f8 >= 4.0f) {
                            w->f4 = 0;
                            o->count_b--;
                            p->active = 0;
                        }
                    }
                }
            }
        }
        if (o->count_b == 0) {
            o->state++;
        }
        break;
    case 1:
    case 2:
        o->state++;
    case 3:
        obj_destroy(o);
        break;
    }
}
