/* Hitachi SH C runtime (sh4nlfzn) strtol; atoi calls it with base 10. The member name is not in the imports. */

extern const unsigned char _ctype[256];
extern volatile int errno;
int fn_8c0d96c0(const char *end, const char *start);

#define isdigit(c) (_ctype[(c) & 0xff] & 0x04)
#define isspace(c) (_ctype[(c) & 0xff] & 0x40)
#define isalnum(c) (_ctype[(c) & 0xff] & (0x01 | 0x02 | 0x04))
#define isupper(c) (_ctype[(c) & 0xff] & 0x01)
#define tolower(c) (isupper(c) ? (((c) - 'A') + 'a') : (c))

long fn_8c0c76f0(const char *nptr, char **endptr, int base)
{
    long result = 0;
    int negative = 0;
    const char *start = nptr;
    char last;
    unsigned long value;
    int digit;
    int overflow;

    while (isspace(*nptr)) {
        ++nptr;
        if (fn_8c0d96c0(nptr, start)) {
            return 0;
        }
    }
    if (*nptr == '+' || *nptr == '-') {
        if (*nptr == '-') {
            negative = 1;
        }
        ++nptr;
        if (fn_8c0d96c0(nptr, start)) {
            return 0;
        }
    }
    if (base == 0) {
        if (*nptr == '0') {
            ++nptr;
            if (fn_8c0d96c0(nptr, start)) {
                return 0;
            }
            if (tolower(*nptr) == 'x') {
                ++nptr;
                if (fn_8c0d96c0(nptr, start)) {
                    return 0;
                }
                base = 16;
            } else {
                base = 8;
            }
        } else {
            base = 10;
        }
    } else if (base == 16 && *nptr == '0') {
        ++nptr;
        if (tolower(*nptr) == 'x') {
            ++nptr;
        }
        if (fn_8c0d96c0(nptr, start)) {
            return 0;
        }
    }
    if (base >= 2 && base <= 36) {
        if (base > 10) {
            last = (char)(base + ('a' - 11));
        } else {
            last = (char)(base + ('0' - 1));
        }
        if (isalnum(*nptr) && tolower(*nptr) <= last) {
            while (*nptr == '0') {
                ++nptr;
                if (fn_8c0d96c0(nptr, start)) {
                    return 0;
                }
            }
            overflow = 0;
            value = 0;
            while (isalnum(*nptr) && tolower(*nptr) <= last) {
                if (!overflow) {
                    if (isdigit(*nptr)) {
                        digit = *nptr - '0';
                    } else {
                        digit = (tolower(*nptr) - 'a') + 10;
                    }
                    if (value > ((0x7fffffffUL + negative) - digit) / base) {
                        overflow = 1;
                    } else {
                        value = (value * base) + digit;
                    }
                }
                ++nptr;
                if (fn_8c0d96c0(nptr, start)) {
                    return 0;
                }
            }
            if (!overflow) {
                if (negative) {
                    value = -value;
                }
                result = value;
            } else {
                errno = 1100;
                if (!negative) {
                    result = 0x7fffffffL;
                } else {
                    result = -0x7fffffffL - 1;
                }
            }
        }
        if (tolower(*nptr) == 'u') {
            ++nptr;
            if (tolower(*nptr) == 'l') {
                ++nptr;
            }
        }
        if (tolower(*nptr) == 'l') {
            ++nptr;
            if (tolower(*nptr) == 'u') {
                ++nptr;
            }
        }
        if (fn_8c0d96c0(nptr, start)) {
            return 0;
        }
    } else {
        errno = 1200;
    }
    if (endptr) {
        *endptr = (char *)nptr;
    }
    return result;
}
