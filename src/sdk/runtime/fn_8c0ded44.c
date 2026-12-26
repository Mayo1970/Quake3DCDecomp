/* Hitachi SH C runtime (sh4nlfzn): a double as a digits-long big-endian integer times 10^scale (_xti
   elsewhere). Returns 0 if finite, 1 for +infinity, -1 for -infinity and 2 for NaN. */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
int fn_8c0e0fa0(char *p, int n);
void _unpack(double v, signed char *sign, short *exp, unsigned char *frac);
int fn_8c0e1254(double value);
void fn_8c0e16ac(int n, unsigned char *frac);
int _lsfts(unsigned char *p, int n, short bits);
void fn_8c0e0fc0(short aexp, const unsigned char *a, int n, unsigned char *out);

int fn_8c0ded44(double value, int digits, unsigned char *integer, int *scale,
         signed char *sign)
{
    unsigned char *bytes;
    unsigned char fraction[8];
    unsigned char upper[8];
    unsigned char lower[8];
    unsigned char copy[8];
    short scale_raised;
    int i;
    int shift;
    int byte_bits;
    short exponent;
    int decimal_exponent;

            byte_bits = 8;
    scale_raised = 0;
    bytes = (unsigned char *)&value;

        if ((bytes[7] & 0x7f) == 0 && fn_8c0e0fa0((char *)bytes, 7)) {
        for (i = 0; i < 8; i++) {
            integer[i] = 0;
        }
        *scale = 0;
        if (bytes[7] & 0x80) {
            *sign = -1;
        } else {
            *sign = 1;
        }
        return 0;
    }
    _unpack(value, sign, &exponent, fraction);
        if (*sign == -1) {
        ((unsigned char *)&value)[7] &= 0x7f;
    }
    if (exponent == 0x7ff) {
                if (bytes[6] == 0xf0 && fn_8c0e0fa0((char *)bytes, 6)) {
                        if (*sign == 1) {
                return 1;
            } else if (*sign == -1) {
                return -1;
            }
        } else {
            return 2;
        }
    }
    exponent -= 1023;
    if (exponent >= 0) {
        decimal_exponent = fn_8c0e1254(value);
    } else {
        decimal_exponent = fn_8c0e1254(value) - 1;
    }
        fraction[7] = 0;
    *scale = decimal_exponent - digits + 1;
        fn_8c0e16ac(digits, upper);
    shift = digits / byte_bits;
    for (i = 0; i < 8 - shift; i++) {
        upper[i] = upper[i + shift];
    }
    for (; i < 8; i++) {
        upper[i] = 0;
    }
    _lsfts(upper, 8, digits - (shift * 8));
    fn_8c0e16ac(digits - 1, lower);
    shift = (digits - 1) / byte_bits;
    for (i = 0; i < 8 - shift; i++) {
        lower[i] = lower[i + shift];
    }
    for (; i < 8; i++) {
        lower[i] = 0;
    }
    _lsfts(lower, 8, digits - 1 - (shift * 8));
        retry:
    fn_8c0e0fc0(exponent, fraction, *scale, integer);
        memcpy(copy, integer, 8);
    if (memcmp(copy, upper, 8) > 0) {
        scale_raised = 1;
        ++*scale;
        goto retry;
    }
    memcpy(copy, integer, 8);
    if (memcmp(copy, upper, 8) == 0) {
        ++*scale;
        fn_8c0e0fc0(exponent, fraction, *scale, integer);
    } else {
        memcpy(copy, integer, 8);
        if (memcmp(copy, lower, 8) < 0 && scale_raised == 0) {
            --*scale;
            goto retry;
        }
    }
    return 0;
}
