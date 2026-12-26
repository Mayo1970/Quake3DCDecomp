/* Hitachi SH C runtime (sh4nlfzn) strrchr: the scan starts at the terminator, so a c of 0 finds it. */
typedef unsigned long size_t;
#define NULL ((void *)0)
size_t strlen(const char *s);

char *strrchr(const char *s, int c)
{
    const char *p = s;
    long i;

    i = strlen(p);
    for (p += i; i >= 0; i--, p--) {
        if (*p == (char)c) {
            return (char *)p;
        }
    }
    return NULL;
}
