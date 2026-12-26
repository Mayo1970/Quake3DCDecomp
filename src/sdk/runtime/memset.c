/* Hitachi SH C runtime (sh4nlfzn) memset. */

typedef unsigned long size_t;

void *memset(void *s, int c, size_t n)
{
    char *p;
    size_t i;

    p = s;
    for (i = 0; i < n; i++)
        *p++ = c;
    return s;
}
