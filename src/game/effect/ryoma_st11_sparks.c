/* @unit 0c035c84-0c036180 -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
void fx_tick_ryoma_st11_sparks(GameObject *o);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_spawn_ryoma_st11_sparks(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 4, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->owner = owner;
        o->flags = 15;
        o->prio = owner->slot != 0 ? 4 : 2;
        o->update = fx_tick_ryoma_st11_sparks;
        o->pos = k_ryoma_st11_sparks_pos;
        o->rot = k_ryoma_st11_sparks_rot;
        o->timer = 80;
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            p->active = 1;
            p->flags = 15;
            obj_part_set_model(p, SPR(owner->slot), k_ryoma_spark_models[i]);
        }
    }
}

void fx_tick_ryoma_st11_sparks(GameObject *o)
{
    ObjPart *p;
    int i;
    int ang;

    if (((Fighter *)o->owner)->state_id != 21) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        for (i = 0; i < o->nparts; i++) {
            p = o->part[i];
            if (PLAYER(o->slot)->power_form == 0) {
                p->mtx_ptr = &PLAYER(o->slot)->body[0][12];
            } else {
                p->mtx_ptr = &PLAYER(o->slot)->body[1][12];
            }
        }
    case 1:
        switch (o->sub) {
        case 0:
            o->timer--;
            if (o->timer == 0) {
                o->sub++;
                for (i = 0; i < o->nparts; i++) {
                    p = o->part[i];
                    thunk_math_mat_get_translate(
                        &PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][12], &p->pos);
                    p->mtx_ptr = 0;
                    ang = PLAYER(o->slot)->rot.y + RAND(16) * 1024;
                    p->vel.x = math_sin_angle16(ang) * 2.0f;
                    p->vel.z = math_cos_angle16(ang) * 2.0f;
                    p->vel.y = -1.0f;
                    p->rvel.x = (int)((float)(RAND(16) - 8) * 65536.0f / 360.0f);
                    p->rvel.y = (int)((float)(RAND(16) - 8) * 65536.0f / 360.0f);
                    p->rvel.z = (int)((float)(RAND(16) - 8) * 65536.0f / 360.0f);
                }
                o->timer = 30;
                o->count_a = 0;
                o->count_b = 1;
            }
            break;
        case 1:
            o->count_a++;
            if (o->count_a % 8 == 0) {
                o->count_b++;
                if (o->count_b > o->nparts) {
                    o->count_b = o->nparts;
                }
            }
            for (i = 0; i < o->count_b; i++) {
                p = o->part[i];
                math_vec3_add(&p->pos, &p->pos, &p->vel);
                p->rot.x += p->rvel.x;
                p->rot.y += p->rvel.y;
                p->rot.z += p->rvel.z;
            }
            o->timer--;
            if (o->timer == 0) {
                for (i = 0; i < o->nparts; i++) {
                    p = o->part[i];
                    ang = PLAYER(o->slot)->rot.y + RAND(16) * 1024;
                    p->vel.x = math_sin_angle16(ang) * 2.0f;
                    p->vel.z = math_cos_angle16(ang) * 2.0f;
                }
                o->timer = 10;
            }
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
