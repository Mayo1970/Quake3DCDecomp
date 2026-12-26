/* Hitachi SH C runtime (sh4nlfzn) _i_ldes: ldexpf on the float's exponent field. */

extern const float _IFNANS;
extern const float _IFZEROS;
extern const float _IFINFS;
extern const float _NIFZEROS;
extern const float _NIFINFS;

float _in_ldexps(float x, int n)
{
    union {
        float f;
        long l;
    } u;
    long e;

    u.f = x;
    e = u.l & 0x7f800000;
    if (e == 0x7f800000) {
        if ((u.l & 0x007fffff) == 0) {
            if ((u.l & 0x80000000) == 0) {
                return _IFINFS;
            }
            return _NIFINFS;
        }
        return _IFNANS;
    }
    if (e <= 0) {
        if ((u.l & 0x80000000) == 0) {
            return _IFZEROS;
        }
        return _NIFZEROS;
    }
    e = (e >> 23) + n;
    if (e <= 0 || e >= 0xff) {
        if (n >= 0) {
            if ((u.l & 0x80000000) == 0) {
                return _IFINFS;
            }
            return _NIFINFS;
        }
        if ((u.l & 0x80000000) == 0) {
            return _IFZEROS;
        }
        return _NIFZEROS;
    }
    u.l = (u.l & 0x80000000) | (e << 23) | (u.l & 0x007fffff);
    return u.f;
}
