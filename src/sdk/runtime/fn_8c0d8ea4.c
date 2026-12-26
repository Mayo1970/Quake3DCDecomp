/* Hitachi SH C runtime (sh4nlfzn): cosf's even series to x^12 by Horner's rule, the twin of _app_sins. The member name is unknown. */

static const float c[7] = {
    2.087561e-09F, -2.7557315e-07F, 2.4801588e-05F, -0.001388889F,
    0.04166667F, -0.5F, 1.0F,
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

float fn_8c0d8ea4(float x)
{
    return poly(x * x, c, 6);
}
