/* Hitachi SH C runtime (sh4nlfzn) _lsft, for the double helpers: shifts the n big-endian bytes at p left by one
   bit. Returns the bit shifted out. */

int _lsft(unsigned char *p, int n)
{
    int c = 0;
    int hi;
    int i;

    for (i = n - 1; i >= 0; i--) {
        hi = p[i] & 0x80;
        p[i] <<= 1;
        if (c) {
            p[i] |= 1;
        }
        c = hi;
    }
    if (c) {
        return 1;
    }
    return 0;
}
