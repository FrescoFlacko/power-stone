/* @unit 0c020258-0c0203d0 -macsave=1 */
/* Draws the button prompts of the VMU screens */
#include "game/globals.h"
#include "game/protos.h"

typedef struct V {
    float f0, x, y, z, scale_x, scale_y, f6, f7, f8, f9;
    int i10;
    float alpha;
    float f12;
    int i13;
} V;
typedef struct R {
    char p0;
    signed char b1;
    char p2[8];
    short h10;
} R;
extern R g_vmu_menu_work;
extern void ui_sprite_queue_add(UiSprite *, void *, int, int, int, int);
void vmu_menu_draw_buttons(void)
{
    V sprite;
    float unused_r;
    short *angle;
    sprite.scale_x = 1.0f;
    sprite.scale_y = 1.0f;
    sprite.i10 = 0;
    sprite.i13 = 5;
    sprite.alpha = 1.0f;
    sprite.z = 7.0f;
    sprite.y = 208.0f;
    sprite.x = 208.0f;
    ui_sprite_queue_add((UiSprite *)&sprite, &g_res_option, 2, 1, 0, 0);
    sprite.x += 112.0f;
    sprite.z += 0.09999999403f;
    ui_sprite_queue_add((UiSprite *)&sprite, &g_res_option, 2, 0, 0, 0);
    sprite.y += 64.0f;
    sprite.x = 204.0f;
    sprite.z += 0.09999999403f;
    ui_sprite_queue_add((UiSprite *)&sprite, &g_res_option, 2, 3, 0, 0);
    sprite.x = 190.0f;
    sprite.z += 0.09999999403f;
    ui_sprite_queue_add((UiSprite *)&sprite, &g_res_option, 2, 4, 0, 0);
    sprite.y = 208.0f;
    angle = &g_vmu_menu_work.h10;
    sprite.x = (float)(g_vmu_menu_work.b1 * 112 + 208);
    *angle += 1456;
    sprite.alpha = math_sin_angle16(g_vmu_menu_work.h10) * 0.25f + 0.75f;
    sprite.z += 0.09999999403f;
    sprite.scale_x = 5.0f;
    ui_sprite_queue_add((UiSprite *)&sprite, &g_res_option, 2, 2, 0, 0);
}
