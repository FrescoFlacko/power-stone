/* @unit 0c0fe8c0-0c0fe924 @fill 00 */
/* Shinobi maple peripherals: device identity record and held buttons. */
typedef struct {
    unsigned int id;
    unsigned int support;
    unsigned int on;
    unsigned int pad_0c[6];
    void *status;
    unsigned char *extra;
    unsigned int pad_2c;
    unsigned int *info;
} PdPeripheral;

typedef struct {
    int head[5];
    int status;
} PdDevice;

typedef struct {
    unsigned int pad_00[2];
    char *data;
} MapleFrame;

extern unsigned char g_pd_extra_data[][8];

extern PdPeripheral *pdGetPeripheral(unsigned int port);

void pd_peripheral_copy_extra_data(int port, PdPeripheral *per, MapleFrame *frame, PdDevice *device)
{
    unsigned char *out;
    unsigned char *q;
    char *in;
    int i;

    in = frame->data;
    per->support = 0;
    per->id = 0;
    in += 8;
    per->status = &device->status;
    out = g_pd_extra_data[port];
    per->extra = out;
    q = out;
    out[0] = *in++;
    q += 2;
    out[1] = *in++;
    i = 6;
    do {
        *q++ = *in++;
    } while (--i);
}

unsigned char *pd_peripheral_get_extra_data(unsigned int port)
{
    PdPeripheral *per;

    per = pdGetPeripheral(port);
    if (per->info[0] & 0x40) {
        return per->extra;
    }
    return 0;
}
