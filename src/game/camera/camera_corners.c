/* @unit 0c041e14-0c042150 -extra=a=400 -macsave=1 */
/* The shadow under each fighter. The names speak of camera corners, but both functions only draw the shadow: a
   flat model on the ground, stretched to the outline of the fighter. */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
typedef struct {
    float x, z;
} Lim;
extern struct {
    float v[11];
} k_stage_corner_frame_alphas;
extern Lim k_cam_corner_scale_limits[][2];

/* Spawns the shadow of a fighter: a flat model of the common set, drawn under everything else, as dark as the stage asks for */
void fx_spawn_stage_corner_frame(char id)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = id;
        obj->visible = 1;
        obj->flags = 0x40F;
        obj->prio = 1;
        obj->rot.x = obj->rot.z = 0;
        obj->alpha = k_stage_corner_frame_alphas.v[g_stage_id];
        obj->update = cam_frame_stage_corners;
        obj->part[0]->active = 1;
        obj->part[0]->flags = 31;
        obj_part_set_model(obj->part[0], g_res_kyoutsuu, 0);
    }
}

/* Update of the shadow: puts it on the ground below the fighter, finds the outline of the 19 body joints in the
   fighter's own axes and scales the model to it, not below a limit by character and form. The two shadows lie 1
   unit apart in height so that they do not flicker into each other. */
void cam_frame_stage_corners(register GameObject *obj)
{
    Vec3 view_pos, corner;
    float minz, maxz, minx, maxx;
    int i;

    minx = minz = 1000000.0f;
    maxx = maxz = -1000000.0f;
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        obj->visible = PLAYER(obj->slot)->visible;
        obj->pos = PLAYER(obj->slot)->pos;
        if (PLAYER(obj->slot)->ground_contact <= 0.0f)
            obj->pos.y = PLAYER(obj->slot)->ground_height;
        obj->rot.y = PLAYER(obj->slot)->rot.y;
        obj->pos.y += obj->slot * 1.0f + 2.5f;
        nlLoadMatrix(PLAYER(obj->slot)->mtx);
        nlInvertMatrix(0);
        for (i = 0; i < 19; i++) {
            thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][i],
                                         &corner);
            nlCalcPoint(&corner, &view_pos);
            if (view_pos.x > maxx)
                maxx = view_pos.x;
            if (view_pos.x < minx)
                minx = view_pos.x;
            if (view_pos.z > maxz)
                maxz = view_pos.z;
            if (view_pos.z < minz)
                minz = view_pos.z;
        }
        obj->part[0]->pos.x = (minx + maxx) / 2.0f;
        obj->part[0]->pos.z = (minz + maxz) / 2.0f;
        obj->part[0]->scale.x = (maxx - obj->part[0]->pos.x) * 1.3f;
        obj->part[0]->scale.z = (maxz - obj->part[0]->pos.z) * 1.3f;
        if (obj->part[0]->scale.x <
            k_cam_corner_scale_limits[PLAYER(obj->slot)->chara][PLAYER(obj->slot)->power_form].x)
            obj->part[0]->scale.x =
                k_cam_corner_scale_limits[PLAYER(obj->slot)->chara][PLAYER(obj->slot)->power_form]
                    .x;
        if (obj->part[0]->scale.z <
            k_cam_corner_scale_limits[PLAYER(obj->slot)->chara][PLAYER(obj->slot)->power_form].z)
            obj->part[0]->scale.z =
                k_cam_corner_scale_limits[PLAYER(obj->slot)->chara][PLAYER(obj->slot)->power_form]
                    .z;
        obj->part[0]->scale.x /= 50.0f;
        obj->part[0]->scale.z /= 50.0f;
        break;
    }
}
