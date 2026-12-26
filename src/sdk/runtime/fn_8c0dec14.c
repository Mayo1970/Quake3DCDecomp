typedef unsigned long size_t;
void *memcpy(void *s1, const void *s2, size_t n);
void *memmove(void *s1, const void *s2, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
char *strcpy(char *s1, const char *s2);
char *strncpy(char *s1, const char *s2, size_t n);
int strcmp(const char *s1, const char *s2);
int strncmp(const char *s1, const char *s2, size_t n);
char *strcat(char *s1, const char *s2);
char *strchr(const char *s, int c);
size_t strlen(const char *s);
char *strncat(char *s1, const char *s2, size_t n);
extern int _sub(int mode, unsigned char *to, const unsigned char *from, int n);
extern int _rsfts(unsigned char *bytes, int n, short bits);
extern int fn_8c0e1978(const unsigned char *s1, const unsigned char *s2, int n);
static const unsigned char eights[17][8] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x20},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0x40},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x38, 0x80},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x35, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x7a, 0x12, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x04, 0xc4, 0xb4, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x2f, 0xaf, 0x08, 0x00},
    {0x00, 0x00, 0x00, 0x01, 0xdc, 0xd6, 0x50, 0x00},
    {0x00, 0x00, 0x00, 0x12, 0xa0, 0x5f, 0x20, 0x00},
    {0x00, 0x00, 0x00, 0xba, 0x43, 0xb7, 0x40, 0x00},
    {0x00, 0x00, 0x07, 0x46, 0xa5, 0x28, 0x80, 0x00},
    {0x00, 0x00, 0x48, 0xc2, 0x73, 0x95, 0x00, 0x00},
    {0x00, 0x02, 0xd7, 0x98, 0x83, 0xd2, 0x00, 0x00},
    {0x00, 0x1c, 0x6b, 0xf5, 0x26, 0x34, 0x00, 0x00},
    {0x01, 0x1c, 0x37, 0x93, 0x7e, 0x08, 0x00, 0x00},
};
void fn_8c0dec14(unsigned char *value, char *digits, int n)
{
    int bit;
    int place;
    int digit;
    int remains;
    int weight;
    int skip;
    char *out;
    unsigned char rest[8];
    unsigned char step[8];
    remains = 1;
    out = digits + n;
    *out = 0;
    memcpy(rest, value, 8);
    for (place = n - 1; place >= 0; place--) {
        skip = 8 - ((((place + 1) / 5) + 1) * 2);
        memcpy(step + skip, eights[place] + skip, 8 - skip);
        digit = 0;
        weight = 8;
        for (bit = 0; bit < 4; bit++) {
            if (fn_8c0e1978(rest + skip, step + skip, 8 - skip) >= 0) {
                remains = _sub(0, rest + skip, step + skip, 8 - skip);
                digit += weight;
            }
            weight /= 2;
            if (weight == 0) {
                break;
            }
            _rsfts(step + skip, 8 - skip, 1);
        }
        if (remains == 0) {
            *--out = digit + '0';
            while (--out >= digits) {
                *out = '0';
            }
            return;
        }
        *--out = digit + '0';
    }
}
