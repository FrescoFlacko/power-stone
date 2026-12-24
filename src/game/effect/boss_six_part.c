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
#include "../include/ps1_ui_constants.h"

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
#define ANGLE(v) (int)((v)*ANGLE_TURN / DEGREES_TURN)
#define SCALE(part_) (scaled = (part_), scaled->scale.x = scaled->scale.y = scaled->scale.z = 2.0f)

/* Spawns one of the boss shots that start from fixed slots around its body */
void fx_spawn_boss_shot(FighterView *source, char slot)
{
    GameObject *obj;
    ObjPart *scaled;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 6, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = source->id;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_update_boss_shot;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        obj->pos.z += k_fx_spawn_boss_shot_pos[obj->work_c][2];
    }
    obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
    obj->owner = (GameObject *)source;
    obj->attach_mtx = (void *)(&source->form[source->power_form].joint[1]);
    obj->work_c = slot;
    obj->pos.x += k_fx_spawn_boss_shot_pos[obj->work_c][0];
    obj->pos.y += k_fx_spawn_boss_shot_pos[obj->work_c][1];
    obj->pos.z += k_fx_spawn_boss_shot_pos[obj->work_c][2];
    obj->rot = k_fx_spawn_boss_shot_rot;
    obj->rot.x += ANGLE(k_boss_shot_spin[obj->work_c][0]);
    obj->rot.y += ANGLE(k_boss_shot_spin[obj->work_c][1]);
    obj->rot.z += ANGLE(k_boss_shot_spin[obj->work_c][2]);
    obj->rot.x &= ANGLE_MASK;
    obj->rot.y &= ANGLE_MASK;
    obj->rot.z &= ANGLE_MASK;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[source->id], 0);
    obj->part[0]->active = (((signed char)obj->visible), 0);
    obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->part[0]->color.a = 1.0f;
    obj->part[0]->rot.x += ANGLE_90;
    SCALE(obj->part[0]);
    obj_part_set_model(obj->part[1], &g_spr_bank_player_fx[source->id], 1);
    obj->part[1]->active = (((signed char)obj->visible), 0);
    obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->part[1]->color.a = 1.0f;
    obj->part[1]->scale.x = 1.0f;
    obj->part[1]->scale.y = 1.0f;
    obj->part[1]->scale.z = 1.0f;
    obj->part[1]->rot.x -= ANGLE_90;
    SCALE(obj->part[1]);
    obj_part_set_model(obj->part[2], &g_spr_bank_player_fx[source->id], 4);
    obj->part[2]->active = (((signed char)obj->visible), 0);
    obj->part[2]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->part[2]->color.a = 1.0f;
    obj->part[2]->scale.x = 0.099999994f;
    obj->part[2]->scale.y = 0.099999994f;
    obj->part[2]->scale.z = 0.099999994f;
    SCALE(obj->part[2]);
    obj_part_set_model(obj->part[3], &g_spr_bank_player_fx[source->id], 5);
    obj->part[3]->active = (((signed char)obj->visible), 0);
    obj->part[3]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->part[3]->color.a = 1.0f;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        return;
    }
    obj->part[3]->scale.x = 0.0f;
    obj->part[3]->scale.y = 1.0f;
    obj->part[3]->scale.z = 0.0f;
    SCALE(obj->part[3]);
    obj_part_set_model(obj->part[4], &g_spr_bank_player_fx[source->id], 2);
    obj->part[4]->active = (((signed char)obj->visible), 0);
    obj->part[4]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->part[4]->color.a = 1.0f;
    obj->part[4]->scale = k_fx_spawn_boss_shot_scale;
    SCALE(obj->part[4]);
    obj_part_set_model(obj->part[5], &g_spr_bank_player_fx[source->id], 2);
    obj->part[5]->active = (((signed char)obj->visible), 0);
    obj->part[5]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->part[5]->color.a = 1.0f;
    obj->part[5]->scale = k_fx_spawn_boss_shot_scale;
    obj->part[5]->rot.x -= ANGLE_180;
    SCALE(obj->part[5]);
    obj->hit_a = 1;
    obj->hit_b = 1;
    obj_set_record_char(obj, 114);
}

/* Charges a boss shot, then flies and turns to the target */
void fx_update_boss_shot(GameObject *obj)
{
    Vec3 to_target;
    ObjPart *scaled;
    FighterView *fighter;
    float speed;
    float turn;
    int angle;
    int step;

    if (game_should_end_effects(obj) == 1) {
        obj->state = -1;
    }
    switch (obj->state) {
    case 0:
        obj->timer = (unsigned int)(math_rand_float() * RAND_SPAN) % 30 + 5;
        obj->state++;
    case 1:
        obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
        if (--obj->timer == 0) {
            obj->part[1]->active = 1;
            obj->part[4]->active = 1;
            obj->timer = 40;
            obj->state++;
        }
        break;
    case 2:
        obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
        switch (obj->sub) {
        case 0:
            if ((obj->part[1]->color.a = (float)obj->timer / 40.0f) <= 0.0f) {
                obj->part[1]->color.a = 0.0f;
                obj->part[1]->active = 0;
                obj->sub++;
            }
            if ((obj->part[4]->color.a = (float)obj->timer / 40.0f) <= 0.0f) {
                obj->part[4]->color.a = 0.0f;
                obj->part[4]->active = 0;
            }
            obj->part[4]->scale.x += 0.02f;
            obj->part[4]->scale.y += 0.02f;
            obj->part[4]->scale.z += 0.02f;
            if ((obj->part[5]->color.a = (float)obj->timer / 40.0f) <= 0.0f) {
                obj->part[5]->color.a = 0.0f;
                obj->part[5]->active = 0;
            }
            obj->part[5]->scale.x += 0.02f;
            obj->part[5]->scale.y += 0.02f;
            obj->part[5]->scale.z += 0.02f;
            obj->timer--;
            break;
        case 1:
            obj->state++;
            obj->sub = 0;
            obj->part[0]->active = 1;
            math_mat_transform_point(&obj->pos, ((Joint *)obj->attach_mtx));
            obj->attach_mtx = 0;
            obj->rot.x -= 0x5555;
            fx_spawn_double_ring(obj->slot, &obj->pos);
            obj->timer = 0;
            obj->count_a = 1;
            obj->count_b = 20;
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 0;
            break;
        }
        break;
    case 3:
        switch (obj->work_d) {
        case 0:
            speed = -((float)obj->count_a * 1.0f) + 30.0f;
            turn = (obj->slot, 10.0f);
            if (obj->timer == 20) {
                obj->work_d++;
            }
            break;
        case 1:
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 0;
            speed = 20.0f;
            turn = 5.0f;
            if (obj->timer == 60) {
                obj->work_d++;
            }
            break;
        default:
            speed = 20.0f + (float)obj->count_a * 0.5f;
            turn = 0.79999995f;
            break;
        }
        obj->count_a++;
        if (obj->count_b == 0) {
            thunk_math_mat_get_translate((fighter = (FighterView *)(&g_players[1 - obj->slot]))
                                             ->form[fighter->power_form]
                                             .joint,
                                         &to_target);
            to_target.x -= obj->pos.x;
            to_target.y -= obj->pos.y;
            to_target.z -= obj->pos.z;
            if (to_target.x == 0.0f) {
                to_target.x = 9.99999997e-07f;
            }
            angle = math_atan_angle16(-to_target.z / to_target.x) & ANGLE_MASK;
            if (to_target.x < 0.0f) {
                angle += ANGLE_180;
            }
            angle = (angle + ANGLE_90) & ANGLE_MASK;
            angle = (angle - obj->rot.y) & ANGLE_MASK;
            if (angle & ANGLE_SIGN) {
                angle |= ANGLE_SIGN_EXT;
            }
            step = (int)(turn * ANGLE_TURN / DEGREES_TURN);
            angle = angle > 0 ? step : -step;
            obj->rot.y = (unsigned short)(obj->rot.y + angle);
            angle = math_atan_angle16(-math_signed_sqrt(SQ(to_target.x) + SQ(to_target.z)) /
                                      to_target.y);
            if (to_target.y < 0.0f) {
                angle += ANGLE_180;
            }
            angle = (unsigned short)(angle + ANGLE_90);
            angle = -angle;
            angle = (unsigned short)(angle - obj->rot.x);
            if (angle & ANGLE_SIGN) {
                angle |= ANGLE_SIGN_EXT;
            }
            angle = angle > 0 ? step : -step;
            obj->rot.x = (unsigned short)(obj->rot.x + angle);
        } else {
            obj->count_b--;
        }
        obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) *
                     math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
        obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) *
                     math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
        obj->vel.y = -(math_cos_angle16(-obj->rot.x + HEADING_BASE) * speed);
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->pos.y += obj->vel.y;
        if ((obj->timer & 3) == 0) {
            fx_spawn_boss_spinning_debris(obj, 0);
        }
        if (++obj->timer == 180) {
            obj->state = -1;
            break;
        }
        if (obj->pos.y > 100.0f) {
            obj->hit_on[2] = 2;
        } else {
            obj->hit_on[2] = 0;
        }
        if (pl_get_hit_count_of_opponent(obj)) {
            snd_play_side_se(obj->slot, 34);
            obj->part[0]->active = 0;
            obj->state = 10;
            return;
        }
        if (obj->nwalls) {
            obj->part[0]->active = 0;
            obj->part[2]->active = 1;
            obj->part[3]->active = 1;
            obj->rot = k_fx_spawn_boss_shot_rot;
            snd_play_side_se(obj->slot, 34);
            obj->timer = 20;
            obj->count_b = 20;
            obj->count_c = 1;
            obj->state++;
        }
        break;
    case 4:
        obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
        switch (obj->step) {
        case 0:
            obj->part[2]->scale.x += 0.02f;
            obj->part[2]->scale.y += 0.02f;
            obj->part[2]->scale.z += 0.02f;
            if ((obj->part[2]->color.a = (float)obj->count_b / 20.0f) <= 0.0f) {
                obj->part[2]->color.a = 0.0f;
                obj->part[2]->active = 0;
                obj->step++;
            }
            obj->count_b--;
            break;
        case 1:
            break;
        }
        switch (obj->step2) {
        case 0:
            if (--obj->count_c == 0) {
                obj->count_c = 20;
                obj->step2++;
            }
            break;
        case 1:
            obj->part[3]->scale.x += 0.04f;
            obj->part[3]->scale.y += 0.01f;
            obj->part[3]->scale.z += 0.04f;
            obj->part[3]->rot.y += 0x1000;
            if ((obj->part[3]->color.a = (float)obj->count_c / 20.0f) <= 0.0f) {
                obj->part[3]->color.a = 0.0f;
                obj->part[3]->active = 0;
                obj->step2++;
            }
            obj->count_c--;
            break;
        case 2:
            break;
        }
        if (--obj->timer == 0) {
            obj->state = -1;
            break;
        }
        break;
    case 10:
        obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
        switch (obj->sub) {
        case 0:
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                obj_part_set_model(0, g_spr_bank_player_fx, 0);
            }
            obj_part_set_model(obj->part[2], &g_spr_bank_player_fx[obj->slot], 2);
            obj->part[2]->active = (((signed char)obj->visible), 1);
            obj->part[2]->flags = (obj->timer, 31);
            obj->part[2]->color.a = 1.0f;
            obj->part[2]->scale = k_fx_update_boss_shot_scale;
            SCALE(obj->part[2]);
            obj_part_set_model(obj->part[3], &g_spr_bank_player_fx[obj->slot], 2);
            obj->part[3]->active = (((signed char)obj->visible), 1);
            obj->part[3]->flags = (obj->timer, 31);
            obj->part[3]->color.a = 1.0f;
            obj->part[3]->scale = k_fx_update_boss_shot_scale;
            obj->part[3]->rot.x -= ANGLE_180;
            SCALE(obj->part[3]);
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[obj->slot], 4);
            obj->part[0]->active = (((signed char)obj->visible), 1);
            obj->part[0]->flags = (obj->timer, 31);
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->scale = k_fx_update_boss_shot_scale;
            SCALE(obj->part[0]);
            obj_part_set_model(obj->part[1], &g_spr_bank_player_fx[obj->slot], 4);
            obj->part[1]->active = (((signed char)obj->visible), 1);
            obj->part[1]->flags = (obj->timer, 31);
            obj->part[1]->color.a = 1.0f;
            obj->part[1]->scale = k_fx_update_boss_shot_scale;
            obj->part[1]->rot.x -= ANGLE_180;
            SCALE(obj->part[1]);
            obj_part_set_model(obj->part[4], &g_spr_bank_player_fx[obj->slot], 1);
            obj->part[4]->active = (((signed char)obj->visible), 1);
            obj->part[4]->flags = (obj->timer, 31);
            obj->part[4]->color.a = 1.0f;
            obj->part[4]->scale = k_fx_update_boss_shot_scale;
            SCALE(obj->part[4]);
            obj->alpha = 1.0f;
            obj->scale = k_fx_spawn_boss_shot_scale;
            obj->timer = 20;
            obj->count_a = 20;
            obj->sub++;
        case 1:
            if ((obj->alpha = (float)obj->count_a / 20.0f) <= 0.0f) {
                obj->alpha = 0.0f;
                obj->visible = 0;
                obj->state = -1;
                break;
            }
            obj->scale.x += 0.049999997f;
            obj->scale.y += 0.049999997f;
            obj->scale.z += 0.049999997f;
            obj->rot.x += 0x400;
            obj->rot.y += 0x400;
            obj->rot.z += 0x400;
            obj->count_a--;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
