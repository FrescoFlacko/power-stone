/* @unit 0c026c7c-0c027658 -macsave=1 -extra=a=400 */
/* Command recognisers: each one steps through a script of inputs, such as a direction followed by a button, and
   gives up when the time between two steps is too long. */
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

/* Clears the command recognisers and active commands of both sides */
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

/* Stores the pad history of a fighter and advances its command recognisers */
void cmd_input_update(Fighter *fighter)
{
    unsigned char side = fighter->slot;
    unsigned char chara = fighter->chara;
    int pad = fighter->held;
    int k;
    unsigned char count;
    unsigned char i;

    if (fighter->mirror != 0) {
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
    count = k_cmd_count_by_char[chara];
    for (i = 0; i < count; i++) {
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
    while (i != count) {
        switch (base362ab0[side][i].kind) {
        case 0:
            if (cmd_input_load_script(side, chara, i)) {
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

/* Loads the command script of a recogniser */
int cmd_input_load_script(unsigned char side, unsigned char chara, unsigned char i)
{
    unsigned short **scripts;
    unsigned short *script;

    scripts = tab32100c[chara];
    script = scripts[i];
    base362ab0[side][i].kind = script[0];
    base362ab0[side][i].time = script[1];
    base362ab0[side][i].script = script;
    base362ab0[side][i].f8 = 0;
    if (0U) { /* no effect: steers SHC's registers */
        cmd_input_reset_all();
        base362ab0[0][0].script = script;
    }
    return 0;
}

/* Command step that waits for all three attack buttons */
int cmd_input_step_multi_press(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;
    unsigned short count;

    script = base362ab0[side][i].script;
    k = g_cmd_held_history[side][0] & ~g_cmd_held_history[side][1];
    if (0U) { /* no effect: steers SHC's registers */
        count = 0;
    }
    count = 0;
    if (k & 0x400) {
        count++;
    }
    if (k & 4) {
        count++;
    }
    if (k & 2) {
        count = count + 1;
    }
    if (count > 2) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
        return 0;
    }
    if (--base362ab0[side][i].time == 0) {
        base362ab0[side][i].kind = 0;
    }
    return 1;
}

/* Command step that waits for newly pressed buttons */
int cmd_input_step_press_exact(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_held_history[side][0] & ~g_cmd_held_history[side][1];
    script = base362ab0[side][i].script;
    if ((k & ((Script *)script)->mask) == ((Script *)script)->want) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
        return 0;
    } else {
        if ((k & ((Script *)script)->bad_mask) != ((Script *)script)->bad) {
            if (--base362ab0[side][i].time != 0) {
                return 1;
            }
        }
        base362ab0[side][i].kind = 0;
    }
    return 1;
}

/* Command step that waits for held buttons (kind 254) */
int cmd_input_step_hold_exact(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_held_history[side][0];
    script = base362ab0[side][i].script;
    if ((k & ((Script *)script)->mask) == ((Script *)script)->want) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
        return 0;
    }
    if ((k & ((Script *)script)->bad_mask) != ((Script *)script)->bad) {
        if (--base362ab0[side][i].time != 0) {
            return 1;
        }
    }
    base362ab0[side][i].kind = 0;
    return 1;
}

/* Command step that waits for any wanted bit in the unmirrored input */
int cmd_input_step_raw_any(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_pressed_history[side][0];
    script = base362ab0[side][i].script;
    if ((k & ((Script *)script)->mask) & ((Script *)script)->want) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
        return 0;
    }
    if (!((k & ((Script *)script)->bad_mask) & ((Script *)script)->bad)) {
        if (--base362ab0[side][i].time != 0) {
            return 1;
        }
    }
    base362ab0[side][i].kind = 0;
    return 1;
}

/* Command step that waits for an exact unmirrored input */
int cmd_input_step_raw_exact(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_pressed_history[side][0];
    script = base362ab0[side][i].script;
    if ((k & ((Script *)script)->mask) == ((Script *)script)->want) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
        return 0;
    }
    if ((k & ((Script *)script)->bad_mask) != ((Script *)script)->bad) {
        if (--base362ab0[side][i].time != 0) {
            return 1;
        }
    }
    base362ab0[side][i].kind = 0;
    return 1;
}

/* Command step that waits for an exact input (kind 2) */
int cmd_input_step_exact(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_held_history[side][0];
    script = base362ab0[side][i].script;
    if ((k & ((Script *)script)->mask) == ((Script *)script)->want) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
        return 0;
    }
    if ((k & ((Script *)script)->bad_mask) != ((Script *)script)->bad) {
        if (--base362ab0[side][i].time != 0) {
            return 1;
        }
    }
    base362ab0[side][i].kind = 0;
    return 1;
}

/* Command step that needs an input held for a number of frames */
int cmd_input_step_hold_time(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_held_history[side][0];
    script = base362ab0[side][i].script;
    if ((k & ((Script *)script)->mask) == ((Script *)script)->want) {
        if (--base362ab0[side][i].time == 0) {
            script += 8;
            base362ab0[side][i].kind = script[0];
            base362ab0[side][i].time = script[1];
            base362ab0[side][i].script = script;
            return 0;
        }
    } else {
        base362ab0[side][i].kind = 0;
    }
    return 1;
}

/* Command step that waits for a change of the wanted buttons */
int cmd_input_step_change(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_held_history[side][0] ^ g_cmd_held_history[side][1];
    script = base362ab0[side][i].script;
    if (k & ((Script *)script)->mask) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
    } else {
        if (--base362ab0[side][i].time == 0) {
            base362ab0[side][i].kind = 0;
        }
    }
    return 1;
}

/* Command step that waits for a change and stores its direction */
int cmd_input_step_change_dir(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_held_history[side][0] ^ g_cmd_held_history[side][1];
    script = base362ab0[side][i].script;
    if (((Script *)script)->mask & k) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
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

/* Command step that waits until an input is released */
int cmd_input_step_release(unsigned char side, unsigned char i)
{
    unsigned short k;
    unsigned short *script;

    k = g_cmd_held_history[side][0];
    script = base362ab0[side][i].script;
    if ((k & ((Script *)script)->mask) != ((Script *)script)->want) {
        script += 8;
        base362ab0[side][i].kind = script[0];
        base362ab0[side][i].time = script[1];
        base362ab0[side][i].script = script;
        return 0;
    }
    return 1;
}

/* Marks a command as recognised for a number of frames */
int cmd_input_step_complete(unsigned char side, unsigned char i)
{
    unsigned short *script = base362ab0[side][i].script;

    g_cmd_entry_groups[side][i].on = 1;
    g_cmd_entry_groups[side][i].time = script[1];
    g_cmd_entry_groups[side][i].f0 = script[0];
    g_cmd_entry_groups[side][i].f6 = script[2];
    script += 9;
    base362ab0[side][i].kind = script[0];
    base362ab0[side][i].script = script;
    return 0;
}

/* Restarts a command recogniser */
int cmd_input_step_restart(unsigned char side, unsigned char i)
{
    unsigned short **scripts;
    unsigned short *script;

    scripts = tab32100c[side];
    script = scripts[i];
    base362ab0[side][i].kind = 0;
    base362ab0[side][i].script = script;
    return 1;
}

int cmd_input_ayame_command_32_active(Fighter *pl);

int cmd_input_ayame_command_33_active(Fighter *pl);
