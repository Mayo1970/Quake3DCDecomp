/* Hitachi SH C runtime (sh4nlfzn): the float log; it sets errno when the kernel returns a NaN or an infinity. */

extern volatile int errno;
float _in_logs(float x);

float logf(float x)
{
    float r;

    r = _in_logs(x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
