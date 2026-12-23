/* ui.h: the 2D layer drawn over the game: the sprite queue every menu and HUD draws through, the fight HUD (health gauges, win
   marks, hit counter, world numbers) and the screen fade.

   Drawing is queued: a draw call adds a sprite request (a 56-byte record) to g_ui_sprite_queue, which the frame's 2D pass
   renders. The HUD state is one record, g_hud_state; ui_draw_hud runs its parts every frame while it is enabled. */
#ifndef UI_H
#define UI_H

#include "game/slots.h"

/* --- sprite queue (ui_sprite_queue.c) ----------------------------------------------------------------------------------- */

void ui_sprite_queue_reset(void);
/* queues sprite `src` from the model record `model` (its texture table at model[2], entry `tex`), frame `frame`; `flip`
   (1: mirrored, the right-hand face) and `c6` go to the entry's flag bytes */
void ui_sprite_queue_add(UiSprite *src, int *model, short tex, int frame, char flip, char c6);

/* --- HUD state (g_hud_state, 0x0C366A70) -------------------------------------------------------------------------------- */

extern HudState g_hud_state;
extern char
    g_player_win_records[]; /* 120 bytes per player; +0x4F wins, +0x50 how each round was won */
extern char g_game_work[];
extern char g_save_options[]; /* +5 and +21: the items are fixed (no cycling) when both are set */
#define GAME_PAUSED (*(int *)(g_game_work + 328))
extern int g_res_cockpit[]; /* HUD sprite model records */
extern int g_res_cockpit_faces[]; /* 12 bytes per character */
extern int g_res_font_model[];
#define PLAYER_WINS(i) \
    (*(signed char *)(g_player_win_records + (unsigned char)((unsigned short)(i)*120) + 0x4F))

/* --- ui_hud_init.c ------------------------------------------------------------------------------------------------------ */
void ui_init_hud(void);
void ui_enable_hud(void);
void ui_disable_hud(void);
void ui_hud_show_wins(void);
void ui_hud_hide_wins(void);
int ui_hud_enabled(void);
void ui_reset_hud_wins(void);
void ui_reset_hud_gauges(void);

/* --- ui_hud_indicators.c ---------------------------------------------------------------------------------------------- */
void ui_update_hud_indicators(void);
void ui_draw_hud_cell_pair(void);

/* --- ui_hud_gauge.c --------------------------------------------------------------------------------------------------- */
void ui_draw_mash_prompt(char slot);
void ui_gauge_break_segment(HudChip *c, HudGauge *g);
void ui_update_gauge(HudGauge *g);
void ui_update_gauge_shards(void);
void ui_draw_hud_gauges(void);

/* --- ui_hud_counter.c ------------------------------------------------------------------------------------------------- */
void ui_draw_hud_faces(void);
struct HudMessage;
void ui_hud_slide_text(struct HudMessage *m);
void ui_draw_hit_counter(int slot, int steps, float y_offset);
void ui_hud_combo_message(int slot, int frames);
int ui_hit_counter_calc_rating(int slot);
void ui_hit_counter_play_voice(int slot);
void ui_hit_counter_show_message(int slot, int frames);
void ui_update_hit_counter(void);

/* --- ui_hud_world.c ----------------------------------------------------------------------------------------------------- */
void ui_project_fighter_to_screen(char slot, Vec3 *out);
void ui_update_hud_transparency(void);
void ui_project_world_to_screen(Vec3 *out, Vec3 *world, float *scale, float height);
void ui_draw_world_text(Vec3 *world, char *text, char mode, float height);
void ui_draw_digit_string(Vec3 *pos, char *text, float scale);
void ui_draw_world_number(Vec3 *pos, unsigned short kind, unsigned short count, int unused);
void ui_draw_corner_logo(void);
void ui_update_item_radar(void);
void ui_draw_no_intro_bar(void);
void ui_draw_hud(void);

/* --- ui_hud_draw.c ------------------------------------------------------------------------------------------------------ */
void ui_draw_text_stub(char *str, int mode, float x, float y, float scale_x, float scale_y);
void ui_draw_sprite_string(char *str, int mode, float x, float y, float scale_x, float scale_y,
                           float z);
void ui_draw_round_clock(void);
int ui_hud_slide_panel(HudPanel *p, int dir, float lo, float hi);
void ui_hud_reset_stone_glint(HudPanel *p);
void ui_hud_close_stone_gap(HudPanel *p);
void ui_hud_panel_state_stones(HudPanel *p);
void ui_hud_panel_state_to_power(HudPanel *p);
void ui_hud_panel_state_power(HudPanel *p);
void ui_hud_panel_state_to_stones(HudPanel *p);
void ui_hud_panel_update(HudPanel *p, char side);
void ui_update_stone_effects(HudPanel *p);
void ui_draw_hud_panels(void);

/* --- stub units ---------------------------------------------------------------------------------------------------------- */
void ui_draw_hud_noop_stub_a(void);
void ui_draw_hud_noop_stub_b(void);

/* --- ui_fade.c ---------------------------------------------------------------------------------------------------------- */
extern FadeState g_fade_state;
extern char g_ui_fade_obj[]; /* the NAOMI object the fade quad is drawn with */
extern char g_ui_fade_obj_data[];
extern Vec3 g_ui_fade_verts[4];
extern float g_ui_fade_colour[4]; /* a r g b */

void ui_fade_init(void);
void ui_fade_start(unsigned int colour, int mode, int dir, int duration);
void ui_fade_reset(void);
void ui_fade_draw(void);

/* from other modules */
void *memset(void *p, int c, int n);
int fx_spawn_hud_enable_mover(void);
int nl_model_bind_textures(char *obj, char *data);
int nlSelectMatrixStack(int mode);
void nlUnitMatrix(void);
int nlSetLightColor(float sx, float sy, float sz);
int nlObjPut(char *obj);
int nlObjPutTrnsl(char *obj, float alpha);

#endif
