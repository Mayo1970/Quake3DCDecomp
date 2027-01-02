/* Hitachi SH C runtime (sh4nlfzn) strtod, which atof calls. double is float here, but the code writes byte 7
   and word 1 of an 8-byte d, so those land past d. */

extern const unsigned char _ctype[256];
extern volatile int errno;
int _strchek(const char *end, const char *start);
float _stf(int sign, const char *digits, int exp, char range);

#define isdigit(c) (_ctype[(c) & 0xff] & 0x04)
#define isspace(c) (_ctype[(c) & 0xff] & 0x40)
#define isupper(c) (_ctype[(c) & 0xff] & 0x01)
#define tolower(c) (isupper(c) ? (((c) - 'A') + 'a') : (c))

double strtod(const char *nptr, char **endptr)
{
    double d;
    int ecount;
    int expadj;
    int range;
    int sign;
    int esign;
    int seen;
    char buf[17];
    char ebuf[3];
    const char *start;
    int nd;
    int e;
    int i;

    nd = 0;
    range = 0;
    ecount = 0;
    sign = 1;
    seen = 0;
    expadj = -1;
    esign = 1;
    start = nptr;

    while (isspace(*nptr)) {
        ++nptr;
        if (_strchek(nptr, start)) {
            return 4294967040.0;
        }
    }
    if (*nptr == '+' || *nptr == '-') {
        if (*nptr == '-') {
            sign = -1;
        }
        ++nptr;
        if (_strchek(nptr, start)) {
            return 4294967040.0;
        }
    }
    while (*nptr == '0') {
        seen = 1;
        ++nptr;
        if (_strchek(nptr, start)) {
            return 4294967040.0;
        }
    }
    while (isdigit(*nptr)) {
        if (nd < 17) {
            buf[nd++] = *nptr;
        } else {
            errno = 1202;
        }
        ++nptr;
        if (_strchek(nptr, start)) {
            return 4294967040.0;
        }
        expadj++;
    }
    if (*nptr == '.') {
        ++nptr;
        if (_strchek(nptr, start)) {
            return 4294967040.0;
        }
        if (nd == 0) {
            while (*nptr == '0') {
                seen = 1;
                ++nptr;
                if (_strchek(nptr, start)) {
                    return 4294967040.0;
                }
                expadj--;
            }
        }
        while (isdigit(*nptr)) {
            seen = 1;
            if (nd < 17) {
                buf[nd++] = *nptr;
            } else {
                errno = 1202;
            }
            ++nptr;
            if (_strchek(nptr, start)) {
                return 4294967040.0;
            }
        }
    }
    if (nd == 0) {
        d = 0.0;
        if (sign == -1) {
            ((char *)&d)[7] |= 0x80;
        }
        if (seen == 1) {
            if (tolower(*nptr) == 'e') {
                ++nptr;
                if (_strchek(nptr, start)) {
                    return 4294967040.0;
                }
                if (*nptr == '+' || *nptr == '-') {
                    ++nptr;
                }
                while (isdigit(*nptr)) {
                    ++nptr;
                    if (_strchek(nptr, start)) {
                        return 4294967040.0;
                    }
                }
            }
            if (tolower(*nptr) == 'f' || tolower(*nptr) == 'l') {
                ++nptr;
                if (_strchek(nptr, start)) {
                    return 4294967040.0;
                }
            }
        }
    } else {
        if (tolower(*nptr) == 'e') {
            ++nptr;
            if (_strchek(nptr, start)) {
                return 4294967040.0;
            }
            if (*nptr == '+' || *nptr == '-') {
                if (*nptr == '-') {
                    esign = -1;
                }
                ++nptr;
                if (_strchek(nptr, start)) {
                    return 4294967040.0;
                }
            }
            while (*nptr == '0') {
                ++nptr;
                if (_strchek(nptr, start)) {
                    return 4294967040.0;
                }
            }
            while (isdigit(*nptr)) {
                if (ecount < 3) {
                    ebuf[ecount++] = *nptr;
                } else {
                    errno = 1204;
                    range = esign;
                }
                ++nptr;
                if (_strchek(nptr, start)) {
                    return 4294967040.0;
                }
            }
        }
        if (tolower(*nptr) == 'f' || tolower(*nptr) == 'l') {
            /* SHC still emits the compare for this empty if */
            if (tolower(*nptr) == 'f') {
            }
            ++nptr;
            if (_strchek(nptr, start)) {
                return 4294967040.0;
            }
        }
        if (range == 0) {
            while (nd < 17) {
                buf[nd++] = '0';
            }
            e = 0;
            for (i = 0; i < ecount; i++) {
                e = e * 10 + ebuf[i] - '0';
            }
            if (esign == -1) {
                e = -e;
            }
            e += expadj;
            if (e >= 1000) {
                errno = 1206;
                range = 1;
            } else if (e <= -1000) {
                errno = 1206;
                range = -1;
            }
        }
        if (range == 1) {
            ((long *)&d)[0] = 0;
            ((long *)&d)[1] = 0x7ff00000;
            if (sign == -1) {
                ((char *)&d)[7] |= 0x80;
            }
        }
        if (range == -1) {
            d = 0.0;
        }
        if (range == 0) {
            d = _stf(sign, buf, e, 4);
        }
    }
    if (endptr) {
        *endptr = (char *)nptr;
    }
    return d;
}
