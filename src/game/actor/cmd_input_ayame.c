/* @unit 0c027658-0c0276c4 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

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

int cmd_input_ayame_command_32_active(Fighter *p)
{
    unsigned char side = p->slot;
    unsigned char chr = p->chara;

    if (chr == 6 && (unsigned char)g_cmd_entry_groups[side][32].on == 1) {
        return 1;
    }
    return 0;
}

int cmd_input_ayame_command_33_active(Fighter *p)
{
    unsigned char side = p->slot;
    unsigned char chr = p->chara;

    if (chr == 6 && (unsigned char)g_cmd_entry_groups[side][33].on == 1) {
        return 1;
    }
    return 0;
}
