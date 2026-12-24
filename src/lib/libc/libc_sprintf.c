/* @unit 0c0e71d4-0c0e7210 @fill 00 */
typedef char *va_list;
#define va_start(ap, param)                                                     \
    ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u              \
                 ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) \
                 : (char *)&(param) + sizeof(param)))
extern int printf_format_core(int, unsigned int, void *, const char *, char *);

int sprintf(char *destination, const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    return printf_format_core(1, 0, destination, format, arguments);
}
