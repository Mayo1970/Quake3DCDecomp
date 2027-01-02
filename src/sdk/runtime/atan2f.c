/* Hitachi SH C runtime (sh4nlfzn): a float math wrapper; it sets errno when the kernel result is a NaN or an
   infinity. */

extern volatile int errno;
float _in_atan2s(float y, float x);

float atan2f(float y, float x)
{
    float r;

    r = _in_atan2s(y, x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
