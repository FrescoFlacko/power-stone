/* @unit 0c10bc80-0c10bce0 @fill 00:00:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui settings lookup (inifile.c).
   The structure follows the Sonic Adventure decompilation, checked against this ROM. */
extern const char k_txt_hardware[];
extern const char k_txt_enabletexture16mb[];
typedef int KMINT32;

KMINT32 kmiGetProfileInt(const char *section, const char *key, KMINT32 fallback);
extern int strcmp(const char *s1, const char *s2);

KMINT32 kmiGetProfileInt(const char *section, const char *key, KMINT32 fallback)
{
    KMINT32 value;

    if (strcmp(section, k_txt_hardware) == 0) {

        if (strcmp(key, k_txt_enabletexture16mb) == 0) {
            value = 0;
        }
    } else {
        value = fallback;
    }

    return value;
}
