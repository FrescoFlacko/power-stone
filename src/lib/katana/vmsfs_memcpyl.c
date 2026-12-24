/* @unit 0c112f5c-0c112f6c @fill 00 @shc 5.1r13 */
void vmsfs_memcpyl(unsigned int *destination, const unsigned int *source, unsigned int bytes)
{
    bytes >>= 2;
    for (;;) {
        *destination = *source;
        ++source;
        ++destination;
        if (--bytes == 0)
            break;
    }
}
