/* Hitachi SH C runtime (sh4nlfzn): the float ceil; it sets errno when fn_8c0c6c34 returns a NaN or an infinity. */

extern volatile int errno;
float fn_8c0c6c34(float x);

float ceil(float x)
{
    float r;

    r = fn_8c0c6c34(x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
