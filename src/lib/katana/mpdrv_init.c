/* @unit 0c111310-0c11142c @fill 00 @shc 5.1r13 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef Sint32 Bool;
typedef struct {
    Uint8 lmon;
    Uint8 lmold;
    Uint8 lmcon;
    Uint8 lmremv;
    Uint32 playcount;
} KDS_PORT;
typedef struct {
    Uint32 function;
    Uint8 fd[3][4];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} KDS_DEVICEINFO;
extern const Sint32 mpdrv_frame_timeout;
struct maple_device {
    Uint8 on;
    Uint8 old;
    Uint8 connect;
    Uint8 remove;
    Uint8 command;
    Uint8 old_command;
    Uint8 queued;
    Uint8 sent;
    Uint8 response;
    Uint8 dst_ap;
    Uint8 src_ap;
    Uint8 datasize;
    Uint8 changed;
    Uint8 recognized;
    Uint8 pad_0e[2];
    void *recvdata;
    Sint32 errcode;
    Sint32 queued_seq;
    Sint32 sent_seq;
    Sint32 done_seq;
    Uint32 retries;
    Uint8 pad_28[4];
};
struct mp_context {
    Uint32 tag_port;
    KDS_PORT port[4];
    Uint32 tag_dev;
    struct maple_device device[24];
    Uint32 tag_info;
    KDS_DEVICEINFO info[24];
    Uint32 tag_enbl;
    char enable[24];
    Uint32 tag_stat;
    Sint32 gunmode;
    Sint32 active_gunmode;
    Uint8 pad_fb4[8];
    Sint32 autoflash;
    Sint32 received;
    Uint32 sendbuf;
    Uint32 recvbuf;
    Uint32 *last_cmd;
    Uint8 pad_fd0[8];
    Sint32 last_cmd_words;
    Sint32 send_size;
    Sint32 next_seq;
    Uint32 tag_radr;
    Uint32 *recv_data[2][24];
    Uint8 *send_frame[2];
    void *last_send;
    Sint32 recv_side;
    Sint32 send_side;
    Uint32 tag_tout;
    Sint32 timeout;
    Sint32 swapmode;
    Sint32 debugmode;
    Sint32 nopcount;
    Sint32 speed;
    Uint32 tag_drqc;
    Uint32 dreqcount;
    Uint32 rootplay;
    Sint32 optimize;
    Sint32 nops;
    Bool recv_pending;
    Uint32 reserved_10ec;
    Uint32 tag_func;
    volatile Sint32 *reg;
    Uint32 tag_end;
};
extern struct mp_context mpdrv_work_area;
extern struct mp_context *mpdrv_work;
extern const Sint32 k_mpdrv_ports[4];
extern void mpdrv_init_globals(void);
extern Sint32 mpdrv_set_end_ns(void);
extern Sint32 mpdrv_set_dreq_ns(Sint32 device);

long mpdrv_init(void *sendbuf, long send_bytes, void *recvbuf)
{
    Sint32 port;
    mpdrv_work = &mpdrv_work_area;
    mpdrv_work->sendbuf = (Uint32)sendbuf;
    mpdrv_work->recvbuf = (Uint32)recvbuf;
    if (mpdrv_work->sendbuf & (32 - 1)) {
        mpdrv_work->sendbuf += 32;
        mpdrv_work->sendbuf &= ~(32 - 1);
    }
    if (mpdrv_work->recvbuf & (32 - 1)) {
        mpdrv_work->recvbuf += 32;
        mpdrv_work->recvbuf &= ~(32 - 1);
    }
    mpdrv_work->sendbuf |= 0xa0000000;
    mpdrv_work->recvbuf |= 0xa0000000;
    mpdrv_init_globals();
    for (port = 0; port < 4; port++) {
        if (mpdrv_work->enable[k_mpdrv_ports[port]]) {
            mpdrv_set_dreq_ns(k_mpdrv_ports[port]);
        }
    }
    mpdrv_set_end_ns();
    mpdrv_work->received = 1;
    mpdrv_work->reg[35] = 0x6155404f;
    mpdrv_work->reg[4] = 0;
    mpdrv_work->reg[32] = mpdrv_work->timeout | mpdrv_work->speed;
    mpdrv_work->reg[5] = 1;
    return 0;
}
