/* Hitachi SH C runtime (sh4nlfzn): makes one bit of the n-byte p sticky: sets it when any lower bit is set.
   bits is its position, counted from 0 at the top bit of p[0] (_setsbit elsewhere). */

void fn_8c0e187c(unsigned char *p, int n, int bits)
{
    int w = 8;
    unsigned char mask;
    unsigned char *q;
    register unsigned char *s;
    unsigned char low;
    unsigned char b;

    q = p + (bits / w);
    s = q;
    mask = 0x80 >> (bits % w);
    if ((*s & mask) == 0) {
        b = mask;
        for (low = 0; b != 0; b >>= 1) {
            low |= b;
        }
        if ((*s & low) != 0) {
            *s |= mask;
        } else {
            for (p += n; ++s < p;) {
                if (*s != 0) {
                    *q |= mask;
                    break;
                }
            }
        }
    }
}
