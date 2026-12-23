/* @unit 0c01d304-0c01e798 -macsave=1 -extra=a=400 */
/* Key configuration screen: sprite elements for the controller, button rows
   and cursors, plus the pad query helpers used by the menu. */
#include "game/game.h"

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
    char layer; /* 0x0c */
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

void pause_menu_init(char player)
{
    g_keycfg.st[0] = g_keycfg.st[1] = g_keycfg.st[2] = g_keycfg.st[3] = 0;
    g_keycfg.player = player;
}

void continue_menu_reset(void)
{
    g_keycfg.st[0] = g_keycfg.st[1] = g_keycfg.st[2] = g_keycfg.st[3] = 0;
}

void pause_pad_lost_reset(void)
{
    g_keycfg.st[0] = g_keycfg.st[1] = g_keycfg.st[2] = g_keycfg.st[3] = 0;
}

int pause_menu_update(void)
{
    int ret = 0;
    char i;

    switch (g_keycfg.st[0]) {
    case 0:
        g_keycfg.visible = 1;
        g_keycfg.hidden = 0;
        g_keycfg.row = 0;
        g_keycfg.sel[0] = 7;
        g_keycfg.sel[1] = 7;
        g_keycfg.repeat[0][0] = g_keycfg.repeat[0][1] = g_keycfg.repeat[1][0] =
            g_keycfg.repeat[1][1] = 0;
        g_keycfg.angle = 0;
        g_keycfg.st[0]++;
    case 1:
        g_keycfg.angle = (unsigned short)(g_keycfg.angle + 0x5B0);
        switch (g_keycfg.st[1]) {
        case 0:
            switch (g_keycfg.st[2]) {
            case 0:
                pause_menu_init_elements();
                g_keycfg.st[2]++;
            case 1:
                if (pause_menu_pad_pressed(g_keycfg.player, 2, 0x20)) {
                    g_keycfg.row++;
                    snd_play_side_se(0, 75);
                    g_keycfg.row = g_keycfg.row % 3;
                } else if (pause_menu_pad_pressed(g_keycfg.player, 2, 0x10)) {
                    g_keycfg.row--;
                    snd_play_side_se(0, 75);
                    if (g_keycfg.row < 0) {
                        g_keycfg.row = 2;
                    }
                }
                if (pause_menu_pad_pressed(g_keycfg.player, 2, 0x08)) {
                    g_keycfg.st[0] = 2;
                    g_keycfg.st[1] = 0;
                    g_keycfg.st[2] = 0;
                    g_keycfg.visible = 0;
                    ret = 1;
                } else if (pause_menu_pad_pressed(g_keycfg.player, 2, 0x04)) {
                    switch (g_keycfg.row) {
                    case 1:
                        snd_play_side_se(0, 77);
                        g_keycfg.st[1] = 1;
                        g_keycfg.st[2] = 0;
                        g_keycfg.hidden = 1;
                        break;
                    case 2:
                        g_keycfg.st[0] = 3;
                        g_keycfg.st[1] = 0;
                        g_keycfg.st[2] = 0;
                        g_keycfg.visible = 0;
                        ret = 2;
                        break;
                    case 0:
                    default:
                        g_keycfg.st[0] = 2;
                        g_keycfg.st[1] = 0;
                        g_keycfg.st[2] = 0;
                        g_keycfg.visible = 0;
                        ret = 1;
                        break;
                    }
                } else if (keycfg_menu_check_trigger_pair(g_keycfg.player)) {
                    g_keycfg.st[1] = 2;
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
        case 1:
            switch (g_keycfg.st[2]) {
            case 0:
                keycfg_menu_init_elements();
                g_keycfg.st[2]++;
            case 1:
                for (i = 0; i < 2; i++) {
                    if (pause_menu_pad_pressed(i, 2, 0x20)) {
                        snd_play_side_se(0, 75);
                        g_keycfg.sel[i]++;
                        g_keycfg.sel[i] = g_keycfg.sel[i] % 8;
                    } else if (pause_menu_pad_pressed(i, 2, 0x10)) {
                        snd_play_side_se(0, 75);
                        g_keycfg.sel[i]--;
                        if (g_keycfg.sel[i] < 0) {
                            g_keycfg.sel[i] = 7;
                        }
                    } else if (g_keycfg.sel[i] < 6) {
                        if (pause_menu_pad_pressed(i, 2, 0x80)) {
                            snd_play_side_se(0, 76);
                            g_save_options.key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])]++;
                            g_save_options.key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])] =
                                g_save_options.key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])] % 9;
                        } else if (pause_menu_pad_pressed(i, 2, 0x40)) {
                            snd_play_side_se(0, 76);
                            g_save_options.key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])]--;
                            if (g_save_options.key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])] <
                                0) {
                                g_save_options.key_config[i][keycfg_menu_map_button_index(i, g_keycfg.sel[i])] = 8;
                            }
                        }
                    }
                    if (pause_menu_pad_pressed(i, 2, 0x08) || pause_menu_pad_pressed(i, 2, 0x04)) {
                        if (g_keycfg.sel[i] == 7) {
                            snd_play_side_se(0, 77);
                            g_keycfg.st[1] = g_keycfg.st[2] = 0;
                            g_keycfg.hidden = 0;
                        } else if (g_keycfg.sel[i] == 6) {
                            snd_play_side_se(0, 77);
                            opt_reset_key_config(i);
                            g_keycfg.sel[i]++;
                            g_keycfg.sel[i] = g_keycfg.sel[i] % 8;
                        } else {
                            snd_play_side_se(0, 75);
                            g_keycfg.sel[i]++;
                            g_keycfg.sel[i] = g_keycfg.sel[i] % 8;
                        }
                    }
                }
                break;
            }
            keycfg_menu_update_elements();
            break;
        case 2:
            if (pause_menu_pad_pressed(g_keycfg.player, 2, 0x08)) {
                g_keycfg.st[0] = 2;
                g_keycfg.st[1] = 0;
                g_keycfg.visible = 0;
                ret = 1;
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
    case 3:
        ret = 2;
        break;
    case 2:
    default:
        ret = 1;
        break;
    }
    return ret;
}

int continue_menu_update(void)
{
    int ret = 0;

    switch (g_keycfg.st[0]) {
    case 0:
        continue_menu_init_elements();
        g_keycfg.row = 0;
        g_keycfg.angle = 0;
        g_keycfg.st[0]++;
    case 1:
        g_keycfg.angle = (unsigned short)(g_keycfg.angle + 0x5B0);
        if (continue_menu_pad_pressed(2, 0x20)) {
            g_keycfg.row++;
            snd_play_side_se(0, 75);
            g_keycfg.row = g_keycfg.row % 2;
        } else if (continue_menu_pad_pressed(2, 0x10)) {
            g_keycfg.row--;
            snd_play_side_se(0, 75);
            if (g_keycfg.row < 0) {
                g_keycfg.row = 1;
            }
        }
        if (continue_menu_pad_pressed(2, 0x08) || continue_menu_pad_pressed(2, 0x04)) {
            switch (g_keycfg.row) {
            case 1:
                g_keycfg.st[0] = 3;
                g_keycfg.st[1] = 0;
                break;
            case 0:
            default:
                g_keycfg.st[0] = 2;
                g_keycfg.st[1] = 0;
                break;
            }
        }
        break;
    case 3:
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
    case 2:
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

void ui_draw_element_sprite(Elem *e)
{
    SpriteReq req;
    Cell *cell = e->cell;

    req.x = e->pos.x + (float)cell->dx;
    req.y = e->pos.y + (float)cell->dy;
    req.z = e->pos.z;
    req.sx = e->sx;
    req.sy = e->sy;
    req.color = e->color;
    req.alpha = e->alpha;
    req.tile = cell->tile;
    ui_sprite_queue_add(&req, ((int *)&g_res_cockpit), cell->group, cell->id, e->layer, 0);
}

void pause_menu_tick_row_label(Elem *e)
{
    Vec3 *p;
    Cell **c;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        p = &k_pause_row_label_pos[e->idx];
        e->pos.x = p->x;
        e->pos.y = p->y;
        e->pos.z = p->z;
        e->sx = e->sy = 1.0f;
        c = &k_pause_row_label_cells[e->idx];
        e->cell = *c;
        e->alpha = 1.0f;
        break;
    }
    if (e->visible && g_keycfg.visible && g_keycfg.hidden == 0) {
        ui_draw_element_sprite(e);
    }
}

void pause_menu_tick_player_label(Elem *e)
{
    Vec3 *p;
    Cell **c;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        p = &k_pause_player_label_pos;
        e->pos.x = p->x;
        e->pos.y = p->y;
        e->pos.z = p->z;
        e->sx = e->sy = 1.0f;
        c = &k_pause_player_label_cells[g_keycfg.player];
        e->cell = *c;
        e->alpha = 1.0f;
        break;
    }
    if (e->visible && g_keycfg.visible && g_keycfg.hidden == 0) {
        ui_draw_element_sprite(e);
    }
}

void pause_menu_tick_cursor(Elem *e)
{
    CursorPos *p;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        e->cell = &k_pause_cursor_cell;
        e->alpha = 1.0f;
        break;
    }
    p = &k_pause_cursor_pos[g_keycfg.row];
    e->pos.x = p->pos.x;
    e->pos.y = p->pos.y;
    e->pos.z = p->pos.z;
    e->sx = p->sx;
    e->sy = p->sy;
    e->alpha = 0.75f + 0.25f * math_sin_angle16(g_keycfg.angle);
    if (e->visible && g_keycfg.visible && g_keycfg.hidden == 0) {
        ui_draw_element_sprite(e);
    }
}

void pause_menu_tick_idle_hint(Elem *e)
{
    switch (e->state) {
    case 0:
        e->state++;
        e->layer = 0;
        e->pos.y = 0.0f;
        e->pos.x = 0.0f;
        e->pos.z = 9.99999997e-07f;
        e->sy = 1.0f;
        e->sx = 1.0f;
        e->cell = &k_pause_idle_hint_cell;
        break;
    }
    switch (e->step) {
    case 0:
        e->timer = 0;
        e->visible = 0;
        e->alpha = 0.0f;
        e->step++;
    case 1:
        if (e->timer++ >= 18000) {
            e->step++;
            e->visible = 1;
            e->alpha = 1.0f;
        }
        break;
    case 2:
        if (g_pad_state[g_keycfg.player].trig) {
            e->step = 0;
        }
        break;
    }
    if (e->visible && g_keycfg.visible) {
        ui_draw_element_sprite(e);
    }
}

void pause_menu_init_elements(void)
{
    int i;
    Elem *e;

    for (i = 0; i < 8; i++) {
        e = &g_elems[i];
        ((ElemInit *)e)->st[0] = ((ElemInit *)e)->st[1] = ((ElemInit *)e)->st[2] =
            ((ElemInit *)e)->st[3] = 0;
        if (i < 5) {
            e->kind = 0;
            e->idx = i;
        } else if (i < 6) {
            e->kind = 1;
            e->idx = i - 5;
        } else if (i < 7) {
            e->kind = 2;
            e->idx = i - 6;
        } else {
            e->kind = 4;
            e->idx = i - 7;
        }
    }
}

void pause_menu_update_elements(void)
{
    int i;
    Elem *e;

    for (i = 0; i < 8; i++) {
        e = &g_elems[i];
        switch (e->kind) {
        case 0:
            pause_menu_tick_row_label(e);
            break;
        case 1:
            pause_menu_tick_player_label(e);
            break;
        case 2:
            pause_menu_tick_cursor(e);
            break;
        case 4:
            pause_menu_tick_idle_hint(e);
            break;
        }
    }
}

void keycfg_menu_tick_title(Elem *e)
{
    Vec3 *p;
    Cell **c;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        p = &k_pause_keycfg_title_pos[e->idx];
        e->pos.x = p->x;
        e->pos.y = p->y;
        e->pos.z = p->z;
        e->sx = e->sy = 1.0f;
        c = &k_pause_keycfg_title_cells[e->idx];
        e->cell = *c;
        e->alpha = 1.0f;
        break;
    }
    if (e->visible && g_keycfg.visible && g_keycfg.hidden == 1) {
        ui_draw_element_sprite(e);
    }
}

void keycfg_menu_tick_button_label(Elem *e)
{
    Vec3 *p;
    Cell **c;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        c = &k_pause_keycfg_button_cells[0][e->player][e->idx];
        e->cell = *c;
        p = &k_pause_keycfg_button_pos[e->player][e->idx];
        e->pos.x = p->x;
        e->pos.y = p->y;
        e->pos.z = p->z;
        e->sx = e->sy = 1.0f;
        break;
    }
    switch (pad_get_type(e->player)) {
    case 1:
        c = &k_pause_keycfg_button_cells[0][e->player][e->idx];
        e->cell = *c;
        e->alpha = 1.0f;
        break;
    case 2:
        c = &k_pause_keycfg_button_cells[1][e->player][e->idx];
        e->cell = *c;
        e->alpha = 1.0f;
        break;
    case 0:
        e->alpha = 0.5f;
        break;
    }
    if (e->visible && g_keycfg.visible && g_keycfg.hidden == 1) {
        ui_draw_element_sprite(e);
    }
}

void keycfg_menu_tick_cursor(Elem *e)
{
    Vec3 *p;
    Cell **c;
    Scale *s;

    switch (e->state) {
    case 0:
        e->state++;
        e->layer = 0;
        c = &k_pause_keycfg_cursor_cells[e->player];
        e->cell = *c;
        break;
    }
    switch (pad_get_type(e->player)) {
    case 1:
    case 2:
        e->visible = 1;
        break;
    case 0:
        e->visible = 0;
        break;
    }
    p = &k_pause_keycfg_cursor_pos[e->player][g_keycfg.sel[e->player]];
    e->pos.x = p->x;
    e->pos.y = p->y;
    e->pos.z = p->z;
    if (g_keycfg.sel[e->player] == 7) {
        e->sx = 4.0f;
        e->sy = 1.0f;
    } else if (g_keycfg.sel[e->player] == 6) {
        e->sx = 15.0f;
        e->sy = 1.5f;
    } else {
        s = &k_pause_keycfg_cursor_scales[g_key_config[e->player]
                                       [keycfg_menu_map_button_index(e->player, g_keycfg.sel[e->player])]];
        e->sx = s->sx;
        e->sy = s->sy;
    }
    e->alpha = 0.75f + 0.25f * math_sin_angle16(g_keycfg.angle);
    if (e->visible && g_keycfg.visible && g_keycfg.hidden == 1) {
        ui_draw_element_sprite(e);
    }
}

void keycfg_menu_tick_action_label(Elem *e)
{
    Vec3 *p;
    Cell **c;
    char k;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        k = g_key_config[e->player][keycfg_menu_map_button_index(e->player, e->idx)];
        c = &k_pause_keycfg_action_cells[k];
        e->cell = *c;
        p = &k_pause_keycfg_action_pos[e->player][e->idx];
        e->pos.x = p->x;
        e->pos.y = p->y;
        e->pos.z = p->z;
        e->sx = e->sy = 1.0f;
        break;
    }
    switch (pad_get_type(e->player)) {
    case 1:
    case 2:
        k = g_key_config[e->player][keycfg_menu_map_button_index(e->player, e->idx)];
        c = &k_pause_keycfg_action_cells[k];
        e->cell = *c;
        e->alpha = 1.0f;
        break;
    case 0:
        e->alpha = 0.5f;
        break;
    }
    if (e->visible && g_keycfg.visible && g_keycfg.hidden == 1) {
        ui_draw_element_sprite(e);
    }
}

void keycfg_menu_init_elements(void)
{
    int i;
    Elem *e;

    for (i = 0; i < 36; i++) {
        e = &g_elems[i];
        ((ElemInit *)e)->st[0] = ((ElemInit *)e)->st[1] = ((ElemInit *)e)->st[2] =
            ((ElemInit *)e)->st[3] = 0;
        if (i < 1) {
            e->kind = 0;
            e->idx = i;
        } else if (i < 11) {
            e->kind = 1;
            e->idx = i - 1;
            e->player = 0;
        } else if (i < 21) {
            e->kind = 1;
            e->idx = i - 11;
            e->player = 1;
        } else if (i < 23) {
            e->kind = 2;
            e->player = i - 21;
        } else if (i < 29) {
            e->kind = 3;
            e->idx = i - 23;
            e->player = 0;
        } else if (i < 35) {
            e->kind = 3;
            e->idx = i - 29;
            e->player = 1;
        } else {
            e->kind = 4;
            e->idx = i - 35;
        }
    }
}

void keycfg_menu_update_elements(void)
{
    int i;
    Elem *e;

    for (i = 0; i < 36; i++) {
        e = &g_elems[i];
        switch (e->kind) {
        case 0:
            keycfg_menu_tick_title(e);
            break;
        case 1:
            keycfg_menu_tick_button_label(e);
            break;
        case 2:
            keycfg_menu_tick_cursor(e);
            break;
        case 3:
            keycfg_menu_tick_action_label(e);
            break;
        case 4:
            pause_menu_tick_idle_hint(e);
            break;
        }
    }
}

void continue_menu_tick_label(Elem *e)
{
    Vec3 *p;
    Cell **c;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        p = &k_continue_label_pos[e->idx];
        e->pos.x = p->x;
        e->pos.y = p->y;
        e->pos.z = p->z;
        e->sx = e->sy = 1.0f;
        c = &k_continue_label_cells[e->idx];
        e->cell = *c;
        e->alpha = 1.0f;
        break;
    }
    if (e->visible) {
        ui_draw_element_sprite(e);
    }
}

void continue_menu_tick_cursor(Elem *e)
{
    CursorPos *p;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        e->cell = &k_pause_cursor_cell;
        e->alpha = 1.0f;
    case 1:
        p = &k_continue_cursor_pos[g_keycfg.row];
        e->pos.x = p->pos.x;
        e->pos.y = p->pos.y;
        e->pos.z = p->pos.z;
        e->sx = p->sx;
        e->sy = p->sy;
        e->alpha = 0.75f + 0.25f * math_sin_angle16(g_keycfg.angle);
        if (g_keycfg.st[0] > 1) {
            e->alpha = 1.0f;
            e->visible = 0;
            e->timer = 0;
            e->state++;
        }
        break;
    default:
        if (e->timer % 4 == 0) {
            e->visible ^= 1;
        }
        e->timer++;
        break;
    }
    if (e->visible) {
        ui_draw_element_sprite(e);
    }
}

void continue_menu_init_elements(void)
{
    int i;
    Elem *e;

    for (i = 0; i < 4; i++) {
        e = &g_elems[i];
        ((ElemInit *)e)->st[0] = ((ElemInit *)e)->st[1] = ((ElemInit *)e)->st[2] =
            ((ElemInit *)e)->st[3] = 0;
        if (i < 3) {
            e->kind = 0;
            e->idx = i;
        } else {
            e->kind = 1;
            e->idx = i - 3;
        }
    }
}

void continue_menu_update_elements(void)
{
    int i;
    Elem *e;

    for (i = 0; i < 4; i++) {
        e = &g_elems[i];
        switch (e->kind) {
        case 0:
            continue_menu_tick_label(e);
            break;
        case 1:
            continue_menu_tick_cursor(e);
            break;
        }
    }
}

void pause_pad_lost_tick_sprite(Elem *e)
{
    Vec3 *p;
    Cell **c;

    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->layer = 0;
        p = &k_pad_lost_pos[e->idx];
        e->pos.x = p->x;
        e->pos.y = p->y;
        e->pos.z = p->z;
        e->sx = e->sy = 1.0f;
        c = &k_pad_lost_cells[e->idx];
        e->cell = *c;
        e->alpha = 1.0f;
        break;
    }
    e->alpha = 0.75f + 0.25f * math_sin_angle16(g_keycfg.angle);
    if (e->visible) {
        ui_draw_element_sprite(e);
    }
}

void pause_pad_lost_init_elements(void)
{
    int i;
    Elem *e;

    for (i = 0; i < 6; i++) {
        e = &g_elems[i];
        ((ElemInit *)e)->st[0] = ((ElemInit *)e)->st[1] = ((ElemInit *)e)->st[2] =
            ((ElemInit *)e)->st[3] = 0;
        e->kind = 0;
        e->idx = i;
    }
}

void pause_pad_lost_update_elements(void)
{
    int i;
    Elem *e;

    for (i = 0; i < 6; i++) {
        e = &g_elems[i];
        switch (e->kind) {
        case 0:
            pause_pad_lost_tick_sprite(e);
            break;
        }
    }
}

char continue_menu_pad_pressed(char kind, int mask)
{
    switch (kind) {
    case 0:
        if ((g_pad_state[0].held & mask) || (g_pad_state[1].held & mask)) {
            return 1;
        }
        break;
    case 1:
        if ((g_pad_state[0].prev & mask) || (g_pad_state[1].prev & mask)) {
            return 1;
        }
        break;
    case 2:
        if ((g_pad_state[0].trig & mask) || (g_pad_state[1].trig & mask)) {
            return 1;
        }
        break;
    }
    return 0;
}

char pause_menu_pad_pressed(char player, char kind, int mask)
{
    switch (kind) {
    case 0:
        if (g_pad_state[player].held & mask) {
            return 1;
        }
        break;
    case 1:
        if (g_pad_state[player].prev & mask) {
            return 1;
        }
        break;
    case 2:
        if (g_pad_state[player].trig & mask) {
            return 1;
        }
        break;
    }
    return 0;
}

char keycfg_menu_check_trigger_pair(u8 player)
{
    if (g_keycfg.repeat[player][0] > 0) {
        g_keycfg.repeat[player][0]--;
    }
    if (g_keycfg.repeat[player][1] > 0) {
        g_keycfg.repeat[player][1]--;
    }
    if (g_pad_state[player].trig & 0x400) {
        g_keycfg.repeat[player][0] = 5;
    }
    if (g_pad_state[player].trig & 0x200) {
        g_keycfg.repeat[player][1] = 5;
    }
    if (g_keycfg.repeat[player][0] * g_keycfg.repeat[player][1]) {
        return 1;
    }
    return 0;
}

char keycfg_menu_map_button_index(u8 player, char button)
{
    switch (pad_get_type(player)) {
    case 0:
    case 1:
        break;
    case 2:
        button = k_keycfg_button_actions[button];
        break;
    }
    return button;
}
