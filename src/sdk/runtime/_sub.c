/* Hitachi SH C runtime (sh4nlfzn) _sub: subtracts the n big-endian bytes at b from those at a, in place.
   Returns -1 if b > a and mode is 0; else 0 if the bytes left in a are all zero, or 1. */

int _sub(int mode, unsigned char *a, const unsigned char *b, int n)
{
    int d;
    int zero = 1;
    int borrow = 0;

    for (--n; n >= 0; --n) {
        d = (int)a[n] - (int)b[n] - borrow;
        borrow = d < 0 ? (d = d + 256, 1) : 0;
        if (d != 0) {
            zero = 0;
        }
        a[n] = (unsigned char)d;
    }
    if (borrow == 1 && mode == 0) {
        return -1;
    }
    if (zero == 1) {
        return 0;
    }
    return 1;
}
