/* @unit 0c012568-0c012870 -extra=a=400 */
#define OWN_g_pad_buttons
#define OWN_g_pad_state
#include "game/globals.h"
#include "game/protos.h"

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
    PadState *p;
    int i;
    int j;

    p = g_pad_state;
    for (i = 0; i < 2; i++, p++) {
        p->connected = 0;
        p->held = 0;
        p->prev = 0;
        p->trig = 0;
        p->release = 0;
        for (j = 0; j < 4; j++) {
            p->axis[j] = 128;
        }
    }
}

void pad_poll_all(void)
{
    PadState *p;
    int i;
    Peripheral *per;
    float x;
    float y;
    int d;

    if (0U) {
        if (0U) {
            p = 0;
        }
        goto stick;
    }
    p = g_pad_state;
    i = 0;
    do {
        per = pdGetPeripheral(k_pad_port_ids[i]);
        if ((per->support & 0x6FE) == 0x6FE) {
            if ((per->support & 0x101) == 0x101) {
                p->connected = 1;
                p->type = 2;
                p->prev = ((short)p->held);
                p->held = per->on;
                p->trig = ((short)p->held) & ~((short)p->prev);
                p->release = ((short)p->prev) & ~((short)p->held);
                p->axis[0] = p->axis[1] = 0;
                p->axis[2] = p->axis[3] = 128;
            } else {
                if ((per->support & 0x30000) == 0x30000) {
                }
                p->connected = 1;
                p->type = 1;
                p->prev = ((short)p->held);
                p->held = per->on;
                p->trig = ((short)p->held) & ~((short)p->prev);
                p->release = ((short)p->prev) & ~((short)p->held);
                p->axis[0] = per->r;
                p->axis[1] = per->l;
                p->axis[2] = per->x + 128;
                p->axis[3] = per->y + 128;
            }
        } else {
            p->connected = 0;
            p->type = 0;
            p->prev = p->held = p->trig = p->release = 0;
            p->axis[0] = p->axis[1] = 0;
            p->axis[2] = p->axis[3] = 128;
        }
    stick:
        x = _builtin_fabsf((float)(p->axis[2] - 128));
        y = _builtin_fabsf((float)(p->axis[3] - 128));
        if ((g_pad_buttons[i].magnitude = math_signed_sqrt(x * x + y * y)) > 15.0f) {
            x = (float)(p->axis[2] - 128);
            y = (float)(p->axis[3] - 128);
            if (x == 0.0f) {
                x = 9.99999997e-07f;
            }
            g_pad_buttons[i].angle = math_atan_angle16(-y / x) & 0xFFFF;
            if (x < 0.0f) {
                g_pad_buttons[i].angle += 0x8000;
            }
            g_pad_buttons[i].angle += 0x4000;
            if (!g_pad_buttons[i].angle) {
                g_pad_buttons[i].angle = 1;
            }
            (*(short *)&p->held) &= 0xFF0F;
            d = 0x1000;
            switch ((g_pad_buttons[i].angle + d) / 0x2000 & 7) {
            case 0:
                (*(short *)&p->held) |= 0x20;
                break;
            case 1:
                (*(short *)&p->held) |= 0xA0;
                break;
            case 2:
                (*(short *)&p->held) |= 0x80;
                break;
            case 3:
                (*(short *)&p->held) |= 0x90;
                break;
            case 4:
                (*(short *)&p->held) |= 0x10;
                break;
            case 5:
                (*(short *)&p->held) |= 0x50;
                break;
            case 6:
                (*(short *)&p->held) |= 0x40;
                break;
            case 7:
                (*(short *)&p->held) |= 0x60;
                break;
            }
            if (0U) {
                (*(short *)&p->held) /= 0x2000;
            }
            p->trig = ((short)p->held) & ~((short)p->prev);
            p->release = ((short)p->prev) & ~((short)p->held);
        } else {
            g_pad_buttons[i].angle = 0;
        }
        i++;
        p++;
    } while (i < 4);
}
