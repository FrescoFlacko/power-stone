/* ps1_input.h: pad input. pad_poll fills one record per port, once per frame. */
#ifndef PS1_INPUT_H
#define PS1_INPUT_H

/* g_pad_state: one record per port as the library reports it. */
typedef struct PadState PadState;
struct PadState {
    int connected; /* 0x000 */
    int type; /* 0x004 1 or 2 (pad_get_type) */
    unsigned short
        held; /* 0x008 2 = B, 4 = A, 8 = START, 0x10 up, 0x20 down, 0x40 left, 0x80 right */
    unsigned short prev; /* 0x00A */
    unsigned short trig; /* 0x00C pressed this frame */
    unsigned short release; /* 0x00E */
    unsigned char
        axis[4]; /* 0x010 right trigger, left trigger (0 = released), stick x, y (0x80 = centred) */
};

/* g_pad_buttons: the same input per player slot, with the key configuration applied. */
typedef struct PadButtons PadButtons;
struct PadButtons {
    unsigned int cur; /* 0x000 same bits as Fighter.held */
    unsigned int prev; /* 0x004 */
    unsigned int press; /* 0x008 */
    unsigned int release; /* 0x00C */
    unsigned char axis[4]; /* 0x010 stick x, y (0x80 = centred), right trigger, left trigger */
    unsigned char prev_axis[4]; /* 0x014 the same, one frame ago */
    short delta[4]; /* 0x018 */
    unsigned short angle; /* 0x020 stick direction */
    unsigned short magnitude; /* 0x022 */
};

#endif
