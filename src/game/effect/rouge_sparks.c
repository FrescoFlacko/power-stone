/* @unit 0c03b4d0-0c03b86c -macsave=1 -extra=a=400 */
#define OWN_obj_part_change_model
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    char p0a[6];
    void (*update)(Obj *); /* 0x010 */
    char p14[0x1C - 0x14];
    Obj *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    char p38[0x50 - 0x38];
    Vec3 scale; /* 0x050 */
    char p5c[0xEC - 0x5C];
    short timer; /* 0x0EC */
    char pee[0x2E0 - 0xEE];
    ObjPart *part; /* 0x2E0 */
    char p2e4[0x308 - 0x2E4];
    struct {
        signed char a, b;
    } work; /* 0x308 */
};
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern ResModel g_spr_bank_player_fx[];
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
void fx_tick_rouge_sparks(Obj *o);

void fx_spawn_rouge_sparks(Obj *owner, Vec3 *pos, int timer, int kind, float scale)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_sparks;
        obj->kind = kind;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = scale;
        obj->pos = *pos;
        obj->owner = owner;
        obj->part->active = 1;
        obj->part->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        obj_part_set_model(
            obj->part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE),
            (unsigned int)(math_rand_float() * RAND_SPAN) % 16 + 10);
        obj->part->scale.x = obj->scale.x;
        obj->part->scale.y = obj->scale.y;
        obj->part->scale.z = obj->scale.z;
        obj->part->color.r = 1.0f;
        obj->part->color.g = 1.0f;
        obj->part->color.b = 1.0f;
        obj->timer = timer;
    }
}

typedef struct {
    signed char a, b;
} Work;
/* Advances the 17-frame flipbook of this effect */
void fx_anim_flipbook_rouge_sparks(Obj *obj)
{
    Work *work = (Work *)&obj->work;
    if (--work->a < 0) {
        work->a = 1;
        if (++work->b > 16) {
            work->b = 0;
        }
        obj_part_change_model(
            obj->part, ((char *)g_spr_bank_player_fx) + (signed char)(obj->id * SPR_BANK_SIZE),
            work->b + 10);
    }
}

/* Plays the spark's model animation, then darkens it. Kind 1 stays on joint 12 while the throw
   lasts; the others rise two units a frame, and kind 2 darkens twice as fast. */
void fx_tick_rouge_sparks(Obj *obj)
{
    Fighter *fighter;
    register float two = 2.0f;
    float zero = 0.0f;

    fighter = (Fighter *)obj->owner;
    if (obj->owner == 0) {
        obj_destroy((GameObject *)obj);
        return;
    }
    if (obj->kind == 1) {
        if (fighter->state_id != PL_STATE_THROW) {
            obj->state = 99;
        }
    }
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        fx_anim_flipbook_rouge_sparks(obj);
        switch (obj->kind) {
        case 1:
            if (--obj->timer < 0) {
                obj->state++;
                obj->timer = 10;
            }
            thunk_math_mat_get_translate(&PLAYER(obj->id)->body[PLAYER(obj->id)->power_form][12],
                                         &obj->pos);
            break;
        case 0:
        case 2:
        default:
            goto d1;
        d1:
            if (--obj->timer < 0) {
                obj->state++;
                obj->timer = 5;
            }
            obj->pos.y += two;
            break;
        }
        break;
    case 2:
        fx_anim_flipbook_rouge_sparks(obj);
        if (--obj->timer < 0) {
            obj->state++;
        }
        switch (obj->kind) {
        case 0:
        default:
            obj->pos.y += two;
            obj->part->color.r -= 0.099999994f;
            obj->part->color.g -= 0.099999994f;
            obj->part->color.b -= 0.099999994f;
            break;
        case 2:
            obj->pos.y += two;
            obj->part->color.r -= 0.19999999f;
            obj->part->color.g -= 0.19999999f;
            obj->part->color.b -= 0.19999999f;
        }
        if (obj->part->color.r < 0.0f) {
            obj->part->color.r = zero;
        }
        if (obj->part->color.g < 0.0f) {
            obj->part->color.g = zero;
        }
        if (obj->part->color.b < 0.0f) {
            obj->part->color.b = zero;
        }
        goto end;
    end:
        break;
    default:
        goto d2;
    d2:
        obj_destroy((GameObject *)obj);
        break;
    }
}
