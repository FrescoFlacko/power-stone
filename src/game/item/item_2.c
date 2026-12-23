/* @unit 0c05a80c-0c05a96c */
#include "game/globals.h"
#include "game/protos.h"

extern char g_save_options[];
typedef struct {
    char pad[0xbc];
    Vec3 a;
    char pad2[0xec - 0xc8];
    Vec3 b;
} G;
extern void ui_draw_world_number(Vec3 *, int, int, int);
extern char _quick_odd_mvn;
void item_draw_marker(GameObject *p)
{
    Vec3 c, b, a;
    if (g_save_options[24] == 0 && g_save_options[25] == 0) {
        b.x = ((G *)g_cam_records)[0].b.x - ((G *)g_cam_records)[0].a.x;
        b.y = ((G *)g_cam_records)[0].b.y - ((G *)g_cam_records)[0].a.y;
        b.z = ((G *)g_cam_records)[0].b.z - ((G *)g_cam_records)[0].a.z;
        math_vec3_normalize_fast(&b);
        a.x = p->pos.x - ((G *)g_cam_records)[0].a.x;
        a.y = p->pos.y - ((G *)g_cam_records)[0].a.y;
        a.z = p->pos.z - ((G *)g_cam_records)[0].a.z;
        math_vec3_normalize_fast(&a);
        if (math_vec3_dot(&b, &a) < 0.0f)
            return;
        if (((Fighter *)p->owner)) {
            c = ((Fighter *)p->owner)->pos;
            c.y += 200.0f * ((Fighter *)p->owner)->body_scale;
        } else {
            c = p->pos;
            c.y += 100.0f;
        }
        ui_draw_world_number(&c, p->item_kind, p->count_c, 0);
    }
}
void item_init_hold_pose(GameObject *p)
{
    p->pos = *(Vec3 *)((char *)t335f70 + (unsigned char)(p->item_kind * 12));
    *(Vec3 *)((char *)p + 44) = *(Vec3 *)((char *)t336048 + (unsigned char)(p->item_kind * 12));
}
