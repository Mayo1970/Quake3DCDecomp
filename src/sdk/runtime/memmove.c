/* Hitachi SH C runtime (sh4nlfzn) memmove: byte copy, backwards when s1 is above s2. */
typedef unsigned long size_t;

void *memmove(void *s1, const void *s2, size_t n)
{
    size_t k;

    if (s1 != s2) {
        if (s1 < s2) {
            char *d = s1;
            const char *s = s2;

            for (k = 0; k < n; k++) {
                *d++ = *s++;
            }
        } else {
            char *d = (char *)s1 + n;
            const char *s = (const char *)s2 + n;

            for (k = 0; k < n; k++) {
                *--d = *--s;
            }
        }
    }
    return s1;
}
