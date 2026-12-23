/* @unit 0c0e7210-0c0e7224 */
/* linker symbol _slow_strcpy = libc_slow_strcpy */
char *strcpy(char *s1, const char *s2)
{
    return _builtin_strcpy(s1, s2);
}
