/* @unit 0c0ffc30-0c101090 @fill 00 @shc 5.1r13 */

typedef struct {
    unsigned char lmon;
    unsigned char lmold;
    unsigned char lmcon;
    unsigned char lmremv;
    unsigned long playcount;
} KDS_PORT;

typedef struct {
    unsigned char on;
    unsigned char old;
    unsigned char connect;
    unsigned char remove;
    unsigned char response;
    unsigned char dst_ap;
    unsigned char src_ap;
    unsigned char datasize;
    void *recvdata;
    long errcode;
    unsigned long reserved[2];
} KDS_DEVICE;

typedef struct {
    unsigned long function;
    unsigned char fd[3][4];
    unsigned char is_root;
    unsigned char area_code;
    unsigned char connector_dir[2];
    char product_name[32];
    char license[64];
    unsigned short stdby_pow;
    unsigned short max_pow;
} KDS_DEVICEINFO;

typedef struct {
    unsigned short partition;
    unsigned short blocksize;
    unsigned short writecount;
    unsigned char direction;
    unsigned char normally;
} KDS_LCDINFO;

typedef struct {
    unsigned short partition;
    unsigned short blocksize;
    unsigned short writecount;
    unsigned short readcount;
    unsigned short removable;
    unsigned short reserved;
} KDS_STORAGEINFO;

typedef struct {
    unsigned char write_timer;
    unsigned char read_timer;
    unsigned char button;
    unsigned char alarm;
} KDS_TIMERINFO;

typedef struct {
    unsigned long button;
} KDS_CONTROLLERINFO;

typedef struct {
    unsigned long function;
} KDS_SIPINFO;

typedef struct {
    unsigned long button;
} KDS_GUNINFO;

typedef struct {
    unsigned long vn;
    unsigned long se;
} KDS_VIBRATIONINFO;

const KDS_DEVICEINFO *kdGetDeviceInfo(long device);

const KDS_DEVICE *kdGetDevice(long device);

long thunk_mpdrv_stat(long device, long seqno);

long thunk_mpdrv_ischanged(long device);

void thunk_mpdrv_recognize(long device);

long kdSetGetMediaInfo(long device, long func, long pt);

long kdSetBlockRead(long device, long func, long pt, long phase,
                      long block);

long kdSetBlockWrite(long device, long func, long pt, long phase,
                       long block, const void *src, long size);

long kdSetGetLastError(long device, long func, long pt, long phase,
                         long block);

void kdSetHandler(unsigned long no, void (*handler)(void));

long kdDevGetControllerInfo(KDS_CONTROLLERINFO *sinfo,
                              const KDS_DEVICEINFO *info);

long kdDevGetLCDInfo(KDS_LCDINFO *sinfo, const KDS_DEVICEINFO *info);

long kdDevGetStorageInfo(KDS_STORAGEINFO *sinfo, const KDS_DEVICEINFO *info);

long kdDevGetTimerInfo(KDS_TIMERINFO *sinfo, const KDS_DEVICEINFO *info);

long kdDevGetSIPInfo(KDS_SIPINFO *sinfo, const KDS_DEVICEINFO *info);

long kdDevGetGunInfo(KDS_GUNINFO *sinfo, const KDS_DEVICEINFO *info);

long kdDevGetVibrationInfo(KDS_VIBRATIONINFO *sinfo,
                             const KDS_DEVICEINFO *info);

const unsigned char *kdDevGetFD(const KDS_DEVICEINFO *dev, unsigned long func);

long kdSetBlockReadEx(long device, long func, long pt, long phase,
                        long block, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetBlockWriteEx(long device, long func, long pt, long phase,
                         long block, const void *src, long size,
                         void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

typedef struct {
    unsigned long send_count;
    unsigned long recv_count;
    unsigned long vbin_count;
    unsigned long dmaend_count;
    unsigned long cannot_send_count;
    unsigned long blocked_count;
    unsigned long total_vover_count;
    unsigned long error_count[4];
    unsigned short send_line[2];
    unsigned short recv_line[2];
    unsigned short vover_count[2];
} KDS_SYSTEMINFO;

long kdInitSystem(void *recvbuf, void *sendbuf);

long kdInitSystemEx(long *devmap, void **recvbuf, void *sendbuf,
                      long num);

void kdExitSystem(void);

const KDS_SYSTEMINFO *kdGetSystemInfo(void);

long kdSendFrame(void);

long kdRecvFrame(void);

long kdSetDriverMode(long type, long mode);

long kdGetDriverMode(long type);

const KDS_PORT *kdGetPortStatus(long port);

void kdGetVersion(long *major, long *minor);

long kdSetDeviceRequest(long device);

long kdSetAllStatusRequest(long device);

long kdSetDeviceReset(long device);

long kdSetDeviceKill(long device);

long kdSetGetCondition(long device, long func);

long kdSetARControl(long device, const void *buf);

long kdSetFT4Control(long device, const void *buf);

long kdSetSetCondition(long device, long func, const void *buf,
                         long size);

long kdSetTransmitAgain(long device);

long kdSetResetPattern(long port);

long kdSetCallback(long device, void (*func)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *), long seqno);

long kdSetDeviceRequestEx(long device, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetAllStatusRequestEx(long device, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetDeviceResetEx(long device, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetDeviceKillEx(long device, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetGetConditionEx(long device, long func, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetGetMediaInfoEx(long device, long func, long pt,
                           void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetGetLastErrorEx(long device, long func, long pt, long phase,
                           long block, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetARControlEx(long device, const void *buf, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetFT4ControlEx(long device, const void *buf, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

long kdSetSetConditionEx(long device, long func, const void *buf,
                           long size, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *));

void kdSetGunCallback(long (*func)(void));

void kdSetGunTrigger(unsigned long port);

void kdGetGunPosition(long *x, long *y);

long kdGetGunLatchedPort(void);

struct maple_device {
    unsigned char on;
    unsigned char old;
    unsigned char connect;
    unsigned char remove;
    unsigned char command;
    unsigned char old_command;
    unsigned char queued;
    unsigned char sent;
    unsigned char response;
    unsigned char dst_ap;
    unsigned char src_ap;
    unsigned char datasize;
    unsigned char changed;
    unsigned char recognized;
    unsigned char pad_0e[2];
    void *recvdata;
    long errcode;
    long queued_seq;
    long sent_seq;
    long done_seq;
    unsigned long retries;
    unsigned char pad_28[4];
};

struct mp_context {
    unsigned long tag_port;
    KDS_PORT port[4];
    unsigned long tag_dev;
    struct maple_device device[24];
    unsigned long tag_info;
    KDS_DEVICEINFO info[24];
    unsigned long tag_enbl;
    char enable[24];
    unsigned long tag_stat;
    long gunmode;
    long active_gunmode;
    unsigned char pad_fb4[8];
    long autoflash;
    long received;
    unsigned long sendbuf;
    unsigned long recvbuf;
    unsigned long *last_cmd;
    unsigned char pad_fd0[8];
    long last_cmd_words;
    long send_size;
    long next_seq;
    unsigned long tag_radr;
    unsigned long *recv_data[2][24];
    unsigned char *send_frame[2];
    void *last_send;
    long recv_side;
    long send_side;
    unsigned long tag_tout;
    long timeout;
    long swapmode;
    long debugmode;
    long nopcount;
    long speed;
    unsigned long tag_drqc;
    unsigned long dreqcount;
    unsigned long rootplay;
    long optimize;
    long nops;
    long recv_pending;
    unsigned long reserved_10ec;
    unsigned long tag_func;
    volatile long *reg;
    unsigned long tag_end;
};

extern char *g_kd_semaphore;

extern struct mp_context *mpdrv_work;

long mpdrv_init(void *sendbuf, long send_bytes, void *recvbuf,
                  long recv_bytes);

long mpdrv_init_ex(long *devmap, void **recvbuf, void *sendbuf, long num);

long mpdrv_exit(void);

long mpdrv_frame_send(void);

long mpdrv_frame_recv_pre(void);

long mpdrv_frame_recv_main(void);

long mpdrv_frame_recv_post(void);

void mpdrv_timeout(long value);

void mpdrv_nopcount(long value);

void mpdrv_speed(long value);

void mpdrv_debugmode(long value);

void mpdrv_dreqcount(long value);

void mpdrv_optimize(long value);

void mpdrv_get_lastsendaddr(long value);

void mpdrv_get_rootplay(long value);

void mpdrv_autoflash(long value);

long mpdrv_get_timeout(void);

long mpdrv_get_swapmode(void);

long mpdrv_get_nopcount(void);

long mpdrv_get_speed(void);

long mpdrv_get_debugmode(void);

long mpdrv_get_dreqcount(void);

long mpdrv_get_optimize(void);

long mpdrv_rootplay(void);

long mpdrv_gunmode(void);

long mpdrv_get_autoflash(void);

const KDS_DEVICEINFO *mpdrv_get_deviceinfo(long device);

const KDS_PORT *mpdrv_get_portstatus(long port);

long mpdrv_stat(long device, long seqno);

long mpdrv_ischanged(long device);

void mpdrv_recognize(long device);

void mpdrv_get_version(long *major, long *minor);

void mpdrv_dpf(const char *format, ...);

void mpdrv_swapmode(long value);

long mpdrv_setcmd_force(long device, unsigned char command, const void *data,
                          long count, const void *extra, long extra_count);

long mpdrv_set_dreq(long device);

long mpdrv_set_allstatreq(long device);

long mpdrv_set_dreset(long device);

long mpdrv_set_dkill(long device);

long mpdrv_set_getcond(long device, long func);

long mpdrv_set_getminfo(long device, long func, long pt);

long mpdrv_set_bread(long device, long func, long pt, long phase,
                       long block);

long mpdrv_set_bwrite(long device, long func, long pt, long phase,
                        long block, const void *src, long size);

long mpdrv_set_getlerr(long device, long func, long pt, long phase,
                         long block);

long mpdrv_set_arctrl(long device, const void *buf);

long mpdrv_set_ft4ctrl(long device, const void *buf);

long mpdrv_set_setcond(long device, long func, const void *buf,
                         long size);

long mpdrv_set_transagain(long device);

long mpdrv_set_dreq_ns(long device);

long mpdrv_set_allstatreq_ns(long device);

long mpdrv_set_dreset_ns(long device);

long mpdrv_set_dkill_ns(long device);

long mpdrv_set_getcond_ns(long device, long func);

long mpdrv_set_getminfo_ns(long device, long func, long pt);

long mpdrv_set_bread_ns(long device, long func, long pt, long phase,
                          long block);

long mpdrv_set_bwrite_ns(long device, long func, long pt, long phase,
                           long block, const void *src, long size);

long mpdrv_set_getlerr_ns(long device, long func, long pt, long phase,
                            long block);

long mpdrv_set_arctrl_ns(long device, const void *buf);

long mpdrv_set_ft4ctrl_ns(long device, const void *buf);

long mpdrv_set_setcond_ns(long device, long func, const void *buf,
                            long size);

long mpdrv_set_hreset(long port);

void syChainDeleteHandler(long chain);

typedef unsigned short SY_TMR_CLOCK;

void *memset(void *s, int c, unsigned long n);

typedef void (*kd_err_func)(long where, long err, long vbin_count,
                            long detail);

struct kd_callback {
    long device;
    long seqno;
    void (*func)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *);
};

void kdVbInHandler(void);

void kdDmaEndHandler0(void *arg);

void kdExecGun(void);

void kdDmaEndHandler1(void *arg);

void kdVbOverHandler(void *arg);

extern const unsigned long k_kd_chain_priorities[4];

extern const unsigned char k_kd_gun_ports[4];

extern const char k_txt_fatal_error_cannot_get_a[];

extern long g_kd_chain_ids[4];

extern void (*g_kd_dma_end_handlers[32])(void);

extern KDS_DEVICE g_kd_devices[24];

extern KDS_SYSTEMINFO g_kd_system_info;

extern kd_err_func g_kd_error_func;

extern long (*g_kd_recv_hook)(void);

extern struct kd_callback g_kd_callbacks[2 * 24];

extern long g_kd_initialized;

extern long g_kd_recv_busy;

extern unsigned long g_kd_send_bank;

extern unsigned long g_kd_dma_trigger;

extern unsigned long g_kd_send_pending;

extern unsigned long g_kd_gun_port_request;

extern long g_kd_gun_port_active;

extern long g_kd_gun_port_latched;

extern long g_kd_gun_pos[2];

extern unsigned long g_kd_recv_count;

extern unsigned long g_kd_gun_exec_pending;

extern unsigned long g_kd_dma_end_count;

extern unsigned long g_kd_gun_command_table[16];

extern unsigned char g_kd_gun_triggers_prev[4];

extern unsigned char g_kd_gun_triggers[4];

void kdVbInHandler(void)
{
    g_kd_system_info.vbin_count++;
    if (g_kd_recv_busy) {
        g_kd_system_info.blocked_count++;
        if (g_kd_error_func != ((void *)0)) {
            g_kd_error_func(0, -1, g_kd_system_info.vbin_count, 0);
        }
    } else {
        kdSendFrame();
    }
}

void kdDmaEndHandler0(void *arg)
{
    long slot;
    void (*handler)(void);
    _builtin_set_imask(15);
    if (g_kd_gun_exec_pending == 0) {
        g_kd_system_info.dmaend_count++;
        kdRecvFrame();
        kdExecGun();
        for (slot = 0; slot < 32; slot++) {
            if (g_kd_dma_end_handlers[slot] != ((void *)0)) {
                handler = g_kd_dma_end_handlers[slot];
                handler();
            }
        }
    } else {
        g_kd_gun_exec_pending = 0;
        g_kd_dma_end_count++;
    }
}

void kdExecGun(void)
{
    long port;
    unsigned long table;
    unsigned long *command;
    unsigned long func;
    if (g_kd_gun_port_request == 0) {
        return;
    }
    port = g_kd_gun_port_request - 1;
    table =
        ((unsigned long)g_kd_gun_command_table & 0x1fffffff & ~(32 - 1UL)) +
        32;
    command = (unsigned long *)(table | 0xa0000000);
    *command =
        0x80000000 | (2 << 8) | ((port) << 16);
    g_kd_gun_exec_pending = 1;
    mpdrv_work->reg[1] = table;
    mpdrv_work->reg[6] = 1;
    func = 0x00000001;
    mpdrv_setcmd_force(port * (24 / 4), 9, &func, 1,
                       ((void *)0), 0);
    g_kd_gun_port_latched = g_kd_gun_port_request;
}

void kdDmaEndHandler1(void *arg)
{
    (*(volatile unsigned long *)0xa05f6900) = 0x1000;
}

void kdVbOverHandler(void *arg)
{
    g_kd_system_info.total_vover_count++;
    g_kd_system_info.vover_count[g_kd_send_bank]++;
    (*(volatile unsigned long *)0xa05f6900) = 0x2000;
}

void kd_refresh_device_cache(void)
{
    long i;
    KDS_DEVICE *dev = g_kd_devices;
    const struct maple_device *device = mpdrv_work->device;
    for (i = 0; i < 24; i++, dev++, device++) {
        dev->on = device->on;
        dev->old = device->old;
        dev->connect = device->connect;
        dev->remove = device->remove;
        dev->recvdata = device->recvdata;
        dev->response = device->response;
        dev->dst_ap = device->dst_ap;
        dev->src_ap = device->src_ap;
        dev->datasize = device->datasize;
        dev->errcode = device->errcode;
    }
}

void kd_setup_interrupt_state(void)
{
    g_kd_chain_ids[0] = syChainAddHandler(0x0900, (void (*)(void *))kdVbInHandler,
                                   k_kd_chain_priorities[0], ((void *)0));
    g_kd_chain_ids[1] = syChainAddHandler(0x0a00,
                                   kdDmaEndHandler0, k_kd_chain_priorities[1], ((void *)0));
    g_kd_chain_ids[2] = syChainAddHandler(0x0a00,
                                   kdDmaEndHandler1, k_kd_chain_priorities[2], ((void *)0));
    g_kd_chain_ids[3] = syChainAddHandler(0x0a20, kdVbOverHandler,
                                   k_kd_chain_priorities[3], ((void *)0));
    g_kd_error_func = ((void *)0);
    g_kd_send_bank = 0;
    g_kd_dma_trigger = 0;
    g_kd_send_pending = 0;
    g_kd_gun_port_request = 0;
    g_kd_gun_port_latched = 0;
    g_kd_gun_port_active = -1;
    g_kd_recv_count = 0;
    g_kd_gun_exec_pending = 0;
    g_kd_dma_end_count = 0;

    memset(&g_kd_system_info, 0, sizeof(g_kd_system_info));
    memset(g_kd_devices, 0, sizeof(g_kd_devices));
    memset(g_kd_callbacks, 0, sizeof(g_kd_callbacks));
    memset(g_kd_dma_end_handlers, 0, sizeof(g_kd_dma_end_handlers));
}

long kdInitSystem(void *recvbuf, void *sendbuf)
{
    unsigned long mask = _builtin_get_imask();
    long err;
    _builtin_set_imask(15);
    kd_setup_interrupt_state();
    err = mpdrv_init(sendbuf, 0xc000, recvbuf, 0xc000);
    kd_refresh_device_cache();
    g_kd_initialized = (1);
    _builtin_set_imask(mask);
    return err;
}

long kdInitSystemEx(long *devmap, void **recvbuf, void *sendbuf, long num)
{
    unsigned long mask = _builtin_get_imask();
    long err;
    _builtin_set_imask(15);
    kd_setup_interrupt_state();
    err = mpdrv_init_ex(devmap, recvbuf, sendbuf, num);
    kd_refresh_device_cache();
    g_kd_initialized = (1);
    _builtin_set_imask(mask);
    return err;
}

long kdSendFrame(void)
{
    long err;
    if (!g_kd_initialized) {
        return 0;
    }
    g_kd_gun_port_active = g_kd_gun_port_latched - 1;
    g_kd_gun_port_latched = 0;
    if (g_kd_gun_port_request != 0) {
        g_kd_gun_pos[0] = (*(volatile unsigned long *)0xa05f80c4) & 0x3ff;
        g_kd_gun_pos[1] = (short)((*(volatile unsigned long *)0xa05f80c4) >> 16) & 0x3ff;
    }
    g_kd_gun_port_request = 0;
    if (g_kd_send_pending != 0) {
        (*(volatile unsigned long *)0xa05f8040) = g_kd_dma_trigger;
        (*(volatile unsigned long *)0xa05f80e8) &= ~0x8;
        g_kd_send_pending = 0;
    }
    if ((*(volatile unsigned long *)0xa05f6908) & 0xf00) {
        if ((*(volatile unsigned long *)0xa05f6908) & (0x800 >> (0))) {
            g_kd_system_info.error_count[0]++;
            if (g_kd_error_func != ((void *)0)) {
                g_kd_error_func(1, (-2 - (0)), g_kd_system_info.vbin_count,
                           (*(volatile unsigned long *)0xa05f6908));
            }
        }
        if ((*(volatile unsigned long *)0xa05f6908) & (0x800 >> (1))) {
            g_kd_system_info.error_count[1]++;
            if (g_kd_error_func != ((void *)0)) {
                g_kd_error_func(1, (-2 - (1)), g_kd_system_info.vbin_count,
                           (*(volatile unsigned long *)0xa05f6908));
            }
        }
        if ((*(volatile unsigned long *)0xa05f6908) & (0x800 >> (2))) {
            g_kd_system_info.error_count[2]++;
            if (g_kd_error_func != ((void *)0)) {
                g_kd_error_func(1, (-2 - (2)), g_kd_system_info.vbin_count,
                           (*(volatile unsigned long *)0xa05f6908));
            }
        }
        if ((*(volatile unsigned long *)0xa05f6908) & (0x800 >> (3))) {
            g_kd_system_info.error_count[3]++;
            if (g_kd_error_func != ((void *)0)) {
                g_kd_error_func(1, (-2 - (3)), g_kd_system_info.vbin_count,
                           (*(volatile unsigned long *)0xa05f6908));
            }
        }
        (*(volatile unsigned long *)0xa05f6908) = 0xf00;
        kdRecvFrame();
        err = mpdrv_frame_send();
        if (err >= 0) {
            kd_refresh_device_cache();
        } else if (g_kd_error_func != ((void *)0)) {
            g_kd_error_func(1, (-6), g_kd_system_info.vbin_count,
                       err);
        }
    } else {
        err = mpdrv_frame_send();
        if (err >= 0) {
            g_kd_gun_exec_pending = 0;
            g_kd_system_info.vover_count[g_kd_send_bank] = 0;
            g_kd_system_info.send_line[g_kd_send_bank] = (*(volatile unsigned long *)0xa05f810c) & 0x3ff;
            kd_refresh_device_cache();
            g_kd_system_info.send_count++;

        } else {
            kdRecvFrame();
            g_kd_system_info.cannot_send_count++;

            if (g_kd_error_func != ((void *)0)) {
                g_kd_error_func(1, (-7), g_kd_system_info.vbin_count,
                           err);
            }
        }
    }
    return err;
}

long kd_scan_gun_triggers(void)
{
    long port;
    unsigned char trigger;
    unsigned char changed;
    unsigned char ports;
    const KDS_DEVICE *dev;
    const KDS_DEVICEINFO *info;
    const unsigned char *response;
    ports = mpdrv_work->active_gunmode;
    for (port = 0; port < 4; port++) {
        if (!(ports & (1 << port))) {
            continue;
        }
        dev = kdGetDevice(k_kd_gun_ports[port]);
        info = kdGetDeviceInfo(k_kd_gun_ports[port]);
        g_kd_gun_triggers_prev[port] = g_kd_gun_triggers[port];
        if ((info->function & 0x00000080) && !dev->connect &&
            dev->response == 0x08) {
            response = dev->recvdata;
            response += 8;
            trigger = *response & 0x04;
            g_kd_gun_triggers[port] = trigger;
            changed = g_kd_gun_triggers_prev[port] ^ trigger;
            if (!trigger && changed) {
                return port + 1;
            }
        }
    }
    return 0;
}

long kdRecvFrame(void)
{
    long err;
    long i;
    struct kd_callback *callback;
    void (*func)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *);
    g_kd_recv_busy = 1;
    err = mpdrv_frame_recv_pre();
    if (err == (-2)) {
        mpdrv_work->recv_pending = 1;
    } else {
        if (err >= 0) {
            mpdrv_frame_recv_main();
            g_kd_system_info.recv_line[g_kd_send_bank] =
                ((*(volatile unsigned long *)0xa05f810c) & 0x3ff) +
                (g_kd_system_info.vover_count[g_kd_send_bank] *
                 ((*(volatile unsigned long *)0xa05f80dc) & 0x3ff));
            kd_refresh_device_cache();
            mpdrv_frame_recv_post();
            if (mpdrv_gunmode()) {
                if (g_kd_recv_hook != ((void *)0)) {
                    if (g_kd_recv_hook()) {
                        g_kd_gun_port_request = kd_scan_gun_triggers();
                    }
                } else {
                    g_kd_gun_port_request = kd_scan_gun_triggers();
                }
                if (mpdrv_work->autoflash != 0) {
                    if (g_kd_gun_port_request != 0) {
                        g_kd_dma_trigger = (*(volatile unsigned long *)0xa05f8040);
                        (*(volatile unsigned long *)0xa05f8040) = mpdrv_work->autoflash;
                        (*(volatile unsigned long *)0xa05f80e8) |= 0x8;
                        g_kd_send_pending = 1;
                        g_kd_recv_count++;
                    }
                }
            }
            callback = g_kd_callbacks;
            for (i = 0; i < 2 * 24; i++, callback++) {
                if (callback->func != ((void *)0) &&
                    thunk_mpdrv_stat(callback->device, callback->seqno)) {
                    func = callback->func;
                    callback->func = ((void *)0);
                    func(callback->device, callback->seqno,
                         (KDS_DEVICE *)kdGetDevice(callback->device),
                         (KDS_DEVICEINFO *)kdGetDeviceInfo(callback->device));
                }
            }
            mpdrv_work->recv_pending = 0;
            g_kd_send_bank ^= 1;
            g_kd_system_info.recv_count++;
        } else if (g_kd_error_func != ((void *)0)) {
            g_kd_error_func(2, (-8), g_kd_system_info.vbin_count, err);
        }
        g_kd_recv_busy = 0;
    }
    return err;
}

void kdExitSystem(void)
{
    unsigned long mask = _builtin_get_imask();
    _builtin_set_imask(15);
    (*(volatile unsigned long *)0xa05f6920) &= ~(0x1000 | 0x2000);
    syChainDeleteHandler(g_kd_chain_ids[3]);
    syChainDeleteHandler(
        g_kd_chain_ids[4]);
    syChainDeleteHandler(g_kd_chain_ids[2]);
    syChainDeleteHandler(g_kd_chain_ids[1]);
    mpdrv_exit();
    memset(g_kd_devices, 0, sizeof(g_kd_devices));
    _builtin_set_imask(mask);
}

const KDS_DEVICE *kdGetDevice(long device)
{
    return &g_kd_devices[device];
}

const KDS_DEVICEINFO *kdGetDeviceInfo(long device)
{
    const KDS_DEVICEINFO *info = mpdrv_get_deviceinfo(device);
    return info;
}

const KDS_PORT *kdGetPortStatus(long port)
{
    const KDS_PORT *status = mpdrv_get_portstatus(port);
    return status;
}

long thunk_mpdrv_stat(long device, long seqno)
{
    return mpdrv_stat(device, seqno);
}

long kdSetDeviceRequest(long device)
{
    long seqno = mpdrv_set_dreq(device);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetAllStatusRequest(long device)
{
    long seqno = mpdrv_set_allstatreq(device);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetDeviceReset(long device)
{
    long seqno = mpdrv_set_dreset(device);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetDeviceKill(long device)
{
    long seqno = mpdrv_set_dkill(device);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetGetCondition(long device, long func)
{
    long seqno = mpdrv_set_getcond(device, func);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetGetMediaInfo(long device, long func, long pt)
{
    long seqno = mpdrv_set_getminfo(device, func, pt);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetBlockRead(long device, long func, long pt, long phase,
                      long block)
{
    long seqno = mpdrv_set_bread(device, func, pt, phase, block);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetBlockWrite(long device, long func, long pt, long phase,
                       long block, const void *src, long size)
{
    long seqno = mpdrv_set_bwrite(device, func, pt, phase, block, src, size);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetGetLastError(long device, long func, long pt, long phase,
                         long block)
{
    long seqno = mpdrv_set_getlerr(device, func, pt, phase, block);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetARControl(long device, const void *buf)
{
    long seqno = mpdrv_set_arctrl(device, buf);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetFT4Control(long device, const void *buf)
{
    long seqno = mpdrv_set_ft4ctrl(device, buf);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetSetCondition(long device, long func, const void *buf,
                         long size)
{
    long seqno = mpdrv_set_setcond(device, func, buf, size);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetTransmitAgain(long device)
{
    long seqno = mpdrv_set_transagain(device);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetResetPattern(long port)
{
    long seqno = mpdrv_set_hreset(port);
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

void kdGetVersion(long *major, long *minor)
{
    mpdrv_get_version(major, minor);
}

long thunk_mpdrv_ischanged(long device)
{
    return mpdrv_ischanged(device);
}

void thunk_mpdrv_recognize(long device)
{
    mpdrv_recognize(device);
}

const unsigned char *kdDevGetFD(const KDS_DEVICEINFO *dev, unsigned long func)
{
    long word = 0;
    unsigned long bit;
    long i;
    const unsigned char *fd = dev->fd[0];
    unsigned long function = dev->function;
    for (i = 0, bit = 0x80000000; i < 32; i++, bit >>= 1) {
        if (function & bit) {
            if (func == bit) {
                return fd;
            }
            word++;
            fd = dev->fd[word];
        }
    }
    return ((void *)0);
}

long kdDevGetControllerInfo(KDS_CONTROLLERINFO *sinfo,
                              const KDS_DEVICEINFO *info)
{
    const unsigned char *fd = kdDevGetFD(info, 0x00000001);
    if (fd == ((void *)0)) {
        return -1;
    }
    sinfo->button = ((unsigned long)fd[0] << 24) | ((unsigned long)fd[1] << 16) |
                    ((unsigned long)fd[2] << 8) | fd[3];
    return 0;
}

long kdDevGetStorageInfo(KDS_STORAGEINFO *sinfo, const KDS_DEVICEINFO *info)
{
    const unsigned char *fd = kdDevGetFD(info, 0x00000002);
    if (fd == ((void *)0)) {
        return -1;
    }
    sinfo->partition = fd[0] + 1;
    sinfo->blocksize = (fd[1] + 1) * 32;
    sinfo->writecount = (fd[2] >> 4) & 15;
    sinfo->readcount = fd[2] & 15;
    sinfo->removable = (fd[3] >> 7) & 1;
    return 0;
}

long kdDevGetSIPInfo(KDS_SIPINFO *sinfo, const KDS_DEVICEINFO *info)
{
    const unsigned char *fd = kdDevGetFD(info, 0x00000010);
    if (fd == ((void *)0)) {
        return -1;
    }
    sinfo->function = ((unsigned long)fd[0] << 24) | ((unsigned long)fd[1] << 16) |
                      ((unsigned long)fd[2] << 8) | fd[3];
    return 0;
}

long kdDevGetLCDInfo(KDS_LCDINFO *sinfo, const KDS_DEVICEINFO *info)
{
    const unsigned char *fd = kdDevGetFD(info, 0x00000004);
    if (fd == ((void *)0)) {
        return -1;
    }
    sinfo->partition = fd[0] + 1;
    sinfo->blocksize = (fd[1] + 1) * 32;
    sinfo->writecount = (fd[2] >> 4) & 15;
    sinfo->direction = (fd[3] >> 6) & 3;
    sinfo->normally = (fd[3] >> 5) & 1;
    return 0;
}

long kdDevGetTimerInfo(KDS_TIMERINFO *sinfo, const KDS_DEVICEINFO *info)
{
    const unsigned char *fd = kdDevGetFD(info, 0x00000008);
    if (fd == ((void *)0)) {
        return -1;
    }
    sinfo->write_timer = fd[0];
    sinfo->read_timer = fd[1];
    sinfo->button = fd[2];
    sinfo->alarm = fd[3];
    return 0;
}

long kdDevGetGunInfo(KDS_GUNINFO *sinfo, const KDS_DEVICEINFO *info)
{
    const unsigned char *fd = kdDevGetFD(info, 0x00000020);
    if (fd == ((void *)0)) {
        return -1;
    }
    sinfo->button = ((unsigned long)fd[0] << 24) | ((unsigned long)fd[1] << 16) |
                    ((unsigned long)fd[2] << 8) | fd[3];
    return 0;
}

long kdDevGetVibrationInfo(KDS_VIBRATIONINFO *sinfo,
                             const KDS_DEVICEINFO *info)
{
    const unsigned char *fd = kdDevGetFD(info, 0x00000100);
    if (fd == ((void *)0)) {
        return -1;
    }
    sinfo->vn = fd[0];
    sinfo->se = fd[1];
    return 0;
}

long kdSetDriverMode(long type, long mode)
{
    switch (type) {
    case 1:
        mpdrv_nopcount(mode);
        break;
    case 2:
        mpdrv_timeout(mode);
        break;
    case 4:
        mpdrv_dreqcount(mode);
        break;
    case 3:
        mpdrv_speed(mode);
        break;
    case 6:
        mpdrv_debugmode(mode);
        break;
    case 5:
        mpdrv_swapmode(mode);
        break;
    case 0:
        mpdrv_optimize(mode);
        break;
    case 7:
        mpdrv_get_lastsendaddr(mode);
        break;
    case 8:
        mpdrv_get_rootplay(mode);
        break;
    case 9:
        mpdrv_autoflash(mode);
        break;
    default:
        return -1;
    }
    return 0;
}

long kdGetDriverMode(long type)
{
    switch (type) {
    case 1:
        return mpdrv_get_nopcount();
    case 2:
        return mpdrv_get_timeout();
    case 4:
        return mpdrv_get_dreqcount();
    case 3:
        return mpdrv_get_speed();
    case 6:
        return mpdrv_get_debugmode();
    case 5:
        return mpdrv_get_swapmode();
    case 0:
        return mpdrv_get_optimize();
    case 7:
        return mpdrv_rootplay();
    case 8:
        return mpdrv_gunmode();
    case 9:
        return mpdrv_get_autoflash();
    default:
        return -1;
    }
}

const KDS_SYSTEMINFO *kdGetSystemInfo(void)
{
    return &g_kd_system_info;
}

void kdGetGunPosition(long *x, long *y)
{
    *x = g_kd_gun_pos[0];
    *y = g_kd_gun_pos[1];
}

long kdGetGunLatchedPort(void)
{
    return g_kd_gun_port_active;
}

void kdSetGunTrigger(unsigned long port)
{
    g_kd_gun_port_request = port + 1;
}

void kdSetGunCallback(long (*func)(void))
{
    g_kd_recv_hook = func;
}

void kdSetHandler(unsigned long no, void (*handler)(void))
{
    if (no <= 32 - 1) {
        g_kd_dma_end_handlers[no] = handler;
    }
}

long kdSetCallback(long device, void (*func)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *), long seqno)
{
    struct kd_callback *callback =
        &g_kd_callbacks[(device * 2) + mpdrv_work->received];
    callback->func = func;
    callback->seqno = seqno;
    callback->device = device;
    return 0;
}

long kdSetDeviceRequestEx(long device, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_dreq_ns(device);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetAllStatusRequestEx(long device, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_allstatreq_ns(device);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetDeviceResetEx(long device, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_dreset_ns(device);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetDeviceKillEx(long device, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_dkill_ns(device);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetGetConditionEx(long device, long func, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_getcond_ns(device, func);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetGetMediaInfoEx(long device, long func, long pt,
                           void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_getminfo_ns(device, func, pt);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetBlockReadEx(long device, long func, long pt, long phase,
                        long block, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_bread_ns(device, func, pt, phase, block);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetBlockWriteEx(long device, long func, long pt, long phase,
                         long block, const void *src, long size,
                         void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_bwrite_ns(device, func, pt, phase, block, src, size);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetGetLastErrorEx(long device, long func, long pt, long phase,
                           long block, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_getlerr_ns(device, func, pt, phase, block);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetARControlEx(long device, const void *buf, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_arctrl_ns(device, buf);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetFT4ControlEx(long device, const void *buf, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_ft4ctrl_ns(device, buf);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}

long kdSetSetConditionEx(long device, long func, const void *buf,
                           long size, void (*cbfunc)(long, long, KDS_DEVICE *, KDS_DEVICEINFO *))
{
    long seqno;
    if (!_builtin_tas(g_kd_semaphore)) {
        mpdrv_dpf(k_txt_fatal_error_cannot_get_a);
        return (-2);
    }
    seqno = mpdrv_set_setcond_ns(device, func, buf, size);
    if (seqno > 0) {
        kdSetCallback(device, cbfunc, seqno);
    }
    *g_kd_semaphore = 0;
    if (mpdrv_work->recv_pending) {
        kdRecvFrame();
    }
    return seqno;
}
