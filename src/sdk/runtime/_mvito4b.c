/* Hitachi SH C runtime (sh4nlfzn) _mvito4b: stores a long as 4 big-endian bytes. */

void _mvito4b(unsigned char *to, const unsigned long *from)
{
    int i;

    for (i = 0; i < 4; i++)
        to[i] = *from >> (24 - i * 8);
}
