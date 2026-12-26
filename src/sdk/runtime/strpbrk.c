/* Hitachi SH C runtime (sh4nlfzn) strpbrk. */
char *strpbrk(const char *s1, const char *s2)
{
    unsigned long i;
    unsigned long k;

    for (i = 0; s1[i] != 0; i++) {
        for (k = 0; s2[k] != 0 && s2[k] != s1[i]; k++)
            ;
        if (s2[k] != 0)
            return (char *)&s1[i];
    }
    return 0;
}
