/* Hitachi SH C runtime (sh4nlfzn) _a_atans: atanf's odd series to x^11 by Horner's rule. */

static const float c[6] = {
    -0.09090788F, 0.111111104F, -0.14285715F, 0.2F, -0.33333334F, 1.0F,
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

float _app_atans(float x)
{
    return x * poly(x * x, c, 5);
}
