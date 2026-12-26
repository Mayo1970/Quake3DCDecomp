/* Hitachi SH C runtime (sh4nlfzn) _in_coss: cosf by octant, each pi/4 wide. */

extern const float _IFNANS;
extern const float _IFONES;
extern const float _QUOPAIS;
extern const float _NQUOPAIS;
float _in_fmods(float x, float y, unsigned long *quo);
float _app_sins(float x);
/* 0x8c0d8ea4 is the cosine series beside _app_sins; the hints give no name for it. */
float fn_8c0d8ea4(float x);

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

float _in_coss(float x)
{
    float r;
    unsigned long oct;
    int k = kind_of(x);

    if (k & 3) {
        return _IFNANS;
    }
    if (k & 8) {
        x = -x;
    }
    x = _in_fmods(x, _QUOPAIS, &oct);
    if (x > _QUOPAIS) {
        return _IFONES;
    }
    oct &= 7;
    if (oct & 1) {
        x = _NQUOPAIS + x;
    }
    switch (oct) {
    case 0:
    case 7:
        r = fn_8c0d8ea4(x);
        break;
    case 1:
    case 2:
        x = _app_sins(x);
        r = -x;
        break;
    case 3:
    case 4:
        x = fn_8c0d8ea4(x);
        r = -x;
        break;
    case 5:
    case 6:
        r = _app_sins(x);
        break;
    }
    return r;
}
