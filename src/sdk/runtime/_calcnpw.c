/* Hitachi SH C runtime (sh4nlfzn): divides an unpacked double by 10^n and writes the result as a 64-bit
   integer, most significant byte first. */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
void _div64(short *bexp, unsigned char *b, short aexp, const unsigned char *a);
void _mult64(short *bexp, unsigned char *b, short aexp, const unsigned char *a);
void _power(int n, short *exp, unsigned char *frac);
void _setsbit(unsigned char *p, int n, int bits);
int _rsfts(unsigned char *p, int n, short bits);
int _rnd(unsigned char *p, int bits);

void _calcnpw(short aexp, const unsigned char *a, int n, unsigned char *out)
{
    short exp;
    short bits;
    short bytes;
    short len;
    short i;
    unsigned char frac[12];

    len = 8;
    if (n > 0) {
        _power(n, &exp, frac);
        _div64(&exp, frac, aexp, a);
    } else {
        _power(-n, &exp, frac);
        _mult64(&exp, frac, aexp, a);
    }
    bits = 63 - exp;
    bytes = bits / len;
    _setsbit(frac, 9, 66 - bits);
    for (i = 8; i >= bytes; i--)
        frac[i] = frac[i - bytes];
    for (; i >= 0; i--)
        frac[i] = 0;
    _rsfts(frac, 9, bits - bytes * 8);
    exp = 63;
    _rnd(frac, 64);
    memcpy(out, frac, 8);
}
