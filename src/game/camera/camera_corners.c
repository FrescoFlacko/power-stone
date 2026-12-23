/* @unit 0c041e14-0c042150 -extra=a=400 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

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

void fx_spawn_stage_corner_frame(char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = id;
        o->visible = 1;
        o->flags = 0x40F;
        o->prio = 1;
        o->rot.x = o->rot.z = 0;
        o->alpha = k_stage_corner_frame_alphas.v[g_stage_id];
        o->update = cam_frame_stage_corners;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], g_res_kyoutsuu, 0);
    }
}

void cam_frame_stage_corners(register GameObject *o)
{
    Vec3 w, v;
    float minz, maxz, minx, maxx;
    int i;

    minx = minz = 1000000.0f;
    maxx = maxz = -1000000.0f;
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        o->visible = PLAYER(o->slot)->visible;
        o->pos = PLAYER(o->slot)->pos;
        if (PLAYER(o->slot)->ground_contact <= 0.0f)
            o->pos.y = PLAYER(o->slot)->ground_height;
        o->rot.y = PLAYER(o->slot)->rot.y;
        o->pos.y += o->slot * 1.0f + 2.5f;
        nlLoadMatrix(PLAYER(o->slot)->mtx);
        nlInvertMatrix(0);
        for (i = 0; i < 19; i++) {
            thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][i],
                                         &v);
            nlCalcPoint(&v, &w);
            if (w.x > maxx)
                maxx = w.x;
            if (w.x < minx)
                minx = w.x;
            if (w.z > maxz)
                maxz = w.z;
            if (w.z < minz)
                minz = w.z;
        }
        o->part[0]->pos.x = (minx + maxx) / 2.0f;
        o->part[0]->pos.z = (minz + maxz) / 2.0f;
        o->part[0]->scale.x = (maxx - o->part[0]->pos.x) * 1.3f;
        o->part[0]->scale.z = (maxz - o->part[0]->pos.z) * 1.3f;
        if (o->part[0]->scale.x <
            k_cam_corner_scale_limits[PLAYER(o->slot)->chara][PLAYER(o->slot)->power_form].x)
            o->part[0]->scale.x =
                k_cam_corner_scale_limits[PLAYER(o->slot)->chara][PLAYER(o->slot)->power_form].x;
        if (o->part[0]->scale.z <
            k_cam_corner_scale_limits[PLAYER(o->slot)->chara][PLAYER(o->slot)->power_form].z)
            o->part[0]->scale.z =
                k_cam_corner_scale_limits[PLAYER(o->slot)->chara][PLAYER(o->slot)->power_form].z;
        o->part[0]->scale.x /= 50.0f;
        o->part[0]->scale.z /= 50.0f;
        break;
    }
}
