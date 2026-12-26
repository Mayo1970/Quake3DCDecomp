/* Hitachi SH C runtime (sh4nlfzn) _in_exps: expf as 2^n times a rational fit of e^t. */

extern const float _IFNANS;
extern const float _IFZEROS;
extern const float _IFINFS;
extern const float _IFONES;
extern const float _NIFONES;
extern const float _LOGE2S;
float _in_ldexps(float x, int n);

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

#pragma inline(whole)
static float whole(float x)
{
    union {
        float f;
        long l;
    } u;
    long sign;

    u.f = x;
    sign = u.l & 0x80000000;
    if ((u.l & 0x7f800000) < 0x4b000000) {
        u.f = (float)(long)x;
    }
    u.l |= sign;
    return u.f;
}

static const float num[7] = {
    1.2648366e-06F, 5.3142125e-05F, 0.0010630326F, 0.012757532F,
    0.095685475F, 0.4210225F, 0.84204495F,
};
static const float den[7] = {
    1.2648366e-06F, -5.3142125e-05F, 0.0010630326F, -0.012757532F,
    0.095685475F, -0.4210225F, 0.84204495F,
};

#pragma inline(poly6)
static float poly6(float x, const float *c)
{
    float s;
    int n;

    s = *c++;
    n = 6;
    do {
        s = s * x + *c++;
    } while (--n > 0);
    return s;
}

float _in_exps(float x)
{
    static const float log2e = 1.4426951F;
    int k = kind_of(x);
    int p;
    float y;
    float w;
    float f;

    if (k & 1) {
        return _IFNANS;
    } else if (k & 4) {
        return _IFONES;
    }
    if ((((*(long *)&x & 0x7f800000) >> 23) - 127) >= 15) {
        if (k & 8) {
            return _IFZEROS;
        } else {
            return _IFINFS;
        }
    }
    y = x * log2e;
    w = whole(y);
    p = (int)w;
    f = y - w;
    if ((((*(long *)&f & 0x7f800000) >> 23) - 127) >= -1) {
        if (*(long *)&f & 0x80000000) {
            f = _IFONES + f;
            p = p - 1;
        } else {
            f = _NIFONES + f;
            p = p + 1;
        }
    }
    y = _LOGE2S * f;
    w = poly6(y, num);
    w /= poly6(y, den);
    return _in_ldexps(w, p);
}
