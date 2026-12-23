/* @unit 0c03b4d0-0c03b86c -macsave=1 -extra=a=400 */
#define OWN_obj_part_change_model
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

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
    Obj *o;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = owner->id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_rouge_sparks;
        o->kind = kind;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = scale;
        o->pos = *pos;
        o->owner = owner;
        o->part->active = 1;
        o->part->flags = 575;
        obj_part_set_model(o->part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24),
                           (unsigned int)(math_rand_float() * 255.0f) % 16 + 10);
        o->part->scale.x = o->scale.x;
        o->part->scale.y = o->scale.y;
        o->part->scale.z = o->scale.z;
        o->part->color.r = 1.0f;
        o->part->color.g = 1.0f;
        o->part->color.b = 1.0f;
        o->timer = timer;
    }
}

typedef struct {
    signed char a, b;
} Work;
void fx_anim_flipbook_rouge_sparks(Obj *o)
{
    Work *w = (Work *)&o->work;
    if (--w->a < 0) {
        w->a = 1;
        if (++w->b > 16) {
            w->b = 0;
        }
        obj_part_change_model(o->part, ((char *)g_spr_bank_player_fx) + (signed char)(o->id * 24),
                     w->b + 10);
    }
}

void fx_tick_rouge_sparks(Obj *o)
{
    Fighter *pl;
    register float two = 2.0f;
    float zero = 0.0f;

    pl = (Fighter *)o->owner;
    if (o->owner == 0) {
        obj_destroy((GameObject *)o);
        return;
    }
    if (o->kind == 1) {
        if (pl->state_id != 28) {
            o->state = 99;
        }
    }
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        fx_anim_flipbook_rouge_sparks(o);
        switch (o->kind) {
        case 1:
            if (--o->timer < 0) {
                o->state++;
                o->timer = 10;
            }
            thunk_math_mat_get_translate(&PLAYER(o->id)->body[PLAYER(o->id)->power_form][12],
                                         &o->pos);
            break;
        case 0:
        case 2:
        default:
            goto d1;
        d1:
            if (--o->timer < 0) {
                o->state++;
                o->timer = 5;
            }
            o->pos.y += two;
            break;
        }
        break;
    case 2:
        fx_anim_flipbook_rouge_sparks(o);
        if (--o->timer < 0) {
            o->state++;
        }
        switch (o->kind) {
        case 0:
        default:
            o->pos.y += two;
            o->part->color.r -= 0.099999994f;
            o->part->color.g -= 0.099999994f;
            o->part->color.b -= 0.099999994f;
            break;
        case 2:
            o->pos.y += two;
            o->part->color.r -= 0.19999999f;
            o->part->color.g -= 0.19999999f;
            o->part->color.b -= 0.19999999f;
        }
        if (o->part->color.r < 0.0f) {
            o->part->color.r = zero;
        }
        if (o->part->color.g < 0.0f) {
            o->part->color.g = zero;
        }
        if (o->part->color.b < 0.0f) {
            o->part->color.b = zero;
        }
        goto end;
    end:
        break;
    default:
        goto d2;
    d2:
        obj_destroy((GameObject *)o);
        break;
    }
}
