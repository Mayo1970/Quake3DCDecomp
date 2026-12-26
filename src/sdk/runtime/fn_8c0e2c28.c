/* Hitachi SH C runtime (sh4nlfzn): builds 10^n (n < 28) as an exponent and a normalized fraction. The member name is unknown. */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
void fn_8c0e16ac(int n, unsigned char *frac);
int _lsfts(unsigned char *p, int n, short bits);

void fn_8c0e2c28(int n, short *exp, unsigned char *frac)
{
    unsigned char *p;
    int i;
    int k;
    unsigned char m;
    unsigned char buf[8];

    *exp = n + 63;
    fn_8c0e16ac(n, buf);
    memset(frac, 0, 8);
    i = 0;
    k = 0;
    p = buf;
    while (*p == 0) {
        *exp -= 8;
        p++;
        i++;
    }
    m = 0x80;
    while (!(*p & m)) {
        m >>= 1;
        k++;
    }
    _lsfts(p, 8 - i, k);
    *exp -= k;
    memcpy(frac, p, 8 - i);
}
