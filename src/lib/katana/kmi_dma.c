/* @unit 0c10b680-0c10bc80 @fill 00:00:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui DMA transfers into the tile accelerator, on DMA channel 2 (dma.c).
   The structure follows the Sonic Adventure decompilation, checked against this ROM. */
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
#define FALSE (0)
#define TRUE (1)
typedef unsigned int KMSTATUS;
typedef int KMINT32;
typedef int KMBOOLEAN;
typedef unsigned long KMDWORD;
#define DMA_QUEUED 0
#define DMA_QUEUE_FULL 0x100
#define DMA_EMPTY 0x103
#define DMA_CYCLE_STEAL 4
#define DMA_SECOND_QUEUE 8
#define DMA_SOURCE_UP 0x10
#define _builtin_set_imask(mask) _builtin_set_imask(mask)
#define _builtin_get_imask() _builtin_get_imask()
#define SAR2 (*(volatile KMDWORD *)0xffa00020)
#define DAR2 (*(volatile KMDWORD *)0xffa00024)
#define DMATCR2 (*(volatile KMDWORD *)0xffa00028)
#define CHCR2 (*(volatile KMDWORD *)0xffa0002c)
#define DMAOR (*(volatile KMDWORD *)0xffa00040)
#define QACR0 (*(volatile KMDWORD *)0xff000038)
#define QACR1 (*(volatile KMDWORD *)0xff00003c)
#define QACR_AREA(address) ((address) >> 24)
#define CH2_DMA_TARGET (*(volatile KMDWORD *)0xa05f6800)
#define CH2_DMA_LENGTH (*(volatile KMDWORD *)0xa05f6804)
#define CH2_DMA_START (*(volatile KMDWORD *)0xa05f6808)
#define CH2_TEXTURE_BUS (*(volatile KMDWORD *)0xa05f6884)
#define TEXTURE_BUS_64BIT 0
#define SOFT_RESET (*(volatile KMDWORD *)0xa05f8008)
#define RESET_TA 1
#define DMAOR_ENABLE 0x1
#define DMAOR_CH2_FIRST 0x200
#define DMAOR_ON_DEMAND 0x8000
#define CHCR_ENABLE 0x1
#define CHCR_32_BYTES 0x40
#define CHCR_BURST 0x80
#define CHCR_TO_BUS 0x200
#define CHCR_SOURCE_UP 0x1000
#define CONTROL_CYCLE_STEAL (CHCR_TO_BUS | CHCR_32_BYTES | CHCR_ENABLE)
#define CONTROL_BURST (CONTROL_CYCLE_STEAL | CHCR_BURST)
#define QUEUES 2
#define SLOTS 8
#define TRANSFER_UNIT 32
#define TA_INPUT 0x10000000UL
#define DMA_WAITING 1
#define DMA_RUNNING 2
#define DMA_BUSY (DMA_WAITING | DMA_RUNNING)
struct dma_request {
    KMDWORD handle;
    KMDWORD source;
    KMDWORD pad_08;
    KMDWORD target;
    KMDWORD pad_10;
    KMDWORD length;
    KMDWORD state;
    KMDWORD pad_1c;
};
#define STARTED_REQUEST (g_kamui_dma_requests[g_kamui_dma_active_queue][g_kamui_dma_active_slot])

extern struct dma_request g_kamui_dma_requests[QUEUES][SLOTS];
extern KMDWORD g_kamui_dma_write_slots[QUEUES];
extern KMDWORD g_kamui_dma_next_handle;
extern KMDWORD g_kamui_dma_read_slots[QUEUES];
extern KMDWORD g_kamui_dma_active_slot;
extern KMDWORD g_kamui_dma_active_queue;

void kmiInitializeDMA(void);
KMSTATUS kmiDMAtoTARequest(KMDWORD target, const KMDWORD *source, KMDWORD length, KMDWORD flags,
                           KMDWORD **handle);
KMBOOLEAN kmiQueryFinishDMA(KMDWORD handle);
KMBOOLEAN kmiWaitForFinishDMA(KMDWORD handle);
KMINT32 kmiDMAHazardReset(void);
KMBOOLEAN kmiExecuteDMAChain(void);
extern void (*sdgPrintFunc)(const char *str);
KMSTATUS kmi_start_ta_dma(const KMDWORD *source, KMDWORD length);

void kmiInitializeDMA(void)
{
    KMDWORD i;

    KMDWORD control;

    control = CHCR2;
    SAR2 = 0;
    DAR2 = 0;
    DMATCR2 = 0;
    CHCR2 = (CONTROL_BURST | CHCR_SOURCE_UP) & ~CHCR_ENABLE;
    DMAOR = DMAOR_ON_DEMAND | DMAOR_CH2_FIRST | DMAOR_ENABLE;
    CH2_TEXTURE_BUS = TEXTURE_BUS_64BIT;
    QACR0 = QACR_AREA(TA_INPUT);
    QACR1 = QACR_AREA(TA_INPUT);
    g_kamui_dma_write_slots[0] = 0;
    g_kamui_dma_write_slots[1] = 0;
    g_kamui_dma_read_slots[0] = 0;
    g_kamui_dma_read_slots[1] = 0;
    g_kamui_dma_next_handle = 0;

    g_kamui_dma_active_slot = SLOTS - 1;
    g_kamui_dma_active_queue = 1;
    for (i = 0; i < SLOTS; i++) {
        g_kamui_dma_requests[0][i].state = 0;
        g_kamui_dma_requests[1][i].state = DMA_SECOND_QUEUE;
    }
}

KMINT32 kmiDMAHazardReset(void)
{
    KMDWORD i;
    KMDWORD control;

    CH2_DMA_START = 0;
    SOFT_RESET = RESET_TA;
    SOFT_RESET = 0;
    while (CH2_DMA_START != 0) {
    }
    control = CHCR2;
    CHCR2 = control & ~CHCR_ENABLE;
    SOFT_RESET = RESET_TA;
    SOFT_RESET = 0;
    g_kamui_dma_write_slots[0] = 0;
    g_kamui_dma_write_slots[1] = 0;
    g_kamui_dma_read_slots[0] = 0;
    g_kamui_dma_read_slots[1] = 0;
    g_kamui_dma_next_handle = 0;
    g_kamui_dma_active_slot = SLOTS - 1;
    g_kamui_dma_active_queue = 7;
    for (i = 0; i < SLOTS; i++) {
        g_kamui_dma_requests[0][i].state = 0;
        g_kamui_dma_requests[1][i].state = DMA_SECOND_QUEUE;
    }
    return 0;
}

KMSTATUS kmiDMAtoTARequest(KMDWORD target, const KMDWORD *source, KMDWORD length, KMDWORD flags,
                           KMDWORD **handle)
{
    int mask;
    KMDWORD queue;
    KMDWORD slot;
    KMDWORD address;
    KMDWORD control;
    KMSTATUS status;

    mask = _builtin_get_imask();
    _builtin_set_imask(14);
    if (length == 0) {
        _builtin_set_imask(mask);
        return DMA_EMPTY;
    }
    status = DMA_QUEUE_FULL;
    queue = (flags & DMA_SECOND_QUEUE) / DMA_SECOND_QUEUE;
    address = (KMDWORD)source;
    slot = g_kamui_dma_write_slots[queue];
    if (!(g_kamui_dma_requests[queue][slot].state & DMA_BUSY)) {
        if (address & (TRANSFER_UNIT - 1)) {
            address += TRANSFER_UNIT - 1;
            address &= ~(TRANSFER_UNIT - 1);
        }
        if (length & (TRANSFER_UNIT - 1)) {
            length += TRANSFER_UNIT - 1;
            length &= ~(TRANSFER_UNIT - 1);
        }
        g_kamui_dma_requests[queue][slot].handle = g_kamui_dma_next_handle;
        g_kamui_dma_requests[queue][slot].source = address;
        g_kamui_dma_requests[queue][slot].target = target;
        g_kamui_dma_requests[queue][slot].length = length;
        g_kamui_dma_requests[queue][slot].state = flags;
        g_kamui_dma_requests[queue][slot].state |= DMA_WAITING;
        *handle = &g_kamui_dma_requests[queue][slot].handle;
        status = DMA_QUEUED;
        g_kamui_dma_write_slots[queue] = (g_kamui_dma_write_slots[queue] + 1) & (SLOTS - 1);
        g_kamui_dma_next_handle++;
    }
    if (status == DMA_QUEUE_FULL) {
        _builtin_set_imask(mask);
        return status;
    }
    if (!(STARTED_REQUEST.state & DMA_BUSY)) {
        if ((g_kamui_dma_requests[queue][slot].state & DMA_BUSY) == DMA_WAITING) {
            g_kamui_dma_requests[queue][slot].state =
                (g_kamui_dma_requests[queue][slot].state & ~DMA_BUSY) | DMA_RUNNING;
            SAR2 = g_kamui_dma_requests[queue][slot].source;
            DAR2 = (g_kamui_dma_requests[queue][slot].target - TA_INPUT) * 2;
            DMATCR2 = length / TRANSFER_UNIT;
            control = CONTROL_CYCLE_STEAL;
            if (!(g_kamui_dma_requests[queue][slot].state & DMA_CYCLE_STEAL)) {
                control = CONTROL_BURST;
            }
            if (g_kamui_dma_requests[queue][slot].state & DMA_SOURCE_UP) {
                control |= CHCR_SOURCE_UP;
            } else {
            }
            CHCR2 = control;
            CH2_DMA_TARGET = g_kamui_dma_requests[queue][slot].target;
            CH2_DMA_LENGTH = g_kamui_dma_requests[queue][slot].length;
            CH2_DMA_START = 1;
            g_kamui_dma_active_slot = slot;
            g_kamui_dma_active_queue = queue;
            g_kamui_dma_read_slots[queue] = (g_kamui_dma_read_slots[queue] + 1) & (SLOTS - 1);
        }
    }
    _builtin_set_imask(mask);
    return status;
}

KMBOOLEAN kmiExecuteDMAChain(void)
{
    struct dma_request *done;
    KMDWORD queue;
    KMDWORD slot;
    KMDWORD control;
    KMBOOLEAN started;

    done = &STARTED_REQUEST, done->state &= ~DMA_BUSY;

    started = FALSE;
    for (queue = 0; queue < QUEUES; queue++) {
        slot = g_kamui_dma_read_slots[queue];
        if ((g_kamui_dma_requests[queue][slot].state & DMA_BUSY) == DMA_WAITING) {
            g_kamui_dma_requests[queue][slot].state =
                (g_kamui_dma_requests[queue][slot].state & ~DMA_BUSY) | DMA_RUNNING;
            SAR2 = g_kamui_dma_requests[queue][slot].source;
            DAR2 = (g_kamui_dma_requests[queue][slot].target - TA_INPUT) * 2;
            DMATCR2 = g_kamui_dma_requests[queue][slot].length / TRANSFER_UNIT;
            control = CONTROL_CYCLE_STEAL;
            if (!(g_kamui_dma_requests[queue][slot].state & DMA_CYCLE_STEAL)) {
                control = CONTROL_BURST;
            }
            if (g_kamui_dma_requests[queue][slot].state & DMA_SOURCE_UP) {
                control |= CHCR_SOURCE_UP;
            } else {
            }
            CHCR2 = control;
            CH2_DMA_TARGET = g_kamui_dma_requests[queue][slot].target;
            CH2_DMA_LENGTH = g_kamui_dma_requests[queue][slot].length;
            CH2_DMA_START = 1;
            g_kamui_dma_active_slot = slot;
            g_kamui_dma_active_queue = queue;
            g_kamui_dma_read_slots[queue] = (g_kamui_dma_read_slots[queue] + 1) & (SLOTS - 1);
            started = TRUE;
            break;
        }
    }
    return started;
}

KMBOOLEAN kmiQueryFinishDMA(KMDWORD handle)
{
    KMDWORD queue;
    KMDWORD slot;

    for (queue = 0; queue < QUEUES; queue++) {
        for (slot = 0; slot < SLOTS; slot++) {
            if (g_kamui_dma_requests[queue][slot].handle == handle) {
                if (g_kamui_dma_requests[queue][slot].state & DMA_BUSY) {
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}

KMBOOLEAN kmiWaitForFinishDMA(KMDWORD handle)
{
    while (kmiQueryFinishDMA(handle) != TRUE) {
    }
    return TRUE;
}

KMSTATUS kmi_start_ta_dma(const KMDWORD *source, KMDWORD length)
{
    length = (length + TRANSFER_UNIT - 1) & ~(TRANSFER_UNIT - 1);
    SAR2 = (KMDWORD)source;
    DAR2 = 0;
    DMATCR2 = length / TRANSFER_UNIT;
    CHCR2 = CONTROL_BURST | CHCR_SOURCE_UP;
    if (length != 0) {
        CH2_DMA_TARGET = TA_INPUT;
        CH2_DMA_LENGTH = length;
        CH2_DMA_START = 1;
        return TRUE;
    }
    return FALSE;
}
