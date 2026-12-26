/* Hitachi SH C runtime (sh4nlfzn): rounds a byte fraction to nearest even; returns 1 on carry out (_rnd
   elsewhere). It tests at most three dropped bits, so lower ones don't break a tie. */

int fn_8c0e2cc0(unsigned char *p, int bits)
{
    int w = 8;
    int carry = 0;
    unsigned char *q;
    unsigned char *r;
    unsigned char m;
    unsigned char half;
    unsigned char quarter;
    unsigned char lm;

    q = p + (bits / w);
    m = 0x80 >> (bits % w);
    half = m >> 1;
    quarter = half >> 1;
    r = p + ((bits - 1) / w);
    lm = 0x80 >> ((bits - 1) % w);
    if (!(*q & m)) {
    } else if ((*q & half) || (*q & quarter)) {
        carry = 1;
    } else if (*r & lm) {
        carry = 1;
    } else {
    }
    if (carry == 1) {
        while ((*r & lm) && r >= p) {
            *r &= ~lm;
            lm <<= 1;
            if (lm == 0) {
                r--;
                lm = 1;
            }
        }
        if (r >= p) {
            *r |= lm;
        } else {
            return 1;
        }
    }
    return 0;
}
