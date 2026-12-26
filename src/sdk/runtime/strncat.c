/* Hitachi SH C runtime (sh4nlfzn) strncat. */
typedef unsigned long size_t;

char *strncat(char *s1, const char *s2, size_t n)
{
    char *d = s1;
    const char *s = s2;
    size_t i;

    while (*d != '\0') {
        d++;
    }
    for (i = 0; i < n; i++) {
        if ((unsigned char)(*d++ = *s++) == '\0') {
            break;
        }
    }
    if (i >= n) {
        *d = '\0';
    }
    return s1;
}
