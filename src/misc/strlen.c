/* strlen from the SHC runtime library. */
unsigned long strlen(const char *s)
{
    unsigned long n = 0;

    while (*s++)
        n++;
    return n;
}
