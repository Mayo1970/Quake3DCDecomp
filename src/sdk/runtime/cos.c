/* Hitachi SH C runtime (sh4nlfzn): the float cos; it sets errno when _in_coss returns a NaN or an infinity. */

extern volatile int errno;
float _in_coss(float x);

float cos(float x)
{
    float r;

    r = _in_coss(x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
