/* Hitachi SH C runtime (sh4nlfzn): a float math wrapper; it sets errno when the kernel result is a NaN or an infinity. The member name is unknown. */

extern volatile int errno;
float fn_8c0c6dfc(float x, float y);

float fn_8c0b74b4(float x, float y)
{
    float r;

    r = fn_8c0c6dfc(x, y);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
