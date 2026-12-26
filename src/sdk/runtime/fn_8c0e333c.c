/* Hitachi SH C runtime (sh4nlfzn): stores a short as 2 big-endian bytes. The member name is unknown. */

void fn_8c0e333c(unsigned char *to, const unsigned short *from)
{
    int i;

    for (i = 0; i < 2; i++)
        to[i] = *from >> (8 - i * 8);
}
