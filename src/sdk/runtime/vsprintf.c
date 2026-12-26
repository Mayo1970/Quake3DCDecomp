/* Hitachi SH C runtime (sh4nlfzn) vsprintf. */

int fn_8c0c61f4(int mode, void *fp, char *s, const char *fmt, char *ap);

int vsprintf(char *s, const char *fmt, char *ap)
{
    return fn_8c0c61f4(1, 0, s, fmt, ap);
}
