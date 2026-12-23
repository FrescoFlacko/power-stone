/* @unit 0c0fc280-0c0fc300 @fill 0900:0900:0900 @poolalign 32 */
/* Kamui strip buffer queries: overflow mode, palette bank and the clip register. */
typedef unsigned int U32;

extern volatile U32 g_kamui_modifier_mode;
extern volatile U32 g_kamui_modifier_second_volume;
extern volatile U32 g_kamui_modifier_arg;
extern volatile U32 g_kamui_wait_vsync_count;
extern U32 kmiReadRegister(U32 offset);

int kmUseAnotherModifier(U32 mode)
{
    int result = 11;

    if (mode & 1) {
        g_kamui_modifier_second_volume = 1;
        g_kamui_modifier_arg = mode;
        result = 0;
    } else {
        g_kamui_modifier_second_volume = 0;
    }
    g_kamui_modifier_mode = 3;
    return result;
}

int kmSetWaitVsyncCount(int count)
{
    g_kamui_wait_vsync_count = count - 1;
    return 0;
}

int kmGetGunTriggerPos(U32 *low, U32 *high)
{
    U32 value = kmiReadRegister(0xc4);

    *low = value & 0x3ff;
    *high = (value >> 16) & 0x3ff;
    return 0;
}
