/* @unit 0c0f2114-0c0f27c4 @fill 00 @shc 5.1r13 */
extern char k_txt_no_device[];
typedef unsigned char U8;
typedef unsigned int U32;
typedef struct {
    int w0, w4;
    U32 buttons;
    int w12, w16, w20;
    short h24, h26, h28, h30, h32, h34;
    void *p36;
    int w40, w44;
    int info;
} PdPeripheral;
extern int g_pd_initialized;
extern int g_pd_init_ex_mode;
extern int g_pd_exec_port_mask;
extern PdPeripheral g_pd_peripherals[24];
extern int g_pd_user_status[24];
extern int g_pd_logic_mode;
extern unsigned char g_pd_trigger_on_level;
extern unsigned char g_pd_trigger_off_level;
extern signed char g_pd_trigger_l_held[24];
extern signed char g_pd_trigger_r_held[24];
extern void *memset(void *, int, unsigned int);
extern int kdInitSystem(int, int);
extern int kdInitSystemEx(int, int, int, int);
extern int kdGetDeviceInfo(int);
extern int kdGetDevice(int);
void pd_peripheral_reset_state(PdPeripheral *per);
void pdInitPeripheral(int mode, int a5, int a6)
{
    int i;
    g_pd_logic_mode = mode;
    g_pd_init_ex_mode = 0;
    g_pd_initialized = 1;
    g_pd_exec_port_mask = 0;
    memset(g_pd_peripherals, 0, sizeof(g_pd_peripherals));
    if (a6 && a5) {
        g_pd_init_ex_mode = 1;
        kdInitSystem(a5, a6);
    }
    for (i = 0; i < 24; i++) {
        g_pd_peripherals[i].info = kdGetDeviceInfo(i);
        pd_peripheral_reset_state(&g_pd_peripherals[i]);
        g_pd_user_status[i] = 0;
        g_pd_trigger_l_held[i] = 0;
        g_pd_trigger_r_held[i] = 0;
    }
    g_pd_trigger_on_level = 0xc0;
    g_pd_trigger_off_level = 0xa0;
}

void pdInitPeripheralEx(int mode, int a5, int a6, int a7, int a8)
{
    int i;
    g_pd_logic_mode = mode;
    g_pd_init_ex_mode = 0;
    g_pd_initialized = 1;
    g_pd_exec_port_mask = 0;
    memset(g_pd_peripherals, 0, sizeof(g_pd_peripherals));
    if (a7 && a6) {
        g_pd_init_ex_mode = 1;
        kdInitSystemEx(a5, a6, a7, a8);
    }
    for (i = 0; i < 24; i++) {
        g_pd_peripherals[i].info = kdGetDeviceInfo(i);
        pd_peripheral_reset_state(&g_pd_peripherals[i]);
        g_pd_user_status[i] = 0;
        g_pd_trigger_l_held[i] = 0;
        g_pd_trigger_r_held[i] = 0;
    }
    g_pd_trigger_on_level = 0xc0;
    g_pd_trigger_off_level = 0xa0;
}

void pd_peripheral_reset_state(PdPeripheral *per)
{
    per->w0 = 0;
    per->w4 = 0;
    if (g_pd_logic_mode == 0) {
        per->buttons = 0;
        per->w12 = -1;
        per->w16 = 0;
        per->w20 = 0;
    } else {
        per->buttons = -1;
        per->w12 = 0;
        per->w16 = -1;
        per->w20 = -1;
    }
    per->h24 = 0;
    per->h26 = 0;
    per->h34 = 0;
    per->h32 = 0;
    per->h30 = 0;
    per->h28 = 0;
    per->w40 = 0;
    per->p36 = (void *)k_txt_no_device;
}

void pd_peripheral_decode_buttons(PdPeripheral *out, U8 *data, int unit)
{
    U32 buttons;
    data = *(U8 **)(data + 8) + 8;
    buttons = data[0] | ((U32)data[1] << 8) | 0xffff0000;
    if ((U32)(int)(signed char)data[3] >= (U32)(int)(signed char)g_pd_trigger_on_level) {
        buttons &= ~0x20000;
        g_pd_trigger_l_held[unit] = 1;
    } else if ((U32)(int)(signed char)data[3] <= (U32)(int)(signed char)g_pd_trigger_off_level) {
        buttons |= 0x20000;
        g_pd_trigger_l_held[unit] = 0;
    } else if (g_pd_trigger_l_held[unit])
        buttons &= ~0x20000;
    if ((U32)(int)(signed char)data[2] >= (U32)(int)(signed char)g_pd_trigger_on_level) {
        buttons &= ~0x10000;
        g_pd_trigger_r_held[unit] = 1;
    } else if ((U32)(int)(signed char)data[2] <= (U32)(int)(signed char)g_pd_trigger_off_level) {
        buttons |= 0x10000;
        g_pd_trigger_r_held[unit] = 0;
    } else if (g_pd_trigger_r_held[unit])
        buttons &= ~0x10000;
    if (!g_pd_logic_mode)
        buttons ^= 0xffffffff;
    out->buttons = buttons;
    out->h24 = (out->w4 & 0x10000) ? data[2] : 0;
    out->h26 = (out->w4 & 0x20000) ? data[3] : 0;
    out->h28 = (out->w4 & 0x40000) ? data[4] - 128 : 0;
    out->h30 = (out->w4 & 0x80000) ? data[5] - 128 : 0;
    out->h32 = (out->w4 & 0x100000) ? data[6] - 128 : 0;
    out->h34 = (out->w4 & 0x200000) ? data[7] - 128 : 0;
}

typedef struct {
    U32 flags;
    char reserved[16];
    char data[1];
} KdDeviceInfo;

extern int kdDevGetControllerInfo(U32 *, KdDeviceInfo *);
extern int kdGetDriverMode(int);
extern void pdExecPeripheralServerUser(void);
extern int k_pd_exec_server_on;

U32 pd_peripheral_pack_capabilities(unsigned int flags)
{
    U32 buttons = (flags >> 10) & 0x003fff00;
    if (flags & 0x20000)
        buttons |= 0xf0;
    if (flags & 0x10000)
        buttons |= 0x0f;
    return buttons;
}

void pd_peripheral_read_controller_info(PdPeripheral *out, KdDeviceInfo *info)
{
    U32 state;

    /* Without controller bit 0 the SDK retains the existing scratch word. */
    if ((info->flags & 1) && kdDevGetControllerInfo(&state, info) < 0) {
        out->w4 = 0;
        out->w0 = 0;
        return;
    }
    if (kdGetDriverMode(5) == 1)
        out->w4 = pd_peripheral_pack_capabilities(state);
    else
        out->w4 = state;
    out->w0 = out->w4;
    out->p36 = info->data;
}

U32 pd_peripheral_device_type_status(PdPeripheral *out, KdDeviceInfo *info, U8 *device)
{
    switch (device[4]) {
    case 0xfc:
        return 0xff0000fc;
    case 0xff:
    case 8:
    case 5:
    case 6:
    case 0:
        return 0;
    default:
        return 0xff000000;
    }
}

void pdExecPeripheralServer(void)
{
    if (k_pd_exec_server_on)
        pdExecPeripheralServerUser();
}

extern void pd_peripheral_copy_extra_data(int port, PdPeripheral *out, U8 *device,
                                          KdDeviceInfo *info);
void pdExecPeripheralServerUser(void)
{
    int port;
    register int invert = -1;
    int gun_port = 0;
    for (port = 0; port < 24; ++port) {
        U8 *device = (U8 *)kdGetDevice(port);
        KdDeviceInfo *info = (KdDeviceInfo *)kdGetDeviceInfo(port);
        PdPeripheral *out = &g_pd_peripherals[port];

        out->info = (int)info;
        out->w44 = out->buttons;
        g_pd_user_status[port] = pd_peripheral_device_type_status(out, info, device);
        if (port % 6 == 0) {
            if ((info->flags & 33) && device[2] == 0 && device[4] == 8) {
                pd_peripheral_read_controller_info(out, info);
                pd_peripheral_decode_buttons(out, device, port);
            } else if ((info->flags & 64) && device[2] == 0 && device[4] == 8) {
                pd_peripheral_copy_extra_data(gun_port, out, device, info);
            } else {
                pd_peripheral_reset_state(out);
            }
            out->w12 = ~out->buttons;
            if (!g_pd_logic_mode) {
                U32 changed = out->w44 ^ out->buttons;
                out->w16 = out->buttons & changed;
                out->w20 = changed & out->w12;
            } else {
                U32 changed = out->w44 ^ out->buttons;
                changed ^= invert;
                out->w16 = out->buttons | changed;
                out->w20 = changed | out->w12;
            }
            gun_port++;
        } else {
            out->p36 = info->data;
        }
    }
}

PdPeripheral *pdGetPeripheral(int port)
{
    return &g_pd_peripherals[port];
}

extern void kdExitSystem(void);
extern int kdSetDriverMode(int, int);
extern void kdSetHandler(int, int);
extern void kdGetGunPosition(short *, short *);
extern int kdGetGunLatchedPort(void);
extern int k_pd_gun_handler_id;
extern const int k_pd_gun_ports[];

void pdExitPeripheral(void)
{
    register PdPeripheral *p;
    register int *errors;

    if (g_pd_init_ex_mode)
        kdExitSystem();
    memset(&g_pd_peripherals, 0, sizeof(g_pd_peripherals));
    p = g_pd_peripherals;
    errors = g_pd_user_status;
    do {
        pd_peripheral_reset_state(p);
        ++p;
        *errors++ = 0;
    } while (p < g_pd_peripherals + 24);
}

int pdGetPeripheralError(int port)
{
    return g_pd_user_status[port];
}

int pdGetPeripheralInfo(int port)
{
    unsigned int slot = port;
    return kdGetDeviceInfo(slot++);
}

void pdSetMode(int mode)
{
    kdSetDriverMode(5, mode);
}

void pdGetMode(void)
{
    kdGetDriverMode(5);
}

void pdSetOptimize(int enabled)
{
    kdSetDriverMode(0, enabled);
}

void pdGetOptimize(void)
{
    int driver_mode = kdGetDriverMode(0);
    (void)driver_mode;
}

void pdSetThreshold(unsigned char on, unsigned char off)
{
    g_pd_trigger_on_level = on;
    g_pd_trigger_off_level = off;
}

void pdGunEnter(int port_mask)
{
    if (port_mask) {
        kdSetDriverMode(8, port_mask);
        kdSetDriverMode(9, -1);
        g_pd_exec_port_mask = port_mask;
    }
}

void pdGunLeave(void)
{
    kdSetDriverMode(8, 0);
    kdSetDriverMode(9, 0);
    kdSetHandler(k_pd_gun_handler_id, 0);
    g_pd_exec_port_mask = 0;
}

void pdGunCheck(void)
{
    kdGetDriverMode(8);
}

void pdGunGetPosition(short *x, short *y)
{
    kdGetGunPosition(x, y);
}

void pdGunSetFlashColor(int color)
{
    kdSetDriverMode(9, color);
}

void pdGunGetFlashColor(void)
{
    int driver_mode = kdGetDriverMode(9);
    (void)driver_mode;
}

int pdGunGetLatchedPort(void)
{
    int port = kdGetGunLatchedPort();
    if (port > 0)
        port = k_pd_gun_ports[port];
    return port;
}
