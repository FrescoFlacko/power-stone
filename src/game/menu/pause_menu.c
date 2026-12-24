/* @unit 0c01d304-0c01e798 -macsave=1 -extra=a=400 */
/* The menus over a match: pause, continue, "controller unplugged" and the key configuration page,
   with their sprite elements and the pad query helpers. */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

/* Elem.kind on the pause menu */
#define PAUSE_ELEM_ROW 0
#define PAUSE_ELEM_PLAYER 1
#define PAUSE_ELEM_CURSOR 2
#define PAUSE_ELEM_IDLE_HINT 4

/* Elem.kind on the key config editor */
#define KEYCFG_ELEM_TITLE 0
#define KEYCFG_ELEM_BUTTON 1
#define KEYCFG_ELEM_CURSOR 2
#define KEYCFG_ELEM_ACTION 3
#define KEYCFG_ELEM_IDLE_HINT 4

/* Elem.kind on the end-of-battle menu */
#define CONTINUE_ELEM_LABEL 0
#define CONTINUE_ELEM_CURSOR 1

/* Rows of the end-of-battle menu */
#define CONTINUE_ROW_RESUME 0
#define CONTINUE_ROW_QUIT 1

typedef unsigned char u8;

typedef struct {
    Vec3 pos;
    float sx, sy;
} CursorPos;

typedef struct {
    float sx, sy;
} Scale;

typedef struct {
    short group;
    short id;
    unsigned short tile;
    short dx;
    short dy;
} Cell;

/* 0x30-byte menu element */
typedef struct {
    u8 state; /* 0x00 */
    u8 step; /* 0x01 */
    u8 b2; /* 0x02 */
    u8 b3; /* 0x03 */
    u8 kind; /* 0x04 */
    u8 idx; /* 0x05 */
    u8 player; /* 0x06 */
    u8 visible; /* 0x07 */
    int timer; /* 0x08 */
    char flip; /* 0x0c */
    float alpha; /* 0x10 */
    float sx; /* 0x14 */
    float sy; /* 0x18 */
    Vec3 pos; /* 0x1c */
    int color; /* 0x28 */
    Cell *cell; /* 0x2c */
} Elem;

typedef struct {
    u8 st[4];
    int rest[11];
} ElemInit;

typedef struct {
    int flags; /* 0x00 */
    float x, y, z; /* 0x04 */
    float sx, sy; /* 0x10 */
    int pad18[4]; /* 0x18 */
    int color; /* 0x28 */
    float alpha; /* 0x2c */
    int pad30; /* 0x30 */
    int tile; /* 0x34 */
} SpriteReq;

typedef struct {
    u8 st[4]; /* 0x00: mode, step, sub, b3 */
    char visible; /* 0x04 */
    u8 hidden; /* 0x05 */
    u8 player; /* 0x06 */
    char row; /* 0x07 */
    char sel[2]; /* 0x08 */
    u8 repeat[2][2]; /* 0x0a */
    int angle; /* 0x10 */
} KeyCfgWork;

extern KeyCfgWork g_pause_keycfg_work;
extern Elem g_pause_elems[36];
extern PadState g_pad_state[4];
extern char g_key_config[2][8];
extern ResModel g_res_cockpit;
extern Cell k_pause_cursor_cell;
extern Cell k_pause_idle_hint_cell;
extern Cell *k_pause_row_label_cells[5];
extern Cell *k_pause_player_label_cells[2];
extern Cell *k_pause_keycfg_title_cells[1];
extern Cell *k_pause_keycfg_button_cells[2][2][10];
extern Cell *k_pause_keycfg_action_cells[9];
extern Cell *k_pause_keycfg_cursor_cells[2];
extern Vec3 k_pause_row_label_pos[5];
extern Vec3 k_pause_player_label_pos;
extern Vec3 k_pause_keycfg_title_pos[1];
extern Vec3 k_pause_keycfg_button_pos[2][10];
extern CursorPos k_pause_cursor_pos[3];
extern Vec3 k_pause_keycfg_cursor_pos[2][8];
extern Scale k_pause_keycfg_cursor_scales[9];
extern Vec3 k_pause_keycfg_action_pos[2][6];
extern Cell *k_continue_label_cells[3];
extern Vec3 k_continue_label_pos[3];
extern CursorPos k_continue_cursor_pos[2];
extern Cell *k_pad_lost_cells[6];
extern Vec3 k_pad_lost_pos[6];
extern char k_keycfg_button_actions[];

#define g_keycfg g_pause_keycfg_work
#define g_elems g_pause_elems

extern float math_sin_angle16(int angle);
extern void ui_sprite_queue_add(SpriteReq *req, int *res, int group, int id, char layer, int flags);
extern int pad_get_type(u8 player);

void pause_pad_lost_init_elements(void);
void pause_pad_lost_update_elements(void);
char keycfg_menu_map_button_index(u8 player, char button);

typedef struct {
    char pad00[0x1d];
    char key_config[2][8];
} SaveOpts;
extern SaveOptions g_save_options;
extern void snd_play_side_se(int side, int id);
extern void opt_reset_key_config(int player);
void pause_menu_init_elements(void);
void pause_menu_update_elements(void);
void keycfg_menu_init_elements(void);
void keycfg_menu_update_elements(void);
void continue_menu_init_elements(void);
void continue_menu_update_elements(void);
char continue_menu_pad_pressed(char kind, int mask);
char pause_menu_pad_pressed(char player, char kind, int mask);
char keycfg_menu_check_trigger_pair(u8 player);

/* Opens the pause menu for the player who paused */
void pause_menu_init(char player)
{
    g_keycfg.st[0] = g_keycfg.st[1] = g_keycfg.st[2] = g_keycfg.st[3] = 0;
    g_keycfg.player = player;
}

/* Resets the two-row end-of-battle menu */
void continue_menu_reset(void)
{
    g_keycfg.st[0] = g_keycfg.st[1] = g_keycfg.st[2] = g_keycfg.st[3] = 0;
}

/* Resets the controller-disconnected display */
void pause_pad_lost_reset(void)
{
    g_keycfg.st[0] = g_keycfg.st[1] = g_keycfg.st[2] = g_keycfg.st[3] = 0;
}

/* Pause menu: resume, key configuration or quit; returns a PAUSE_ result */
int pause_menu_update(void)
{
    int ret = PAUSE_RUNNING;
    char i;

    switch (g_keycfg.st[0]) {
    case PAUSE_STATE_INIT:
        g_keycfg.visible = 1;
        g_keycfg.hidden = 0;
        g_keycfg.row = PAUSE_ROW_RESUME;
        g_keycfg.sel[0] = 7;
        g_keycfg.sel[1] = 7;
        g_keycfg.repeat[0][0] = g_keycfg.repeat[0][1] = g_keycfg.repeat[1][0] =
            g_keycfg.repeat[1][1] = 0;
        g_keycfg.angle = 0;
        g_keycfg.st[0]++;
    case PAUSE_STATE_RUN:
        g_keycfg.angle = (unsigned short)(g_keycfg.angle + 0x5B0);
        switch (g_keycfg.st[1]) {
        case PAUSE_PAGE_MENU:
            switch (g_keycfg.st[2]) {
            case 0:
                pause_menu_init_elements();
                g_keycfg.st[2]++;
            case 1:
                if (pause_menu_pad_pressed(g_keycfg.player, PAD_TRIG, BTN_DOWN)) {
                    g_keycfg.row++;
                    snd_play_side_se(0, SE_MENU_MOVE);
                    g_keycfg.row = g_keycfg.row % 3;
                } else if (pause_menu_pad_pressed(g_keycfg.player, PAD_TRIG, BTN_UP)) {
                    g_keycfg.row--;
                    snd_play_side_se(0, SE_MENU_MOVE);
                    if (g_keycfg.row < 0) {
                        g_keycfg.row = PAUSE_ROW_QUIT;
                    }
                }
                if (pause_menu_pad_pressed(g_keycfg.player, PAD_TRIG, BTN_START)) {
                    g_keycfg.st[0] = PAUSE_STATE_RESUME;
                    g_keycfg.st[1] = PAUSE_PAGE_MENU;
                    g_keycfg.st[2] = 0;
                    g_keycfg.visible = 0;
                    ret = PAUSE_RESUME;
                } else if (pause_menu_pad_pressed(g_keycfg.player, PAD_TRIG, BTN_A)) {
                    switch (g_keycfg.row) {
                    case PAUSE_ROW_KEY_CONFIG:
                        snd_play_side_se(0, SE_MENU_CONFIRM);
                        g_keycfg.st[1] = PAUSE_PAGE_KEY_CONFIG;
                        g_keycfg.st[2] = 0;
                        g_keycfg.hidden = 1;
                        break;
                    case PAUSE_ROW_QUIT:
                        g_keycfg.st[0] = PAUSE_STATE_QUIT;
                        g_keycfg.st[1] = PAUSE_PAGE_MENU;
                        g_keycfg.st[2] = 0;
                        g_keycfg.visible = 0;
                        ret = PAUSE_QUIT;
                        break;
                    case PAUSE_ROW_RESUME:
                    default:
                        g_keycfg.st[0] = PAUSE_STATE_RESUME;
                        g_keycfg.st[1] = PAUSE_PAGE_MENU;
                        g_keycfg.st[2] = 0;
                        g_keycfg.visible = 0;
                        ret = PAUSE_RESUME;
                        break;
                    }
                } else if (keycfg_menu_check_trigger_pair(g_keycfg.player)) {
                    g_keycfg.st[1] = PAUSE_PAGE_HIDDEN;
                    g_keycfg.st[2] = 0;
                    g_keycfg.hidden = 2;
                    g_keycfg.visible = 0;
                    g_keycfg.repeat[0][0] = g_keycfg.repeat[0][1] = g_keycfg.repeat[1][0] =
                        g_keycfg.repeat[1][1] = 0;
                }
                break;
            }
            pause_menu_update_elements();
            break;
        case PAUSE_PAGE_KEY_CONFIG:
            switch (g_keycfg.st[2]) {
            case 0:
                keycfg_menu_init_elements();
                g_keycfg.st[2]++;
            case 1:
                for (i = 0; i < 2; i++) {
                    if (pause_menu_pad_pressed(i, PAD_TRIG, BTN_DOWN)) {
                        snd_play_side_se(0, SE_MENU_MOVE);
                        g_keycfg.sel[i]++;
                        g_keycfg.sel[i] = g_keycfg.sel[i] % 8;
                    } else if (pause_menu_pad_pressed(i, PAD_TRIG, BTN_UP)) {
                        snd_play_side_se(0, SE_MENU_MOVE);
                        g_keycfg.sel[i]--;
                        if (g_keycfg.sel[i] < 0) {
                            g_keycfg.sel[i] = 7;
                        }
                    } else if (g_keycfg.sel[i] < 6) {
                        if (pause_menu_pad_pressed(i, PAD_TRIG, BTN_RIGHT)) {
                            snd_play_side_se(0, SE_MENU_CHANGE);
                            g_save_options
                                .key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])]++;
                            g_save_options
                                .key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])] =
                                g_save_options.key_config[i][keycfg_menu_map_button_index(
                                    i, g_keycfg.sel[i])] %
                                9;
                        } else if (pause_menu_pad_pressed(i, PAD_TRIG, BTN_LEFT)) {
                            snd_play_side_se(0, SE_MENU_CHANGE);
                            g_save_options
                                .key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])]--;
                            if (g_save_options.key_config[i][keycfg_menu_map_button_index(
                                    i, g_keycfg.sel[i])] < 0) {
                                g_save_options.key_config[i][keycfg_menu_map_button_index(
                                    i, g_keycfg.sel[i])] = 8;
                            }
                        }
                    }
                    if (pause_menu_pad_pressed(i, PAD_TRIG, BTN_START) ||
                        pause_menu_pad_pressed(i, PAD_TRIG, BTN_A)) {
                        if (g_keycfg.sel[i] == 7) {
                            snd_play_side_se(0, SE_MENU_CONFIRM);
                            g_keycfg.st[1] = g_keycfg.st[2] = 0;
                            g_keycfg.hidden = 0;
                        } else if (g_keycfg.sel[i] == 6) {
                            snd_play_side_se(0, SE_MENU_CONFIRM);
                            opt_reset_key_config(i);
                            g_keycfg.sel[i]++;
                            g_keycfg.sel[i] = g_keycfg.sel[i] % 8;
                        } else {
                            snd_play_side_se(0, SE_MENU_MOVE);
                            g_keycfg.sel[i]++;
                            g_keycfg.sel[i] = g_keycfg.sel[i] % 8;
                        }
                    }
                }
                break;
            }
            keycfg_menu_update_elements();
            break;
        case PAUSE_PAGE_HIDDEN:
            if (pause_menu_pad_pressed(g_keycfg.player, PAD_TRIG, BTN_START)) {
                g_keycfg.st[0] = PAUSE_STATE_RESUME;
                g_keycfg.st[1] = PAUSE_PAGE_MENU;
                g_keycfg.visible = 0;
                ret = PAUSE_RESUME;
            } else if (keycfg_menu_check_trigger_pair(g_keycfg.player)) {
                g_keycfg.st[1] = g_keycfg.st[2] = 0;
                g_keycfg.hidden = 0;
                g_keycfg.visible = 1;
                g_keycfg.repeat[0][0] = g_keycfg.repeat[0][1] = g_keycfg.repeat[1][0] =
                    g_keycfg.repeat[1][1] = 0;
            }
            break;
        }
        break;
    case PAUSE_STATE_QUIT:
        ret = PAUSE_QUIT;
        break;
    case PAUSE_STATE_RESUME:
    default:
        ret = PAUSE_RESUME;
        break;
    }
    return ret;
}

/* Runs the two-row end-of-battle menu; returns 1 or 2 for the chosen row */
int continue_menu_update(void)
{
    int ret = 0;

    switch (g_keycfg.st[0]) {
    case PAUSE_STATE_INIT:
        continue_menu_init_elements();
        g_keycfg.row = 0;
        g_keycfg.angle = 0;
        g_keycfg.st[0]++;
    case PAUSE_STATE_RUN:
        g_keycfg.angle = (unsigned short)(g_keycfg.angle + 0x5B0);
        if (continue_menu_pad_pressed(PAD_TRIG, BTN_DOWN)) {
            g_keycfg.row++;
            snd_play_side_se(0, SE_MENU_MOVE);
            g_keycfg.row = g_keycfg.row % 2;
        } else if (continue_menu_pad_pressed(PAD_TRIG, BTN_UP)) {
            g_keycfg.row--;
            snd_play_side_se(0, SE_MENU_MOVE);
            if (g_keycfg.row < 0) {
                g_keycfg.row = 1;
            }
        }
        if (continue_menu_pad_pressed(PAD_TRIG, BTN_START) ||
            continue_menu_pad_pressed(PAD_TRIG, BTN_A)) {
            switch (g_keycfg.row) {
            case CONTINUE_ROW_QUIT:
                g_keycfg.st[0] = PAUSE_STATE_QUIT;
                g_keycfg.st[1] = 0;
                break;
            case CONTINUE_ROW_RESUME:
            default:
                g_keycfg.st[0] = PAUSE_STATE_RESUME;
                g_keycfg.st[1] = 0;
                break;
            }
        }
        break;
    case PAUSE_STATE_QUIT:
        switch (g_keycfg.st[1]) {
        case 0:
            g_keycfg.sel[0] = 60;
            g_keycfg.st[1]++;
            break;
        }
        if (--g_keycfg.sel[0] <= 0) {
            ret = 2;
        }
        break;
    case PAUSE_STATE_RESUME:
    default:
        switch (g_keycfg.st[1]) {
        case 0:
            g_keycfg.sel[0] = 60;
            g_keycfg.st[1]++;
            break;
        }
        if (--g_keycfg.sel[0] <= 0) {
            ret = 1;
        }
        break;
    }
    continue_menu_update_elements();
    return ret;
}

/* Runs the controller-disconnected display */
void pause_pad_lost_update(void)
{
    switch (g_keycfg.st[0]) {
    case 0:
        pause_pad_lost_init_elements();
        g_keycfg.angle = 0;
        g_keycfg.st[0]++;
    case 1:
        g_keycfg.angle = (unsigned short)(g_keycfg.angle + 0x5B0);
        pause_pad_lost_update_elements();
        break;
    case 2:
        break;
    }
}

void ui_draw_element_sprite(Elem *elem)
{
    SpriteReq req;
    Cell *cell = elem->cell;

    req.x = elem->pos.x + (float)cell->dx;
    req.y = elem->pos.y + (float)cell->dy;
    req.z = elem->pos.z;
    req.sx = elem->sx;
    req.sy = elem->sy;
    req.color = elem->color;
    req.alpha = elem->alpha;
    req.tile = cell->tile;
    ui_sprite_queue_add(&req, ((int *)&g_res_cockpit), cell->group, cell->id, elem->flip, 0);
}

/* Draws one row label of the pause menu */
void pause_menu_tick_row_label(Elem *elem)
{
    Vec3 *pos;
    Cell **cell;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        pos = &k_pause_row_label_pos[elem->idx];
        elem->pos.x = pos->x;
        elem->pos.y = pos->y;
        elem->pos.z = pos->z;
        elem->sx = elem->sy = 1.0f;
        cell = &k_pause_row_label_cells[elem->idx];
        elem->cell = *cell;
        elem->alpha = 1.0f;
        break;
    }
    if (elem->visible && g_keycfg.visible && g_keycfg.hidden == 0) {
        ui_draw_element_sprite(elem);
    }
}

/* Draws the label of the player who paused */
void pause_menu_tick_player_label(Elem *elem)
{
    Vec3 *pos;
    Cell **cell;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        pos = &k_pause_player_label_pos;
        elem->pos.x = pos->x;
        elem->pos.y = pos->y;
        elem->pos.z = pos->z;
        elem->sx = elem->sy = 1.0f;
        cell = &k_pause_player_label_cells[g_keycfg.player];
        elem->cell = *cell;
        elem->alpha = 1.0f;
        break;
    }
    if (elem->visible && g_keycfg.visible && g_keycfg.hidden == 0) {
        ui_draw_element_sprite(elem);
    }
}

/* Draws the pulsing pause menu cursor */
void pause_menu_tick_cursor(Elem *elem)
{
    CursorPos *cursor;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        elem->cell = &k_pause_cursor_cell;
        elem->alpha = 1.0f;
        break;
    }
    cursor = &k_pause_cursor_pos[g_keycfg.row];
    elem->pos.x = cursor->pos.x;
    elem->pos.y = cursor->pos.y;
    elem->pos.z = cursor->pos.z;
    elem->sx = cursor->sx;
    elem->sy = cursor->sy;
    elem->alpha = 0.75f + 0.25f * math_sin_angle16(g_keycfg.angle);
    if (elem->visible && g_keycfg.visible && g_keycfg.hidden == 0) {
        ui_draw_element_sprite(elem);
    }
}

/* Shows a sprite after 18000 frames without input */
void pause_menu_tick_idle_hint(Elem *elem)
{
    switch (elem->state) {
    case 0:
        elem->state++;
        elem->flip = 0;
        elem->pos.y = 0.0f;
        elem->pos.x = 0.0f;
        elem->pos.z = 9.99999997e-07f;
        elem->sy = 1.0f;
        elem->sx = 1.0f;
        elem->cell = &k_pause_idle_hint_cell;
        break;
    }
    switch (elem->step) {
    case 0:
        elem->timer = 0;
        elem->visible = 0;
        elem->alpha = 0.0f;
        elem->step++;
    case 1:
        if (elem->timer++ >= 18000) {
            elem->step++;
            elem->visible = 1;
            elem->alpha = 1.0f;
        }
        break;
    case 2:
        if (g_pad_state[g_keycfg.player].trig) {
            elem->step = 0;
        }
        break;
    }
    if (elem->visible && g_keycfg.visible) {
        ui_draw_element_sprite(elem);
    }
}

/* Resets the eight pause menu elements */
void pause_menu_init_elements(void)
{
    int i;
    Elem *elem;

    for (i = 0; i < 8; i++) {
        elem = &g_elems[i];
        ((ElemInit *)elem)->st[0] = ((ElemInit *)elem)->st[1] = ((ElemInit *)elem)->st[2] =
            ((ElemInit *)elem)->st[3] = 0;
        if (i < 5) {
            elem->kind = PAUSE_ELEM_ROW;
            elem->idx = i;
        } else if (i < 6) {
            elem->kind = PAUSE_ELEM_PLAYER;
            elem->idx = i - 5;
        } else if (i < 7) {
            elem->kind = PAUSE_ELEM_CURSOR;
            elem->idx = i - 6;
        } else {
            elem->kind = PAUSE_ELEM_IDLE_HINT;
            elem->idx = i - 7;
        }
    }
}

/* Runs the eight pause menu elements */
void pause_menu_update_elements(void)
{
    int i;
    Elem *elem;

    for (i = 0; i < 8; i++) {
        elem = &g_elems[i];
        switch (elem->kind) {
        case PAUSE_ELEM_ROW:
            pause_menu_tick_row_label(elem);
            break;
        case PAUSE_ELEM_PLAYER:
            pause_menu_tick_player_label(elem);
            break;
        case PAUSE_ELEM_CURSOR:
            pause_menu_tick_cursor(elem);
            break;
        case PAUSE_ELEM_IDLE_HINT:
            pause_menu_tick_idle_hint(elem);
            break;
        }
    }
}

/* Draws the title of the key config editor */
void keycfg_menu_tick_title(Elem *elem)
{
    Vec3 *pos;
    Cell **cell;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        pos = &k_pause_keycfg_title_pos[elem->idx];
        elem->pos.x = pos->x;
        elem->pos.y = pos->y;
        elem->pos.z = pos->z;
        elem->sx = elem->sy = 1.0f;
        cell = &k_pause_keycfg_title_cells[elem->idx];
        elem->cell = *cell;
        elem->alpha = 1.0f;
        break;
    }
    if (elem->visible && g_keycfg.visible && g_keycfg.hidden == 1) {
        ui_draw_element_sprite(elem);
    }
}

/* Draws one button label for the connected controller type */
void keycfg_menu_tick_button_label(Elem *elem)
{
    Vec3 *pos;
    Cell **cell;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        cell = &k_pause_keycfg_button_cells[0][elem->player][elem->idx];
        elem->cell = *cell;
        pos = &k_pause_keycfg_button_pos[elem->player][elem->idx];
        elem->pos.x = pos->x;
        elem->pos.y = pos->y;
        elem->pos.z = pos->z;
        elem->sx = elem->sy = 1.0f;
        break;
    }
    switch (pad_get_type(elem->player)) {
    case PAD_TYPE_A:
        cell = &k_pause_keycfg_button_cells[0][elem->player][elem->idx];
        elem->cell = *cell;
        elem->alpha = 1.0f;
        break;
    case PAD_TYPE_B:
        cell = &k_pause_keycfg_button_cells[1][elem->player][elem->idx];
        elem->cell = *cell;
        elem->alpha = 1.0f;
        break;
    case PAD_TYPE_NONE:
        elem->alpha = 0.5f;
        break;
    }
    if (elem->visible && g_keycfg.visible && g_keycfg.hidden == 1) {
        ui_draw_element_sprite(elem);
    }
}

/* Draws the pulsing cursor of the key config editor */
void keycfg_menu_tick_cursor(Elem *elem)
{
    Vec3 *pos;
    Cell **cell;
    Scale *scale;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->flip = 0;
        cell = &k_pause_keycfg_cursor_cells[elem->player];
        elem->cell = *cell;
        break;
    }
    switch (pad_get_type(elem->player)) {
    case PAD_TYPE_A:
    case PAD_TYPE_B:
        elem->visible = 1;
        break;
    case PAD_TYPE_NONE:
        elem->visible = 0;
        break;
    }
    pos = &k_pause_keycfg_cursor_pos[elem->player][g_keycfg.sel[elem->player]];
    elem->pos.x = pos->x;
    elem->pos.y = pos->y;
    elem->pos.z = pos->z;
    if (g_keycfg.sel[elem->player] == 7) {
        elem->sx = 4.0f;
        elem->sy = 1.0f;
    } else if (g_keycfg.sel[elem->player] == 6) {
        elem->sx = 15.0f;
        elem->sy = 1.5f;
    } else {
        scale =
            &k_pause_keycfg_cursor_scales[g_key_config[elem->player][keycfg_menu_map_button_index(
                elem->player, g_keycfg.sel[elem->player])]];
        elem->sx = scale->sx;
        elem->sy = scale->sy;
    }
    elem->alpha = 0.75f + 0.25f * math_sin_angle16(g_keycfg.angle);
    if (elem->visible && g_keycfg.visible && g_keycfg.hidden == 1) {
        ui_draw_element_sprite(elem);
    }
}

/* Draws the action assigned to one button */
void keycfg_menu_tick_action_label(Elem *elem)
{
    Vec3 *pos;
    Cell **cell;
    char k;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        k = g_key_config[elem->player][keycfg_menu_map_button_index(elem->player, elem->idx)];
        cell = &k_pause_keycfg_action_cells[k];
        elem->cell = *cell;
        pos = &k_pause_keycfg_action_pos[elem->player][elem->idx];
        elem->pos.x = pos->x;
        elem->pos.y = pos->y;
        elem->pos.z = pos->z;
        elem->sx = elem->sy = 1.0f;
        break;
    }
    switch (pad_get_type(elem->player)) {
    case PAD_TYPE_A:
    case PAD_TYPE_B:
        k = g_key_config[elem->player][keycfg_menu_map_button_index(elem->player, elem->idx)];
        cell = &k_pause_keycfg_action_cells[k];
        elem->cell = *cell;
        elem->alpha = 1.0f;
        break;
    case PAD_TYPE_NONE:
        elem->alpha = 0.5f;
        break;
    }
    if (elem->visible && g_keycfg.visible && g_keycfg.hidden == 1) {
        ui_draw_element_sprite(elem);
    }
}

/* Resets the 36 key config editor elements */
void keycfg_menu_init_elements(void)
{
    int i;
    Elem *elem;

    for (i = 0; i < 36; i++) {
        elem = &g_elems[i];
        ((ElemInit *)elem)->st[0] = ((ElemInit *)elem)->st[1] = ((ElemInit *)elem)->st[2] =
            ((ElemInit *)elem)->st[3] = 0;
        if (i < 1) {
            elem->kind = KEYCFG_ELEM_TITLE;
            elem->idx = i;
        } else if (i < 11) {
            elem->kind = KEYCFG_ELEM_BUTTON;
            elem->idx = i - 1;
            elem->player = 0;
        } else if (i < 21) {
            elem->kind = KEYCFG_ELEM_BUTTON;
            elem->idx = i - 11;
            elem->player = 1;
        } else if (i < 23) {
            elem->kind = KEYCFG_ELEM_CURSOR;
            elem->player = i - 21;
        } else if (i < 29) {
            elem->kind = KEYCFG_ELEM_ACTION;
            elem->idx = i - 23;
            elem->player = 0;
        } else if (i < 35) {
            elem->kind = KEYCFG_ELEM_ACTION;
            elem->idx = i - 29;
            elem->player = 1;
        } else {
            elem->kind = KEYCFG_ELEM_IDLE_HINT;
            elem->idx = i - 35;
        }
    }
}

void keycfg_menu_update_elements(void)
{
    int i;
    Elem *elem;

    for (i = 0; i < 36; i++) {
        elem = &g_elems[i];
        switch (elem->kind) {
        case KEYCFG_ELEM_TITLE:
            keycfg_menu_tick_title(elem);
            break;
        case KEYCFG_ELEM_BUTTON:
            keycfg_menu_tick_button_label(elem);
            break;
        case KEYCFG_ELEM_CURSOR:
            keycfg_menu_tick_cursor(elem);
            break;
        case KEYCFG_ELEM_ACTION:
            keycfg_menu_tick_action_label(elem);
            break;
        case KEYCFG_ELEM_IDLE_HINT:
            pause_menu_tick_idle_hint(elem);
            break;
        }
    }
}

/* Draws one label of the end-of-battle menu */
void continue_menu_tick_label(Elem *elem)
{
    Vec3 *pos;
    Cell **cell;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        pos = &k_continue_label_pos[elem->idx];
        elem->pos.x = pos->x;
        elem->pos.y = pos->y;
        elem->pos.z = pos->z;
        elem->sx = elem->sy = 1.0f;
        cell = &k_continue_label_cells[elem->idx];
        elem->cell = *cell;
        elem->alpha = 1.0f;
        break;
    }
    if (elem->visible) {
        ui_draw_element_sprite(elem);
    }
}

/* Draws the end-of-battle menu cursor, flashing after the choice */
void continue_menu_tick_cursor(Elem *elem)
{
    CursorPos *cursor;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        elem->cell = &k_pause_cursor_cell;
        elem->alpha = 1.0f;
    case 1:
        cursor = &k_continue_cursor_pos[g_keycfg.row];
        elem->pos.x = cursor->pos.x;
        elem->pos.y = cursor->pos.y;
        elem->pos.z = cursor->pos.z;
        elem->sx = cursor->sx;
        elem->sy = cursor->sy;
        elem->alpha = 0.75f + 0.25f * math_sin_angle16(g_keycfg.angle);
        if (g_keycfg.st[0] > 1) {
            elem->alpha = 1.0f;
            elem->visible = 0;
            elem->timer = 0;
            elem->state++;
        }
        break;
    default:
        if (elem->timer % 4 == 0) {
            elem->visible ^= 1;
        }
        elem->timer++;
        break;
    }
    if (elem->visible) {
        ui_draw_element_sprite(elem);
    }
}

/* Resets the four end-of-battle menu elements */
void continue_menu_init_elements(void)
{
    int i;
    Elem *elem;

    for (i = 0; i < 4; i++) {
        elem = &g_elems[i];
        ((ElemInit *)elem)->st[0] = ((ElemInit *)elem)->st[1] = ((ElemInit *)elem)->st[2] =
            ((ElemInit *)elem)->st[3] = 0;
        if (i < 3) {
            elem->kind = CONTINUE_ELEM_LABEL;
            elem->idx = i;
        } else {
            elem->kind = CONTINUE_ELEM_CURSOR;
            elem->idx = i - 3;
        }
    }
}

/* Runs the four end-of-battle menu elements */
void continue_menu_update_elements(void)
{
    int i;
    Elem *elem;

    for (i = 0; i < 4; i++) {
        elem = &g_elems[i];
        switch (elem->kind) {
        case CONTINUE_ELEM_LABEL:
            continue_menu_tick_label(elem);
            break;
        case CONTINUE_ELEM_CURSOR:
            continue_menu_tick_cursor(elem);
            break;
        }
    }
}

/* Draws one pulsing sprite of the controller-disconnected display */
void pause_pad_lost_tick_sprite(Elem *elem)
{
    Vec3 *pos;
    Cell **cell;

    switch (elem->state) {
    case 0:
        elem->state++;
        elem->visible = 1;
        elem->flip = 0;
        pos = &k_pad_lost_pos[elem->idx];
        elem->pos.x = pos->x;
        elem->pos.y = pos->y;
        elem->pos.z = pos->z;
        elem->sx = elem->sy = 1.0f;
        cell = &k_pad_lost_cells[elem->idx];
        elem->cell = *cell;
        elem->alpha = 1.0f;
        break;
    }
    elem->alpha = 0.75f + 0.25f * math_sin_angle16(g_keycfg.angle);
    if (elem->visible) {
        ui_draw_element_sprite(elem);
    }
}

/* Resets the six controller-disconnected sprites */
void pause_pad_lost_init_elements(void)
{
    int i;
    Elem *elem;

    for (i = 0; i < 6; i++) {
        elem = &g_elems[i];
        ((ElemInit *)elem)->st[0] = ((ElemInit *)elem)->st[1] = ((ElemInit *)elem)->st[2] =
            ((ElemInit *)elem)->st[3] = 0;
        elem->kind = 0;
        elem->idx = i;
    }
}

/* Runs the six controller-disconnected sprites */
void pause_pad_lost_update_elements(void)
{
    int i;
    Elem *elem;

    for (i = 0; i < 6; i++) {
        elem = &g_elems[i];
        switch (elem->kind) {
        case 0:
            pause_pad_lost_tick_sprite(elem);
            break;
        }
    }
}

/* Tests held, pressed or repeated buttons on either pad for the end-of-battle menu */
char continue_menu_pad_pressed(char kind, int mask)
{
    switch (kind) {
    case PAD_HELD:
        if ((g_pad_state[0].held & mask) || (g_pad_state[1].held & mask)) {
            return 1;
        }
        break;
    case PAD_PREV:
        if ((g_pad_state[0].prev & mask) || (g_pad_state[1].prev & mask)) {
            return 1;
        }
        break;
    case PAD_TRIG:
        if ((g_pad_state[0].trig & mask) || (g_pad_state[1].trig & mask)) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Tests held, pressed or repeated buttons of one player for the pause menu */
char pause_menu_pad_pressed(char player, char kind, int mask)
{
    switch (kind) {
    case PAD_HELD:
        if (g_pad_state[player].held & mask) {
            return 1;
        }
        break;
    case PAD_PREV:
        if (g_pad_state[player].prev & mask) {
            return 1;
        }
        break;
    case PAD_TRIG:
        if (g_pad_state[player].trig & mask) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Tests whether both triggers were pressed within five frames */
char keycfg_menu_check_trigger_pair(u8 player)
{
    if (g_keycfg.repeat[player][0] > 0) {
        g_keycfg.repeat[player][0]--;
    }
    if (g_keycfg.repeat[player][1] > 0) {
        g_keycfg.repeat[player][1]--;
    }
    if (g_pad_state[player].trig & BTN_X) {
        g_keycfg.repeat[player][0] = 5;
    }
    if (g_pad_state[player].trig & BTN_Y) {
        g_keycfg.repeat[player][1] = 5;
    }
    if (g_keycfg.repeat[player][0] * g_keycfg.repeat[player][1]) {
        return 1;
    }
    return 0;
}

/* Maps a screen row to a button index for the connected controller type */
char keycfg_menu_map_button_index(u8 player, char button)
{
    switch (pad_get_type(player)) {
    case PAD_TYPE_NONE:
    case PAD_TYPE_A:
        break;
    case PAD_TYPE_B:
        button = k_keycfg_button_actions[button];
        break;
    }
    return button;
}
