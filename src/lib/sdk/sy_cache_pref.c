/* @unit 0c0fe924-0c0fe938 @fill 00 */
extern void _builtin_prefetch(void *);

void syCachePREF_s(void *address, unsigned long size)
{
    size += 31;
    size >>= 5;
    do {
        _builtin_prefetch(address);
        address = (char *)address + 32;
    } while (--size);
}
