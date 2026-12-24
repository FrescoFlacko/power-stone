/* @unit 0c03fd08-0c040260 -extra=a=400 */
#include "game/globals.h"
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
    signed char step; /* 0x00A */
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
    void (*update)(Obj *); /* 0x010 */
    char p14[4];
    Obj *next; /* 0x018 */
    Obj *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short count_a;
    short ff0;
    short count_c;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    int attach_mtx; /* 0x118 */
    char p11c[0x270 - 0x11C];
    float f270, f274, f278; /* 0x270 */
    char p27c[0x2A8 - 0x27C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D4 - 0x2A9];
    float ground; /* 0x2D4 */
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10]; /* 0x2E0 */
    signed char f308[20]; /* 0x308 */
};
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
#define PLAYER(n) (&g_players[n])
extern GameObject *obj_create_beside(int, GameObject *, int, int, int);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern void math_mat_transform_point(Vec3 *v, Joint *m);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern int math_atan_angle16(float x);
extern float math_sin_angle16(int a);
extern void fx_tick_boss_scatter(Obj *o);
void fx_aim_at_target(Obj *o, Fighter *tgt);
void fx_tick_boss_target_beam(Obj *o);
void fx_spawn_boss_scatter(Obj *owner);
#define COLOR(p) (*(Vec3 *)&(p)->color.r)
#define AIM_MAT(pl) ((Joint *)((char *)(pl) + 0x47C0))
#define PHASE(p) (*(short *)&(p)->vel.x)

/* Attaches the beam's charging glow to the owner's right hand and spawns three groups of particles
   around it. */
void fx_spawn_boss_target_beam(Fighter *owner)
{
    Obj *obj;
    ObjPart *part;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->id = ((Obj *)owner)->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_boss_target_beam;
        obj->pos = k_boss_scatter_zero;
        obj->scale = k_boss_scatter_one;
        obj->rot = k_boss_target_beam_rot;
        obj->pos.z = 50.0f;
        obj->pos.y = -30.0f;
        obj->count_a = 80;
        obj->count_c = 0;
        obj->attach_mtx = (int)((Joint *)((Fighter *)owner)->hand_r);
        obj->owner = (Obj *)owner;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(part, SPR(((Obj *)owner)->id), 17);
        part->flags = DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->pos = k_boss_scatter_zero;
        part->scale = k_boss_scatter_zero;
        part->scale.z = 1.0f;
        COLOR(part) = k_boss_scatter_zero;
        fx_spawn_boss_scatter(obj);
        fx_spawn_boss_scatter(obj);
        fx_spawn_boss_scatter(obj);
    }
}

/* Places the beam in front of the fighter's aiming joint, 200 units above the fighter's position,
   and turns it to face away from the fighter. */
void fx_aim_at_target(Obj *obj, Fighter *fighter)
{
    Vec3 from_fighter;
    int angle;

    obj->pos.x = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.z = 70.0f;
    math_mat_transform_point(&obj->pos, AIM_MAT(fighter));
    obj->pos.y = fighter->pos.y + 200.0f;
    math_vec3_sub(&from_fighter, &obj->pos, &fighter->pos);
    if (from_fighter.z == 0.0f) {
        from_fighter.z = 9.99999975e-06f;
    }
    angle = math_atan_angle16(from_fighter.x / from_fighter.z);
    if (from_fighter.z < 0.0f) {
        angle += ANGLE_180;
    }
    obj->rot = fighter->rot;
    obj->rot.x += fighter->aim_angle;
    obj->rot.y = angle;
}

/* Runs the beam: the glow brightens and grows at the hand, shrinks away after 80 frames, and is
   replaced by the beam model, which is re-aimed every frame. The beam pulses once the owner's
   motion changes and closes when the owner's count_a is set. It ends at once if the owner leaves
   the special-move state. */
void fx_tick_boss_target_beam(register Obj *obj)
{
    Fighter *owner = (Fighter *)obj->owner;
    ObjPart *part;
    ObjPart *beam_part;

    if (owner->state_id != PL_STATE_SPECIAL) {
        obj->state = 9;
    }
    if (obj->count_a != 0) {
        obj->count_a--;
    }
    part = obj->part[0];
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 60;
    case 1:
        beam_part = obj->part[0];
        if (beam_part->color.r < 1.0f) {
            beam_part->color.r += 0.0333333313f;
            beam_part->color.g += 0.0333333313f;
            beam_part->color.b = beam_part->color.b + 0.0333333313f;
            if (beam_part->color.b >= 1.0f) {
                COLOR(beam_part) = k_boss_scatter_one;
            }
        }
        if (beam_part->scale.x < 2.0f) {
            beam_part->scale.x += 0.0333333313f;
            beam_part->scale.y += 0.0333333313f;
        }
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        if (obj->count_a == 0) {
            obj->state++;
            obj->count_c = 1;
        }
        break;
    case 3:
        part = obj->part[0];
        part->scale.x -= 0.133333325f;
        part->scale.y -= 0.133333325f;
        if (part->scale.y <= 0.0f) {
            obj->state++;
            obj->visible = 1;
            obj->attach_mtx = 0;
            obj_part_change_model(part, SPR(obj->id), 13);
            obj->pos.z = 130.0f;
            part->flags = DRAW_SCALE;
            part->scale.x = part->scale.y = 0.5f;
            part->scale.z = 1.0f;
            fx_aim_at_target(obj, owner);
        }
        break;
    case 4:
        fx_aim_at_target(obj, owner);
        if (owner->motion_id != 99) {
            obj->state++;
            PHASE(part) = 0x1000;
        }
        break;
    case 5:
        fx_aim_at_target(obj, owner);
        part->scale.x = part->scale.y = math_sin_angle16(PHASE(part)) * 1.0f;
        PHASE(part) = (PHASE(part) + 0x1000) & 0x3FFF;
        if (((Obj *)owner)->count_a != 0) {
            obj->state = 8;
            part->vel.y = part->scale.x / 10.0f;
        }
        break;
    case 8:
        fx_aim_at_target(obj, owner);
        beam_part = obj->part[0];
        beam_part->scale.x -= beam_part->vel.y;
        beam_part->scale.y -= beam_part->vel.y;
        if (beam_part->scale.y <= 0.0f) {
            obj->state++;
        }
        break;
    case 9:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Spawns ten hidden particles beside the glow and attached to the same joint; fx_tick_boss_scatter
   shows and moves them. */
void fx_spawn_boss_scatter(Obj *owner)
{
    Obj *obj;
    ObjPart *part;
    int i;

    if ((obj = (Obj *)obj_create_beside(OBJ_CLASS_FX, (GameObject *)owner, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_boss_scatter;
        obj->pos = owner->pos;
        obj->scale = k_boss_scatter_one;
        obj->rot = k_boss_target_beam_rot;
        obj->attach_mtx = owner->attach_mtx;
        obj->owner = owner;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            part->active = 0;
            obj_part_set_model(part, SPR(obj->id), 16);
            part->flags = DRAW_POS | DRAW_BILLBOARD | DRAW_TINT;
            part->scale = k_boss_scatter_one;
            part->rot = k_boss_target_beam_rot;
        }
    }
}
