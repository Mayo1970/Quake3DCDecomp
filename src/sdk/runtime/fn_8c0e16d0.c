/* Hitachi SH C runtime (sh4nlfzn): 10^n as an exponent and 8-byte fraction (_power elsewhere). */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
void fn_8c0e15d0(short *bexp, unsigned char *b, short aexp, const unsigned char *a);
int fn_8c0e2cc0(unsigned char *p, int bits);
void fn_8c0e2c28(int n, short *exp, unsigned char *frac);

static const unsigned char pow10_frac[2][8][8] = {
    {
        {0xce, 0xcb, 0x8f, 0x27, 0xf4, 0x20, 0x0f, 0x3a},
        {0xa7, 0x0c, 0x3c, 0x40, 0xa6, 0x4e, 0x6c, 0x52},
        {0xda, 0x01, 0xee, 0x64, 0x1a, 0x70, 0x8d, 0xeb},
        {0xb9, 0xa7, 0x4a, 0x06, 0x37, 0xce, 0x2e, 0xe3},
        {0x86, 0xa3, 0x36, 0x4e, 0xa6, 0x2c, 0x67, 0x2f},
        {0x8d, 0x9e, 0x89, 0xd1, 0x13, 0x46, 0xbd, 0xaa},
        {0x9c, 0xb0, 0x0b, 0xfd, 0x6f, 0x02, 0x53, 0x43},
        {0xbf, 0xce, 0x0f, 0x5a, 0xb8, 0xa6, 0x76, 0x36}
    },
    {
        {0x9e, 0x74, 0xd1, 0xb7, 0x91, 0xe0, 0x7e, 0x48},
        {0xc4, 0x28, 0xd0, 0x5a, 0xa4, 0x75, 0x1e, 0x4c},
        {0x96, 0x4e, 0x85, 0x8c, 0x91, 0xba, 0x26, 0x54},
        {0xb0, 0x80, 0x39, 0x2c, 0xc4, 0x34, 0x9d, 0xea},
        {0xf3, 0x61, 0x1d, 0xad, 0x8e, 0xa3, 0x09, 0xe6},
        {0xe7, 0x61, 0x83, 0x2e, 0xfd, 0xc0, 0x64, 0x53},
        {0xd1, 0x21, 0x1f, 0xe3, 0x7a, 0xc6, 0xa1, 0x2d},
        {0xaa, 0xd7, 0x1a, 0x5a, 0xab, 0x16, 0xdc, 0x40}
    }
};

static const short pow10_exp[2][8] = {
    {89, 179, 358, 717, 1435, 2870, 5740, 11480},
    {-90, -180, -359, -718, -1436, -2871, -5741, -11481}
};

void fn_8c0e16d0(int n, short *exp, unsigned char *frac)
{
    int neg;
    int q;
    int r;
    int i;
    short e;
    unsigned char buf[9];
    unsigned char unused[12]; /* pads the stack frame to its size on the disc */

    (void)unused;
    if (n >= 0) {
        neg = 0;
    } else {
        neg = 1;
        n = -n;
    }
    q = n / 27;
    r = n % 27;
    if (neg == 1 && r != 0) {
        r = 27 - r;
        e = pow10_exp[1][0];
        memcpy(buf, pow10_frac[1][0], 8);
        buf[8] = 0;
    } else {
        memset(buf, 0, 9);
        buf[0] |= 0x80;
        e = 0;
    }
    for (i = 0; i < 8; i++) {
        if (q & 1) {
            fn_8c0e15d0(&e, buf, pow10_exp[neg][i], pow10_frac[neg][i]);
            if (fn_8c0e2cc0(buf, 64)) {
                e++;
                buf[0] |= 0x80;
            }
        }
        q >>= 1;
    }
    if (r != 0) {
        fn_8c0e2c28(r, exp, frac);
        fn_8c0e15d0(&e, buf, *exp, frac);
        if (fn_8c0e2cc0(buf, 64) == 1) {
            e++;
            buf[0] |= 0x80;
        }
    }
    *exp = e;
    memcpy(frac, buf, 8);
}
