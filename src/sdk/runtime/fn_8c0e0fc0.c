/* Hitachi SH C runtime (sh4nlfzn): divides an unpacked double by 10^n and writes the result as a 64-bit
   integer, most significant byte first. The member name is unknown. */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
void _div64(short *bexp, unsigned char *b, short aexp, const unsigned char *a);
void fn_8c0e15d0(short *bexp, unsigned char *b, short aexp, const unsigned char *a);
void fn_8c0e16d0(int n, short *exp, unsigned char *frac);
void fn_8c0e187c(unsigned char *p, int n, int bits);
int _rsfts(unsigned char *p, int n, short bits);
int fn_8c0e2cc0(unsigned char *p, int bits);

void fn_8c0e0fc0(short aexp, const unsigned char *a, int n, unsigned char *out)
{
    short exp;
    short bits;
    short bytes;
    short len;
    short i;
    unsigned char frac[12];

    len = 8;
    if (n > 0) {
        fn_8c0e16d0(n, &exp, frac);
        _div64(&exp, frac, aexp, a);
    } else {
        fn_8c0e16d0(-n, &exp, frac);
        fn_8c0e15d0(&exp, frac, aexp, a);
    }
    bits = 63 - exp;
    bytes = bits / len;
    fn_8c0e187c(frac, 9, 66 - bits);
    for (i = 8; i >= bytes; i--)
        frac[i] = frac[i - bytes];
    for (; i >= 0; i--)
        frac[i] = 0;
    _rsfts(frac, 9, bits - bytes * 8);
    exp = 63;
    fn_8c0e2cc0(frac, 64);
    memcpy(out, frac, 8);
}
