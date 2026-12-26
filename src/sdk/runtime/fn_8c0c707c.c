/* Hitachi SH C runtime (sh4nlfzn) tan kernel: reduces |x| modulo pi/4, then uses the rational approximation y *
   p(y*y) / q(y*y) or its reciprocal. */

extern const float _IFNANS;
extern const float _IFZEROS;
extern const float _IFINFS;
extern const float _IFONES;
extern const float _NIFONES;
extern const float _QUOPAIS;
float _in_fmods(float x, float y, unsigned long *quo);

static const float p[4] = { -36.206127F, 6942.333F, -270371.69F, 2027025.0F };
static const float q[5] = { 1.0098523F, -632.05743F, 52021.23F, -946046.69F, 2027025.0F };

#pragma inline(kind_of, poly)
static int kind_of(float x)
{
    int k = 0;
    union {
        float f;
        long l;
    } u;

    u.f = x;
    if (u.l < 0) {
        k = 8;
    }
    if (x == 0.0F) {
        k |= 4;
    } else if ((u.l & 0x7fffffff) == 0x7f800000) {
        k |= 2;
    } else if (x != x) {
        k |= 1;
    }
    return k;
}

static float poly(float x, const float *c, int n)
{
    float s = *c++;

    do {
        s = s * x + *c++;
    } while (--n > 0);
    return s;
}

float fn_8c0c707c(float x)
{
    unsigned long oct;
    int kind = kind_of(x);
    int neg;
    float r;
    float y;

    if (kind & 3) {
        return _IFNANS;
    } else if (kind & 8) {
        x = -x;
        neg = 1;
    } else {
        neg = 0;
    }
    y = _in_fmods(x, _QUOPAIS, &oct);
    oct &= 3;
    if (((*(long *)&y & 0x7f800000) >> 23) - 127 <= -127) {
        switch (oct) {
        case 0:
            r = _IFZEROS;
            break;
        case 1:
            r = _IFONES;
            break;
        case 2:
            r = _IFINFS;
            break;
        case 3:
            r = _NIFONES;
            break;
        }
    } else {
        switch (oct) {
        case 0:
            r = y * poly(y * y, p, 3) / poly(y * y, q, 4);
            break;
        case 1:
            y = _QUOPAIS - y;
            r = poly(y * y, q, 4) / (y * poly(y * y, p, 3));
            break;
        case 2:
            r = poly(y * y, q, 4) / (y * poly(y * y, p, 3));
            neg++;
            break;
        case 3:
            y = _QUOPAIS - y;
            r = y * poly(y * y, p, 3) / poly(y * y, q, 4);
            neg++;
            break;
        }
    }
    if (neg & 1) {
        r = -r;
    }
    return r;
}
