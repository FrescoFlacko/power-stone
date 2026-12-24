/* @unit 0c012568-0c012870 -extra=a=400 */
/* Reads every pad into g_pad_state */
#define OWN_g_pad_buttons
#define OWN_g_pad_state
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    int id;
    int support; /* 0x04 */
    short on; /* 0x08 */
    char p0a[0x18 - 0x0A];
    short r, l; /* 0x18 */
    short x, y; /* 0x1C */
} Peripheral;
extern PadState g_pad_state[4];
extern PadButtons g_pad_buttons[2];
extern Peripheral *pdGetPeripheral(int port);

void pad_state_clear(void)
{
    PadState *pad;
    int i;
    int j;

    pad = g_pad_state;
    for (i = 0; i < 2; i++, pad++) {
        pad->connected = 0;
        pad->held = 0;
        pad->prev = 0;
        pad->trig = 0;
        pad->release = 0;
        for (j = 0; j < 4; j++) {
            pad->axis[j] = 128;
        }
    }
}

/* Reads all ports into g_pad_state */
void pad_poll_all(void)
{
    PadState *pad;
    int i;
    Peripheral *per;
    float x;
    float y;
    int half_step;

    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            pad = 0;
        }
        goto stick;
    }
    pad = g_pad_state;
    i = 0;
    do {
        per = pdGetPeripheral(k_pad_port_ids[i]);
        if ((per->support & 0x6FE) == 0x6FE) {
            if ((per->support & 0x101) == 0x101) {
                pad->connected = 1;
                pad->type = 2;
                pad->prev = ((short)pad->held);
                pad->held = per->on;
                pad->trig = ((short)pad->held) & ~((short)pad->prev);
                pad->release = ((short)pad->prev) & ~((short)pad->held);
                pad->axis[0] = pad->axis[1] = 0;
                pad->axis[2] = pad->axis[3] = 128;
            } else {
                if ((per->support & 0x30000) == 0x30000) {
                }
                pad->connected = 1;
                pad->type = 1;
                pad->prev = ((short)pad->held);
                pad->held = per->on;
                pad->trig = ((short)pad->held) & ~((short)pad->prev);
                pad->release = ((short)pad->prev) & ~((short)pad->held);
                pad->axis[0] = per->r;
                pad->axis[1] = per->l;
                pad->axis[2] = per->x + 128;
                pad->axis[3] = per->y + 128;
            }
        } else {
            pad->connected = 0;
            pad->type = 0;
            pad->prev = pad->held = pad->trig = pad->release = 0;
            pad->axis[0] = pad->axis[1] = 0;
            pad->axis[2] = pad->axis[3] = 128;
        }
    stick:
        x = _builtin_fabsf((float)(pad->axis[2] - 128));
        y = _builtin_fabsf((float)(pad->axis[3] - 128));
        if ((g_pad_buttons[i].magnitude = math_signed_sqrt(x * x + y * y)) > 15.0f) {
            x = (float)(pad->axis[2] - 128);
            y = (float)(pad->axis[3] - 128);
            if (x == 0.0f) {
                x = 9.99999997e-07f;
            }
            g_pad_buttons[i].angle = math_atan_angle16(-y / x) & ANGLE_MASK;
            if (x < 0.0f) {
                g_pad_buttons[i].angle += ANGLE_180;
            }
            g_pad_buttons[i].angle += ANGLE_90;
            if (!g_pad_buttons[i].angle) {
                g_pad_buttons[i].angle = 1;
            }
            (*(short *)&pad->held) &= 0xFF0F; /* ~BTN_DIRS: SHC needs the literal */
            half_step = 0x1000;
            switch ((g_pad_buttons[i].angle + half_step) / ANGLE_45 & 7) {
            case 0:
                (*(short *)&pad->held) |= BTN_DOWN;
                break;
            case 1:
                (*(short *)&pad->held) |= BTN_DOWN | BTN_RIGHT;
                break;
            case 2:
                (*(short *)&pad->held) |= BTN_RIGHT;
                break;
            case 3:
                (*(short *)&pad->held) |= BTN_UP | BTN_RIGHT;
                break;
            case 4:
                (*(short *)&pad->held) |= BTN_UP;
                break;
            case 5:
                (*(short *)&pad->held) |= BTN_UP | BTN_LEFT;
                break;
            case 6:
                (*(short *)&pad->held) |= BTN_LEFT;
                break;
            case 7:
                (*(short *)&pad->held) |= BTN_DOWN | BTN_LEFT;
                break;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                (*(short *)&pad->held) /= 0x2000;
            }
            pad->trig = ((short)pad->held) & ~((short)pad->prev);
            pad->release = ((short)pad->prev) & ~((short)pad->held);
        } else {
            g_pad_buttons[i].angle = 0;
        }
        i++;
        pad++;
    } while (i < 4);
}
