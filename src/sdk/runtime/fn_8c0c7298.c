/* Hitachi SH C runtime (sh4nlfzn): a float math wrapper for fn_8c0d9374; it sets errno when the result is a NaN
   or an infinity. The member name is unknown. */

extern volatile int errno;
float fn_8c0d9374(float x);

float fn_8c0c7298(float x)
{
    float r;

    r = fn_8c0d9374(x);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
