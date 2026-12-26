/* Hitachi SH C runtime (sh4nlfzn) log10 kernel. The member name is unknown. */

static const float log10_e = 0.43429449F;
float fn_8c0d9508(float x);

float fn_8c0d9374(float x)
{
    return log10_e * fn_8c0d9508(x);
}
