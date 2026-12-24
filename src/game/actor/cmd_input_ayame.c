/* @unit 0c027658-0c0276c4 -macsave=1 -extra=a=400 */
/* Two commands that only Ayame has. */
#include "game/globals.h"
#include "../include/ps1_constants.h"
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

/* Tests whether Ayame's command 32 is active */
int cmd_input_ayame_command_32_active(Fighter *fighter)
{
    unsigned char side = fighter->slot;
    unsigned char chara = fighter->chara;

    if (chara == CHARA_AYAME && (unsigned char)g_cmd_entry_groups[side][32].on == 1) {
        return 1;
    }
    return 0;
}

/* Tests whether Ayame's command 33 is active */
int cmd_input_ayame_command_33_active(Fighter *fighter)
{
    unsigned char side = fighter->slot;
    unsigned char chara = fighter->chara;

    if (chara == CHARA_AYAME && (unsigned char)g_cmd_entry_groups[side][33].on == 1) {
        return 1;
    }
    return 0;
}
