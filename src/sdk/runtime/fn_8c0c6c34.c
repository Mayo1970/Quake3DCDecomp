/* Hitachi SH C runtime (sh4nlfzn) ceil kernel, _in_ceils in other SHC releases. */

extern const float _IFONES;

#pragma inline(trunc_of)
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

float fn_8c0c6c34(float x)
{
    float r;

    r = trunc_of(x);
    if (!(*(long *)&x & 0x80000000)) {
        if (x != r) {
            r = _IFONES + r;
        }
    }
    return r;
}
