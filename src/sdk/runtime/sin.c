/* Hitachi SH C runtime (sh4nlfzn): the float sin; it sets errno when _in_sins returns a NaN or an infinity. */

extern volatile int errno;
float _in_sins(float x);

float sin(float x)
{
    float r;

    r = _in_sins(x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
