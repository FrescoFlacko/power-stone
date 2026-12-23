/* @unit 0c0ca268-0c0cb00c -macsave=1 -extra=a=400 */
/* Homing shell: spawner with six parts, then charge, homing flight, hit and fade-out. */
#define OWN_game_should_end_effects
#define OWN_fx_spawn_double_ring
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_mat_transform_point
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_pl_get_hit_count_of_opponent
#define OWN_snd_play_side_se
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Joint joint[20];
} JointSet;
typedef struct {
    signed char active;
    char p01[2];
    signed char id; /* 0x0003 */
    char p04[0x300 - 4];
    JointSet form[8]; /* 0x0300 */
    char p7100[0x71F1 - 0x7100];
    signed char power_form; /* 0x71F1 */
    char p71f2[0x72D0 - 0x71F2];
} FighterView;
extern Fighter g_players[2];
extern ResModel g_spr_bank_player_fx[4];
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *o, int record);
extern int game_should_end_effects(GameObject *o);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void math_mat_transform_point(Vec3 *v, Joint *m);
extern void thunk_math_mat_get_translate(Joint *joint, Vec3 *pos);
extern void fx_spawn_double_ring(int id, Vec3 *pos);
extern void fx_spawn_boss_spinning_debris(GameObject *o, int kind);
extern char pl_get_hit_count_of_opponent(void *);
extern void snd_play_side_se(int id, int se);

#define SQ(v) ((v) * (v))
#define ANGLE(v) (int)((v)*65536.0f / 360.0f)
#define SCALE(p) (q = (p), q->scale.x = q->scale.y = q->scale.z = 2.0f)

void fx_spawn_boss_shot(FighterView *src, char slot)
{
    GameObject *o;
    ObjPart *q;

    if ((o = obj_create(1, 1, 6, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = src->id;
    o->visible = 1;
    o->flags = 1055;
    o->prio = 25;
    o->update = fx_update_boss_shot;
    if (0U) {
        o->pos.z += k_fx_spawn_boss_shot_pos[o->f0e][2];
    }
    o->vel.x = o->vel.y = o->vel.z = 0.0f;
    o->owner = (GameObject *)src;
    o->attach_mtx = (void *)(&src->form[src->power_form].joint[1]);
    o->f0e = slot;
    o->pos.x += k_fx_spawn_boss_shot_pos[o->f0e][0];
    o->pos.y += k_fx_spawn_boss_shot_pos[o->f0e][1];
    o->pos.z += k_fx_spawn_boss_shot_pos[o->f0e][2];
    o->rot = k_fx_spawn_boss_shot_rot;
    o->rot.x += ANGLE(k_boss_shot_spin[o->f0e][0]);
    o->rot.y += ANGLE(k_boss_shot_spin[o->f0e][1]);
    o->rot.z += ANGLE(k_boss_shot_spin[o->f0e][2]);
    o->rot.x &= 0xFFFF;
    o->rot.y &= 0xFFFF;
    o->rot.z &= 0xFFFF;
    o->scale.x = o->scale.y = o->scale.z = 0.5f;
    obj_part_set_model(o->part[0], &g_spr_bank_player_fx[src->id], 0);
    o->part[0]->active = (((signed char)o->visible), 0);
    o->part[0]->flags = 1055;
    o->part[0]->color.a = 1.0f;
    o->part[0]->rot.x += 0x4000;
    SCALE(o->part[0]);
    obj_part_set_model(o->part[1], &g_spr_bank_player_fx[src->id], 1);
    o->part[1]->active = (((signed char)o->visible), 0);
    o->part[1]->flags = 1055;
    o->part[1]->color.a = 1.0f;
    o->part[1]->scale.x = 1.0f;
    o->part[1]->scale.y = 1.0f;
    o->part[1]->scale.z = 1.0f;
    o->part[1]->rot.x -= 0x4000;
    SCALE(o->part[1]);
    obj_part_set_model(o->part[2], &g_spr_bank_player_fx[src->id], 4);
    o->part[2]->active = (((signed char)o->visible), 0);
    o->part[2]->flags = 1055;
    o->part[2]->color.a = 1.0f;
    o->part[2]->scale.x = 0.099999994f;
    o->part[2]->scale.y = 0.099999994f;
    o->part[2]->scale.z = 0.099999994f;
    SCALE(o->part[2]);
    obj_part_set_model(o->part[3], &g_spr_bank_player_fx[src->id], 5);
    o->part[3]->active = (((signed char)o->visible), 0);
    o->part[3]->flags = 1055;
    o->part[3]->color.a = 1.0f;
    if (0U) {
        return;
    }
    o->part[3]->scale.x = 0.0f;
    o->part[3]->scale.y = 1.0f;
    o->part[3]->scale.z = 0.0f;
    SCALE(o->part[3]);
    obj_part_set_model(o->part[4], &g_spr_bank_player_fx[src->id], 2);
    o->part[4]->active = (((signed char)o->visible), 0);
    o->part[4]->flags = 1055;
    o->part[4]->color.a = 1.0f;
    o->part[4]->scale = k_fx_spawn_boss_shot_scale;
    SCALE(o->part[4]);
    obj_part_set_model(o->part[5], &g_spr_bank_player_fx[src->id], 2);
    o->part[5]->active = (((signed char)o->visible), 0);
    o->part[5]->flags = 1055;
    o->part[5]->color.a = 1.0f;
    o->part[5]->scale = k_fx_spawn_boss_shot_scale;
    o->part[5]->rot.x -= 0x8000;
    SCALE(o->part[5]);
    o->hit_a = 1;
    o->hit_b = 1;
    obj_set_record_char(o, 114);
}

void fx_update_boss_shot(GameObject *o)
{
    Vec3 v;
    ObjPart *q;
    FighterView *pl;
    float speed;
    float turn;
    int a;
    int step;

    if (game_should_end_effects(o) == 1) {
        o->state = -1;
    }
    switch (o->state) {
    case 0:
        o->timer = (unsigned int)(math_rand_float() * 255.0f) % 30 + 5;
        o->state++;
    case 1:
        o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
        if (--o->timer == 0) {
            o->part[1]->active = 1;
            o->part[4]->active = 1;
            o->timer = 40;
            o->state++;
        }
        break;
    case 2:
        o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
        switch (o->sub) {
        case 0:
            if ((o->part[1]->color.a = (float)o->timer / 40.0f) <= 0.0f) {
                o->part[1]->color.a = 0.0f;
                o->part[1]->active = 0;
                o->sub++;
            }
            if ((o->part[4]->color.a = (float)o->timer / 40.0f) <= 0.0f) {
                o->part[4]->color.a = 0.0f;
                o->part[4]->active = 0;
            }
            o->part[4]->scale.x += 0.02f;
            o->part[4]->scale.y += 0.02f;
            o->part[4]->scale.z += 0.02f;
            if ((o->part[5]->color.a = (float)o->timer / 40.0f) <= 0.0f) {
                o->part[5]->color.a = 0.0f;
                o->part[5]->active = 0;
            }
            o->part[5]->scale.x += 0.02f;
            o->part[5]->scale.y += 0.02f;
            o->part[5]->scale.z += 0.02f;
            o->timer--;
            break;
        case 1:
            o->state++;
            o->sub = 0;
            o->part[0]->active = 1;
            math_mat_transform_point(&o->pos, ((Joint *)o->attach_mtx));
            o->attach_mtx = 0;
            o->rot.x -= 0x5555;
            fx_spawn_double_ring(o->slot, &o->pos);
            o->timer = 0;
            o->count_a = 1;
            o->count_b = 20;
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 0;
            break;
        }
        break;
    case 3:
        switch (o->f0f) {
        case 0:
            speed = -((float)o->count_a * 1.0f) + 30.0f;
            turn = (o->slot, 10.0f);
            if (o->timer == 20) {
                o->f0f++;
            }
            break;
        case 1:
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 0;
            speed = 20.0f;
            turn = 5.0f;
            if (o->timer == 60) {
                o->f0f++;
            }
            break;
        default:
            speed = 20.0f + (float)o->count_a * 0.5f;
            turn = 0.79999995f;
            break;
        }
        o->count_a++;
        if (o->count_b == 0) {
            thunk_math_mat_get_translate(
                (pl = (FighterView *)(&g_players[1 - o->slot]))->form[pl->power_form].joint, &v);
            v.x -= o->pos.x;
            v.y -= o->pos.y;
            v.z -= o->pos.z;
            if (v.x == 0.0f) {
                v.x = 9.99999997e-07f;
            }
            a = math_atan_angle16(-v.z / v.x) & 0xFFFF;
            if (v.x < 0.0f) {
                a += 0x8000;
            }
            a = (a + 0x4000) & 0xFFFF;
            a = (a - o->rot.y) & 0xFFFF;
            if (a & 0x8000) {
                a |= 0xFFFF0000;
            }
            step = (int)(turn * 65536.0f / 360.0f);
            a = a > 0 ? step : -step;
            o->rot.y = (unsigned short)(o->rot.y + a);
            a = math_atan_angle16(-math_signed_sqrt(SQ(v.x) + SQ(v.z)) / v.y);
            if (v.y < 0.0f) {
                a += 0x8000;
            }
            a = (unsigned short)(a + 0x4000);
            a = -a;
            a = (unsigned short)(a - o->rot.x);
            if (a & 0x8000) {
                a |= 0xFFFF0000;
            }
            a = a > 0 ? step : -step;
            o->rot.x = (unsigned short)(o->rot.x + a);
        } else {
            o->count_b--;
        }
        o->vel.x =
            math_cos_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * speed;
        o->vel.z =
            math_sin_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * speed;
        o->vel.y = -(math_cos_angle16(-o->rot.x + 0x14000) * speed);
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += o->vel.y;
        if ((o->timer & 3) == 0) {
            fx_spawn_boss_spinning_debris(o, 0);
        }
        if (++o->timer == 180) {
            o->state = -1;
            break;
        }
        if (o->pos.y > 100.0f) {
            o->hit_on[2] = 2;
        } else {
            o->hit_on[2] = 0;
        }
        if (pl_get_hit_count_of_opponent(o)) {
            snd_play_side_se(o->slot, 34);
            o->part[0]->active = 0;
            o->state = 10;
            return;
        }
        if (o->nwalls) {
            o->part[0]->active = 0;
            o->part[2]->active = 1;
            o->part[3]->active = 1;
            o->rot = k_fx_spawn_boss_shot_rot;
            snd_play_side_se(o->slot, 34);
            o->timer = 20;
            o->count_b = 20;
            o->count_c = 1;
            o->state++;
        }
        break;
    case 4:
        o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
        switch (o->step) {
        case 0:
            o->part[2]->scale.x += 0.02f;
            o->part[2]->scale.y += 0.02f;
            o->part[2]->scale.z += 0.02f;
            if ((o->part[2]->color.a = (float)o->count_b / 20.0f) <= 0.0f) {
                o->part[2]->color.a = 0.0f;
                o->part[2]->active = 0;
                o->step++;
            }
            o->count_b--;
            break;
        case 1:
            break;
        }
        switch (o->step2) {
        case 0:
            if (--o->count_c == 0) {
                o->count_c = 20;
                o->step2++;
            }
            break;
        case 1:
            o->part[3]->scale.x += 0.04f;
            o->part[3]->scale.y += 0.01f;
            o->part[3]->scale.z += 0.04f;
            o->part[3]->rot.y += 0x1000;
            if ((o->part[3]->color.a = (float)o->count_c / 20.0f) <= 0.0f) {
                o->part[3]->color.a = 0.0f;
                o->part[3]->active = 0;
                o->step2++;
            }
            o->count_c--;
            break;
        case 2:
            break;
        }
        if (--o->timer == 0) {
            o->state = -1;
            break;
        }
        break;
    case 10:
        o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
        switch (o->sub) {
        case 0:
            if (0U) {
                obj_part_set_model(0, g_spr_bank_player_fx, 0);
            }
            obj_part_set_model(o->part[2], &g_spr_bank_player_fx[o->slot], 2);
            o->part[2]->active = (((signed char)o->visible), 1);
            o->part[2]->flags = (o->timer, 31);
            o->part[2]->color.a = 1.0f;
            o->part[2]->scale = k_fx_update_boss_shot_scale;
            SCALE(o->part[2]);
            obj_part_set_model(o->part[3], &g_spr_bank_player_fx[o->slot], 2);
            o->part[3]->active = (((signed char)o->visible), 1);
            o->part[3]->flags = (o->timer, 31);
            o->part[3]->color.a = 1.0f;
            o->part[3]->scale = k_fx_update_boss_shot_scale;
            o->part[3]->rot.x -= 0x8000;
            SCALE(o->part[3]);
            obj_part_set_model(o->part[0], &g_spr_bank_player_fx[o->slot], 4);
            o->part[0]->active = (((signed char)o->visible), 1);
            o->part[0]->flags = (o->timer, 31);
            o->part[0]->color.a = 1.0f;
            o->part[0]->scale = k_fx_update_boss_shot_scale;
            SCALE(o->part[0]);
            obj_part_set_model(o->part[1], &g_spr_bank_player_fx[o->slot], 4);
            o->part[1]->active = (((signed char)o->visible), 1);
            o->part[1]->flags = (o->timer, 31);
            o->part[1]->color.a = 1.0f;
            o->part[1]->scale = k_fx_update_boss_shot_scale;
            o->part[1]->rot.x -= 0x8000;
            SCALE(o->part[1]);
            obj_part_set_model(o->part[4], &g_spr_bank_player_fx[o->slot], 1);
            o->part[4]->active = (((signed char)o->visible), 1);
            o->part[4]->flags = (o->timer, 31);
            o->part[4]->color.a = 1.0f;
            o->part[4]->scale = k_fx_update_boss_shot_scale;
            SCALE(o->part[4]);
            o->alpha = 1.0f;
            o->scale = k_fx_spawn_boss_shot_scale;
            o->timer = 20;
            o->count_a = 20;
            o->sub++;
        case 1:
            if ((o->alpha = (float)o->count_a / 20.0f) <= 0.0f) {
                o->alpha = 0.0f;
                o->visible = 0;
                o->state = -1;
                break;
            }
            o->scale.x += 0.049999997f;
            o->scale.y += 0.049999997f;
            o->scale.z += 0.049999997f;
            o->rot.x += 0x400;
            o->rot.y += 0x400;
            o->rot.z += 0x400;
            o->count_a--;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
