/* @unit 0c0b97c0-0c0b9b0c -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_stage_b
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
typedef struct {
    char m[4];
} ModelBank;
extern char g_res_stage_b[];
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void obj_spawn_wangtang_shot_impact(GameObject *, char);
void fx_update_14(GameObject *o);

/* Fires Wang-Tang's energy ball (shot 14) from one of his joints, chosen by index, with attack record
   112. */
void fx_spawn_14(Fighter *fighter, unsigned char index)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = fighter->slot;
        obj->update = fx_update_14;
        obj->owner = (GameObject *)fighter;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->rot.x = fighter->rot.x;
        obj->rot.y = fighter->rot.y;
        obj->rot.z = fighter->rot.z;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][k_wt_ball_parts[index]],
            &obj->pos);
        obj_set_record_char(obj, 112);
        obj->hit_a = 1;
        obj->hit_b = 1;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[fighter->slot], 0);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Aims the ball at the opponent's height, spawns the ring in front of it and flies it at 50 units
   a frame. At a wall or after 60 frames it stops hitting, flattens for ten frames and disappears.
   */
void fx_update_14(GameObject *obj)
{
    float dx, dy, dz;
    int angle;
    ObjPart **part_slot;

    if (game_should_end_effects())
        obj->state = 3;
    switch (obj->state) {
    case 0:
        dx = obj->owner->owner->pos.x - obj->owner->pos.x;
        dy = obj->owner->owner->pos.y - obj->owner->pos.y;
        dz = obj->owner->owner->pos.z - obj->owner->pos.z;
        if (dx == 0.0f)
            dx = 0.000001f;
        if (dy == 0.0f)
            dy = 0.000001f;
        if (dz == 0.0f)
            dz = 0.000001f;
        angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f)
            angle += ANGLE_180;
        obj->rot.x = -(unsigned short)(angle + ANGLE_90);
        obj->vel.x = math_sin_angle16(HEADING_BASE - obj->rot.x) *
                     math_cos_angle16(HEADING_BASE - obj->rot.y) * 50.0f;
        obj->vel.y = math_cos_angle16(HEADING_BASE - obj->rot.x) * 50.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.x) *
                     math_sin_angle16(HEADING_BASE - obj->rot.y) * 50.0f;
        obj_spawn_wangtang_shot_impact(obj, 0);
        obj->special_flag = 2;
        obj->timer = 60;
        obj->state++;
    case 1:
        part_slot = obj->part;
        part_slot[0]->rot.z += 3094;
        if (obj->nwalls || --obj->timer == 0) {
            obj->pos.x -= obj->vel.x;
            obj->pos.y += obj->vel.y;
            obj->pos.z -= obj->vel.z;
            obj->hit_a = 0;
            obj->hit_b = 0;
            obj->timer = 10;
            obj->state++;
        } else {
            obj->pos.x += obj->vel.x;
            obj->pos.y -= obj->vel.y;
            obj->pos.z += obj->vel.z;
        }
        break;
    case 2:
        obj->scale.x += 0.39999998f;
        obj->scale.y += 0.39999998f;
        obj->scale.z -= 0.099999994f;
        if (--obj->timer == 0)
            obj->state++;
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
