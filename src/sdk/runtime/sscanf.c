/* Hitachi SH C runtime (sh4nlfzn) sscanf: scans a string through the shared scan engine at 0x8c0c5374. */

#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

int fn_8c0c5374(int mode, void *fp, const char *s, const char *fmt, char *ap);

int sscanf(const char *s, const char *fmt, ...)
{
    char *ap;

    VA_START(ap, fmt);
    return fn_8c0c5374(1, 0, s, fmt, ap);
}
