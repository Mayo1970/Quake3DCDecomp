/* Hitachi SH C runtime (sh4nlfzn) log kernel, _in_logs in other SHC releases.
 * For x = m * 2^n with 1 <= m < 2, ln x = (n + 1/2) ln 2 + 2 atanh t, where t = (m - sqrt 2) / (m + sqrt 2). */

extern const float _IFNANS;
extern const float _IFZEROS;
extern const float _IFINFS;
extern const float _IFONES;
extern const float _NIFINFS;
extern const float _HALFS;
extern const float _LOGE2S;

#pragma inline(kind_of)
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

static const float sqrt2 = 1.4142136F;
static const float nsqrt2 = -1.4142136F;
static const float c[8] = {
    0.13237529F, 0.1538774F, 0.18181759F, 0.22222223F,
    0.2857143F, 0.40000001F, 0.6666667F, 2.0F,
};

#pragma inline(poly)
static float poly(float x, const float *p, int n)
{
    float s = *p++;

    do {
        s = s * x + *p++;
    } while (--n > 0);
    return s;
}

float fn_8c0d9508(float x)
{
    float m;
    float e;
    float t;
    float r;
    int k = kind_of(x);

    if (k & 1) {
        return _IFNANS;
    } else if (k & 4) {
        return _NIFINFS;
    } else if (k & 8) {
        return _IFNANS;
    } else if (k & 2) {
        return _IFINFS;
    }
    if (x == _IFONES) {
        return _IFZEROS;
    }
    m = x;
    *(long *)&m &= 0x807fffff;
    *(long *)&m |= 0x3f800000;
    e = ((((*(long *)&x & 0x7f800000) >> 23) - 127) + _HALFS) * _LOGE2S;
    t = (m + nsqrt2) / (m + sqrt2);
    r = t * poly(t * t, c, 7);
    return e + r;
}
