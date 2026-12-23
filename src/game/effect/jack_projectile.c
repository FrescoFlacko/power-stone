/* @unit 0c0bb2e8-0c0bbaf8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern float math_rand_float(void);

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_update_jack_projectile(GameObject *o);

void fx_spawn_jack_projectile(Fighter *pl, unsigned char n)
{
    GameObject *o;
    int i;

    if ((o = obj_create(1, 1, 3, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = pl->slot;
        o->update = fx_update_jack_projectile;
        o->owner = (GameObject *)pl;
        o->flags = 31;
        o->prio = 25;
        o->rot.x = pl->rot.x;
        o->rot.y = pl->rot.y;
        o->rot.z = pl->rot.z;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][0],
                                     &o->pos);
        o->pos.x += k_fx_spawn_jack_projectile_pos_a[n] *
                    math_cos_angle16((int)(k_fx_spawn_jack_projectile_pos_b[n] * 65536.0f / 360.0f) + 0x4000);
        o->pos.z += k_fx_spawn_jack_projectile_pos_a[n] *
                    math_sin_angle16((int)(k_fx_spawn_jack_projectile_pos_b[n] * 65536.0f / 360.0f) + 0x4000);
        o->count_c = n;
        o->hit_a = 1;
        o->hit_b = 1;
        obj_set_record_char(o, 120);
        for (i = 0;;) {
            obj_part_set_model(o->part[i], &g_spr_bank_player_fx[pl->slot], i + 2);
            o->part[i]->active = 1;
            o->part[i]->flags = 31;
            o->part[i]->scale.x = 1.0f;
            o->part[i]->scale.y = 1.0f;
            o->part[i]->scale.z = 2.0f;
            i++;
            if (i >= 3)
                break;
        }
        o->part[1]->active = 0;
    }
}

void fx_update_jack_projectile(GameObject *o)
{
    float dx, dy, dz, spd;
    int a;
    unsigned short us;
    Vec3 v;

    if (game_should_end_effects())
        o->state = 7;
    switch (o->state) {
    case 0:
        dx = o->owner->owner->pos.x - o->owner->pos.x;
        dy = o->owner->owner->pos.y - o->owner->pos.y;
        dz = o->owner->owner->pos.z - o->owner->pos.z;
        if (dx == 0.0f)
            dx = 0.000001f;
        if (dy == 0.0f)
            dy = 0.000001f;
        if (dz == 0.0f)
            dz = 0.000001f;
        a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f)
            a += 0x8000;
        o->rot.x = -0x4000;
        o->vel.x =
            math_sin_angle16(0x14000 - o->rot.x) * math_cos_angle16(0x14000 - o->rot.y) * 50.0f;
        o->vel.y = math_cos_angle16(0x14000 - o->rot.x) * 50.0f;
        o->vel.z =
            math_sin_angle16(0x14000 - o->rot.x) * math_sin_angle16(0x14000 - o->rot.y) * 50.0f;
        o->special_flag = 2;
        o->timer = 20;
        o->state++;
    case 1:
        o->pos.x += o->vel.x;
        o->pos.y -= o->vel.y;
        o->pos.z += o->vel.z;
        if (--o->timer == 0) {
            o->part[1]->active = 1;
            o->part[2]->active = 0;
            o->timer = 1;
            o->state++;
        }
        break;
    case 2:
        if (--o->timer == 0) {
            thunk_math_mat_get_translate(
                &PLAYER(o->owner->owner->slot)->body[PLAYER(o->owner->owner->slot)->power_form][0],
                &v);
            dx = v.x - o->pos.x;
            dy = v.y - o->pos.y;
            dz = v.z - o->pos.z;
            if (dx == 0.0f)
                dx = 0.000001f;
            if (dy == 0.0f)
                dy = 0.000001f;
            if (dz == 0.0f)
                dz = 0.000001f;
            a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
            if (dy < 0.0f)
                a += 0x8000;
            a += (int)((float)(RAND(10) + RAND(10) + RAND(10) + 75) * 65536.0f / 360.0f);
            us = a;
            o->rot.x = -us;
            a = math_atan_angle16(-dz / dx);
            if (dx < 0.0f)
                a += 0x8000;
            a += (int)((float)(RAND(10) + RAND(10) + RAND(10) + 75) * 65536.0f / 360.0f);
            us = a;
            o->rot.y = us;
            o->rot.z = (float)RAND(360);
            spd = (float)(RAND(20) + 50);
            o->vel.x =
                spd * math_sin_angle16(0x14000 - o->rot.x) * math_cos_angle16(0x14000 - o->rot.y);
            o->vel.y = spd * math_cos_angle16(0x14000 - o->rot.x);
            o->vel.z =
                spd * math_sin_angle16(0x14000 - o->rot.x) * math_sin_angle16(0x14000 - o->rot.y);
            o->timer = 20;
            o->state++;
        }
        break;
    case 3:
        o->pos.x += o->vel.x;
        o->pos.y -= o->vel.y;
        o->pos.z += o->vel.z;
        if (--o->timer == 0) {
            o->timer = 60;
            o->state = 4;
        }
        break;
    case 4:
        if (--o->timer == 0)
            o->state = 7;
        if (o->nwalls) {
            o->hit_a = 0;
            o->hit_b = 0;
            o->timer = 60;
            o->state = 5;
        }
        o->pos.x += o->vel.x;
        o->pos.y -= o->vel.y;
        o->pos.z += o->vel.z;
        break;
    case 5:
        if (--o->timer == 0) {
            o->part[0]->flags = 0x41F;
            o->part[1]->flags = 0x41F;
            o->part[0]->color.a = 1.0f;
            o->part[1]->color.a = 1.0f;
            o->timer = 20;
            o->state = 6;
        }
        break;
    case 6:
        o->part[0]->color.a -= 0.049999997f;
        o->part[1]->color.a -= 0.049999997f;
        if (--o->timer == 0)
            o->state = 7;
        break;
    case 7:
        obj_destroy(o);
        break;
    }
}
