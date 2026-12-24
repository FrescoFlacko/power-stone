/* @unit 0c037848-0c037ab8 -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active;
    unsigned char visible;
    unsigned char f2;
    signed char id;
    signed char f4;
    unsigned char prio;
    short flags;
    signed char phase;
    char pad09[0x10 - 9];
    void (*update)(Obj *);
    char pad14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    char pad38[0xEC - 0x38];
    short timer;
    char padee[0xF2 - 0xEE];
    short count_c;
    char padf4[0x2E0 - 0xF4];
    ObjPart *part[2];
    char pad2e8[0x71BA - 0x2E8];
    signed char state_id;
};

typedef struct {
    char p0[0x300];
    Joint mats[8][20];
    char pad[0x71F1 - 0x300 - 8 * 20 * 0xB0];
    signed char power_form;
} Pl;

extern char g_players[];
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern void obj_part_set_model(ObjPart *, void *, char);

void obj_tick_wt_joint_hit_ring(Obj *o);

/* Spawns two models for Wang-Tang's strike, both at zero size. */
void obj_spawn_wt_joint_hit_ring(Obj *owner)
{
    Obj *obj;
    int i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->id = owner->id;
        obj->update = obj_tick_wt_joint_hit_ring;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = owner->pos.x;
        obj->pos.y = owner->pos.y;
        obj->pos.z = owner->pos.z;
        obj->rot.x = owner->rot.x;
        obj->rot.y = owner->rot.y;
        obj->rot.z = owner->rot.z;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(
                obj->part[i],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE), i + 20);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj->part[i]->scale.x = 0.0f;
            obj->part[i]->scale.y = 0.0f;
            obj->part[i]->scale.z = 0.0f;
        }
    }
}

/* Follows Wang-Tang's joint 4, on the ground plane after the first frame, while part 1 stretches
   forwards for 18 frames. It ends early when the owner's count_c is 1 or the special move is over.
   */
void obj_tick_wt_joint_hit_ring(Obj *obj)
{
    Vec3 joint_pos;

    if (game_should_end_effects()) {
        obj->phase = 4;
    }
    switch (obj->phase) {
    case 0:
        obj->phase++;
        break;
    case 1:
        thunk_math_mat_get_translate(
            &PLAYER(obj->owner->id)->mats[PLAYER(obj->owner->id)->power_form][4], &joint_pos);
        obj->pos.x = joint_pos.x;
        obj->pos.y = joint_pos.y;
        obj->pos.z = joint_pos.z;
        obj->part[0]->scale.x = 1.0f;
        obj->part[0]->scale.y = 1.0f;
        obj->part[0]->scale.z = 1.0f;
        obj->part[1]->scale.x = 1.0f;
        obj->part[1]->scale.y = 1.0f;
        obj->part[1]->scale.z = 0.0f;
        obj->timer = 18;
        obj->phase++;
        break;
    case 2:
        if (--obj->timer == 0 || obj->owner->count_c == 1 ||
            obj->owner->state_id != PL_STATE_SPECIAL) {
            obj->phase++;
            return;
        }
        thunk_math_mat_get_translate(
            &PLAYER(obj->owner->id)->mats[PLAYER(obj->owner->id)->power_form][4], &joint_pos);
        obj->pos.x = joint_pos.x;
        obj->pos.z = joint_pos.z;
        obj->part[1]->scale.z += 0.5f;
        break;
    case 3:
        obj_destroy((GameObject *)obj);
        break;
    case 4:
        obj_destroy((GameObject *)obj);
        break;
    default:
        break;
    }
}
