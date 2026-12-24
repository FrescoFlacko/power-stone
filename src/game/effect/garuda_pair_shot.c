/* @unit 0c0c033c-0c0c07bc -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern Fighter g_players[2];
#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int math_atan2_angle16(float y, float x);
extern float math_signed_sqrt(float x);
extern float math_rand_float(void);
extern void obj_set_record_char(GameObject *o, int id);
extern int game_should_end_effects(void);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern signed char pl_tick_hitstop(GameObject *pl);
void fx_update_garuda_hand_shot(GameObject *o);

/* Spawns a shot that charges at Garuda's hand */
void fx_spawn_garuda_hand_shot(GameObject *source, char kind)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_garuda_hand_shot;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        i = 0;
        for (; i < 2; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj_part_set_model(obj->part[i], &g_spr_bank_player_fx[source->slot], i);
            obj->part[i]->color.a = 1.0f;
            continue;
        }
        obj->owner = source;
        obj->sub = kind;
        switch (kind) {
        case 0:
            obj->state = 10;
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
            obj->attach_mtx =
                (void *)((int)&((Fighter *)source)->body[((Fighter *)source)->power_form][12]);
            obj->pos.x = -20.0f;
            obj->pos.y = 0.0f;
            obj->pos.z = 0.0f;
            obj->scale.x = 0.0f;
            obj->scale.y = 0.0f;
            obj->scale.z = 0.0f;
            obj->rot.x += ANGLE_90;
            obj->rot.z += 0x38E;
            obj->part[1]->active = 0;
            obj->timer = 20;
            obj->count_a = 50;
            obj->count_b = 64;
            break;
        case 10:
            obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
            obj->state = 10;
            obj->pos.x += 0.0f;
            obj->pos.y += 100.0f;
            obj->pos.z += 0.0f;
            obj->scale.x = 0.0f;
            obj->scale.y = 0.0f;
            obj->scale.z = 0.0f;
            obj->rot.x -= ANGLE_90;
            obj->rot.y += ANGLE_90;
            obj->part[1]->active = 0;
            obj->timer = 20;
            obj->count_a = 50;
            obj->count_b = 64;
            break;
        }
    }
}

/* Grows the shot at the hand, then fires it */
void fx_update_garuda_hand_shot(GameObject *obj)
{
    Fighter *fighter;
    float speed;

    if (game_should_end_effects() == 1)
        obj->state = -1;
    if (((Fighter *)obj->owner)->state_id != PL_STATE_SPECIAL)
        obj->state = -1;
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
    switch (obj->state) {
    case 10:
        if (pl_tick_hitstop(obj->owner))
            break;
        obj->scale.x += 0.049999997f;
        obj->scale.y += 0.049999997f;
        obj->scale.z += 0.049999997f;
        if (--obj->timer == 0)
            obj->state++;
        obj->count_a--;
        obj->count_b--;
        break;
    case 11:
        if (pl_tick_hitstop(obj->owner))
            break;
        obj->scale.z += 0.066666663f;
        if (--obj->count_a == 0)
            obj->state++;
        obj->count_b--;
        break;
    case 12:
        if (!pl_tick_hitstop(obj->owner) && --obj->count_b == 0) {
            obj->timer = 0;
            obj->count_a = 120;
            obj->state++;
            obj->attach_mtx = 0;
            obj->rot.x = obj->owner->rot.x;
            obj->rot.y = obj->owner->rot.y;
            obj->rot.z = obj->owner->rot.z;
            if (obj->sub == 0) {
                thunk_math_mat_get_translate(
                    &(fighter = PLAYER(obj->slot))->body[fighter->power_form][12], &obj->pos);
                obj->rot.x -= 0x31C7;
            } else {
                obj->rot.x -= ANGLE_90;
            }
            obj->part[1]->active = 1;
        }
        break;
    case 13:
        speed = 80.0f;
        obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) *
                     math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
        obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) *
                     math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
        obj->vel.y = -(math_cos_angle16(-obj->rot.x + HEADING_BASE) * speed);
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->pos.y += obj->vel.y;
        if (--obj->count_a == 0 || obj->nwalls != 0)
            obj->state++;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
