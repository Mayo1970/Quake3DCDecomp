/* Hitachi SH C runtime (sh4nlfzn): multiplies two 8-byte fractions into a 16-byte product. */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
void _add(unsigned char *a, const unsigned char *b, int n);
void _mvsto2b(unsigned char *to, const unsigned short *from);

void _mult(const unsigned char *a, const unsigned char *b, unsigned char *out)
{
    unsigned short t;
    unsigned short prod;
    short i;
    short j;
    unsigned char tmp[16];

    memset(out, 0, 16);
    for (i = 7; i >= 0; i--) {
        if (b[i] != 0) {
            memset(tmp, 0, 16);
            for (j = 7; j >= 0; j--) {
                prod = a[j] * b[i];
                t = *(tmp + i + j + 1);
                t += prod;
                _mvsto2b(tmp + i + j, &t);
            }
            if (i == 7)
                memcpy(&out[i], &tmp[i], 9);
            else
                _add(&out[i], &tmp[i], 9);
        }
    }
}
