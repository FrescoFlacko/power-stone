/* The game's projected sprites as the matching build compiles them, under other names (test_dc_port_view.c).
   GAME_SPRITES is the path of the unit at 0c028030, from tools/check.py. */
#undef PS1_DC_PORT
#define draw_project_point_sprite retail_project_point_sprite
#define draw_project_point_sprite_z01 retail_project_point_sprite_z01
#define nl_sprite_draw retail_sprite_draw
/* the rest of the unit, so that nothing is defined twice */
#define ui_sprite_queue_clear_count retail_0c02828e
#define ui_sprite_queue_flush retail_0c0282cc
#define ui_sprite_anim_set_frame retail_0c0283c4
#define ui_sprite_anim_tick retail_0c0283f0
#define ui_draw_cell_object retail_0c02842a
#include GAME_SPRITES
