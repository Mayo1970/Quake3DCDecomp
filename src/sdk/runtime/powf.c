/* Hitachi SH C runtime (sh4nlfzn): a float math wrapper; it sets errno when the kernel result is a NaN or an
   infinity. */

extern volatile int errno;
float _in_pows(float x, float y);

float powf(float x, float y)
{
    float r;

    r = _in_pows(x, y);
    if ((*(long *)&r & 0x7f800000) == 0x7f800000) {
        if (*(long *)&r & 0x7fffff)
            errno = 0x44d;
        else
            errno = 0x44c;
    }
    return r;
}
