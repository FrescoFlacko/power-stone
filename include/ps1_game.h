/* ps1_game.h: the records the game modes share: scene state, match state, per-player results, options. */
#ifndef PS1_GAME_H
#define PS1_GAME_H

/* g_game_work: the scene machine and the settings that outlive a match. */
typedef struct GameWork GameWork;
struct GameWork {
    unsigned char scene; /* 0x000 what the main loop runs */
    char _pad001[0x4 - 0x1];
    unsigned char step[10]; /* 0x004 mode, phase, step, substep... of the scene */
    short f0e; /* 0x00E */
    short wait; /* 0x010 */
    short timer; /* 0x012 */
    short f14; /* 0x014 */
    char _pad016[0x18 - 0x16];
    short f18; /* 0x018 */
    short f1a; /* 0x01A */
    char _pad01C[0x22 - 0x1C];
    signed char f22; /* 0x022 */
    signed char f23; /* 0x023 */
    signed char f24; /* 0x024 */
    signed char f25; /* 0x025 */
    signed char f26; /* 0x026 */
    char _pad027[0x28 - 0x27];
    unsigned char region; /* 0x028 */
    unsigned char coin_mode; /* 0x029 */
    unsigned char chuter; /* 0x02A */
    signed char freeplay; /* 0x02B */
    signed char demo_sound; /* 0x02C */
    signed char f2d; /* 0x02D */
    signed char sound_mode; /* 0x02E */
    signed char f2f; /* 0x02F */
    signed char f30; /* 0x030 */
    signed char f31; /* 0x031 */
    signed char f32; /* 0x032 */
    signed char f33; /* 0x033 */
    signed char f34; /* 0x034 */
    signed char f35; /* 0x035 */
    signed char f36; /* 0x036 */
    signed char f37; /* 0x037 */
    signed char f38; /* 0x038 */
    signed char vib_disabled; /* 0x039 */
    char _pad03A[0x3C - 0x3A];
    unsigned int play_time; /* 0x03C */
    char _pad040[0x44 - 0x40];
    int f44; /* 0x044 */
    int coins; /* 0x048 */
    int plays; /* 0x04C */
    int f50; /* 0x050 */
    int chara_counts[11]; /* 0x054 */
    int f80[11]; /* 0x080 */
    int fac[11]; /* 0x0AC */
    int stage_counts[9]; /* 0x0D8 */
    int ffc[11]; /* 0x0FC */
    char _pad128[0x12B - 0x128];
    signed char f12b; /* 0x12B */
    signed char f12c; /* 0x12C */
    signed char f12d; /* 0x12D */
    signed char f12e; /* 0x12E */
    char _pad12F[0x134 - 0x12F];
    int frame; /* 0x134 */
    signed char f138; /* 0x138 */
    signed char f139; /* 0x139 */
    char _pad13A[0x13C - 0x13A];
    signed char f13c; /* 0x13C */
    signed char f13d; /* 0x13D */
    signed char f13e; /* 0x13E */
    signed char f13f; /* 0x13F */
    int boot_state; /* 0x140 */
    int running; /* 0x144 */
    int paused; /* 0x148 */
    char _pad14C[0x170 - 0x14C];
    signed char input_mode; /* 0x170 */
};

/* g_game_state: the running match, then the ranking tables. */
typedef struct GameState GameState;
struct GameState {
    signed char mode[4]; /* 0x000 */
    signed char f04; /* 0x004 */
    char _pad005[0xA - 0x5];
    short timer[4]; /* 0x00A */
    char _pad012[0x14 - 0x12];
    short f14[2]; /* 0x014 */
    short f18; /* 0x018 */
    short f1a; /* 0x01A */
    short f1c; /* 0x01C */
    char _pad01E[0x1F - 0x1E];
    signed char f1f; /* 0x01F */
    signed char rounds; /* 0x020 */
    signed char clock; /* 0x021 */
    signed char f22; /* 0x022 */
    signed char winner; /* 0x023 */
    signed char f24; /* 0x024 */
    signed char stage; /* 0x025 0..9 */
    signed char area; /* 0x026 */
    signed char f27; /* 0x027 */
    signed char f28; /* 0x028 */
    signed char f29; /* 0x029 */
    char _pad02A[0x2B - 0x2A];
    signed char f2b; /* 0x02B */
    char _pad02C[0x30 - 0x2C];
    unsigned char cpu[2]; /* 0x030 by player slot */
    char _pad032[0x40 - 0x32];
    signed char score[2]; /* 0x040 */
    signed char f42; /* 0x042 */
    signed char f43; /* 0x043 */
    signed char f44; /* 0x044 */
    unsigned char vs_mode; /* 0x045 */
    signed char f46; /* 0x046 */
    unsigned char vs_kind; /* 0x047 3 = both slots on one side */
    signed char f48; /* 0x048 */
    signed char f49; /* 0x049 */
    signed char f4a; /* 0x04A */
    signed char f4b; /* 0x04B */
    signed char f4c; /* 0x04C */
    char _pad04D[0x50 - 0x4D];
    int frame; /* 0x050 */
    signed char f54; /* 0x054 */
    signed char ending; /* 0x055 */
    signed char f56; /* 0x056 */
    signed char time_chara[10]; /* 0x057 ranking by time */
    char time_name[10][4]; /* 0x061 */
    char _pad089[0x8A - 0x89];
    short time[10][3]; /* 0x08A */
    signed char score_chara[10]; /* 0x0C6 ranking by score */
    char score_name[10][4]; /* 0x0D0 */
    unsigned int score_value[10]; /* 0x0F8 */
    signed char win_chara[10]; /* 0x120 ranking by wins in a row */
    char win_name[10][4]; /* 0x12A */
    short win[10]; /* 0x152 */
    signed char f166; /* 0x166 */
    char _pad167[0x168 - 0x167];
    short f168; /* 0x168 */
    signed char f16a; /* 0x16A */
    signed char f16b; /* 0x16B */
    signed char f16c; /* 0x16C */
    signed char f16d; /* 0x16D */
    char _pad16E[0x16F - 0x16E];
    signed char f16f; /* 0x16F */
    char _pad170[0x171 - 0x170];
    signed char f171; /* 0x171 */
    signed char f172; /* 0x172 */
    char _pad173[0x189 - 0x173];
    signed char f189; /* 0x189 */
};

/* g_player_win_records: one per player slot, from character select to the results. */
typedef struct WinRecord WinRecord;
struct WinRecord {
    char _pad000[0x1 - 0x0];
    signed char f01[4]; /* 0x001 */
    signed char rank[3]; /* 0x005 */
    char _pad008[0x9 - 0x8];
    signed char side; /* 0x009 */
    short timer[2]; /* 0x00A */
    char _pad00E[0x12 - 0xE];
    short time[2][3]; /* 0x012 hours, minutes, seconds: total, then this round */
    char _pad01E[0x20 - 0x1E];
    unsigned int score; /* 0x020 */
    char _pad024[0x44 - 0x24];
    short streak; /* 0x044 */
    signed char max_combo; /* 0x046 */
    char _pad047[0x49 - 0x47];
    signed char f49; /* 0x049 */
    signed char count[2]; /* 0x04A */
    signed char f4c; /* 0x04C */
    signed char f4d; /* 0x04D */
    signed char f4e; /* 0x04E */
    signed char wins; /* 0x04F */
    signed char result[5]; /* 0x050 */
    signed char chara; /* 0x055 character chosen */
    signed char level; /* 0x056 */
    char _pad057[0x58 - 0x57];
    short beaten; /* 0x058 */
    signed char cursor[4]; /* 0x05A state of the select cursor */
    char _pad05E[0x64 - 0x5E];
    signed char colour; /* 0x064 palette chosen */
    char _pad065[0x68 - 0x65];
    signed char name[4]; /* 0x068 */
    unsigned int buttons; /* 0x06C */
    short rep[2]; /* 0x070 */
    char _pad074[0x78 - 0x74];
};

/* g_save_options: what the VMU file keeps besides the rankings. */
typedef struct SaveOptions SaveOptions;
struct SaveOptions {
    signed char unlock[9]; /* 0x000 omake unlock levels */
    char _pad009[0xA - 0x9];
    short unlock_mask; /* 0x00A */
    int f0c; /* 0x00C */
    int f10; /* 0x010 */
    signed char option[9]; /* 0x014 game options (defaults: opt_reset_game_options) */
    char key_config[2][8]; /* 0x01D button maps by player */
};

#endif
