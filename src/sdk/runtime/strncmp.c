/* Hitachi SH C runtime (sh4nlfzn) strncmp. */
typedef unsigned long size_t;

int strncmp(const char *s1, const char *s2, size_t n)
{
    const char *a = s1;
    const char *b = s2;
    size_t i;

    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (*a++ != *b++ || a[-1] == '\0') {
            break;
        }
    }
    return (unsigned char)a[-1] - (unsigned char)b[-1];
}
