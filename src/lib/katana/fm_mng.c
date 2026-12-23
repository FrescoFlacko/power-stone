/* @unit 0c1135b8-0c113d18 @fill 00 @shc 5.1r13 */
extern const char k_txt_katana_flash[];
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef Sint32 Bool;
typedef struct SYS_BT_FL_BLK_INFO {
    Sint32 fmaddr;
    Sint32 size;
} SY_BT_FL_BLKINFO;
extern Sint32 syBtFlGetInfo(Sint32 part, SY_BT_FL_BLKINFO *info);
extern Sint32 syBtFlRead(Sint32 address, void *buffer, Sint32 size);
extern Sint32 syBtFlWrite(Sint32 address, void *buffer, Sint32 size);
extern Sint32 syBtFlDeleteSct(Sint32 address);
typedef struct FMS_BLK_HDR {
    char format_id[16];
    Sint8 blockno;
    Sint8 type;
    Sint8 reserved[64 - 18];
} FM_BLKHDR;
typedef struct FMS_PKT_NRM {
    Uint16 offset;
    Uint8 data[60];
    Uint16 chk;
} FM_PKTN;
typedef struct FMS_WORKAREA {
    Sint16 fmblock;
    Sint16 fmtype;
    Sint32 blk_adr;
    Sint32 blk_size;
    void *blk_buf;
    Sint32 blk_fre_adr;
    Sint32 blk_pat_adr;
    Sint32 blk_pat_size;
    Sint32 exec_mode;
    Sint32 exec_stat;
    Sint32 exec_flag;
    Sint32 exec_ofs;
    Sint32 exec_err;
    void *exec_buf;
    union {
        FM_PKTN packet;
        FM_BLKHDR header;
    } pkt_buf;
} FM_WRK;
extern Uint32 fmcalccrc(Sint32 size, const Uint8 *data);
extern FM_WRK *g_fm_work_ptr;
extern FM_WRK g_fm_work;
int fmMngSncmp(const char *left, const char *right, long count);
void fmMngMcpy4(const void *source, void *destination,
                             long bytes);
void fmMngMcpy(const unsigned char *from, unsigned char *to, long count);
void fmMngClearBuf(char *cache, long bytes);
long fmMngBit2Num(const unsigned char *map, long map_packets);
long fmMngNum2Bit(long used, char *map, long map_packets);
int fmMngChkEmptyData(FM_WRK *work, FM_PKTN *packet);
long fm_mng_load_partition(FM_WRK *work);
long fm_mng_rewrite_partition(FM_WRK *work);
long fm_mng_append_block(FM_WRK *work);
long fm_mng_read_block(FM_WRK *work);
long fm_mng_write_step(FM_WRK *work);
long fmMngInit(long bank, void *workspace);
long fmMngFormat(long format);
long fmMngRead(long offset, void *buf);
long fmMngWrite(long offset, void *buf);
long fmMngExecServer(void);
long shinobi_fm_mng_get_err(void);
void shinobi_fm_mng_finish(void);
long shinobi_fm_mng_refresh(void);
long fm_mng_remaining_blocks(void);

int fmMngSncmp(const char *left, const char *right, long count)
{
    while (count-- > 0) {
        if (*left++ != *right++) {
            return (0);
        }
    }
    return (1);
}

void fmMngMcpy4(const void *source, void *destination,
                             long bytes)
{
    const Sint32 *from = source;
    Sint32 *to = destination;
    bytes /= 4;
    while (bytes-- > 0) {
        *to++ = *from++;
    }
}

void fmMngMcpy(const unsigned char *from, unsigned char *to, long count)
{
    while (count-- > 0) {
        *to++ = *from++;
    }
}

void fmMngClearBuf(char *cache, long bytes)
{
    for (; bytes > 0; bytes--) {
        *cache++ = -1;
    }
}

long fmMngBit2Num(const unsigned char *map, long map_packets)
{
    Sint32 count = 0;
    Sint32 bytes;
    for (bytes = map_packets * 64; bytes > 0; bytes--) {
        Sint8 bits = *map++;
        Sint32 bit;
        for (bit = 8; bit > 0; bit--) {
            if (bits & 0x80) {
                return count;
            }
            bits <<= 1;
            count++;
        }
    }
    return count;
}

long fmMngNum2Bit(long used, char *map, long map_packets)
{
    Sint32 bytes;
    Sint32 bit;
    for (bytes = map_packets * 64; bytes > 0; bytes--) {
        if (used >= 8) {
            *map++ = 0;
            used -= 8;
        } else if (used > 0) {
            Uint8 bits;
            for (bit = 0; bit < 8; bit++) {
                bits <<= 1;
                if (used > 0) {
                    used--;
                } else {
                    bits |= 1;
                }
            }
            *map++ = bits;
        } else {
            *map++ = -1;
        }
    }
    return 0;
}

int fmMngChkEmptyData(FM_WRK *work, FM_PKTN *packet)
{
    Uint8 *at = packet->data;
    Sint32 count;
    Uint16 crc;
    for (count = 60; count > 0; count--) {
        if (*at++ != 0xff) {
            return (0);
        }
    }
    crc = fmcalccrc((64 - 2), (Uint8 *)packet);
    if (packet->chk != crc) {
        return (0);
    }
    at = (Uint8 *)packet;
    for (count = 64; count > 0; count--) {
        *at++ = 0xff;
    }
    return (1);
}

long fm_mng_load_partition(FM_WRK *work)
{
    Sint32 address = work->blk_adr;
    Uint8 *cache = work->blk_buf;
    Sint32 result;
    Sint32 map_offset;
    Sint32 remaining;
    Sint32 read_address;
    Uint16 crc;
    FM_PKTN *packet;
    result = syBtFlRead(address, cache, 64);
    if (result == (-1)) {
        return (-1);
    }
    map_offset = (work->blk_pat_adr + 1) * 64;
    result = syBtFlRead(address + map_offset, cache + map_offset,
                        work->blk_pat_size * 64);
    if (result == (-1)) {
        return (-1);
    }
    work->blk_fre_adr = remaining =
        fmMngBit2Num(cache + map_offset, work->blk_pat_size);
    read_address = address + 64;
    if (work->fmtype == 0) {
        packet = &work->pkt_buf.packet;
        for (; remaining > 0; remaining--, read_address += 64) {
            result = syBtFlRead(read_address, packet, 64);
            if (result == (-1)) {
                return (-1);
            }
            if (packet->offset == 0xffff) {
                break;
            }
            crc = fmcalccrc((64 - 2), (Uint8 *)packet);
            if (packet->chk == crc && packet->offset < work->blk_pat_adr) {
                fmMngMcpy4(
                    packet, cache + ((packet->offset + 1) * 64),
                    64);
            }
        }
        return 0;
    }
    return (-6);
}

long fm_mng_rewrite_partition(FM_WRK *work)
{
    Sint32 address = work->blk_adr;
    Sint32 write_address;
    Sint32 map_offset;
    Sint32 result;
    Sint32 used;
    Sint32 remaining;
    FM_PKTN *packet;
    if (work->fmtype == 0) {
        packet = work->blk_buf;
        write_address = address;
        result = syBtFlWrite(address, packet++, 64);
        if (result != 64) {
            return (-2);
        }
        write_address += 64;
        used = 0;
        for (remaining = work->blk_pat_adr; remaining > 0;
             remaining--, packet++) {
            if (packet->offset != 0xffff) {
                if (!fmMngChkEmptyData(work, packet)) {
                    result =
                        syBtFlWrite(write_address, packet, 64);
                    if (result != 64) {
                        return (-2);
                    }
                    write_address += 64;
                    used++;
                }
            }
        }
        map_offset = (work->blk_pat_adr + 1) * 64;
        fmMngNum2Bit(used, (Sint8 *)packet, work->blk_pat_size);
        result = syBtFlWrite(address + map_offset, packet,
                             work->blk_pat_size * 64);
        if (result != work->blk_pat_size * 64) {
            return (-2);
        }
        work->blk_fre_adr = used;
        return 0;
    }
    return (-6);
}

long fm_mng_append_block(FM_WRK *work)
{
    FM_PKTN *packet;
    Sint32 result;
    Sint32 byte_offset;
    Sint32 map_offset;
    Uint16 crc;
    if (work->fmtype == 0) {
        packet = &work->pkt_buf.packet;
        packet->offset = work->exec_ofs;
        fmMngMcpy(work->exec_buf, packet->data, 60);
        crc = fmcalccrc((64 - 2), (Uint8 *)packet);
        packet->chk = crc;
        byte_offset = (work->exec_ofs + 1) * 64;
        fmMngMcpy4(packet, (Uint8 *)work->blk_buf + byte_offset,
                         64);
        if (work->blk_fre_adr >= work->blk_pat_adr) {
            return (-10);
        }
        map_offset = (work->blk_pat_adr + 1) * 64;
        fmMngNum2Bit(work->blk_fre_adr + 1,
                       (Sint8 *)work->blk_buf + map_offset, work->blk_pat_size);
        result = syBtFlWrite(work->blk_adr + map_offset,
                             (Uint8 *)work->blk_buf + map_offset,
                             work->blk_pat_size * 64);
        if (result != work->blk_pat_size * 64) {
            return (-2);
        }
        byte_offset = (work->blk_fre_adr + 1) * 64;
        work->blk_fre_adr++;
        result = syBtFlWrite(work->blk_adr + byte_offset, packet,
                             64);
        if (result != 64) {
            return (-2);
        }
        return 0;
    }
    return (-6);
}

long fm_mng_read_block(FM_WRK *work)
{
    FM_PKTN *slot;
    Uint16 crc;
    if (work->fmtype == 0) {
        slot = (FM_PKTN *)((Uint8 *)work->blk_buf + ((work->exec_ofs + 1) << 6));
        fmMngMcpy(slot->data, work->exec_buf, 60);
        if (slot->offset != 0xffff) {
            crc = fmcalccrc((64 - 2), (Uint8 *)slot);
            if (slot->chk != crc) {
                return (-4);
            }
        }
        return 0;
    }
    return (-6);
}

long fm_mng_write_step(FM_WRK *work)
{
    Sint32 result;
    Sint32 appended;
    switch (work->exec_flag) {
    case 0:
        appended = fm_mng_append_block(work);
        if (appended == (-10)) {
            work->exec_flag = 1;
            result = 1;
        } else {
            result = appended;
        }
        break;
    case 1:
        result = syBtFlDeleteSct(work->blk_adr);
        if (result == (-1)) {
            result = (-3);
        } else {
            work->exec_flag = 2;
            result = 1;
        }
        break;
    case 2:
        result = fm_mng_rewrite_partition(work);
        break;
    default:
        result = (-2);
        break;
    }
    return result;
}

long fmMngInit(long bank, void *workspace)
{
    SY_BT_FL_BLKINFO info;
    Sint32 result;
    FM_BLKHDR *header;
    if (bank < 1 || bank >= 5) {
        return (-7);
    }
    g_fm_work_ptr = &g_fm_work;
    syBtFlGetInfo(bank, &info);
    g_fm_work_ptr->fmblock = bank;
    g_fm_work_ptr->blk_adr = info.fmaddr;
    g_fm_work_ptr->blk_size = info.size;
    g_fm_work_ptr->blk_pat_size =
        (g_fm_work_ptr->blk_size + (32768 - 1)) >>
        15;
    g_fm_work_ptr->blk_pat_adr = (g_fm_work_ptr->blk_size >> 6) -
                                g_fm_work_ptr->blk_pat_size - 1;
    g_fm_work_ptr->blk_buf = workspace;
    g_fm_work_ptr->exec_mode = 0;
    g_fm_work_ptr->exec_stat = 0;
    g_fm_work_ptr->exec_err = 0;
    result = syBtFlRead(g_fm_work_ptr->blk_adr, &g_fm_work_ptr->pkt_buf,
                        64);
    if (result == (-1)) {
        return (-1);
    }
    header = &g_fm_work_ptr->pkt_buf.header;
    result =
        fmMngSncmp(header->format_id, k_txt_katana_flash,
                          16 - 4);
    if (!result) {
        return (-8);
    }
    if (g_fm_work_ptr->fmblock != header->blockno) {
        return (-8);
    }
    g_fm_work_ptr->fmtype = header->type;
    if (g_fm_work_ptr->fmtype != 0 &&
        g_fm_work_ptr->fmtype != 1) {
        return (-8);
    }
    fmMngClearBuf(g_fm_work_ptr->blk_buf, g_fm_work_ptr->blk_size);
    result = fm_mng_load_partition(g_fm_work_ptr);
    if (result != 0) {
        return result;
    }
    return 0;
}

long fmMngFormat(long format)
{
    FM_BLKHDR *header;
    Sint32 result;
    if (g_fm_work_ptr == ((void *)0)) {
        return (-11);
    }
    if (format != 0 && format != 1) {
        return (-6);
    }
    result = syBtFlDeleteSct(g_fm_work_ptr->blk_adr);
    if (result != 0) {
        return (-3);
    }
    header = &g_fm_work_ptr->pkt_buf.header;
    fmMngMcpy((const Uint8 *)k_txt_katana_flash, (Uint8 *)header->format_id,
                     16);
    g_fm_work_ptr->fmtype = format;
    header->type = format;
    header->blockno = g_fm_work_ptr->fmblock;
    result = syBtFlWrite(g_fm_work_ptr->blk_adr, header, 18);
    if (result != 18) {
        return (-2);
    }
    fmMngClearBuf(g_fm_work_ptr->blk_buf, g_fm_work_ptr->blk_size);
    result = fm_mng_load_partition(g_fm_work_ptr);
    if (result != 0) {
        return result;
    }
    return 0;
}

long fmMngRead(long offset, void *buf)
{
    if (g_fm_work_ptr == ((void *)0)) {
        return (-11);
    }
    if (g_fm_work_ptr->exec_mode != 0) {
        return (-9);
    }
    if (offset < 0 || offset >= g_fm_work_ptr->blk_pat_adr) {
        return (-5);
    }
    g_fm_work_ptr->exec_mode = 1;
    g_fm_work_ptr->exec_stat = 2;
    g_fm_work_ptr->exec_ofs = offset;
    g_fm_work_ptr->exec_buf = buf;
    return 0;
}

long fmMngWrite(long offset, void *buf)
{
    if (g_fm_work_ptr == ((void *)0)) {
        return (-11);
    }
    if (g_fm_work_ptr->exec_mode != 0) {
        return (-9);
    }
    if (offset < 0 || offset >= g_fm_work_ptr->blk_pat_adr) {
        return (-5);
    }
    g_fm_work_ptr->exec_mode = 2;
    g_fm_work_ptr->exec_stat = 2;
    g_fm_work_ptr->exec_ofs = offset;
    g_fm_work_ptr->exec_buf = buf;
    g_fm_work_ptr->exec_flag = 0;
    return 0;
}

long fmMngExecServer(void)
{
    if (g_fm_work_ptr == ((void *)0)) {
        return 0;
    }
    switch (g_fm_work_ptr->exec_mode) {
    case 0:
        break;
    case 1: {
        Sint32 result = fm_mng_read_block(g_fm_work_ptr);
        g_fm_work_ptr->exec_mode = 0;
        if (result != 0) {
            g_fm_work_ptr->exec_stat = 3;
        } else {
            g_fm_work_ptr->exec_stat = 1;
        }
        g_fm_work_ptr->exec_err = result;
        break;
    }
    case 2: {
        Sint32 result = fm_mng_write_step(g_fm_work_ptr);
        if (result == 1) {
            break;
        }
        g_fm_work_ptr->exec_mode = 0;
        if (result != 0) {
            g_fm_work_ptr->exec_stat = 3;
        } else {
            g_fm_work_ptr->exec_stat = 1;
        }
        g_fm_work_ptr->exec_err = result;
        break;
    }
    default:
        g_fm_work_ptr->exec_mode = 0;
        g_fm_work_ptr->exec_stat = 0;
        break;
    }
    return g_fm_work_ptr->exec_stat;
}

long shinobi_fm_mng_get_err(void)
{
    if (g_fm_work_ptr == ((void *)0)) {
        return (-11);
    }
    return g_fm_work_ptr->exec_err;
}

void shinobi_fm_mng_finish(void)
{
    g_fm_work_ptr = ((void *)0);
}

long shinobi_fm_mng_refresh(void)
{
    Sint32 result;
    if (g_fm_work_ptr == ((void *)0)) {
        return (-11);
    }
    result = syBtFlDeleteSct(g_fm_work_ptr->blk_adr);
    if (result == (-1)) {
        result = (-3);
    } else {
        result = fm_mng_rewrite_partition(g_fm_work_ptr);
    }
    return result;
}

long fm_mng_remaining_blocks(void)
{
    if (g_fm_work_ptr == ((void *)0)) {
        return (-11);
    }
    return g_fm_work_ptr->blk_pat_adr - g_fm_work_ptr->blk_fre_adr;
}
