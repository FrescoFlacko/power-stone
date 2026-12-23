/* @unit 0c10bce0-0c10c0e0 @fill 00:00:0900 @poolalign 32 -extra=a=800 -speed */
typedef unsigned int U32;

extern volatile U32 g_kamui_ta_glob_tile_clip;
extern volatile U32 g_kamui_board_type;
extern volatile U32 g_kamui_device_caps;
extern volatile U32 g_kamui_hw_flags;

extern int kmiWriteRegister(U32 reg, U32 value);
extern U32 kmiReadRegister(U32 reg);
extern int thunk_kmiWriteRegister(U32 reg, U32 value);
extern void kmiMemCopy4(U32 dst, const void *src, U32 size);

void kmiResetBoard(void)
{
    kmiWriteRegister(8, 3);
    kmiWriteRegister(0, 0);
    kmiWriteRegister(8, 0);
}

void kmi_board_noop(void)
{
}

int kmi_init_pvr_hw(void)
{
    U32 id;
    U32 revision;
    int format;
    U32 value;
    U32 timing;
    U32 zero;
    int i;

    timing = 0x0dd18957;
    g_kamui_ta_glob_tile_clip = 0;
    id = kmiReadRegister(0);
    revision = kmiReadRegister(4);
    g_kamui_board_type = 5;
    if (id != 0x17fd11db) {
        g_kamui_board_type = 5;
    } else if (revision == 1) {
        g_kamui_board_type = 5;
    } else if (revision >= 17) {
        g_kamui_board_type = 6;
        g_kamui_ta_glob_tile_clip = 0x00800408;
        timing = 0x15d1c951;
    }
    format = *(U32 *)0xa05f689c;
    switch (format) {
    case 0:
        g_kamui_device_caps = 0;
        value = 0;
        break;
    case 1:
        g_kamui_device_caps = 1;
        value = 0;
        break;
    case 2:
        g_kamui_device_caps = 3;
        value = 0x101;
        break;
    case 4:
    case 5:
    case 6:
        g_kamui_device_caps = 127;
        value = 0x00010101;
        break;
    case 8:
        g_kamui_device_caps = 31;
        value = 0x101;
        break;
    case 9:
        g_kamui_device_caps = 15, value = 0x101;
        break;
    default:
        g_kamui_device_caps = 15;
        value = 0x101;
        break;
    }
    kmiWriteRegister(0xa8, timing);
    kmiWriteRegister(0xa0, 32);
    kmiWriteRegister(8, 0);
    kmiWriteRegister(0xe4, 3);
    kmiWriteRegister(72, 9);
    if (g_kamui_hw_flags & 1) {
        thunk_kmiWriteRegister(68, 0x00800000);
    } else {
        thunk_kmiWriteRegister(68, 0);
    }
    kmiWriteRegister(92, 0);
    kmiWriteRegister(104, 0x02800000);
    kmiWriteRegister(108, 0x01e00000);
    if (g_kamui_board_type == 6) {
        kmiWriteRegister(0x110, 0x00093f39);
        kmiWriteRegister(0x98, g_kamui_ta_glob_tile_clip);
    } else {
        kmiWriteRegister(0x110, 0x00092039);
    }
    kmiWriteRegister(76, 160);
    kmiWriteRegister(116, 0);
    kmiWriteRegister(120, 0x3f800000);
    kmiWriteRegister(132, 0);
    kmiWriteRegister(48, value);
    kmiWriteRegister(176, 0x007f7f7f);
    kmiWriteRegister(180, 0x007f7f7f);
    kmiWriteRegister(192, 0);
    kmiWriteRegister(188, 0xffffffff);
    kmiWriteRegister(128, 7);
    kmiWriteRegister(136, 0x3727c5a0);
    kmiWriteRegister(140, 0x01203000);
    kmiWriteRegister(116, 1);
    if (g_kamui_board_type != 6) {
        while (1) {
        }
    }
    kmiWriteRegister(124, g_kamui_board_type == 6 ? 0x0027df77 : 0x0007df77);
    zero = 0;
    for (i = 0; i < 0x200000; i++) {
        kmiMemCopy4(0xa5000000 + i * 4, &zero, 4);
    }
    return 1;
}

void kmiInitializeFog(void)
{
    register int v1, v2;
    register int reg;
    int i;
    kmiWriteRegister(0xb8, 0x0000ff07);
    kmiWriteRegister(0xb4, 0x007f7f7f);
    kmiWriteRegister(0xb0, 0x007f7f7f);
    for (i = 0, reg = 0x200, v2 = 254, v1 = 255; i < 128; i++, reg += 4, v2--, v1--) {
        kmiWriteRegister(reg, (unsigned short)(((unsigned char)v1 << 8) | (unsigned char)v2));
    }
}

void kmiUnloadDevice(void)
{
}
