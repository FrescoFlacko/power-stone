/* @unit 0c0c571c-0c0c6094 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_pl_get_hit_count_of_opponent
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char state;
    char pad[3];
    float dist;
} Work;
typedef struct {
    char p0[0x300];
    signed char face4_active;
    char p301[0x350 - 0x301];
    int face4_node;
    char p354[0x400 - 0x354];
    int face5_node;
    char p404[0x14A0 - 0x404];
} PlSubA;
typedef struct {
    char p0[0x90];
    int hand_l_node;
    char p94[0x6E0 - 0x94];
} PlSubB;
typedef struct Pl Pl;
struct Pl {
    char p0[3];
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    char p5[0x1C - 5];
    Pl *link; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    char p38[0x300 - 0x38];
    Joint mats[2][20]; /* 0x300 */
    PlSubA subA[2]; /* 0x1E80 */
    char p47c0[0x5580 - 0x1E80 - 2 * 0x14A0];
    PlSubB subB[2]; /* 0x5580 */
    char p6340[0x71F1 - 0x5580 - 2 * 0x6E0];
    signed char power_form; /* 0x71F1 */
};
extern char g_players[];
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void fx_spawn_kraken_spin_rings(void *, char);
extern void fx_spawn_kraken_spinners(GameObject *, int);
extern char pl_get_hit_count_of_opponent(void *);


/* Spawns the hook that Kraken fires from his arm */
GameObject *fx_spawn_kraken_hook(Pl *fighter, signed char kind)
{
    GameObject *obj;
    ObjPart *part;
    Work *work;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->slot = fighter->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        if (fighter->id)
            obj->prio = LIGHT_P2;
        else
            obj->prio = LIGHT_P1;
        obj->update = fx_update_kraken_hook;
        thunk_math_mat_get_translate(&PLAYER(fighter->id)->mats[PLAYER(fighter->id)->power_form][8],
                                     &obj->pos);
        obj->rot = fighter->rot;
        obj->owner = (GameObject *)fighter;
        obj->kind = kind;
        obj->hit_a = 1;
        obj->hit_b = 1;
        obj_set_record_char(obj, obj->kind * 3 + 120);
        for (i = 0; i < 3; i++) {
            part = obj->part[i];
            part->active = 1;
            part->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(part, &g_spr_bank_player_fx[fighter->id], 0);
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 1.0f;
            switch (i) {
            case 0:
                part->model = fighter->subA[fighter->power_form].face4_node;
                break;
            case 1:
                part->model = fighter->subA[fighter->power_form].face5_node;
                break;
            case 2:
                part->model = fighter->subB[fighter->power_form].hand_l_node;
                break;
            }
        }
        work = &(*(Work *)&obj->rec);
        work->state = 1;
        return obj;
    }
    return 0;
}

/* Tests if Kraken's hook touches the opponent */
int fx_kraken_hook_has_hit_opponent(GameObject *obj)
{
    int i;

    if (obj->ncontacts) {
        for (i = 0; i < 5; i++) {
            if (obj->contacts[i] == obj->owner->owner)
                return 0;
        }
        return 1;
    }
    return 0;
}

/* Starts the return of Kraken's hook */
void fx_kraken_hook_start_retract(GameObject *obj, Work *work)
{
    work->state = 3;
    obj->sub = 2;
    obj->step = 0;
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
}

/* Moves Kraken's hook out, holds and returns it */
void fx_update_kraken_hook(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;
    Work *work = &(*(Work *)&obj->rec);
    Vec3 to_target;
    int i, pulse;

    switch (obj->state) {
    case 0:
        obj->timer = 33;
        obj->vel.y = 0.0f;
        obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) * 30.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) * 30.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
        obj->part[0]->rot.x = -ANGLE_90;
        obj->part[1]->rot.x = -ANGLE_90;
        obj->part[0]->rot.z = ANGLE_90;
        obj->part[1]->rot.z = ANGLE_90;
        obj->part[2]->rot.z = ANGLE_90;
        obj->part[2]->pos.x += -10.0f;
        obj->part[2]->pos.z += -5.0f;
        obj->part[0]->rot.x += -ANGLE_90;
        obj->part[1]->rot.x += ANGLE_90;
        fx_spawn_kraken_spin_rings(obj, 1);
        for (i = 0; i < 10; i++)
            fx_spawn_kraken_spinners(obj, i);
        obj->state++;
    case 1:
        if (fighter->subA[fighter->power_form].face4_active == 1) {
            work->state = 0;
            obj->visible = 0;
            obj->state = 2;
            obj->step = 0;
            obj->sub = 0;
            break;
        }
        switch (obj->sub) {
        case 0:
            if (obj->hit_count) {
                if (pl_get_hit_count_of_opponent(obj)) {
                    obj->sub = 3;
                    break;
                }
                obj->hit_count = 0;
            }
            if (obj->nwalls || fx_kraken_hook_has_hit_opponent(obj)) {
                work->state = 2;
                obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
                obj->sub = 1;
                break;
            } else if (obj->timer == 0) {
                fx_kraken_hook_start_retract(obj, work);
                break;
            }
            obj->pos.x += obj->vel.x;
            obj->pos.y += obj->vel.y;
            obj->pos.z += obj->vel.z;
            obj->timer--;
            break;
        case 1:
            if (work->state == 9) {
                fx_kraken_hook_start_retract(obj, work);
                break;
            }
            switch (obj->step) {
            case 0:
                obj->timer = 4;
                obj->step++;
            case 1:
                obj->part[0]->rot.x += 0x1000;
                obj->part[1]->rot.x += -0x1000;
                if (--obj->timer == 0)
                    obj->step++;
                break;
            }
            break;
        case 2:
            switch (obj->step) {
            case 0:
                obj->part[0]->rot.x = -ANGLE_90;
                obj->part[1]->rot.x = -ANGLE_90;
                thunk_math_mat_get_translate(
                    &PLAYER(fighter->id)->mats[PLAYER(fighter->id)->power_form][8], &to_target);
                to_target.x -= obj->pos.x;
                to_target.y -= obj->pos.y;
                to_target.z -= obj->pos.z;
                work->dist = _builtin_sqrtf(math_pow_float(to_target.x, 2.0f) +
                                            math_pow_float(to_target.z, 2.0f));
                work->dist = _builtin_sqrtf(math_pow_float(to_target.y, 2.0f) +
                                            math_pow_float(work->dist, 2.0f));
                obj->rot.y = -math_atan2_angle16(to_target.z, to_target.x) - ANGLE_90;
                if ((obj->timer = (short)(work->dist / 40.0f)) == 0) {
                    thunk_math_mat_get_translate(
                        &PLAYER(fighter->id)->mats[PLAYER(fighter->id)->power_form][8], &obj->pos);
                    work->state = 0;
                    obj->state = 2;
                    obj->step = 0;
                    obj->sub = 0;
                    break;
                }
                obj->vel.x = to_target.x / (float)obj->timer;
                obj->vel.y = to_target.y / (float)obj->timer;
                obj->vel.z = to_target.z / (float)obj->timer;
                obj->step++;
            case 1:
                if (--obj->timer == 0) {
                    thunk_math_mat_get_translate(
                        &PLAYER(fighter->id)->mats[PLAYER(fighter->id)->power_form][8], &obj->pos);
                    work->state = 0;
                    obj->state = 2;
                    obj->step = 0;
                    obj->sub = 0;
                    break;
                }
                obj->pos.x += obj->vel.x;
                obj->pos.y += obj->vel.y;
                obj->pos.z += obj->vel.z;
                break;
            }
            break;
        case 3:
            if (work->state == 9) {
                fx_kraken_hook_start_retract(obj, work);
                break;
            }
            switch (obj->step) {
            case 0:
                obj->hit_count = 0;
                obj->timer = 60;
                obj->count_a = 15;
                obj->count_b = 1;
                obj->count_c = 0;
                obj->scale.x = obj->scale.y = obj->scale.z = 4.0f;
                {
                    ObjPart **parts = obj->part;
                    ObjPart *part0, *part1, *part2;

                    part0 = parts[0];
                    part1 = parts[1];
                    part2 = parts[2];
                    part0->scale.x = part0->scale.y = part0->scale.z = part1->scale.x =
                        part1->scale.y = part1->scale.z = part2->scale.x = part2->scale.y =
                            part2->scale.z = 0.5f;
                    /* never runs: steers SHC's register and scheduling choices (README.md) */
                    if (0U) {
                        if (part0 == part1 || part1 == part2) {
                            return;
                        }
                        if (part0 && parts) {
                            return;
                        }
                    }
                }
                if (fighter->link->kind != 10) {
                    thunk_math_mat_get_translate(
                        &PLAYER(fighter->link->id)->mats[PLAYER(fighter->link->id)->power_form][0],
                        &to_target);
                    to_target.x -= math_sin_angle16(obj->rot.y) * 60.0f;
                    to_target.z -= math_cos_angle16(obj->rot.y) * 60.0f;
                    to_target.x -= obj->pos.x;
                    to_target.y -= obj->pos.y;
                    to_target.z -= obj->pos.z;
                    fighter->link->pos.x -= to_target.x;
                    fighter->link->pos.y -= to_target.y;
                    fighter->link->pos.z -= to_target.z;
                }
                obj->step++;
            case 1:
                if (--obj->count_a == 0) {
                    obj_set_record_char(obj, obj->kind * 3 + (signed char)obj->count_b + 120);
                    obj->count_a = 15;
                    obj->count_b++;
                    if (obj->count_b >= 3)
                        obj->step++;
                }
                break;
            default:
                if (pl_get_hit_count_of_opponent(obj))
                    fx_kraken_hook_start_retract(obj, work);
                break;
            }
            pulse = obj->count_c;
            if (pulse > 7)
                pulse = 15 - pulse;
            obj->part[0]->rot.x = -ANGLE_90 - pulse * 0x888;
            obj->part[1]->rot.x = -ANGLE_90 + pulse * 0x888;
            if (--obj->count_c < 0)
                obj->count_c = 14;
            if (--obj->timer <= 0)
                fx_kraken_hook_start_retract(obj, work);
            break;
        }
        thunk_math_mat_get_translate(&PLAYER(fighter->id)->mats[PLAYER(fighter->id)->power_form][8],
                                     &to_target);
        to_target.x -= obj->pos.x;
        to_target.y -= obj->pos.y;
        to_target.z -= obj->pos.z;
        work->dist =
            _builtin_sqrtf(math_pow_float(to_target.x, 2.0f) + math_pow_float(to_target.z, 2.0f));
        work->dist =
            _builtin_sqrtf(math_pow_float(to_target.y, 2.0f) + math_pow_float(work->dist, 2.0f));
        break;
    case 2:
        work->state = 0;
        obj->state++;
        obj->visible = 0;
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
