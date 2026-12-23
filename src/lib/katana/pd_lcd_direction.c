/* @unit 0c0f2ccc-0c0f2d38 @fill 00 */
/* Peripheral LCD direction: combine the routed device's state with the port's own, through a table. */
typedef struct {
    unsigned char reserved[18];
    unsigned char state[2];
} DeviceInfo;
extern DeviceInfo *kdGetDeviceInfo(int);
/* device routing table */
extern unsigned char k_pd_lcd_parent_ports[];
/* device direction matrix */
extern unsigned char k_pd_lcd_directions[];

int pdLcdGetDirection(int port)
{
    DeviceInfo *first;
    DeviceInfo *second;
    int offset;
    second = (first = kdGetDeviceInfo(k_pd_lcd_parent_ports[port]), kdGetDeviceInfo(port));
    switch (port) {
    case 2:
    case 8:
    case 14:
    case 20:
        offset = 1;
        break;
    default:
        offset = 0;
        break;
    }
    return k_pd_lcd_directions[(first->state[offset] << 2) + second->state[0]];
}

void pd_lcd_noop_hook(void)
{
}
