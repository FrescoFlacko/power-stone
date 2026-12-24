/* @unit 0c0c2a20-0c0c2e5c -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char timer, frame, gen;
} FxRec;
#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int pl_angle_to_opponent(Fighter *pl);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record_char(GameObject *o, int c);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern void obj_destroy(GameObject *o);
extern void fx_update_29(GameObject *o);

/* Spawns one flame pillar (shot 29) around Rouge. idx is its direction in eighths of a turn from
   the opponent, and k the ring it belongs to: 200 units out plus 150 per ring. */
void fx_spawn_29(owner, idx, k) GameObject *owner;
char idx;
char k;
{
    GameObject *obj;
    int heading;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->kind = idx;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_29;
        heading = pl_angle_to_opponent(PLAYER(obj->slot));
        obj->pos.x = PLAYER(obj->slot)->pos.x +
                     math_sin_angle16((unsigned short)(obj->kind * ANGLE_45 + heading)) *
                         (float)(k * 150 + 200);
        obj->pos.z = PLAYER(obj->slot)->pos.z +
                     math_cos_angle16((unsigned short)(obj->kind * ANGLE_45 + heading)) *
                         (float)(k * 150 + 200);
        obj->pos.y = PLAYER(obj->slot)->ground_height;
        obj->scale = k_rouge_shot29_scale;
        obj->timer = 0;
        obj->hit_on[0] = 1;
        obj->hit_on[2] = 1;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
            29);
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
        obj->hit_a = 5;
        obj->hit_b = 5;
        {
            signed char *work = ((signed char *)&obj->rec);
            work[0] = work[1] = 0;
            work[2] = k;
        }
        obj_set_record_char(obj, 124);
    }
}

/* Spawns a full ring of eight flame pillars. */
void fx29_spawn_burst8(GameObject *owner, signed char k)
{
    int i;

    for (i = 0; i < 8; i++)
        fx_spawn_29(owner, i, k);
}

/* Steps the pillar through its six models. */
void fx29_advance_kid_frame(GameObject *obj)
{
    FxRec *rec = (FxRec *)((signed char *)&obj->rec);

    if (--rec->timer) {
        rec->timer = 2;
        if (++rec->frame > 5)
            rec->frame = 0;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_change_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
            rec->frame + 29);
    }
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U)
        rec = 0;
}

/* Raises the pillar over ten frames; the first pillar of a ring then spawns the next ring, up to
   ring 3. After that the pillar darkens and narrows. The turn speed is computed from n, which is
   never set: the original code has the same bug. The Dreamcast port fills it in and looks for
   `int n;` (tools/dc_gcc_prepare.py). */
void fx_update_29(GameObject *obj)
{
    int n;
    ObjPart **part_slot;
    FxRec *rec = (FxRec *)((signed char *)&obj->rec);
    int turn = (int)((n * 60 + 120) * ANGLE_TURN / DEGREES_TURN);

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->visible = 1;
        obj->timer = 10;
        obj->hit_on[0] = 0;
    case 1:
        fx29_advance_kid_frame(obj);
        obj->scale.y += 0.099999994f;
        if (obj->scale.y > 1.0f)
            obj->scale.y = 1.0f;
        obj->rot.y += turn;
        obj->rot.y &= ANGLE_MASK;
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 10;
            if (obj->kind == 0 && rec->gen < 3)
                fx29_spawn_burst8(obj, rec->gen + 1);
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->color.r = 1.0f;
            obj->part[0]->color.g = 1.0f;
            obj->part[0]->color.b = 1.0f;
        }
        break;
    case 2:
        if (--obj->timer < 0)
            obj->state++;
        obj->rot.y += turn;
        obj->rot.y &= ANGLE_MASK;
        part_slot = obj->part;
        obj->part[0]->color.r -= 0.0799999982f;
        obj->part[0]->color.g -= 0.0799999982f;
        obj->part[0]->color.b -= 0.0799999982f;
        if (obj->part[0]->color.r < 0.0f)
            obj->part[0]->color.r = 0.0f;
        if (obj->part[0]->color.g < 0.0f)
            (*part_slot)->color.g = 0.0f;
        if ((*part_slot)->color.b < 0.0f)
            (*part_slot)->color.b = 0.0f;
        obj->scale.x -= 0.049999997f;
        if (obj->scale.x < 9.99999975e-05f)
            obj->scale.x = 9.99999975e-05f;
        obj->scale.z -= 0.049999997f;
        if (obj->scale.z < 9.99999975e-05f)
            obj->scale.z = 9.99999975e-05f;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
