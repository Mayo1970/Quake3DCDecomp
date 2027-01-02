/* Hitachi SH C runtime (sh4nlfzn) log10 kernel. */

static const float log10_e = 0.43429449F;
float _in_logs(float x);

float _in_log10s(float x)
{
    return log10_e * _in_logs(x);
}
