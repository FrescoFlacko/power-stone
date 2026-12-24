/* @unit 0c109020-0c1092e0 @fill 00:0900:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui video memory allocator: reset and start-up. The structure follows the
   Sonic Adventure decompilation's fballoc_kamui_lib.c, checked against this ROM. */
typedef unsigned int U32;

#define BLOCKS 4096
#define TEXTURE_CONTROL 0x0e4
#define NOT_ENOUGH_MEMORY 3

/* a run of video memory in one bank, free or allocated */
typedef struct Block {
    unsigned short flags;
    struct Block *prev;
    struct Block *next;
    int offset;
    int size;
    void *owner;
} Block;

/* a bank's allocated and free blocks, each list with its tail */
typedef struct {
    Block *used;
    Block *used_tail;
    Block *free;
    Block *free_tail;
    U32 free_size;
} Bank;

/* a block that small VQ textures share */
typedef struct VqPage {
    unsigned short flags;
    struct VqPage *next;
} VqPage;

extern int k_kamui_vram_16mb; /* 1: all of texture memory is bank 0 */
extern U32 g_kamui_vram_size; /* bank size */
extern U32 g_kamui_vram_bank0_start; /* bank 0 base, size */
extern U32 g_kamui_vram_bank0_size;
extern U32 g_kamui_vram_bank1_end; /* bank 1 base, size */
extern U32 g_kamui_vram_bank1_start;
extern Bank g_kamui_fb_banks[2];
extern VqPage *g_kamui_vq_pages;
extern Block g_kamui_fb_blocks[BLOCKS];
extern volatile U32 g_kamui_vram_total_size; /* texture memory size */
typedef struct {
    char text[12];
} Text;
extern const Text k_kamui_profile_section_hw; /* "HARDWARE" */
extern const Text k_kamui_profile_key_tex16mb; /* "EnableTexture16MB" */

extern int kmytex_FBFreeEntry;
extern int kmytex_FBAllocEntry;
extern int kmytex_VQFreeEntry;
/* the rest of the original file is over 4 KB away: SHC loads such a callee's
   address at each call, as these casts do */
#define block_drop ((void (*)(Block *)) & kmytex_FBFreeEntry)
#define block_take ((Block * (*)(void)) & kmytex_FBAllocEntry)
#define vq_drop ((void (*)(VqPage *)) & kmytex_VQFreeEntry)

extern int kmiGetProfileInt(const char *section, const char *key, int missing);
extern void kmiWriteRegister(int offset, U32 value);

/* return every block and VQ page to its pool and empty the lists */
U32 kmiFBreset(void)
{
    Block *block;
    Block *next;
    VqPage *page;
    VqPage *next_page;
    int i;

    for (block = g_kamui_fb_banks[0].free; block; block = next) {
        next = block->next;
        block_drop(block);
    }
    for (block = g_kamui_fb_banks[0].used; block; block = next) {
        next = block->next;
        block_drop(block);
    }
    for (block = g_kamui_fb_banks[1].free; block; block = next) {
        next = block->next;
        block_drop(block);
    }
    for (block = g_kamui_fb_banks[1].used; block; block = next) {
        next = block->next;
        block_drop(block);
    }
    for (i = 0; i < BLOCKS; i++) {
        g_kamui_fb_blocks[i].flags = 0;
    }
    g_kamui_fb_banks[0].used = 0;
    g_kamui_fb_banks[0].used_tail = 0;
    g_kamui_fb_banks[0].free = 0;
    g_kamui_fb_banks[0].free_tail = 0;
    g_kamui_fb_banks[0].free_size = 0;
    g_kamui_fb_banks[1].used = 0;
    g_kamui_fb_banks[1].used_tail = 0;
    g_kamui_fb_banks[1].free = 0;
    g_kamui_fb_banks[1].free_tail = 0;
    g_kamui_fb_banks[1].free_size = 0;
    for (page = g_kamui_vq_pages; page; page = next_page) {
        next_page = page->next;
        vq_drop(page);
    }
    g_kamui_vq_pages = 0;
    return 0;
}

/* lay out the banks for the memory fitted and give each one free block */
U32 kmi_init_vram_layout(void)
{
    Block *block;

    if (k_kamui_vram_16mb == 1) {
        if (kmiGetProfileInt(k_kamui_profile_section_hw.text, k_kamui_profile_key_tex16mb.text,
                             0) == 1) {
            g_kamui_vram_total_size = 0x1000000;
            g_kamui_vram_size = 0x1000000;
            g_kamui_vram_bank0_start = 0;
            g_kamui_vram_bank0_size = 0x1000000;
            g_kamui_vram_bank1_end = 0x1000000;
            g_kamui_vram_bank1_start = 0;
            kmiWriteRegister(TEXTURE_CONTROL, 0);
        } else {
            g_kamui_vram_total_size = 0x800000;
            g_kamui_vram_size = 0x800000;
            g_kamui_vram_bank0_start = 0;
            g_kamui_vram_bank0_size = 0x800000;
            g_kamui_vram_bank1_end = 0x800000;
            g_kamui_vram_bank1_start = 0;
            kmiWriteRegister(TEXTURE_CONTROL, 0);
        }
        kmiFBreset();
        g_kamui_fb_banks[0].free_size = g_kamui_vram_bank0_size;
        g_kamui_fb_banks[1].free_size = g_kamui_vram_bank1_start;
        block = block_take();
        if (block == 0) {
            return NOT_ENOUGH_MEMORY;
        }
        block->offset = g_kamui_vram_bank0_start;
        block->size = g_kamui_vram_bank0_size;
        block->next = g_kamui_fb_banks[0].free;
        g_kamui_fb_banks[0].free = block;
        block->prev = g_kamui_fb_banks[0].free_tail;
        g_kamui_fb_banks[0].free_tail = block;
        return 0;
    }
    if (kmiGetProfileInt(k_kamui_profile_section_hw.text, k_kamui_profile_key_tex16mb.text, 0) ==
        1) {
        g_kamui_vram_total_size = 0x1000000;
        g_kamui_vram_size = 0x800000;
        g_kamui_vram_bank0_start = 0;
        g_kamui_vram_bank0_size = 0x800000;
        g_kamui_vram_bank1_end = 0x800000;
        g_kamui_vram_bank1_start = 0x800000;
        kmiWriteRegister(TEXTURE_CONTROL, 0);
    } else {
        g_kamui_vram_total_size = 0x800000;
        g_kamui_vram_size = 0x400000;
        g_kamui_vram_bank0_start = 0;
        g_kamui_vram_bank0_size = 0x400000;
        g_kamui_vram_bank1_end = 0x400000;
        g_kamui_vram_bank1_start = 0x400000;
        kmiWriteRegister(TEXTURE_CONTROL, 0);
    }
    kmiFBreset();
    g_kamui_fb_banks[0].free_size = g_kamui_vram_bank0_size;
    g_kamui_fb_banks[1].free_size = g_kamui_vram_bank1_start;
    block = block_take();
    if (block == 0) {
        return NOT_ENOUGH_MEMORY;
    }
    block->offset = g_kamui_vram_bank0_start;
    block->size = g_kamui_vram_bank0_size;
    block->next = g_kamui_fb_banks[0].free;
    g_kamui_fb_banks[0].free = block;
    block->prev = g_kamui_fb_banks[0].free_tail;
    g_kamui_fb_banks[0].free_tail = block;
    block = block_take();
    if (block == 0) {
        return NOT_ENOUGH_MEMORY;
    }
    block->offset = g_kamui_vram_bank1_end;
    block->size = g_kamui_vram_bank1_start;
    block->next = g_kamui_fb_banks[1].free;
    g_kamui_fb_banks[1].free = block;
    block->prev = g_kamui_fb_banks[1].free_tail;
    g_kamui_fb_banks[1].free_tail = block;
    return 0;
}
