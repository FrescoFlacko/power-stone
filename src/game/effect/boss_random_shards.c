/* @unit 0c040550-0c040a84 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define DEG(x) ((int)((x)*65536.0f / 360.0f))
#define COLOR(p) (*(Vec3 *)&(p)->color.r)
#define ACCEL(p) (*(float *)&(p)->rvel.y)

void fx_spawn_boss_random_shards(int id, char k, Vec3 *pos)
{
    GameObject *o;
    ObjPart *p;
    int i;
    int ang;
    float r;

    if ((o = obj_create(5, 1, 5, 0)) != 0) {
        o->active = 1;
        o->slot = id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_boss_random_shards;
        o->pos = *pos;
        o->scale = k_boss_random_shards_scale_one;
        o->rot = k_boss_random_shards_rot;
        o->attach_mtx = 0;
        p = o->part[0];
        p->active = 1;
        obj_part_set_model(p, SPR(id), k + 9);
        p->flags = 0x21F;
        p->scale = k_boss_random_shards_scale_zero;
        p->rot = k_boss_random_shards_rot;
        p->rot.y = DEG((float)(RAND(36) * 10));
        COLOR(p) = k_boss_random_shards_scale_one;
        p->vel.x = p->vel.y = p->vel.z = 0.125f;
        p->color.a = 10.0f;
        for (i = 1; i < 5; i++) {
            p = o->part[i];
            p->active = 0;
            p->color.a = 0.0f;
            obj_part_set_model(p, SPR(id), i % 2 + 14);
            p->flags = 0x23F;
            p->pos = k_boss_random_shards_scale_zero;
            p->scale = k_boss_random_shards_scale_one;
            p->rot = k_boss_random_shards_rot;
            p->rot.z = DEG((float)(RAND(36) * 10));
            COLOR(p) = k_boss_random_shards_scale_one;
            ang = DEG((float)RAND(16) * 22.5f);
            r = (float)RAND(10) + 10.0f;
            p->vel.x = math_sin_angle16(ang) * r;
            p->vel.z = math_cos_angle16(ang) * r;
            p->vel.y = (float)RAND(20) + 20.0f;
            ACCEL(p) = -(p->vel.y / 10.0f);
            p->rvel.x = RAND(4) + 4;
        }
    }
}

int fx_fade_core_boss_random_shards(GameObject *o)
{
    ObjPart *p = o->part[0];

    if (p->active == 0) {
        return 0;
    }
    math_vec3_add(&p->scale, &p->scale, &p->vel);
    if (p->color.a) {
        p->color.a--;
    } else {
        p->color.r -= 0.125f;
        p->color.g -= 0.125f;
        p->color.b -= 0.125f;
        if (p->color.b <= 0.0f) {
            p->active = 0;
        }
    }
    return 1;
}

int fx_fade_sparks_boss_random_shards(GameObject *o)
{
    ObjPart *p;
    int n = 0;
    int i;

    for (i = 1; i < 5; i++) {
        p = o->part[i];
        if (p->scale.x) {
            n++;
            if (p->color.a) {
                p->color.a--;
            } else {
                p->active = 1;
                math_vec3_add(&p->pos, &p->pos, &p->vel);
                p->vel.y += ACCEL(p);
                if ((float)p->rvel.x == 0.0f) {
                    p->color.r -= 0.099999994f;
                    p->color.g -= 0.099999994f;
                    p->color.b -= 0.099999994f;
                    p->scale.x -= 0.099999994f;
                    if ((p->scale.y -= 0.099999994f) <= 0.0f) {
                        p->scale = k_boss_random_shards_scale_zero;
                        COLOR(p) = k_boss_random_shards_scale_zero;
                        p->active = 0;
                    }
                } else {
                    p->rvel.x--;
                }
            }
        }
    }
    return n;
}

void fx_tick_boss_random_shards(GameObject *o)
{
    char n;

    n = fx_fade_core_boss_random_shards(o);
    if ((char)(n + fx_fade_sparks_boss_random_shards(o)) == 0) {
        obj_destroy(o);
    }
}
