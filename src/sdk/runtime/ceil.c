/* Hitachi SH C runtime (sh4nlfzn): the float ceil; it sets errno when _in_ceils returns a NaN or an infinity. */

extern volatile int errno;
float _in_ceils(float x);

float ceil(float x)
{
    float r;

    r = _in_ceils(x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
