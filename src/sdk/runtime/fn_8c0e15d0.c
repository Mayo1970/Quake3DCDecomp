/* Hitachi SH C runtime (sh4nlfzn): multiplies b by a, each an exponent and a 64-bit fraction. b must have room
   for 9 bytes: the ninth gets the product's next two bits and a sticky bit. The member name is unknown. */

typedef unsigned long size_t;
void *memcpy(void *s1, const void *s2, size_t n);
int _lsft(unsigned char *p, int n);
void fn_8c0e187c(unsigned char *p, int n, int bits);
void fn_8c0e2b40(const unsigned char *a, const unsigned char *b, unsigned char *out);

void fn_8c0e15d0(short *bexp, unsigned char *b, short aexp, const unsigned char *a)
{
    unsigned char prod[16];

    *bexp = *bexp + aexp;
    fn_8c0e2b40(b, a, prod);
    if (prod[0] & 0x80)
        (*bexp)++;
    else
        _lsft(prod, 16);
    fn_8c0e187c(prod, 16, 66);
    prod[8] &= 0xe0;
    memcpy(b, prod, 9);
}
