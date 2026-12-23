/* @unit 0c0f2808-0c0f2bb0 @fill 00 */
union heap_unit {
    struct {
        union heap_unit *next;
        unsigned long units;
    } header;
    char bytes[32];
};
extern union heap_unit g_sy_malloc_base;
extern union heap_unit *g_sy_malloc_free_list;
extern char *g_sy_malloc_heap;
extern unsigned long g_sy_malloc_heap_size;
extern char *g_sy_malloc_heap_end;
void *syMalloc_default_malloc(unsigned long size);
void syMalloc_default_free(void *ptr);

void syMallocInit(void *heap, unsigned long size)
{
    union heap_unit *block;
    g_sy_malloc_heap_end = g_sy_malloc_heap =
        (char *)(((unsigned long)heap + sizeof(union heap_unit) - 1) &
                 ~(sizeof(union heap_unit) - 1));
    size &= ~(sizeof(union heap_unit) - 1);
    g_sy_malloc_heap_size = size;
    g_sy_malloc_base.header.next = g_sy_malloc_free_list = &g_sy_malloc_base;
    g_sy_malloc_base.header.units = 0;
    block = (union heap_unit *)g_sy_malloc_heap;
    block->header.units = size / sizeof(union heap_unit);
    syMalloc_default_free(block + 1);
}

void syMallocFinish(void)
{
}

void syMallocStat(unsigned long *wholeFreeSize, unsigned long *biggestFreeBlockSize)
{
    unsigned long largest;
    unsigned long whole;
    union heap_unit *block;
    union heap_unit *before;
    unsigned short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    before = g_sy_malloc_free_list;
    whole = 0;
    largest = 0;
    for (block = before->header.next;;
         before = block, block = block->header.next) {
        if (block->header.units > 0) {
            whole += block->header.units - 1;
            if (largest < block->header.units - 1) {
                largest = block->header.units - 1;
            }
        }
        if (block == g_sy_malloc_free_list) {
            break;
        }
    }
    *wholeFreeSize = whole * sizeof(union heap_unit);
    *biggestFreeBlockSize = largest * sizeof(union heap_unit);
    _builtin_set_imask(mask);
}

void *sy_malloc_default_alloc_entry(unsigned long size)
{
    return syMalloc_default_malloc(size);
}

void *syMalloc_default_malloc(unsigned long size)
{
    union heap_unit *block;
    union heap_unit *before;
    unsigned long units;
    unsigned short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    units =
        ((size + sizeof(union heap_unit) - 1) / sizeof(union heap_unit)) + 1;
    before = g_sy_malloc_free_list;
    for (block = before->header.next;;
         before = block, block = block->header.next) {
        if (block->header.units >= units) {
            if (block->header.units == units) {
                before->header.next = block->header.next;
            } else {
                block->header.units -= units;
                block += block->header.units;
                block->header.units = units;
            }
            g_sy_malloc_free_list = before;
            _builtin_set_imask(mask);
            return block + 1;
        }
        if (block == g_sy_malloc_free_list) {
            _builtin_set_imask(mask);
            return ((void *)0);
        }
    }
    _builtin_set_imask(mask);
}

void syMalloc_default_free(void *ptr)
{
    union heap_unit *block;
    union heap_unit *before;
    unsigned short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    if (ptr != ((void *)0)) {
        block = (union heap_unit *)ptr - 1;
        for (before = g_sy_malloc_free_list;
             !(block > before && block < before->header.next);
             before = before->header.next) {
            if (before >= before->header.next &&
                (block > before || block < before->header.next)) {
                break;
            }
        }
        if (block + block->header.units == before->header.next) {
            block->header.units += before->header.next->header.units;
            block->header.next = before->header.next->header.next;
        } else {
            block->header.next = before->header.next;
        }
        if (before + before->header.units == block) {
            before->header.units += block->header.units;
            before->header.next = block->header.next;
        } else {
            before->header.next = block;
        }
        g_sy_malloc_free_list = before;
    }
    _builtin_set_imask(mask);
}

void *syMalloc_default_realloc(void *ptr, unsigned long size)
{
    union heap_unit *to;
    union heap_unit *from;
    union heap_unit *before;
    union heap_unit *block;
    union heap_unit *old;
    unsigned long units;
    unsigned long kept;
    union heap_unit *first;
    unsigned short mask;
    old = (union heap_unit *)ptr;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    units = size + sizeof(union heap_unit) - 1;
    units >>= 2;
    units >>= 2;
    units = units >> 1;
    ++units;
    to = old - 1;
    if (units <= to->header.units) {
        kept = units;
    } else {
        kept = to->header.units;
    }
    syMalloc_default_free(from = old);
    before = first = g_sy_malloc_free_list;
    for (block = before->header.next;;
         before = block, block = block->header.next) {
        if (block->header.units >= units) {
            if (block->header.units == units) {
                before->header.next = block->header.next;
            } else {
                block->header.units -= units;
                block += block->header.units;
            }
            if (from != block + 1) {
                if (from < block + 1) {
                    for (to = block + kept + 1; to > block + 1;) {
                        *to-- = *from--;
                    }
                } else if (from > block + 1) {
                    for (to = block + 1; to < block + kept + 1;) {
                        *to++ = *from++;
                    }
                }
            }
            block->header.units = units;
            g_sy_malloc_free_list = before;
            _builtin_set_imask(mask);
            return block + 1;
        }
        if (block == first) {
            _builtin_set_imask(mask);
            return ((void *)0);
        }
    }
}

void *syMalloc_default_calloc(unsigned long nmemb, unsigned long size)
{
    unsigned char *block;
    unsigned long at;
    unsigned short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    size *= nmemb;
    if ((block = syMalloc_default_malloc(size)) != ((void *)0)) {
        for (at = 0; at < size; at += sizeof(unsigned long)) {
            *(unsigned long *)(block + at) = 0;
        }
        for (at -= sizeof(unsigned long); at < (size & (sizeof(unsigned long) - 1)); at++) {
            block[at] = 0;
        }
        _builtin_set_imask(mask);
        return block;
    } else {
        _builtin_set_imask(mask);
        return ((void *)0);
    }
}
