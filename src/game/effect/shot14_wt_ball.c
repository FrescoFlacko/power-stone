/* @unit 0c0b97c0-0c0b9b0c -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_stage_b
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
typedef struct {
    char m[4];
} ModelBank;
extern char g_res_stage_b[];
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void obj_spawn_wangtang_shot_impact(GameObject *, char);
void fx_update_14(GameObject *o);

void fx_spawn_14(Fighter *pl, unsigned char n)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = pl->slot;
        o->update = fx_update_14;
        o->owner = (GameObject *)pl;
        o->flags = 31;
        o->prio = 25;
        o->rot.x = pl->rot.x;
        o->rot.y = pl->rot.y;
        o->rot.z = pl->rot.z;
        o->scale.x = 1.0f;
        o->scale.y = 1.0f;
        o->scale.z = 1.0f;
        thunk_math_mat_get_translate(
            &PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][k_wt_ball_parts[n]], &o->pos);
        obj_set_record_char(o, 112);
        o->hit_a = 1;
        o->hit_b = 1;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[pl->slot], 0);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void fx_update_14(GameObject *o)
{
    float dx, dy, dz;
    int a;
    ObjPart **pp;

    if (game_should_end_effects())
        o->state = 3;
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
        o->rot.x = -(unsigned short)(a + 0x4000);
        o->vel.x =
            math_sin_angle16(0x14000 - o->rot.x) * math_cos_angle16(0x14000 - o->rot.y) * 50.0f;
        o->vel.y = math_cos_angle16(0x14000 - o->rot.x) * 50.0f;
        o->vel.z =
            math_sin_angle16(0x14000 - o->rot.x) * math_sin_angle16(0x14000 - o->rot.y) * 50.0f;
        obj_spawn_wangtang_shot_impact(o, 0);
        o->special_flag = 2;
        o->timer = 60;
        o->state++;
    case 1:
        pp = o->part;
        pp[0]->rot.z += 3094;
        if (o->nwalls || --o->timer == 0) {
            o->pos.x -= o->vel.x;
            o->pos.y += o->vel.y;
            o->pos.z -= o->vel.z;
            o->hit_a = 0;
            o->hit_b = 0;
            o->timer = 10;
            o->state++;
        } else {
            o->pos.x += o->vel.x;
            o->pos.y -= o->vel.y;
            o->pos.z += o->vel.z;
        }
        break;
    case 2:
        o->scale.x += 0.39999998f;
        o->scale.y += 0.39999998f;
        o->scale.z -= 0.099999994f;
        if (--o->timer == 0)
            o->state++;
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
