/* Hitachi SH C runtime (sh4nlfzn): decimal exponent estimate of a double (_log10 elsewhere), with frexp and
   modf helpers. The modf one stores the value with its fraction. */

extern volatile int errno;

int fn_8c0e2afc(double x);
void _mvito4b(unsigned char *to, const unsigned long *from);
int _lsft(unsigned char *p, int n);

static double fn_8c0e129e(double value, int *exp);
static double fn_8c0e141c(double value, double *whole);

int fn_8c0e1254(double value)
{
    int exp;
    double whole;

    fn_8c0e129e(value, &exp);
    fn_8c0e141c(exp * 0.301, &whole);
    return (int)whole;
}

static double fn_8c0e129e(double value, int *exp)
{
    unsigned char bytes[8];
    unsigned int keep = 0x800f;
    unsigned char *at;
    int kind;

    if ((kind = fn_8c0e2afc(value))) {
        if (kind == 1) {
            errno = 1208;
        }
        if (kind == 2) {
            errno = 1100;
        }
        ((unsigned long *)&value)[0] = -1;
        ((unsigned long *)&value)[1] = -1;
        return value;
    }
    if (value == 0.0) {
        *exp = 0;
        return 0.0;
    }
    at = (unsigned char *)&value;
    kind = *((unsigned short *)at + 3);
    *exp = (((unsigned int)kind >> 4) & 0x7ff) - 1022;
    if (!(*exp + 1022)) {
        /* a subnormal: shift the fraction up to the implicit bit */
        ++*exp;
        *((unsigned short *)at + 3) &= keep;
        _mvito4b(bytes, (unsigned long *)at + 1);
        _mvito4b(bytes + 4, (unsigned long *)at);
        while (!(bytes[1] & 0x10)) {
            _lsft(bytes + 1, 7);
            --*exp;
        }
        _mvito4b(at + 4, (unsigned long *)bytes);
        _mvito4b(at, (unsigned long *)bytes + 1);
    }
    kind = 0x3fe0;
    *((unsigned short *)at + 3) &= keep;
    *((unsigned short *)at + 3) |= kind;
    return value;
}

static double fn_8c0e141c(double value, double *whole)
{
    int kind;
    int exp;

    if ((kind = fn_8c0e2afc(value))) {
        if (kind == 1) {
            errno = 1208;
        }
        if (kind == 2) {
            errno = 1100;
        }
        ((unsigned long *)&value)[0] = -1;
        ((unsigned long *)&value)[1] = -1;
        return value;
    }
    exp = ((unsigned short *)((unsigned char *)&value + 6))[0];
    exp = ((unsigned int)exp >> 4 & 0x7ff) - 1023;
    if (exp < 0) {
        *whole = 0.0;
    } else {
        *whole = value;
        if (exp < 52) {
            if ((52 - exp) / 32 > 0) {
                ((unsigned long *)&value)[0] = 0;
            }
            /* For exponents 21..51 this masks the high word where it should mask the low one.
             * *whole is already set, so only the return value is affected, and the caller ignores it. */
            exp = -1UL << ((52 - exp) % 32);
            ((unsigned long *)&value)[1] &= exp;
        }
    }
    value -= *whole;
    if (*whole < 0.0) {
        ((unsigned char *)&value)[7] |= 0x80;
    }
    return value;
}
