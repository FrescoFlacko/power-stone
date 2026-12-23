/* @unit 0c03d8b0-0c03dca8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern float math_rand_float(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_tick_kraken_splash(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define DEG(x) ((int)((float)(x)*65536.0f / 360.0f))

void fx_spawn_kraken_splash(GameObject *owner, signed char kind)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        if (kind < 3) {
            o->flags = 575;
        } else {
            o->flags = 543;
        }
        o->prio = 25;
        o->update = fx_tick_kraken_splash;
        o->owner = owner;
        o->kind = kind;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], SPR(owner->slot), o->kind + 8);
        if (0U) {
        }
    }
}

void fx_tick_kraken_splash(GameObject *o)
{
    Fighter *pl;
    Vec3 v;
    int a, b, c;
    float r;

    pl = (Fighter *)o->owner;
    switch (o->state) {
    case 0:
        o->state++;
        if (o->kind >= 3) {
            o->rot.y = RAND(15) * 0x1000;
        }
        thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][4],
                                     &o->pos);
        o->pos.y += -15.0f;
        o->pos.x += 30.0f * math_sin_angle16(pl->rot.y);
        o->pos.z += 30.0f * math_cos_angle16(pl->rot.y);
        a = DEG(RAND(61)) + 0x2AAB;
        b = -0x2000 + DEG(RAND(91));
        if (b & 0x8000) {
            b |= 0xFFFF0000;
        }
        b += pl->rot.y;
        c = (unsigned short)b;
        r = math_sin_angle16(a) * 400.0f;
        v.x = math_sin_angle16(c) * r;
        v.y = math_cos_angle16(a) * 400.0f;
        v.z = math_cos_angle16(c) * r;
        o->pos.x += v.x;
        o->pos.y += v.y;
        o->pos.z += v.z;
        o->vel.x = -(v.x / 40.0f);
        o->vel.y = -(v.y / 40.0f);
        o->vel.z = -(v.z / 40.0f);
        o->timer = 40;
        o->count_a = 0;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        o->tint.x = 0.0f;
        o->tint.y = 0.0f;
        o->tint.z = 0.0f;
    case 1:
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        o->scale.x += -0.0249999985f;
        o->scale.y += -0.0249999985f;
        o->scale.z += -0.0249999985f;
        if (o->count_a == 0) {
            o->tint.x += 0.049999997f;
            o->tint.y += 0.049999997f;
            o->tint.z += 0.049999997f;
            if (o->tint.x >= 1.0f) {
                o->count_a++;
                o->tint.x = 1.0f;
                o->tint.y = 1.0f;
                o->tint.z = 1.0f;
            }
        }
        if (--o->timer == 0 || pl->motion_bank != 1 || pl->motion_id != 108) {
            o->state++;
        }
        break;
    case 2:
        o->state++;
    default:
        obj_destroy(o);
        break;
    }
}
