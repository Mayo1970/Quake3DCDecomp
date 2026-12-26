/* Hitachi SH C runtime (sh4nlfzn): packs a biased exponent and a 24-bit fraction into a positive float.
   Clears the top bit of frac in place. The member name is unknown. */

typedef unsigned long size_t;
void *memcpy(void *s1, const void *s2, size_t n);
void _mvito4b(unsigned char *to, const unsigned long *from);

float fn_8c0e1640(short exp, unsigned char *frac)
{
    float f;
    unsigned char buf[4];

    frac[0] &= 0x7f;
    memcpy(&buf[1], frac, 3);
    buf[0] = exp / 2;
    buf[1] |= (exp % 2) << 7;
    _mvito4b((unsigned char *)&f, (unsigned long *)buf);
    return f;
}
