/* Hitachi SH C runtime (sh4nlfzn) strchr: the c test comes first, so a c of 0 finds the terminator. */
#define NULL ((void *)0)

char *strchr(const char *s, int c)
{
    const char *p = s;

    while (*p != (char)c) {
        if (*p == '\0') {
            return NULL;
        }
        p++;
    }
    return (char *)p;
}
