/* Hitachi SH C runtime (sh4nlfzn): an 8-byte integer times 10 plus a digit (_calcint elsewhere). */

typedef unsigned long size_t;

void *memcpy(void *s1, const void *s2, size_t n);
int _lsfts(unsigned char *p, int n, short bits);
int _lsft(unsigned char *p, int n);
void _add(unsigned char *a, const unsigned char *b, int n);

void fn_8c0deb68(unsigned char *integer, int digit, int count)
{
    unsigned char times4[16];
    unsigned char *whole = integer;
    unsigned char *copy;
    int bytes;
    unsigned short sum;
    unsigned short i;

    copy = times4;
    bytes = (((count + 1) / 5) + 1) * 2;
    copy = copy + 8 - bytes;
    integer = integer + 8 - bytes;
    if (0) { /* inferred: moves i and the zero to the disc code's registers */
        bytes += bytes;
    }
    memcpy(copy, integer, bytes);
    _lsfts(copy, bytes, 2);
    _add(integer, copy, bytes);
    _lsft(integer, bytes);
    if (digit != 0) {
        sum = 0;
        for (i = 7; i >= 0; i--) {
            whole[i] = sum += whole[i] + digit;
            if (sum >= 256) {
                sum = 1;
                digit = 0;
            } else {
                break;
            }
        }
    }
}
