/* @unit 0c0bed78-0c0bf488 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern signed char pl_tick_hitstop(GameObject *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern float math_rand_float(void);
extern void snd_play_char_voice(Fighter *, int);
extern void fx_spawn_four_particle_trail(GameObject *, int);

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

void fx_update_garuda_falling_shot(GameObject *o);

/* Spawns one of Garuda's ten falling shots */
void fx_spawn_garuda_falling_shot(Fighter *owner, signed char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 5, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_garuda_falling_shot;
        obj->pos = owner->pos;
        obj->vel.x = 0.0f;
        obj->vel.y = -40.0f;
        obj->vel.z = 0.0f;
        obj->acc.x = 0.0f;
        obj->acc.y = -1.0f;
        obj->acc.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->rot.x = ANGLE_90;
        obj->rot.y = 0;
        obj->rot.z = 0;
        obj->owner = (GameObject *)owner;
        obj->visible = 0;
        obj->work_d = kind;
        obj->hit_a = 2;
        obj->hit_b = 2;
        if (obj->work_d < 5)
            obj_set_record_char(obj, 117);
        else
            obj_set_record_char(obj, 113);
        obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 0);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
        obj->part[0]->scale.z = 3.0f;
        obj->timer = k_fx_spawn_garuda_falling_shot_timer_tbl[obj->work_d] + 10;
        obj_part_set_model(obj->part[1], &g_spr_bank_player_fx[owner->slot], 1);
        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[1]->color.a = 1.0f;
        obj->part[1]->scale.z = 3.0f;
        obj_part_set_model(obj->part[2], &g_spr_bank_player_fx[owner->slot], 15);
        obj->part[2]->active = 1;
        obj->part[2]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[2]->color.a = 1.0f;
        obj->part[2]->pos.z += 350.0f;
        obj->part[2]->scale.x = 0.0f;
        obj->part[2]->scale.y = 0.0f;
        obj->part[2]->scale.z = 0.0f;
        obj_part_set_model(obj->part[3], &g_spr_bank_player_fx[owner->slot], 16);
        obj->part[3]->active = 1;
        obj->part[3]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[3]->color.a = 1.0f;
        obj->part[3]->pos.z += 100.0f;
        obj->part[3]->scale.x = 0.0f;
        obj->part[3]->scale.y = 0.0f;
        obj->part[3]->scale.z = 0.0f;
        obj->count_a = 10;
        obj_part_set_model(obj->part[4], &g_spr_bank_player_fx[owner->slot], 17);
        obj->part[4]->active = 1;
        obj->part[4]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->part[4]->color.a = 1.0f;
        obj->part[4]->pos.z -= 100.0f;
        obj->part[4]->scale.x = 1.0f;
        obj->part[4]->scale.y = 1.0f;
        obj->part[4]->scale.z = 1.0f;
    }
}

/* Drops a shot from above the opponent */
void fx_update_garuda_falling_shot(GameObject *obj)
{
    Vec3 joint_pos;
    signed char phase;

    if (game_should_end_effects() == 1)
        obj->state = -1;
    switch (obj->state) {
    case 0:
        if (!pl_tick_hitstop(obj->owner)) {
            if (obj->timer == 10) {
                thunk_math_mat_get_translate(
                    &PLAYER(1 - obj->slot)->body[PLAYER(1 - obj->slot)->power_form][0], &obj->pos);
                if (obj->work_d <= 2) {
                } else {
                    obj->pos.x += (float)RAND(20) * 10.0f - 100.0f;
                    obj->pos.z += (float)RAND(20) * 10.0f - 100.0f;
                }
                obj->pos.y += 700.0f;
            }
            if (obj->timer-- == 0) {
                obj->timer = 180;
                obj->visible = 1;
                snd_play_char_voice((Fighter *)obj->owner, 50);
                obj->state++;
            }
        }
        if (((Fighter *)obj->owner)->state_id != PL_STATE_SPECIAL)
            obj->state = -1;
        break;
    case 1:
        obj->vel.y += obj->acc.y;
        obj->pos.y += obj->vel.y;
        phase = obj->timer;
        phase &= 7;
        obj->part[1]->scale.x = obj->part[1]->scale.y = obj->part[1]->scale.z =
            k_fx_update_garuda_falling_shot_scale_a[phase];
        phase = obj->timer;
        phase &= 3;
        obj->part[2]->scale.x = obj->part[2]->scale.y = obj->part[2]->scale.z =
            k_fx_update_garuda_falling_shot_scale_b[phase];
        obj->part[2]->rot.z += ANGLE_45;
        obj->part[3]->scale.x += 0.25f;
        obj->part[3]->scale.y += 0.25f;
        obj->part[3]->scale.z += 0.25f;
        obj->part[3]->rot.z += ANGLE_45;
        obj->part[3]->pos.z += 20.0f;
        if (--obj->count_a == 0) {
            obj->count_a = 10;
            obj->part[3]->scale.x = 0.0f;
            obj->part[3]->scale.y = 0.0f;
            obj->part[3]->scale.z = 0.0f;
            obj->part[3]->pos.z += 0.0f;
        }
        obj->part[4]->scale.z += 0.03f;
        if (--obj->timer == 0) {
            obj->state = 4;
            break;
        }
        thunk_math_mat_get_translate(
            &PLAYER(1 - obj->slot)->body[PLAYER(1 - obj->slot)->power_form][0], &joint_pos);
        if (obj->pos.y > joint_pos.y + 0.0f) {
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
        } else {
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 0;
        }
        if (obj->nwalls) {
            obj->part[1]->active = 0;
            obj->part[2]->active = 0;
            obj->part[3]->active = 0;
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
            fx_spawn_four_particle_trail(obj, 0);
            obj->timer = 8;
            obj->state = -1;
        }
        break;
    case 2:
        phase = obj->timer;
        phase &= 15;
        obj->rot.y += k_fx_update_garuda_falling_shot_rot[phase];
        obj->rot.y &= ANGLE_MASK;
        obj->part[4]->color.a = (float)obj->timer / 8.0f;
        if (--obj->timer == 0) {
            obj->part[4]->active = 0;
            obj->timer = 10;
            obj->state++;
        }
        break;
    case 3:
        if ((obj->part[0]->color.a = (float)obj->timer / 8.0f) <= 0.0f) {
            obj->part[0]->color.a = 0.0f;
            obj->part[0]->active = 0;
            obj->state++;
        }
        obj->timer--;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
