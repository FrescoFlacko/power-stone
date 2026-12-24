/* @unit 0c05a80c-0c05a96c */
/* Items: the number above a carried item and its place in the hand. */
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

/* Draws kind and remaining uses above the owner, or above the item when it lies on the stage. Skipped behind the
   camera and when either of two options is set. */
void item_draw_marker(GameObject *obj)
{
    Vec3 label_pos, view_dir, to_item;
    if (g_save_options[24] == 0 && g_save_options[25] == 0) {
        view_dir.x = ((G *)g_cam_records)[0].b.x - ((G *)g_cam_records)[0].a.x;
        view_dir.y = ((G *)g_cam_records)[0].b.y - ((G *)g_cam_records)[0].a.y;
        view_dir.z = ((G *)g_cam_records)[0].b.z - ((G *)g_cam_records)[0].a.z;
        math_vec3_normalize_fast(&view_dir);
        to_item.x = obj->pos.x - ((G *)g_cam_records)[0].a.x;
        to_item.y = obj->pos.y - ((G *)g_cam_records)[0].a.y;
        to_item.z = obj->pos.z - ((G *)g_cam_records)[0].a.z;
        math_vec3_normalize_fast(&to_item);
        if (math_vec3_dot(&view_dir, &to_item) < 0.0f)
            return;
        if (((Fighter *)obj->owner)) {
            label_pos = ((Fighter *)obj->owner)->pos;
            label_pos.y += 200.0f * ((Fighter *)obj->owner)->body_scale;
        } else {
            label_pos = obj->pos;
            label_pos.y += 100.0f;
        }
        ui_draw_world_number(&label_pos, obj->item_kind, obj->count_c, 0);
    }
}
/* Copies position and rotation for the item kind from two tables. */
void item_init_hold_pose(GameObject *obj)
{
    obj->pos = *(Vec3 *)((char *)t335f70 + (unsigned char)(obj->item_kind * 12));
    *(Vec3 *)((char *)obj + 44) = *(Vec3 *)((char *)t336048 + (unsigned char)(obj->item_kind * 12));
}
