/* Hitachi SH C runtime (sh4nlfzn) strcat. */

char *strcat(char *s1, const char *s2)
{
    unsigned char *p;
    const unsigned char *q;

    p = (unsigned char *)s1;
    q = (const unsigned char *)s2;
    while (*p != 0)
        p++;
    while ((*p++ = *q++) != 0)
        ;
    return s1;
}
