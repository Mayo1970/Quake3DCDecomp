/* Hitachi SH C runtime (sh4nlfzn) _div64: divides unpacked double fraction a by b, bit by bit. The quotient
   replaces b with 9 bytes: the last holds its lowest bits and a flag for a remainder. */

typedef unsigned long size_t;

void *memset(void *s, int c, size_t n);
void *memcpy(void *s1, const void *s2, size_t n);
void _add(unsigned char *a, const unsigned char *b, int n);
int _sub(int mode, unsigned char *a, const unsigned char *b, int n);
int _lsft(unsigned char *p, int n);
int _rsft(unsigned char *p, int n);

void _div64(short *bexp, unsigned char *b, short aexp, const unsigned char *a)
{
    unsigned char rem[12];
    unsigned char den[12];
    unsigned char quo[16];
    int i;

    memset(rem, 0, 4);
    memcpy(&rem[4], a, 8);
    memset(den, 0, 4);
    memcpy(&den[4], b, 8);
    memset(quo, 0, 16);
    for (i = 0; i < 66; i++) {
        _lsft(quo, 12);
        if (_sub(0, rem, den, 12) >= 0) {
            quo[11]++;
        } else {
            _add(rem, den, 12);
        }
        _lsft(rem, 12);
    }
    for (i = 0; i < 2; i++) {
        _rsft(quo, 16);
    }
    if (rem[0] || rem[1] || rem[2] || rem[3] || rem[4] || rem[5] || rem[6] || rem[7] ||
        rem[8] || rem[9] || rem[10] || rem[11]) {
        quo[12] |= 0x20;
    }
    *bexp = aexp - *bexp;
    if (quo[4] || quo[5] || quo[6] || quo[7] || quo[8] || quo[9] || quo[10] || quo[11] || quo[12]) {
        while (!(quo[4] & 0x80)) {
            _lsft(&quo[4], 9);
            --*bexp;
        }
    }
    memcpy(b, &quo[4], 9);
}
