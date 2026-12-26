/* Hitachi SH C runtime (sh4nlfzn) _rsft, for the double helpers: shifts the n big-endian bytes at p right by
   one bit. Returns the bit shifted out. */

int _rsft(unsigned char *p, int n)
{
    int i;
    int c;
    int lo;

    c = 0;
    for (i = 0; i < n; i++) {
        lo = p[i] & 1;
        p[i] >>= 1;
        if (c) {
            p[i] |= 0x80;
        }
        c = lo;
    }
    return c;
}
