/* Hitachi SH C runtime (sh4nlfzn) power kernel, _in_pows in other SHC releases. */

extern const float _IFNANS;
extern const float _IFZEROS;
extern const float _IFONES;
float fn_8c0d9508(float x);
float _in_exps(float x);
float _in_ldexps(float x, int n);

#pragma inline(kind_of, trunc_of)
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

static float trunc_of(float x)
{
    union {
        float f;
        long l;
    } u;
    long s;

    u.f = x;
    s = u.l & 0x80000000;
    if ((u.l & 0x7f800000) < 0x4b000000) {
        u.f = (float)(int)x;
    }
    u.l |= s;
    return u.f;
}

float fn_8c0c6dfc(float x, float y)
{
    float h;
    int kx = kind_of(x);
    int ky = kind_of(y);

    if ((kx | ky) & 1) {
        return _IFNANS;
    } else if (kx & 4) {
        if (ky & 12) {
            return _IFNANS;
        } else {
            return _IFZEROS;
        }
    }
    if (ky & 4) {
        return _IFONES;
    }
    if (kx & 8) {
        if (y == trunc_of(y) && !(ky & 2)) {
            x = -x;
            x = _in_exps(fn_8c0d9508(x) * y);
            h = _in_ldexps(y, -1);
            if (h != trunc_of(h)) {
                x = -x;
            }
            return x;
        } else {
            return _IFNANS;
        }
    } else {
        return _in_exps(fn_8c0d9508(x) * y);
    }
}
