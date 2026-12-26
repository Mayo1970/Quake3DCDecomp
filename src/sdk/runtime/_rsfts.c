/* Hitachi SH C runtime (sh4nlfzn) _rsfts, for the double helpers: shifts the n big-endian bytes at p right by
   bits, 0 to 7. Returns 1 if any bit shifted out was set, else 0. */

int _rsfts(unsigned char *p, int n, short bits)
{
    int i;
    int mask;
    short rest;
    unsigned char c;
    unsigned char lo;

    rest = 8 - bits;
    if (rest != 0) {
        mask = 0xff >> rest;
        c = 0;
        for (i = 0; i < n; i++) {
            lo = *p & mask;
            *p >>= bits;
            *p |= c;
            c = lo << rest;
            p = p + 1;
        }
        if (c != 0) {
            return 1;
        }
        return 0;
    }
    /* No return for a shift of 8: the disc leaves r0 as it is there. */
}
