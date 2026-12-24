/* @unit 0c0e5178-0c0e6d00 @fill 00 -optimize=0 -extra=a=400 */
/* Sound driver host side: AICA program upload, sound bank slots, port commands,
   the command queue and stream channels. */
#define BANKS 8

/* words of a bank header; word 0 is the magic */
#define BANK_ID 1
#define BANK_SIZE 2

/* sound RAM mailbox */
#define REG(a) (*(int *)(a))
#define SND_RAM 0xa0800000
#define SND_BANK_IDS 0xa0800060
#define SND_RELEASE 0xa08000b0
#define SND_PAUSED 0xa08000b4
#define ARM_RESET 0xa0702c00

typedef struct {
    int id;
    int address;
    int size;
} SndBankSlot;

typedef struct {
    short state;
    short bits;
    int addr[2];
    int freq;
    int *status;
    int *header;
} SndStream;

typedef struct {
    char head[7];
    unsigned char blocks;
    unsigned char format;
    char pad9[33];
    unsigned short rate;
    char pad2c[20];
} SndHeader;

extern int *g_snd_command_ptr;
extern int *g_snd_stream_area_ptr;
extern int g_snd_ram_size;
extern int g_snd_bank_area_used;
extern int g_snd_stream_chunk_size;
extern SndStream g_snd_streams[8];
extern char k_txt_libsnd0_77_19990121[];
extern const char k_txt_dtpk[]; /* bank magic */
extern SndBankSlot g_snd_bank_slots[BANKS];
#define BANK(i) g_snd_bank_slots[(signed char)(i)]
extern int g_snd_bank_area_start; /* first bank address */
extern int g_snd_bank_loading; /* background load state */
extern int g_snd_bank_load_step_size; /* words copied per step */
extern int g_snd_bank_load_size; /* bytes left */
extern int g_snd_bank_load_following; /* bytes to move out of the way */
extern int *g_snd_bank_load_src; /* source */
extern int *g_snd_bank_load_dst; /* destination */

int snd_send_command(int command);

int snd_driver_memmove_start(int from, int to, int bytes)
{
    REG(0xa0800090) = from + 0x5f800000;
    REG(0xa0800094) = to + 0x5f800000;
    REG(0xa0800098) = bytes;
    while (snd_send_command(0x2000a0) == -1) {
    }
    return 0;
}

int snd_driver_memmove_busy(void)
{
    if (*(int *)0xa0800098 != 0) {
        return 1;
    }
    return 0;
}

int snd_bank_check_slot(int *bank, int slot)
{
    int end;
    int size;
    int i;
    char *p;
    const char *q;

    if (slot < 0 || slot >= BANKS) {
        return -1;
    }
    p = (char *)bank;
    q = k_txt_dtpk;
    for (i = 0; i < 4; i++) {
        if (*p++ != *q++) {
            return -2;
        }
    }
    if (BANK(slot).id != -1) {
        return -3;
    }
    size = bank[BANK_SIZE];
    end = *(int *)0xa0800088;
    if (g_snd_bank_area_used + size > end) {
        return -4;
    }
    if (g_snd_bank_loading != 0) {
        return -5;
    }
    return 0;
}

int snd_bank_place(int slot, int id, int size, int *following)
{
    int total;
    int i;
    int start;

    g_snd_bank_area_used += size;
    BANK(slot).id = id;
    BANK(slot).size = size;
    REG(slot * 4 + SND_BANK_IDS) = id;
    start = total = 0;
    for (i = slot - 1; i >= 0; i--) {
        if (BANK(i).id != -1) {
            start = BANK(i).address + BANK(i).size;
            break;
        }
    }
    if (start == 0) {
        start = g_snd_bank_area_start;
    }
    BANK(slot).address = start;
    for (i = slot + 1; i < BANKS; i++) {
        if (BANK(i).id != -1) {
            total += BANK(i).size;
            BANK(i).address += size;
        }
    }
    *following = total;
    return start;
}

int snd_driver_upload(char *image, int mode)
{
    register unsigned int i;
    register unsigned int value;
    register int *src;
    register int *dst;
    int pad[2];

    if (mode == 0) {
        g_snd_ram_size = 0x200000;
    } else if (mode == 512) {
        g_snd_ram_size = 0x800000;
    } else {
        return -2;
    }
    REG(0xa0702800) = mode;
    value = REG(ARM_RESET);
    value = (value & 0xfffe) | 1;
    REG(ARM_RESET) = value;
    src = (int *)image;
    dst = (int *)SND_RAM;
    value = REG(image + 84);
    for (i = 0; i < value >> 2; i++) {
        *dst++ = *src++;
    }
    REG(0xa0800050) = mode;
    dst = (int *)SND_BANK_IDS;
    for (i = 0; i < BANKS; i++) {
        do {
            *dst = -1;
        } while (*dst != -1);
        dst++;
    }
    value = REG(ARM_RESET);
    value &= 0xfffe;
    REG(ARM_RESET) = value;
    for (i = 0; i < BANKS; i++) {
        BANK(i).id = -1;
        BANK(i).address = 0;
        BANK(i).size = 0;
    }
    for (i = 0; i < 8; i++) {
        g_snd_streams[(unsigned char)i].state = -1;
        g_snd_streams[(unsigned char)i].addr[0] = g_snd_streams[(unsigned char)i].addr[1] = -1;
    }
    g_snd_bank_area_start = REG(image + 0x84) + SND_RAM;
    g_snd_stream_area_ptr = (int *)(REG(image + 0x80) + 0xa0800010);
    g_snd_command_ptr = (int *)0xa0800400;
    g_snd_bank_area_used = 0;
    g_snd_bank_loading = 0;
    while (REG(0xa080005c) == 0) {
    }
    return 0;
}

int snd_bank_load(int *bank, int slot)
{
    register unsigned int i;
    register int *src;
    register int *dst;
    int address;
    unsigned int size;
    int id;
    int result;
    int following;

    if ((result = snd_bank_check_slot(bank, slot)) != 0) {
        return result;
    }
    size = bank[BANK_SIZE];
    id = bank[BANK_ID];
    address = snd_bank_place(slot, id, size, &following);
    while (snd_send_command(0x18a0) == -1) {
    }
    while (REG(SND_PAUSED) == 0) {
    }
    if (following != 0) {
        snd_driver_memmove_start(address, address + size, following);
        while (snd_driver_memmove_busy() != 0) {
        }
    }
    src = bank;
    dst = (int *)address;
    for (i = 0; i < size >> 2; i++) {
        *dst++ = *src++;
    }
    REG(SND_RELEASE) = 1;
    while (REG(SND_PAUSED) != 0) {
    }
    REG(SND_RELEASE) = 0;
    return 0;
}

/* starts a bank load that snd_bank_load_step carries on, step words at a time */
int snd_bank_load_begin(int *bank, int slot, int step)
{
    int size;
    int id;
    int result;
    int following;

    if ((result = snd_bank_check_slot(bank, slot)) != 0) {
        return result;
    }
    size = bank[BANK_SIZE];
    id = bank[BANK_ID];
    g_snd_bank_load_dst = (int *)snd_bank_place(slot, id, size, &following);
    g_snd_bank_load_src = bank;
    g_snd_bank_loading = 1;
    g_snd_bank_load_step_size = step;
    g_snd_bank_load_size = size;
    g_snd_bank_load_following = following;
    return 0;
}

int snd_bank_load_step(void)
{
    register int i;

    switch (g_snd_bank_loading) {
    case 0:
        return -1;
    case 1:
        while (snd_send_command(0x18a0) == -1) {
        }
        g_snd_bank_loading = 2;
        return 1;
    case 2:
        if (REG(SND_PAUSED) == 0) {
            return 1;
        }
        if (g_snd_bank_load_following != 0) {
            snd_driver_memmove_start((int)g_snd_bank_load_dst,
                                     (int)g_snd_bank_load_dst + g_snd_bank_load_size,
                                     g_snd_bank_load_following);
        }
        g_snd_bank_loading = 3;
        return 1;
    case 3:
        if (snd_driver_memmove_busy() != 0) {
            return 1;
        }
        g_snd_bank_loading = 4;
    case 4:
        for (i = 0; i < g_snd_bank_load_step_size; i++) {
            *g_snd_bank_load_dst++ = *g_snd_bank_load_src++;
            if ((g_snd_bank_load_size -= 4) == 0) {
                REG(SND_RELEASE) = 1;
                g_snd_bank_loading = 5;
                return 1;
            }
        }
        return 1;
    case 5:
        if (REG(SND_PAUSED) != 0) {
            return 1;
        }
        REG(SND_RELEASE) = 0;
        g_snd_bank_loading = 0;
        return 0;
    }
}

int snd_bank_unload(int slot)
{
    register int start;
    register int total;
    register int i;
    register int size;

    if (slot < 0 || slot >= BANKS) {
        return -1;
    }
    if (BANK(slot).id == -1) {
        return -2;
    }
    BANK(slot).id = -1;
    size = BANK(slot).size;
    g_snd_bank_area_used -= size;
    start = total = 0;
    for (i = slot + 1; i < BANKS; i++) {
        if (BANK(i).id != -1) {
            if (start == 0) {
                start = BANK(i).address;
            }
            total += BANK(i).size;
            BANK(i).address -= size;
        }
    }
    REG(slot * 4 + SND_BANK_IDS) = -1;
    while (snd_send_command(0x18a0) == -1) {
    }
    while (REG(SND_PAUSED) == 0) {
    }
    if (start != 0) {
        snd_driver_memmove_start(start, start - size, total);
        while (snd_driver_memmove_busy() != 0) {
        }
    }
    REG(SND_RELEASE) = 1;
    while (REG(SND_PAUSED) != 0) {
    }
    REG(SND_RELEASE) = 0;
    return 0;
}

int snd_send_port_command(unsigned short port, int code, int value)
{
    register int command;

    command = ((port & 15) << 24) + code;
    if (code & 0xff00) {
        switch (code) {
        case 0x1a0:
        case 0x4a0:
        case 0x9a0:
        case 0xaa0:
        case 0x10a0:
            command += (value & 127) << 16;
            break;
        case 0x5a0:
        case 0x6a0:
        case 0x7a0:
        case 0x11a0:
            command += ((value + 64) & 127) << 16;
            break;
        }
    }
    return snd_send_command(command);
}

int snd_port_set_param(int port, int channel, int code, int value)
{
    register int command;

    command = ((channel - 1) & 15) + ((port & 15) << 24) + code;
    switch (code) {
    case 0x7b0:
    case 0x27b0:
        command += (value & 127) << 16;
        break;
    case 0xab0:
    case 0x2ab0:
        command += ((value + 64) & 127) << 16;
        break;
    default:
        return -2;
    }
    return snd_send_command(command);
}

int snd_midi_set_channel_param(int channel, int code, int value)
{
    register int command;
    register int result;

    command = code + ((channel & 15) << 8);
    switch (code) {
    case 0xa5:
        command = ((channel & 15) << 8) + ((value & 0x7f00) << 8) + 0x70a5;
        if ((result = snd_send_command(command)) != 0) {
            return result;
        }
        command = ((channel & 15) << 8) + ((value & 127) << 16) + 0xa5;
        break;
    case 0x10a5:
        command += (value & 127) << 16;
        break;
    case 0xa7:
    case 0x10a7:
    case 0x20a5:
    case 0x30a5:
    case 0x40a5:
        command += ((value + 64) & 127) << 16;
        break;
    case 0x50a5:
        command += (value & 15) << 16;
        break;
    case 0xa6:
        command += ((value & 127) << 16) + ((value & 128) << 5);
        break;
    default:
        return -2;
    }
    return snd_send_command(command);
}

int snd_midi_set_port_param(int channel, int code, int value)
{
    register int command;
    register int result;

    command = code + ((channel & 15) << 8);
    switch (code) {
    case 0xa4:
        command = ((value & 0x7f00) << 8) + 0x70a4;
        if ((result = snd_send_command(command)) != 0) {
            return result;
        }
        command = ((value & 127) << 16) + 0xa4;
        break;
    case 0x10a4:
        command += (value & 15) << 16;
        break;
    case 0x20a4:
        command += ((value + 64) & 127) << 16;
        break;
    default:
        return -2;
    }
    return snd_send_command(command);
}

int snd_set_master_volume(int code, int value)
{
    register int command;
    register int result;

    command = code;
    switch (command) {
    case 0xa3:
        command += (value & 15) << 16;
        if ((result = snd_send_command(command)) != 0) {
            return result;
        }
        command += 0x100;
        return snd_send_command(command);
    default:
        return -2;
    }
}

int snd_send_command(int command)
{
    if (*g_snd_command_ptr != 0) {
        return -1;
    }
    *g_snd_command_ptr++ = command;
    if (g_snd_command_ptr == (int *)0xa0800500) {
        g_snd_command_ptr = (int *)0xa0800400;
    }
    return 0;
}

int snd_get_command_backlog(void)
{
    return *(int *)0xa0800088 - g_snd_bank_area_used;
}

char *snd_get_driver_version(void)
{
    return k_txt_libsnd0_77_19990121;
}

int snd_stream_setup(short mono, short stereo, short mode)
{
    unsigned int size;
    int gap;
    int addr;
    int port;
    int start;
    short i;
    short total;

    if (mode != 0) {
        return -2;
    }
    total = stereo * 2 + mono;
    if (total > 8) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (g_snd_streams[(unsigned char)i].state == 1) {
            return -3;
        }
    }
    *(int *)0xa08000a0 = mono;
    *(int *)0xa08000a4 = stereo;
    size = *(unsigned int *)0xa080008c;
    if (total != 0) {
        if ((g_snd_stream_chunk_size = (size - total * 64) / total & 0x7fffffe0) > 0x4000) {
            g_snd_stream_chunk_size = 0x4000;
        }
        gap = g_snd_stream_chunk_size + 64;
        if ((start = *g_snd_stream_area_ptr) & 31) {
            start = (start & ~31) + 32;
        }
        addr = g_snd_ram_size - gap - start;
        port = 0xa0800100;
    } else {
        gap = 0;
        g_snd_stream_chunk_size = 0;
    }
    *(int *)0xa08000a8 = gap;
    for (i = 0; i < mono; i++) {
        g_snd_streams[(unsigned char)i].state = 0;
        g_snd_streams[(unsigned char)i].addr[0] = addr + 0xa0800000;
        *(int *)(port + 12) = addr;
        addr -= gap;
        g_snd_streams[(unsigned char)i].addr[1] = 0;
        *(int *)(port + 16) = 0;
        g_snd_streams[(unsigned char)i].status = (int *)(port + 20);
        g_snd_streams[(unsigned char)i].header = (int *)(port + 4);
        port += 96;
    }
    for (; i < mono + stereo; i++) {
        g_snd_streams[(unsigned char)i].state = 0;
        g_snd_streams[(unsigned char)i].addr[1] = addr + 0xa0800000;
        *(int *)(port + 16) = addr;
        addr -= gap;
        g_snd_streams[(unsigned char)i].addr[0] = addr + 0xa0800000;
        *(int *)(port + 12) = addr;
        addr -= gap;
        g_snd_streams[(unsigned char)i].status = (int *)(port + 20);
        g_snd_streams[(unsigned char)i].header = (int *)(port + 4);
        port += 96;
    }
    for (; i < 8; i++) {
        g_snd_streams[(unsigned char)i].state = -1;
        g_snd_streams[(unsigned char)i].addr[0] = g_snd_streams[(unsigned char)i].addr[1] = -1;
    }
    snd_send_command(0xa1);
    return 0;
}

SndHeader *snd_stream_get_header(void *data, int *size)
{
    SndHeader *h = data;

    *size = h->blocks << 4;
    return h;
}

void snd_stream_upload_header(short ch, SndHeader *h)
{
    short i;
    short format;
    int *src;
    int *dst;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    src = (int *)h;
    dst = (int *)(ch * 96 + 0xa0800100) + 8;
    for (i = 0; i < sizeof(SndHeader) / 4; i++) {
        *dst++ = *src++;
    }
    g_snd_streams[(unsigned char)ch].freq = h->rate;
    switch (format = ((unsigned char *)h)[8]) {
    case 0:
        g_snd_streams[(unsigned char)ch].bits = 16;
        break;
    case 1:
        g_snd_streams[(unsigned char)ch].bits = 8;
        break;
    case 2:
    case 3:
        g_snd_streams[(unsigned char)ch].bits = 4;
        break;
    }
    return;
}

int snd_stream_get_buffer(short ch, short side, int *size)
{
    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return 0;
    }
    *size = g_snd_stream_chunk_size;
    return g_snd_streams[(unsigned char)ch].addr[side];
}

int snd_stream_get_freq(short ch)
{
    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return 0;
    }
    return g_snd_streams[(unsigned char)ch].freq;
}

int snd_stream_get_bits(short ch)
{
    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return 0;
    }
    return g_snd_streams[(unsigned char)ch].bits;
}

int snd_stream_get_play_pos(short ch)
{
    int pos;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return 0;
    }
    pos = *g_snd_streams[(unsigned char)ch].status;
    return pos;
}

int snd_stream_alloc(short nch)
{
    int unused;
    short i;
    short found;

    found = 0;
    if (nch == 1) {
        for (i = 0; i < 8; i++) {
            if (g_snd_streams[(unsigned char)i].state == 0 &&
                g_snd_streams[(unsigned char)i].addr[1] == 0) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            return -1;
        }
    } else if (nch == 2) {
        for (i = 0; i < 8; i++) {
            if (g_snd_streams[(unsigned char)i].state == 0 &&
                g_snd_streams[(unsigned char)i].addr[1] != 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return -1;
        }
    } else {
        return -1;
    }
    g_snd_streams[(unsigned char)i].state = 1;
    return i;
}

void snd_stream_free(short ch)
{
    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    g_snd_streams[(unsigned char)ch].state = 0;
    return;
}

void snd_stream_start(short ch)
{
    int command;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    command = (ch << 12) + 0x1a1;
    snd_send_command(command);
    return;
}

void snd_stream_stop(short ch)
{
    register int *p0;
    register int *p1;
    register int v0;
    register int v1;
    int cmd;
    int *slot;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    slot = (int *)(0xa0800128 + ch * 0x60);
    cmd = (ch << 12) + 0x2a1;
    p0 = (int *)((*g_snd_streams[(unsigned char)ch].header) | 0xa0000000);
    v0 = *p0;
    v0 &= 0x7ff;
    *p0 = v0;
    if ((*slot & 0x300) == 0x100) {
        p1 = g_snd_streams[(unsigned char)ch].header;
        p1++;
        p1 = (int *)(*p1 | 0xa0000000);
        v1 = *p1;
        v1 &= 0x7ff;
        *p1 = v1;
    }
    v0 |= 0x8000;
    *p0 = v0;
    snd_send_command(cmd);
    return;
}

typedef struct {
    char p0[9];
    char b9;
    char p1[24];
    short h34;
    char p2[13];
    char b49[1];
} SndHdrS;
void snd_stream_noop_stub_a(short a)
{
    return;
}
void snd_stream_noop_stub_b(short a)
{
    return;
}
extern char k_snd_stream_header_magic[];
void snd_stream_header_init(char *d)
{
    char *dst;
    char *src;
    int i;
    src = k_snd_stream_header_magic;
    dst = d;
    for (i = 0; i < 64; i++) {
        *dst++ = *src++;
    }
    return;
}
void snd_stream_header_set_pitch(SndHdrS *p, short i, short v)
{
    SndHdrS *s = p;
    s->h34 = (i << 11) | v;
    return;
}
void snd_stream_header_set_channels(char *p, short i)
{
    char *q = p + 9;
    switch (i) {
    case 1:
        *q = *q & 128;
        break;
    case 2:
        *q = (*q & 128) | 1;
        break;
    case 4:
        *q = (*q & 128) | 2;
        break;
    }
    return;
}
void snd_stream_header_set_volume(char *p, short i, short v)
{
    char *s = p;
    *(s + i * 4 + 49) = v;
    return;
}
void snd_stream_header_set_pan(char *p, short i, short v)
{
    char *s = p;
    *(s + i * 4 + 50) = v;
    return;
}
void snd_stream_header_set_format(char *p, short i)
{
    char *s = p;
    switch (i) {
    case 4:
        s[8] = 3;
        break;
    case 8:
        s[8] = 1;
        break;
    case 16:
        s[8] = 0;
        break;
    }
    return;
}
void snd_stream_header_set_fx(char *p, short i, short v)
{
    char *q;
    int n;
    int x;
    q = p + 51;
    x = (i << 4) | v;
    for (n = 0; n < 4; n++) {
        *q = x;
        q += 4;
    }
    return;
}
void snd_stream_header_set_direct_level(char *p, short v)
{
    char *q;
    int n;
    q = p + 48;
    for (n = 0; n < 4; n++) {
        *q = v;
        q += 4;
    }
    return;
}

int snd_stream_header_get_param(char *hdr, int query, short ch)
{
    register int size;
    register int channels;
    register int bits;

    size = ((int *)hdr)[3];
    switch (hdr[9] & 3) {
    case 0:
        channels = 1;
        break;
    case 1:
        channels = 2;
        break;
    case 2:
        channels = 4;
        break;
    }
    switch (hdr[8]) {
    case 0:
        bits = 16;
        break;
    case 1:
        bits = 8;
        break;
    case 2:
    case 3:
        bits = 4;
        break;
    }
    switch (query) {
    case 0:
        return ((unsigned short *)hdr)[21];
    case 1:
        return bits;
    case 2:
        return ((size * 8) / bits) / channels;
    case 3:
        return size;
    case 4:
        return channels;
    case 5:
        return (unsigned char)hdr[ch * 4 + 49];
    case 6:
        return (unsigned char)hdr[ch * 4 + 50];
    case 7:
        return (unsigned char)hdr[51] & 0xf;
    case 8:
        return ((unsigned char)hdr[51] & 0xf0) >> 4;
    case 9:
        if (hdr[31] != 0) {
            return 0;
        } else {
            size = ((unsigned short *)hdr)[11] >> 6;
            if (size == 0) {
                return 1;
            } else {
                return size;
            }
        }
    case 10:
        return ((unsigned char *)hdr)[30];
    default:
        return -1;
    }
}

void snd_stream_cmd_volume(short ch, short a5, short a6)
{
    register int cmd;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    cmd = 0xa2 | ((ch << 12) | (a6 << 16));
    cmd += a5 << 11;
    snd_send_command(cmd);
    return;
}

void snd_stream_cmd_master_param(short ch, short val)
{
    register int cmd;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    cmd = ((val + 64) << 16) | (ch << 12) | 0xca1;
    snd_send_command(cmd);
    return;
}

void snd_stream_cmd_pan(short ch, short a5, short a6)
{
    register int cmd;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    cmd = (ch << 12) | (a6 << 16) | 0x1a2;
    cmd += a5 << 11;
    snd_send_command(cmd);
    return;
}

void snd_stream_cmd_pitch_coarse(short ch, short val)
{
    register int cmd;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    cmd = ((val + 64) << 16) | (ch << 12) | 0x8a1;
    snd_send_command(cmd);
    return;
}

void snd_stream_cmd_pitch_fine(short ch, short val)
{
    register int cmd;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    cmd = ((val + 64) << 16) | (ch << 12) | 0x9a1;
    snd_send_command(cmd);
    return;
}

void snd_stream_cmd_fx(short ch, short a5, short a6)
{
    register int cmd1;
    register int cmd2;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    cmd1 = (ch << 12) | (a6 << 16) | 0x2a2;
    snd_send_command(cmd1);
    cmd2 = (ch << 12) | (a5 << 16) | 0x3a2;
    snd_send_command(cmd2);
    if (g_snd_streams[(unsigned char)ch].addr[1] != 0) {
        cmd1 += 0x800;
        snd_send_command(cmd1);
        cmd2 += 0x800;
        snd_send_command(cmd2);
    }
    return;
}

void snd_stream_cmd_filter(short ch, short a5, short a6)
{
    register int cmd;

    if (g_snd_streams[(unsigned char)ch].state != 1) {
        return;
    }
    cmd = (ch << 12) | (a5 << 16) | 0xaa1;
    snd_send_command(cmd);
    cmd = (ch << 12) | (a6 << 16) | 0xba1;
    snd_send_command(cmd);
    return;
}
