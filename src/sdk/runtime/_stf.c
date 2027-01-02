/* Hitachi SH C runtime (sh4nlfzn) float builder under the scan engine: 17 decimal digits to a float.
 * exp is the power of ten of the first digit. */

typedef unsigned long size_t;
void *memset(void *s, int c, size_t n);
void _calcint(unsigned char *integer, int digit, int place);
float _calcfpow(unsigned char *integer, int exp, char range);

float _stf(int sign, const char *digits, int exp, char range)
{
    unsigned char integer[8];
    int last;
    int i;
    float value;

    memset(integer, 0, sizeof(integer));
    exp -= 16;
    /* Trailing zeros only raise the exponent. */
    for (last = 16; digits[last] == '0'; last--, exp++) {
    }
    for (i = 0; i <= last; i++) {
        _calcint(integer, digits[i] - '0', i);
    }
    value = _calcfpow(integer, exp, range);
    value *= sign;
    return value;
}
