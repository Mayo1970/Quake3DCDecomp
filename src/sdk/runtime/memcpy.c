/* Hitachi SH C runtime (sh4nlfzn) memcpy. */
typedef unsigned long size_t;

/* Copies in the widest unit that both addresses and the size allow, backwards when s1 is above s2. */
void *memcpy(void *s1, const void *s2, size_t n)
{
    unsigned long bits;
    size_t n2;
    size_t n4;

    if (s1 != s2 && n > 0) {
        bits = (unsigned long)s1 | (unsigned long)s2 | n;
        n4 = n >> 2;
        n2 = n >> 1;
        if (s1 < s2) {
            if ((bits & 1) == 0) {
                if ((bits & 3) == 0) {
                    long *d = s1;
                    const long *s = s2;

                    n = n4;
                    do {
                        *d++ = *s++;
                    } while (--n != 0);
                } else {
                    short *d = s1;
                    const short *s = s2;

                    n = n2;
                    do {
                        *d++ = *s++;
                    } while (--n != 0);
                }
            } else {
                char *d = s1;
                const char *s = s2;

                do {
                    *d++ = *s++;
                } while (--n != 0);
            }
        } else if ((bits & 1) == 0) {
            if ((bits & 3) == 0) {
                long *d = (long *)((char *)s1 + n);
                const long *s = (const long *)((const char *)s2 + n);

                n = n4;
                do {
                    *--d = *--s;
                } while (--n != 0);
            } else {
                short *d = (short *)((char *)s1 + n);
                const short *s = (const short *)((const char *)s2 + n);

                n = n2;
                do {
                    *--d = *--s;
                } while (--n != 0);
            }
        } else {
            char *d = (char *)s1 + n;
            const char *s = (const char *)s2 + n;

            do {
                *--d = *--s;
            } while (--n != 0);
        }
    }
    return s1;
}
