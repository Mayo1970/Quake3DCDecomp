/* Hitachi SH C runtime (sh4nlfzn) _i_fmds: fmodf that also stores the whole part of |x| / |y|. The division
   rounds first, so the whole part can be one too large. */

extern const float _IFNANS;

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

float _in_fmods(float x, float y, unsigned long *quo)
{
    union {
        float f;
        long l;
    } a, b, r;
    float q;
    long sign;

    a.f = x;
    b.f = y;
    if ((a.l & 0x7f800000) == 0x7f800000 ||
        ((b.l & 0x7f800000) == 0x7f800000 && (b.l & 0x007fffff) != 0) ||
        b.f == 0.0F) {
        *quo = 0;
        r.f = _IFNANS;
    } else if ((b.l & 0x7f800000) == 0x7f800000) {
        *quo = 0;
        r.f = x;
    } else {
        sign = a.l & 0x80000000;
        a.l &= ~0x80000000;
        b.l &= ~0x80000000;
        q = whole(a.f / b.f);
        *quo = (unsigned long)q;
        r.f = a.f - q * b.f;
        r.l |= sign;
    }
    return r.f;
}
