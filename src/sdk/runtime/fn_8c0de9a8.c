/* Hitachi SH C runtime (sh4nlfzn): an 8-byte integer times 10^n as a float (_calcfpow elsewhere). */

typedef unsigned long size_t;

extern volatile int errno;
void *memset(void *s, int c, size_t n);
void *memcpy(void *s1, const void *s2, size_t n);
int _lsfts(unsigned char *p, int n, short bits);
int _lsft(unsigned char *p, int n);
void _div64(short *bexp, unsigned char *b, short aexp, const unsigned char *a);
void fn_8c0e15d0(short *bexp, unsigned char *b, short aexp, const unsigned char *a);
void fn_8c0e16d0(int n, short *exp, unsigned char *frac);
void fn_8c0e187c(unsigned char *p, int n, int bits);
float fn_8c0e1640(short exp, unsigned char *frac);

float fn_8c0de9a8(unsigned char *integer, int n, char range_errno)
{
    short exponent;
    unsigned char scaled[9];
    unsigned char fraction[20]; /* 8 bytes used; the size sets the 44-byte frame */
    int zero_bytes;
    int zero_bits;
    int top_exponent = 63;
    unsigned char *top;
    unsigned char mask;

    memset(fraction, 0, 8);
    zero_bytes = 0;
    zero_bits = 0;
    for (top = integer; *top == 0; top++, zero_bytes++, top_exponent -= 8) {
    }
    for (mask = 0x80; (*top & mask) == 0; mask >>= 1, zero_bits++) {
    }
    _lsfts(top, 8 - zero_bytes, zero_bits);
    top_exponent -= zero_bits;
    memcpy(fraction, top, 8 - zero_bytes);
    if (n < 0) {
        fn_8c0e16d0(-n, &exponent, scaled);
        _div64(&exponent, scaled, top_exponent, fraction);
    } else {
        fn_8c0e16d0(n, &exponent, scaled);
        fn_8c0e15d0(&exponent, scaled, top_exponent, fraction);
    }
    fn_8c0e187c(scaled, 9, 26);
    exponent += 127;
    while ((*scaled & 0x80) == 0) {
        _lsft(scaled, 4);
        exponent--;
    }
    if (exponent <= 0) {
        switch (range_errno) {
        case 1:
            errno = 1220;
            break;
        case 2:
            errno = 1260;
            break;
        case 3:
            errno = 1280;
            break;
        case 4:
            errno = 1100;
            break;
        default:
            break;
        }
        memset(scaled, 0, 4);
        exponent = 0;
    }
    if (exponent >= 255) {
        switch (range_errno) {
        case 1:
            errno = 1210;
            break;
        case 2:
            errno = 1250;
            break;
        case 3:
            errno = 1270;
            break;
        case 4:
            errno = 1100;
            break;
        default:
            break;
        }
        memset(scaled, 0, 4);
        exponent = 255;
    }
    return fn_8c0e1640(exponent, scaled);
}
