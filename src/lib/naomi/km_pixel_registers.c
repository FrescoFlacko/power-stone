/* @unit 0c0fbc20-0c0fbce0 @fill 0900:0900:0900 @poolalign 32 */
typedef union {
    unsigned long dwPacked;
    struct {
        unsigned char bBlue, bGreen, bRed, bAlpha;
    } byte;
} KMPACKEDARGB;
extern int kmiWriteRegister(int, int);
extern volatile unsigned long g_kamui_alpha_threshold;
extern volatile unsigned long g_kamui_fb_write_control;

int kmSetAlphaThreshold(unsigned long threshold)
{
    unsigned long value;

    if (threshold & 0x80000000) {
        threshold = 0;
    }
    if (threshold & 0x7fffff00) {
        threshold = 255;
    }
    g_kamui_alpha_threshold = threshold;
    value = g_kamui_fb_write_control & 0xff00ffff;
    value |= (unsigned char)threshold << 15;
    g_kamui_fb_write_control = value;
    kmiWriteRegister(0x48, value);
    return 0;
}

int kmSetCullingRegister(float value)
{
    kmiWriteRegister(120, *(int *)&value & 0x7fffffff);
    return 0;
}

int kmSetColorClampValue(KMPACKEDARGB max, KMPACKEDARGB min)
{
    kmiWriteRegister(0xbc, max.dwPacked);
    kmiWriteRegister(0xc0, min.dwPacked);
    return 0;
}

int kmSetFogTableColor(KMPACKEDARGB color)
{
    kmiWriteRegister(0xb0, color.dwPacked);
    return 0;
}
