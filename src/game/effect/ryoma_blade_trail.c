/* @unit 0c033cd0-0c0342a0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Joint m[20];
} MatSet;
typedef struct {
    char p0[9];
    signed char ctrl;
    char p0a[0x10B - 0x0A];
    signed char hitstop;
    char p10c[0x300 - 0x10C];
    MatSet mats[2]; /* 0x300 */
    char p1e80[0x3690 - 0x300 - 2 * 0xDC0];
    Joint m3690; /* 0x3690 */
    char p3740[0x71BA - 0x3690 - 0xB0];
    signed char state_id;
    char p71bb[0x71F1 - 0x71BB];
    signed char power_form;
    char p71f2[0x72D0 - 0x71F2];
} Player;
extern Player g_players[2];
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Runs the gathering while Ryoma is in one of a few attack states or throwing. The core pulses at
   the joint for count_a frames, slides to the blade tip while it shrinks over count_b frames, and
   the streaks then collapse. Each streak shrinks inwards over nine frames and restarts at a random
   angle. Hit stop pauses both counters. */
void fx_tick_ryoma_blade_trail(GameObject *obj)
{
    Vec3 tip;
    Vec3 local_pos;
    ObjPart *part;
    ObjPart **part_slot;
    int i, index;
    float ratio;
    int ctrl;
    int state_id;

    ctrl = ((Player *)((char *)g_players + (unsigned short)(obj->slot * 0x72D0)))->ctrl;
    if (ctrl == 0 || ctrl == 2) {
        if (((Player *)((char *)g_players + (unsigned short)(obj->slot * 0x72D0)))->ctrl ==
            PL_CTRL_THROWING) {
            goto ok;
        } else if ((state_id =
                        ((Player *)((char *)g_players + (unsigned short)(obj->slot * 0x72D0)))
                            ->state_id) == PL_STATE_ATTACK ||
                   state_id == 11 || state_id == 12 || state_id == 22 || state_id == 21) {
            goto ok;
        }
    }
    {
        obj->visible = 0;
        obj_destroy(obj);
        return;
    }
ok:
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->part[0]->rvel.x = 0x1555;
        obj->part[0]->rvel.y = 0x71C;
        obj->part[0]->rvel.z = 0x1C71;
        obj->timer = 0;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->visible = 0;
            obj->scale.x = obj->scale.y = obj->scale.z = 0.0f;
            break;
        case 1:
            obj->sub++;
            obj->visible = 1;
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        case 2:
            thunk_math_mat_get_translate(
                (Joint *)&g_players[obj->slot].mats[g_players[obj->slot].power_form], &obj->pos);
            obj->timer++;
            if (obj->timer & 2)
                obj->part[0]->scale.x -= 0.29999998f;
            else
                obj->part[0]->scale.x += 0.29999998f;
            obj->part[0]->scale.y = obj->part[0]->scale.z = obj->part[0]->scale.x;
            part = obj->part[0];
            math_vec3i_add(&part->rot, &part->rot, &part->rvel);
            if (g_players[obj->slot].hitstop)
                obj->count_a++;
            obj->count_a--;
            if (obj->count_a == 0)
                obj->sub++;
            index = 9 - obj->timer % 9;
            part_slot = &obj->part[1];
            for (i = 9; i != 0; i--) {
                part = *part_slot++;
                if (--index < 1) {
                    index = 9;
                    part->active = 1;
                    part->rot.x = RAND(128) << 9;
                    part->rot.y = RAND(128) << 9;
                    part->rot.z = RAND(128) << 9;
                }
                part->scale.y = (float)index * 1.0f;
                part->scale.x = (float)index * 0.111111104f;
                part->scale.z = part->scale.x;
            }
            break;
        case 3:
            obj->timer++;
            thunk_math_mat_get_translate(
                (Joint *)&g_players[obj->slot].mats[g_players[obj->slot].power_form], &obj->pos);
            local_pos.x = local_pos.y = 0.0f;
            local_pos.z = 100.0f;
            nlSelectMatrixStack(1);
            nlLoadMatrix(&g_players[obj->slot].m3690);
            nlCalcPoint(&local_pos, &tip);
            math_vec3_sub(&tip, &tip, &obj->pos);
            ratio = (float)obj->count_b / (float)obj->count_c;
            obj->part[0]->scale.y = obj->part[0]->scale.z = obj->part[0]->scale.x = ratio;
            ratio = 1.0f - ratio;
            math_vec3_mul_xyz(&tip, ratio, ratio, ratio);
            math_vec3_add(&obj->pos, &obj->pos, &tip);
            part = obj->part[0];
            math_vec3i_add(&part->rot, &part->rot, &part->rvel);
            if (g_players[obj->slot].hitstop)
                obj->count_b++;
            obj->count_b--;
            if (obj->count_b == 0) {
                obj->sub++;
                obj->count_b = 9;
            }
            index = 9 - obj->timer % 9;
            part_slot = &obj->part[1];
            for (i = 9; i != 0; i--) {
                part = *part_slot++;
                if (--index < 1) {
                    index = 9;
                    part->active = 1;
                    part->rot.x = RAND(128) << 9;
                    part->rot.y = RAND(128) << 9;
                    part->rot.z = RAND(128) << 9;
                }
                part->scale.y = (float)index * 1.0f;
                part->scale.x = (float)index * 0.111111104f;
                part->scale.z = part->scale.x;
            }
            break;
        case 4:
            local_pos.x = local_pos.y = 0.0f;
            local_pos.z = 100.0f;
            nlSelectMatrixStack(1);
            nlLoadMatrix(&g_players[obj->slot].m3690);
            nlCalcPoint(&local_pos, &obj->pos);
            part_slot = &obj->part[1];
            for (i = 9; i != 0; i--) {
                part = *part_slot++;
                part->scale.y -= 1.0f;
                part->scale.x -= 0.111111104f;
                if (part->scale.y < 0.0f)
                    part->scale.y = 0.0f;
                if (part->scale.x < 0.0f)
                    part->scale.x = 0.0f;
                part->scale.z = part->scale.x;
            }
            obj->count_b--;
            if (obj->count_b == 0)
                obj->state++;
            break;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
