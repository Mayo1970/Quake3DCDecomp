/* Hitachi SH C runtime (sh4nlfzn): a float math wrapper for _in_log10s; it sets errno when the result is a NaN
   or an infinity. */

extern volatile int errno;
float _in_log10s(float x);

float log10f(float x)
{
    float r;

    r = _in_log10s(x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
