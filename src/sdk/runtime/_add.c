/* Hitachi SH C runtime (sh4nlfzn) _add: adds big-endian b to a, n bytes each, dropping the last carry. */

void _add(unsigned char *a, const unsigned char *b, int n)
{
    int i;
    int s;
    int c = 0;

    for (i = n - 1; i >= 0; i--) {
        s = a[i] + b[i] + c;
        a[i] = (unsigned char)s;
        c = s / 256;
    }
}
