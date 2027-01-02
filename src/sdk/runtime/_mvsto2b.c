/* Hitachi SH C runtime (sh4nlfzn): stores a short as 2 big-endian bytes. */

void _mvsto2b(unsigned char *to, const unsigned short *from)
{
    int i;

    for (i = 0; i < 2; i++)
        to[i] = *from >> (8 - i * 8);
}
