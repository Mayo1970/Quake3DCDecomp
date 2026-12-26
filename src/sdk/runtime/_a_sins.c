/* Hitachi SH C runtime (sh4nlfzn) _a_sins: sinf's odd series to x^13 by Horner's rule. */

static const float c[7] = {
    1.6058363e-10F, -2.5052105e-08F, 2.755732e-06F, -0.00019841271F,
    0.008333334F, -0.16666668F, 1.0F,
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

float _app_sins(float x)
{
    return x * poly(x * x, c, 6);
}
