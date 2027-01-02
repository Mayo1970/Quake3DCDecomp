/* Hitachi SH C runtime (sh4nlfzn) vsprintf. */

int _fmtout(int mode, void *fp, char *s, const char *fmt, char *ap);

int vsprintf(char *s, const char *fmt, char *ap)
{
    return _fmtout(1, 0, s, fmt, ap);
}
