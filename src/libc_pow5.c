/* @unit 0c0eeb6c-0c0eeb90 @fill 00 */
extern int memcpy(int, int, int);
extern unsigned char k_pow5_powers[];

void pow5(int index, int result)
{
    memcpy(result, ((index << 2) << 1) + (int)k_pow5_powers, 8);
}
