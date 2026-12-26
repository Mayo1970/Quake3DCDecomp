/* Hitachi SH C runtime (sh4nlfzn): the float log; it sets errno when the kernel returns a NaN or an infinity. */

extern volatile int errno;
float fn_8c0d9508(float x);

float logf(float x)
{
    float r;

    r = fn_8c0d9508(x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
