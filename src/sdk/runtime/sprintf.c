/* Hitachi SH C runtime (sh4nlfzn) sprintf: formats into a string through the shared print engine at 0x8c0c61f4. */

#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

int fn_8c0c61f4(int mode, void *fp, char *s, const char *fmt, char *ap);

int sprintf(char *s, const char *fmt, ...)
{
    char *ap;

    VA_START(ap, fmt);
    return fn_8c0c61f4(1, 0, s, fmt, ap);
}
