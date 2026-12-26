/* Hitachi SH C runtime (sh4nlfzn) strncpy. */
typedef unsigned long size_t;

char *strncpy(char *s1, const char *s2, size_t n)
{
    char *d = s1;
    const char *s = s2;
    size_t i;

    for (i = 0; i < n && *s != '\0'; i++) {
        *d++ = *s++;
    }
    for (; i < n; i++) {
        *d++ = '\0';
    }
    return s1;
}
