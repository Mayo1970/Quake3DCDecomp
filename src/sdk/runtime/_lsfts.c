/* Hitachi SH C runtime (sh4nlfzn) _lsfts, for the double helpers: shifts the n big-endian bytes at p left by
   bits, 0 to 7. Returns 1 if any bit shifted out was set, else 0. */

int _lsfts(unsigned char *p, int n, short bits)
{
    short rest;
    int mask;
    int i;
    unsigned char c;
    unsigned char hi;

    rest = 8 - bits;
    if (rest != 0) {
        mask = 0xff << rest;
        c = 0;
        for (i = n - 1; i >= 0; i--) {
            hi = p[i] & mask;
            p[i] <<= bits;
            p[i] |= c;
            c = hi >> rest;
        }
        if (c != 0) {
            return 1;
        }
        return 0;
    }
    /* No return for a shift of 8: the disc leaves r0 as it is there. */
}
