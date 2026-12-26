/* Hitachi SH C runtime (sh4nlfzn) _unpack: splits a nonzero double into sign (-1 or 1), biased exponent and a
   7-byte big-endian fraction with the leading 1 on top. Zero never returns. */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
void _mvito4b(unsigned char *to, const unsigned long *from);
int _lsfts(unsigned char *p, int n, short bits);

void _unpack(double v, signed char *sign, short *exp, unsigned char *frac)
{
    unsigned short *top;
    unsigned char w[4];

    top = (unsigned short *)&v + 3;
    *sign = (*top & 0x8000) == 0x8000 ? -1 : 1;
    *exp = *top;
    *exp = (*exp & 0x7ff0) >> 4;
    _mvito4b(w, (const unsigned long *)(top - 1));
    memcpy(frac, w + 1, 3);
    _mvito4b(w, (const unsigned long *)(top - 3));
    memcpy(frac + 3, w, 4);
    _lsfts(frac, 7, 3);
    if (*exp > 0) {
        frac[0] |= 0x80;
    } else {
        ++*exp;
        frac[0] &= 0x7f;
        while (!(frac[0] & 0x80)) {
            _lsfts(frac, 7, 1);
            --*exp;
        }
    }
}
