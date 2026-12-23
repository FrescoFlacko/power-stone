/* @unit 0c0ec150-0c0ec180 @fill 00 */
extern int printf_format_core(int mode, int handle, char *output, const char *format, void *args);

/* manual: Forward the buffer, format, and argument cursor to the formatting engine. */
int vsprintf(char *output, const char *format, void *args)
{
    return printf_format_core(1, 0, output, format, args);
}
