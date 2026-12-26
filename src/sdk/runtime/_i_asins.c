/* Hitachi SH C runtime (sh4nlfzn) _i_asins: asinf as twice the atanf of the half-angle tangent. */

extern const float _IFNANS;
extern const float _IFONES;
extern const float _HALFS;
extern const float _HLFPAIS;
float _in_atans(float x);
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

float _in_asins(float x)
{
    unsigned int k = kind_of(x);
    float a;
    float r;

    if (k & 1) {
        r = _IFNANS;
        return r;
    }
    a = x;
    if (*(long *)&a & 0x80000000) {
        a = -a;
    }
    if (a > _IFONES) {
        r = _IFNANS;
    } else if (a == _IFONES) {
        r = _HLFPAIS;
        if (k & 8) {
            r = -r;
        }
    } else if (k & 4) {
        r = x;
    } else {
        if (_HALFS > a) {
            r = x / (_IFONES + _builtin_sqrtf(_IFONES - x * x));
        } else {
            r = (_IFONES - _builtin_sqrtf(_IFONES - x * x)) / x;
        }
        r = _in_ldexps(_in_atans(r), 1);
    }
    return r;
}
