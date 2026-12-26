/* Hitachi SH C runtime (sh4nlfzn) strlen. */
unsigned long strlen(const char *s)
{
    unsigned long n;

    n = 0;
    while (*s++ != 0) {
        n++;
    }
    return n;
}
