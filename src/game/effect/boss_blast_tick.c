/* @unit 0c040cd0-0c041574 -macsave=1 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

typedef struct {
    signed char a[4];
    signed char b[4];
    signed char c[2];
    signed char d[2];
} FxMeta;

extern GameObject *obj_create_beside(int, GameObject *, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, char);
extern float math_rand_float(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_tick_boss_blast(GameObject *);

extern ResModel g_spr_bank_player_fx[2];

void fx_spawn_boss_blast_beside(GameObject *parent)
{
    GameObject *o;
    ObjPart *p;
    ObjPart *p2;
    ObjPart **pp;
    const Vec2 *v2;
    FxMeta *meta;
    int i, j;
    int ang;
    float spd;
    float z, c737, c360;
    char kind;
    char model_off;

    if ((o = obj_create_beside(5, parent, 1, 10, 0)) != 0) {
        o->active = 1;
        o->slot = parent->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_boss_blast;
        o->pos = parent->pos;
        o->pos.y += 5.0f;
        o->scale = k_boss_blast_tick_beside_scale;
        o->rot = parent->rot;
        o->attach_mtx = 0;
        o->owner = parent;
        o->timer = parent->timer;
        meta = &(*(FxMeta *)&o->rec);
        z = 0.0f;
        c737 = 737280.0f;
        c360 = 360.0f;

        i = 0;
        do {
            meta->a[i / 2] = 0;
            meta->b[i / 2] = (unsigned int)(math_rand_float() * 255.0f) % 8 + 4;
            kind = (unsigned int)(math_rand_float() * 255.0f) % 3;
            p = o->part[i];
            p->active = 1;
            obj_part_set_model(p, &g_spr_bank_player_fx[o->slot], (model_off = kind * 2) + 25);
            p->flags = 31;
            p->scale = k_boss_blast_tick_beside_scale;
            p->scale.y = z;
            ang = (float)((unsigned int)(math_rand_float() * 255.0f) % 32) * c737 / c360;
            spd = (float)((unsigned int)(math_rand_float() * 255.0f) % 8) * 10.0f + 100.0f;
            p->pos.x = math_sin_angle16(ang) * spd;
            p->pos.z = math_cos_angle16(ang) * spd;
            p->pos.y = z;
            p->vel.y = k_boss_blast_tick_beside_vel[kind].x;
            p->vel.x = k_boss_blast_tick_beside_vel[kind].y;
            p->rot.y = (float)((unsigned int)(math_rand_float() * 255.0f) % 32) * c737 / c360;

            p2 = o->part[i + 1];
            p2->active = 1;
            obj_part_set_model(p2, &g_spr_bank_player_fx[o->slot], model_off + 26);
            p2->flags = 0x21f;
            p2->mtx_ptr = (void *)o->part[i]->mtx;
            (*(Vec3 *)&p2->color.r) = k_boss_blast_tick_beside_scale;
            i += 2;
        } while (i < 8);

        i = 8;
        pp = &o->part[8];
        v2 = &k_boss_blast_outer_vel;
        do {
            p = *pp++;
            j = i - 8;
            meta->c[j] = 0;
            meta->d[j] = (unsigned int)(math_rand_float() * 255.0f) % 8 + 4;
            p->active = 1;
            obj_part_set_model(p, &g_spr_bank_player_fx[o->slot], 33);
            p->flags = 0x21f;
            p->scale = k_boss_blast_tick_beside_scale;
            p->scale.y = z;
            (*(Vec3 *)&p->color.r) = k_boss_blast_tick_beside_scale;
            ang = (float)((unsigned int)(math_rand_float() * 255.0f) % 32) * c737 / c360;
            spd = (float)((unsigned int)(math_rand_float() * 255.0f) % 8) * 10.0f + 100.0f;
            p->pos.x = math_sin_angle16(ang) * spd;
            p->pos.z = math_cos_angle16(ang) * spd;
            p->pos.y = z;
            p->vel.y = v2->x;
            p->vel.x = v2->y;
            p->rot.y = (float)((unsigned int)(math_rand_float() * 255.0f) % 32) * c737 / c360;
            i++;
        } while (i < 10);
    }
}

extern int game_should_end_effects(void);
extern void obj_destroy(GameObject *);
extern void obj_part_change_model(ObjPart *, void *, int);
void fx_tick_boss_blast(GameObject *o)
{
    ObjPart *p;
    ObjPart *p2;
    ObjPart **pp;
    FxMeta *meta;
    int i, j;
    int rem;

    if (game_should_end_effects()) {
        o->state = 1;
    }
    meta = &(*(FxMeta *)&o->rec);
    if (o->timer != 0) {
        o->timer--;
    }
    switch (o->state) {
    case 0:
        rem = 6;
        for (i = 0; i < 8; i += 2) {
            j = i / 2;
            p = o->part[i];
            p2 = o->part[i + 1];
            switch (meta->a[j]) {
            case 0:
                if (--meta->b[j] == 0) {
                    meta->a[j]++;
                }
                break;
            case 1:
                if ((p->scale.y += 0.125f) >= 1.0f) {
                    meta->a[j]++;
                }
                break;
            case 2:
                if (!o->timer) {
                    meta->a[j]++;
                }
                break;
            case 3:
                p2->color.r -= 0.125f;
                p2->color.g -= 0.125f;
                p2->color.b -= 0.125f;
                if (p2->color.b <= 0.0f) {
                    p2->active = 0;
                    meta->a[j]++;
                    meta->b[j] = (unsigned int)(math_rand_float() * 255.0f) % 8 + 1;
                }
                break;
            case 4:
                if (--meta->b[j] == 0) {
                    meta->a[j]++;
                    meta->b[j] = 100;
                }
                break;
            case 5:
                p->pos.y += p->vel.y;
                p->vel.y += p->vel.x;
                if (--meta->b[j] == 0) {
                    meta->a[j]++;
                    p->active = 0;
                }
                break;
            default:
                rem--;
                break;
            }
        }
        for (i = 8, pp = &o->part[8]; i < 10; i++) {
            j = i - 8;
            p = *pp++;
            switch (meta->c[j]) {
            case 0:
                if (--meta->d[j] == 0) {
                    meta->c[j]++;
                }
                break;
            case 1:
                if ((p->scale.y += 0.125f) >= 1.0f) {
                    meta->c[j]++;
                }
                break;
            case 2:
                if (!o->timer) {
                    meta->c[j]++;
                }
                break;
            case 3:
                p->color.r -= 0.125f;
                p->color.g -= 0.125f;
                p->color.b -= 0.125f;
                if (p->color.b <= 0.0f) {
                    obj_part_change_model(p, (char *)g_spr_bank_player_fx + (signed char)(o->slot * 24),
                                 (unsigned int)(math_rand_float() * 255.0f) % 2 + 31);
                    p->flags = 31;
                    meta->c[j]++;
                    meta->d[j] = (unsigned int)(math_rand_float() * 255.0f) % 8 + 1;
                }
                break;
            case 4:
                if (--meta->d[j] == 0) {
                    meta->c[j]++;
                    meta->d[j] = 100;
                }
                break;
            case 5:
                p->pos.y += p->vel.y;
                p->vel.y += p->vel.x;
                if (--meta->d[j] == 0) {
                    meta->c[j]++;
                    p->active = 0;
                }
                break;
            default:
                rem--;
                break;
            }
        }
        if (rem == 0) {
            o->state++;
        }
        break;
    case 1:
        obj_destroy(o);
        break;
    }
}
