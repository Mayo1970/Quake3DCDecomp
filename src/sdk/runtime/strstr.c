/* Hitachi SH C runtime (sh4nlfzn) strstr: memcmp at each start that leaves room for s2. An empty s2 gives NULL,
   not s1 as in standard C. */
typedef unsigned long size_t;
#define NULL ((void *)0)
size_t strlen(const char *s);
int memcmp(const void *s1, const void *s2, size_t n);

char *strstr(const char *s1, const char *s2)
{
    size_t n2;
    long span;
    size_t i;

    n2 = strlen(s2);
    span = strlen(s1) - n2 + 1;
    if (span > 0 && n2 > 0) {
        for (i = 0; i < (size_t)span; i++) {
            if (memcmp(&s1[i], s2, n2) == 0) {
                return (char *)&s1[i];
            }
        }
    }
    return NULL;
}
