/* Hitachi SH C runtime (sh4nlfzn) _i_atans: atanf from known atans at the quarters of [0, 1]. */

extern const float _IFNANS;
extern const float _IFZEROS;
extern const float _IFONES;
extern const float _HLFPAIS;
extern const float _QUOPAIS;
extern const float _NIFONES;
extern const float _NHALFS;
extern const float _NQUOTS;
float _in_fmods(float x, float y, unsigned long *quo);
float _in_ldexps(float x, int n);
float _app_atans(float x);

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

float _in_atans(float x)
{
    float base;
    float t;
    float r;
    float a;
    unsigned long eighth;
    unsigned int k;
    static const float atan_q = 0.24497867F;
    static const float atan_h = 0.4636476F;
    static const float atan_tq = 0.6435011F;
    static const float tq = 0.75F;
    static const float ntq = -0.75F;
    static const float eighth_f = 0.125F;

    k = kind_of(x);
    a = x;
    if (*(long *)&a & 0x80000000) {
        a = -a;
    }
    if (k & 1) {
        r = _IFNANS;
    } else if ((((*(long *)&a & 0x7f800000) >> 23) - 127) >= 32) {
        r = _HLFPAIS;
        if (k & 8) {
            r = -r;
        }
    } else if (k & 4) {
        r = x;
    } else {
        if (a < _IFONES) {
            base = _IFZEROS;
            t = a;
        } else if (_IFONES == a) {
            r = _QUOPAIS;
            if (k & 8) {
                r = -r;
            }
            return r;
        } else {
            base = _QUOPAIS;
            t = (_NIFONES + a) / (_IFONES + a);
        }
        _in_fmods(t, eighth_f, &eighth);
        switch (eighth) {
        case 0:
            r = base + _app_atans(t);
            break;
        case 1:
        case 2:
            r = base + atan_q + _app_atans((_NQUOTS + t) / (_IFONES + _in_ldexps(t, -2)));
            break;
        case 3:
        case 4:
            r = base + atan_h + _app_atans((_NHALFS + t) / (_IFONES + _in_ldexps(t, -1)));
            break;
        case 5:
        case 6:
            r = base + atan_tq + _app_atans((t + ntq) / (_IFONES + t * tq));
            break;
        case 7:
        case 8:
            r = base + _QUOPAIS + _app_atans((_NIFONES + t) / (_IFONES + t));
            break;
        }
        if (k & 8) {
            r = -r;
        }
    }
    return r;
}
