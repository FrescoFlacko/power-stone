/* @unit 0c043bdc-0c044094 -macsave=1 -extra=a=400 */
#define OWN_g_cam_records
#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    float step; /* 0x00 */
    signed char on; /* 0x04 */
    signed char wait; /* 0x05 */
    signed char frame; /* 0x06 */
    signed char time; /* 0x07 */
    signed char index; /* 0x08 */
    signed char hidden; /* 0x09 */
} Spark;
typedef struct {
    Vec3 v[2]; /* 0x00, 0x0C */
    char p18[0xB0 - 0x18];
} CamRec;
extern Fighter g_players[2];
typedef struct {
    CamRec rec[2];
} Cams;
extern Cams g_cam_records[];
extern int g_frame_counter;
extern int g_res_kyoutsuu;
extern void *memset(void *, int, unsigned int);
extern float math_rand_float(void);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern void math_vec3_normalize_fast(Vec3 *v);
extern void fx_spawn_dark_smoke_puff(int id, Vec3 *pos);
extern void obj_part_change_model(ObjPart *part, void *res, int id);
#define RND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define PLAYER(n) (&g_players[n])

void fx_tick_joint_rubble_ring(GameObject *o);

void fx_spawn_joint_rubble_ring(GameObject *src)
{
    GameObject *o;
    ObjPart *part;
    Spark *s;
    signed char i;

    if ((o = obj_create(5, 1, 8, 0)) == 0)
        return;
    o->active = 1;
    o->visible = 1;
    o->slot = src->slot;
    o->flags = 15;
    o->prio = 1;
    o->update = fx_tick_joint_rubble_ring;
    o->pos = k_joint_rubble_ring_pos;
    o->attach_mtx = 0;
    o->rot = k_joint_rubble_ring_rot;
    o->scale = k_joint_rubble_ring_scale;
    for (i = 0; i < 8; i++) {
        part = o->part[i];
        s = (Spark *)&part->rvel;
        memset(s, 0, 12);
        obj_part_set_model(part, &g_res_kyoutsuu, s->frame + 117);
        part->active = 1;
        part->flags = 49;
        part->scale.x = part->scale.y = part->scale.z = (RND(10) + 1) / 10.0f + 1.0f;
        s->step = part->scale.x / 8.0f;
        s->on = 1;
        s->wait = RND(3) + 1;
        s->frame = RND(4);
        s->time = RND(8) + 1;
    }
    o->timer = 120;
    o->count_a = 0;
    o->count_b = 8;
    o->count_c = 0;
    o->owner = src;
}

void fx_tick_joint_rubble_ring(GameObject *o)
{
    Fighter *pl;
    ObjPart *part;
    Spark *s;
    Vec3 dir;
    int i;

    if (((Fighter *)o->owner)->f7226 != 64) {
        o->state = 2;
    } else {
        for (i = 0; i < 8; i++) {
            thunk_math_mat_get_translate(
                &(pl = PLAYER(o->slot))->body[pl->power_form][k_rubble_ring_parts[i]], &o->part[i]->pos);
            math_vec3_sub(&dir, &o->part[i]->pos, &g_cam_records[0].rec[1].v[1]);
            math_vec3_normalize_fast(&dir);
            dir.x *= 30.0f;
            dir.y *= 30.0f;
            dir.z *= 30.0f;
            math_vec3_sub(&o->part[i]->pos, &o->part[i]->pos, &dir);
        }
        if (!(g_frame_counter & 3)) {
            fx_spawn_dark_smoke_puff(o->slot, &o->part[o->count_c]->pos);
            o->count_c = (o->count_c + 1) % 8;
        }
    }
    if (!((Fighter *)o->owner)->f7228) {
        if (!o->count_a)
            o->count_a = 1;
    }
    switch (o->state) {
    case 0:
        for (i = 0; i < 8; i++) {
            part = o->part[i];
            s = (Spark *)&part->rvel;
            if (s->on) {
                if (--s->wait == 0) {
                    s->wait = 2;
                    s->frame = (s->frame + 1) % 4;
                    obj_part_change_model(part, &g_res_kyoutsuu, s->frame + 117);
                }
                if (o->count_a) {
                    if (s->hidden == 0) {
                        if (--s->time == 0) {
                            s->time = k_rubble_ring_blink_times[s->index][0];
                            s->hidden++;
                            part->active = 0;
                            part->scale.x -= s->step;
                            part->scale.y -= s->step;
                            part->scale.z -= s->step;
                        }
                    } else {
                        if (--s->time == 0) {
                            s->time = k_rubble_ring_blink_times[s->index][1];
                            s->index++;
                            s->hidden = 0;
                            part->active = 1;
                            if (s->index >= 4.0f) {
                                s->on = 0;
                                o->count_b--;
                                part->active = 0;
                            }
                        }
                    }
                }
            }
        }
        if (o->count_b == 0)
            o->state++;
        break;
    case 1:
    case 2:
        o->state++;
    case 3:
        obj_destroy(o);
        break;
    }
}
