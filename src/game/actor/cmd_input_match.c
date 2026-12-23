/* @unit 0c026c7c-0c027658 -macsave=1 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    unsigned short v;
} Keys;

typedef struct {
    unsigned short kind;
    unsigned short time;
    unsigned short f4;
    unsigned short want;
    unsigned short mask;
    unsigned short bad;
    unsigned short bad_mask;
    unsigned short f14;
} Script;

typedef struct {
    unsigned short kind;
    short time;
    unsigned short *script;
    short f8;
} Cmd;

typedef struct {
    short f0;
    short time;
    signed char on;
    signed char dir;
    short f6;
    short f8;
} CmdHit;

extern Cmd base362ab0[2][40];
extern CmdHit g_cmd_entry_groups[2][40];

int cmd_input_load_script(unsigned char side, unsigned char chr, unsigned char i);
int cmd_input_step_multi_press(unsigned char side, unsigned char i);
int cmd_input_step_press_exact(unsigned char side, unsigned char i);
int cmd_input_step_hold_exact(unsigned char side, unsigned char i);
int cmd_input_step_raw_any(unsigned char side, unsigned char i);
int cmd_input_step_raw_exact(unsigned char side, unsigned char i);
int cmd_input_step_exact(unsigned char side, unsigned char i);
int cmd_input_step_hold_time(unsigned char side, unsigned char i);
int cmd_input_step_change(unsigned char side, unsigned char i);
int cmd_input_step_change_dir(unsigned char side, unsigned char i);
int cmd_input_step_release(unsigned char side, unsigned char i);
int cmd_input_step_complete(unsigned char side, unsigned char i);
int cmd_input_step_restart(unsigned char side, unsigned char i);

void cmd_input_reset_all(void)
{
    unsigned char i;
    unsigned char j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 40; j++) {
            base362ab0[i][j].time = 0;
            base362ab0[i][j].kind = 0;
            base362ab0[i][j].script = 0;
            base362ab0[i][j].f8 = 0;
            g_cmd_entry_groups[i][j].on = 0;
            g_cmd_entry_groups[i][j].time = 0;
            g_cmd_entry_groups[i][j].dir = 0;
            g_cmd_entry_groups[i][j].f0 = 0;
            g_cmd_entry_groups[i][j].f6 = 0;
        }
    }
}

void cmd_input_update(Fighter *pl)
{
    unsigned char side = pl->slot;
    unsigned char chr = pl->chara;
    int pad = pl->held;
    int k;
    unsigned char n;
    unsigned char i;

    if (pl->mirror != 0) {
        k = pad & 0x637;
        if (pad & 64) {
            k |= 128;
        }
        if (pad & 128) {
            k |= 64;
        }
    } else {
        k = pad;
    }
    g_cmd_held_history[side][3] = g_cmd_held_history[side][2];
    g_cmd_held_history[side][2] = g_cmd_held_history[side][1];
    g_cmd_held_history[side][1] = g_cmd_held_history[side][0];
    g_cmd_held_history[side][0] = k;
    g_cmd_pressed_history[side][3] = g_cmd_pressed_history[side][2];
    g_cmd_pressed_history[side][2] = g_cmd_pressed_history[side][1];
    g_cmd_pressed_history[side][1] = g_cmd_pressed_history[side][0];
    g_cmd_pressed_history[side][0] = pad;
    n = k_cmd_count_by_char[chr];
    for (i = 0; i < n; i++) {
        if (g_cmd_entry_groups[side][i].on != 0) {
            if (--g_cmd_entry_groups[side][i].time == 0) {
                g_cmd_entry_groups[side][i].on = 0;
                g_cmd_entry_groups[side][i].time = 0;
                g_cmd_entry_groups[side][i].dir = 0;
                g_cmd_entry_groups[side][i].f0 = 0;
                g_cmd_entry_groups[side][i].f6 = 0;
            }
        }
    }
    i = 0;
    while (i != n) {
        switch (base362ab0[side][i].kind) {
        case 0:
            if (cmd_input_load_script(side, chr, i)) {
                i++;
            }
            break;
        case 252:
            if (cmd_input_step_multi_press(side, i)) {
                i++;
            }
            break;
        case 253:
            if (cmd_input_step_press_exact(side, i)) {
                i++;
            }
            break;
        case 254:
            if (cmd_input_step_hold_exact(side, i)) {
                i++;
            }
            break;
        case 255:
            if (cmd_input_step_raw_any(side, i)) {
                i++;
            }
            break;
        case 1:
            if (cmd_input_step_raw_exact(side, i)) {
                i++;
            }
            break;
        case 2:
            if (cmd_input_step_exact(side, i)) {
                i++;
            }
            break;
        case 3:
            if (cmd_input_step_hold_time(side, i)) {
                i++;
            }
            break;
        case 4:
            if (cmd_input_step_change(side, i)) {
                i++;
            }
            break;
        case 5:
            if (cmd_input_step_change_dir(side, i)) {
                i++;
            }
            break;
        case 6:
            if (cmd_input_step_release(side, i)) {
                i++;
            }
            break;
        case 8:
            if (cmd_input_step_complete(side, i)) {
                i++;
            }
            break;
        case 99:
            if (cmd_input_step_restart(side, i)) {
                i++;
            }
            break;
        }
    }
}

int cmd_input_load_script(unsigned char side, unsigned char chr, unsigned char i)
{
    unsigned short **t;
    unsigned short *s;

    t = tab32100c[chr];
    s = t[i];
    base362ab0[side][i].kind = s[0];
    base362ab0[side][i].time = s[1];
    base362ab0[side][i].script = s;
    base362ab0[side][i].f8 = 0;
    if (0U) {
        cmd_input_reset_all();
        base362ab0[0][0].script = s;
    }
    return 0;
}

int cmd_input_step_multi_press(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;
    unsigned short n;

    s = base362ab0[side][i].script;
    k = g_cmd_held_history[side][0] & ~g_cmd_held_history[side][1];
    if (0U) {
        n = 0;
    }
    n = 0;
    if (k & 0x400) {
        n++;
    }
    if (k & 4) {
        n++;
    }
    if (k & 2) {
        n = n + 1;
    }
    if (n > 2) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
        return 0;
    }
    if (--base362ab0[side][i].time == 0) {
        base362ab0[side][i].kind = 0;
    }
    return 1;
}

int cmd_input_step_press_exact(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_held_history[side][0] & ~g_cmd_held_history[side][1];
    s = base362ab0[side][i].script;
    if ((k & ((Script *)s)->mask) == ((Script *)s)->want) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
        return 0;
    } else {
        if ((k & ((Script *)s)->bad_mask) != ((Script *)s)->bad) {
            if (--base362ab0[side][i].time != 0) {
                return 1;
            }
        }
        base362ab0[side][i].kind = 0;
    }
    return 1;
}

int cmd_input_step_hold_exact(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_held_history[side][0];
    s = base362ab0[side][i].script;
    if ((k & ((Script *)s)->mask) == ((Script *)s)->want) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
        return 0;
    }
    if ((k & ((Script *)s)->bad_mask) != ((Script *)s)->bad) {
        if (--base362ab0[side][i].time != 0) {
            return 1;
        }
    }
    base362ab0[side][i].kind = 0;
    return 1;
}

int cmd_input_step_raw_any(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_pressed_history[side][0];
    s = base362ab0[side][i].script;
    if ((k & ((Script *)s)->mask) & ((Script *)s)->want) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
        return 0;
    }
    if (!((k & ((Script *)s)->bad_mask) & ((Script *)s)->bad)) {
        if (--base362ab0[side][i].time != 0) {
            return 1;
        }
    }
    base362ab0[side][i].kind = 0;
    return 1;
}

int cmd_input_step_raw_exact(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_pressed_history[side][0];
    s = base362ab0[side][i].script;
    if ((k & ((Script *)s)->mask) == ((Script *)s)->want) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
        return 0;
    }
    if ((k & ((Script *)s)->bad_mask) != ((Script *)s)->bad) {
        if (--base362ab0[side][i].time != 0) {
            return 1;
        }
    }
    base362ab0[side][i].kind = 0;
    return 1;
}

int cmd_input_step_exact(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_held_history[side][0];
    s = base362ab0[side][i].script;
    if ((k & ((Script *)s)->mask) == ((Script *)s)->want) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
        return 0;
    }
    if ((k & ((Script *)s)->bad_mask) != ((Script *)s)->bad) {
        if (--base362ab0[side][i].time != 0) {
            return 1;
        }
    }
    base362ab0[side][i].kind = 0;
    return 1;
}

int cmd_input_step_hold_time(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_held_history[side][0];
    s = base362ab0[side][i].script;
    if ((k & ((Script *)s)->mask) == ((Script *)s)->want) {
        if (--base362ab0[side][i].time == 0) {
            s += 8;
            base362ab0[side][i].kind = s[0];
            base362ab0[side][i].time = s[1];
            base362ab0[side][i].script = s;
            return 0;
        }
    } else {
        base362ab0[side][i].kind = 0;
    }
    return 1;
}

int cmd_input_step_change(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_held_history[side][0] ^ g_cmd_held_history[side][1];
    s = base362ab0[side][i].script;
    if (k & ((Script *)s)->mask) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
    } else {
        if (--base362ab0[side][i].time == 0) {
            base362ab0[side][i].kind = 0;
        }
    }
    return 1;
}

int cmd_input_step_change_dir(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_held_history[side][0] ^ g_cmd_held_history[side][1];
    s = base362ab0[side][i].script;
    if (((Script *)s)->mask & k) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
        if (k & 0) {
            g_cmd_entry_groups[side][i].dir = 0;
        }
        if (k & 0x400) {
            g_cmd_entry_groups[side][i].dir = 1;
        }
        if (k & 4) {
            g_cmd_entry_groups[side][i].dir = 0;
        }
        if (k & 2) {
            g_cmd_entry_groups[side][i].dir = 1;
        }
        return 0;
    } else {
        if (--base362ab0[side][i].time == 0) {
            base362ab0[side][i].kind = 0;
        }
    }
    return 1;
}

int cmd_input_step_release(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *s;

    k = g_cmd_held_history[side][0];
    s = base362ab0[side][i].script;
    if ((k & ((Script *)s)->mask) != ((Script *)s)->want) {
        s += 8;
        base362ab0[side][i].kind = s[0];
        base362ab0[side][i].time = s[1];
        base362ab0[side][i].script = s;
        return 0;
    }
    return 1;
}

int cmd_input_step_complete(unsigned char side, unsigned char i)
{
    unsigned short *s = base362ab0[side][i].script;

    g_cmd_entry_groups[side][i].on = 1;
    g_cmd_entry_groups[side][i].time = s[1];
    g_cmd_entry_groups[side][i].f0 = s[0];
    g_cmd_entry_groups[side][i].f6 = s[2];
    s += 9;
    base362ab0[side][i].kind = s[0];
    base362ab0[side][i].script = s;
    return 0;
}

int cmd_input_step_restart(unsigned char side, unsigned char i)
{
    unsigned short **t;
    unsigned short *s;

    t = tab32100c[side];
    s = t[i];
    base362ab0[side][i].kind = 0;
    base362ab0[side][i].script = s;
    return 1;
}

int cmd_input_ayame_command_32_active(Fighter *pl);

int cmd_input_ayame_command_33_active(Fighter *pl);
