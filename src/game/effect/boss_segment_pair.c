/* @unit 0c0c9834-0c0c99c0 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos;
    char f0c;
    signed char flash_timer;
    signed char shard_side, pulse_part, pulse_timer;
    char p11[3];
} Sub;
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    Vec3 vel; /* 0x28 */
    Rot3 rvel; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    int mtx; /* 0x50 */
    char p54[0x90 - 0x54];
    int mtx_ptr; /* 0x90 */
} ObjPartView;

extern void fx_update_boss_beam(GameObject *o);
extern char g_spr_bank_player_fx[];

/* Spawns the beam of the boss */
void fx_spawn_boss_beam(GameObject *owner, unsigned char arg)
{
    GameObject *obj;
    ObjPartView *part;
    int link;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) == 0)
        return;
    obj->active = 1;
    obj->slot = owner->slot;
    obj->kind = owner->kind;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_update_boss_beam;
    obj->attach_mtx = 0;
    obj->scale.z = obj->scale.x = obj->scale.y = 1.0f;
    obj->hit_on[0] = 1;
    obj->hit_on[1] = 1;
    obj->hit_on[2] = 1;
    link = 0;
    ((ObjPartView **)obj->part)[0]->active = 1;
    ((ObjPartView **)obj->part)[0]->flags = DRAW_POS_ROT_SCALE;
    obj_part_set_model((ObjPart *)(((ObjPartView **)obj->part)[0]),
                       g_spr_bank_player_fx + (signed char)(owner->slot * SPR_BANK_SIZE), 7);
    ((ObjPartView **)obj->part)[0]->scale.z = 0.0f;
    ((ObjPartView **)obj->part)[0]->mtx_ptr = link;
    {
        ObjPartView **part_slot = (ObjPartView **)obj->part;
        link = (*part_slot++)->mtx;
        part = *part_slot;
    }
    obj_part_set_model((ObjPart *)part,
                       g_spr_bank_player_fx + (signed char)(owner->slot * SPR_BANK_SIZE), 6);
    part->active = 0;
    part->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    part->scale.y = part->scale.z = 1.0f;
    part->scale.x = 1.0f;
    obj->owner = owner;
    obj->count_a = arg;
    memset((Sub *)&obj->rec, 0, sizeof(Sub));
    (*(Sub *)&obj->rec).shard_side = 0;
    (*(Sub *)&obj->rec).pulse_part = 0;
    (*(Sub *)&obj->rec).pulse_timer = 8;
    fx_spawn_boss_segment_flash(obj);
}

/* Segment flash: copies the position and timer of its owner */
void fx_follow_owner_boss_segment_flash(GameObject *obj)
{
    Sub *sub = &(*(Sub *)&obj->owner->rec);
    obj->pos = sub->pos;
    obj->timer = sub->flash_timer;
}

/* Segment flash: tests if its owner is ending */
int fx_is_owner_ending_boss_segment_flash(GameObject *obj)
{
    GameObject *owner = obj->owner;
    if (owner->state >= 2)
        return 1;
    return 0;
}
