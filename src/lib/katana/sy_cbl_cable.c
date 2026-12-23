/* @unit 0c0eb5a4-0c0eb5c8 */
/* Low-level cable detection: PCTRA cable bits and their decoded value. */
int syCblCheckCableType(void);

int syCblCheckCable(void)
{
    unsigned int cable;

    cable = 3 & ((unsigned int)syCblCheckCableType() >> 8);
    return cable;
}

int syCblCheckCableType(void)
{
    unsigned short cable;

    cable = *(unsigned short *)0xFF800030;
    return cable & 0x300;
}
