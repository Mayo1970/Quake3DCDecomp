/* Hitachi SH C runtime (sh4nlfzn): multiplies b by a, each an exponent and a 64-bit fraction. b must have room
   for 9 bytes: the ninth gets the product's next two bits and a sticky bit. */

typedef unsigned long size_t;
void *memcpy(void *s1, const void *s2, size_t n);
int _lsft(unsigned char *p, int n);
void _setsbit(unsigned char *p, int n, int bits);
void _mult(const unsigned char *a, const unsigned char *b, unsigned char *out);

void _mult64(short *bexp, unsigned char *b, short aexp, const unsigned char *a)
{
    unsigned char prod[16];

    *bexp = *bexp + aexp;
    _mult(b, a, prod);
    if (prod[0] & 0x80)
        (*bexp)++;
    else
        _lsft(prod, 16);
    _setsbit(prod, 16, 66);
    prod[8] &= 0xe0;
    memcpy(b, prod, 9);
}
