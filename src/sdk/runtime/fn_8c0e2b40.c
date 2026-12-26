/* Hitachi SH C runtime (sh4nlfzn): multiplies two 8-byte fractions into a 16-byte product. The member name is unknown. */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
void _add(unsigned char *a, const unsigned char *b, int n);
void fn_8c0e333c(unsigned char *to, const unsigned short *from);

void fn_8c0e2b40(const unsigned char *a, const unsigned char *b, unsigned char *out)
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
                fn_8c0e333c(tmp + i + j, &t);
            }
            if (i == 7)
                memcpy(&out[i], &tmp[i], 9);
            else
                _add(&out[i], &tmp[i], 9);
        }
    }
}
