typedef void (*NGputc)(int c, void *arg);

char *rawPrintPercent = "%";
char *rawPrintBadFormat = "%?\?\?";
char *rawPrintEthFormat = "%02X%02X%02X-%02X%02X%02X";
char *rawPrintIpFormat = "%d.%d.%d.%d";
extern int ngSPrintf(char *buf, const char *fmt, ...);

/* SHC's va_arg for a 4-byte type */
#define VA_ARG(ap, t) \
    (*(t *)((ap) = ((unsigned long)((ap) + 4) & 3) ? (ap) + 8 : (ap) + 4, \
            ((unsigned long)((ap) - 4) & 3) ? (ap) - 8 : (ap) - 4))

static void NG_PrintPad(NGputc putc, char **out, int n, int on, int zero)
{
    if (on) {
        while (n-- > 0) {
            if (putc)
                putc(zero ? '0' : ' ', out);
            else
                *(*out)++ = zero ? '0' : ' ';
        }
    }
}

static int NG_DigitToChar(unsigned long d, int c)
{
    if (d < 10)
        return d + '0';
    return (int)d + c - 33;
}

int ngRawPrintf(NGputc putc, char **out, const char *fmt, char *ap)
{
    int count;
    unsigned long v;
    int left;
    char c;
    int sign;
    unsigned long base;
    int zero;
    char buf[16];
    char *p;
    int width;
    int lng;
    int state;

    count = 0;
    for (;;) {
        switch (c = *fmt++) {
        case '\0':
            if (putc)
                putc(-1, out);
            else
                **out = '\0';
            return count;
        case '%':
        zero = 0;
        width = 0;
        lng = 0;
        left = 0;
        p = 0;
        base = 10;
        sign = 0;
        state = 0;
        while (state == 0) {
            switch (c = *fmt++) {
            case '\0':
                fmt--;
                state = 7;
                break;
            case '-':
                left = 1;
                break;
            case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9':
                width = width * 10 + c - '0';
                if (width == 0)
                    zero = 1;
                break;
            case 'l':
                lng = 1;
                break;
            case 'c':
                p = buf;
                p[0] = VA_ARG(ap, int);
                p[1] = '\0';
                state = 1;
                break;
            case 's':
                p = VA_ARG(ap, char *);
                state = 1;
                break;
            case 'x':
            case 'X':
                base = 16;
                state = 2;
                break;
            case 'd':
            case 'i':
                sign = 1;
                state = 2;
                break;
            case 'u':
                state = 2;
                break;
            case 'E':
                state = 5;
                break;
            case 'I':
                state = 6;
                break;
            case '%':
                state = 3;
                break;
            default:
                state = 7;
                break;
            }
        }
        switch (state) {
        case 3:
            p = rawPrintPercent;
            break;
        case 7:
            p = rawPrintBadFormat;
            break;
        case 5:
            width -= 13;
            NG_PrintPad(putc, out, width, !left, 0);
            count += (!left && width > 0) ? width : 0;
            p = VA_ARG(ap, char *);
            ngSPrintf(buf, rawPrintEthFormat, (unsigned char)p[0], (unsigned char)p[1],
                        (unsigned char)p[2], (unsigned char)p[3],
                        (unsigned char)p[4], (unsigned char)p[5]);
            p = buf;
            break;
        case 6:
          {
            unsigned long ip;

            ip = VA_ARG(ap, unsigned long);
            ngSPrintf(buf, rawPrintIpFormat, ((unsigned char *)&ip)[0],
                        ((unsigned char *)&ip)[1], ((unsigned char *)&ip)[2],
                        ((unsigned char *)&ip)[3]);
            p = buf;
            break;
          }
        case 2:
            if (lng)
                v = VA_ARG(ap, unsigned long);
            else
                v = VA_ARG(ap, unsigned int);
            if (sign) {
                /* SHC's long and int are both 32 bits, so both arms are the same
                   sign bit; the original tests lng anyway. An SDK bug: %d of -2147483648 gives -0. */
                sign = v >= (lng ? 0x80000000UL : 0x80000000U);
                if (sign) {
                    v = -v;
                    if (!lng)
                        v &= 0x7fffffffUL;
                }
            }
            p = buf + sizeof(buf);
            *--p = '\0';
            do {
                *--p = NG_DigitToChar(v % base, c);
                v /= base;
            } while (v > 0);
            if (sign)
                *--p = '-';
            break;
        }
        {
            char *q;
            for (q = p; *q++; )
                width--;
        }
        NG_PrintPad(putc, out, width, !left, zero);
        count += (!left && width > 0) ? width : 0;
        while (*p) {
            if (putc)
                putc(*p, out);
            else
                *(*out)++ = *p;
            p++;
            count++;
        }
        NG_PrintPad(putc, out, width, left, 0);
        count += (left && width > 0) ? width : 0;
        break;
        default:
            if (putc)
                putc(c, out);
            else
                *(*out)++ = c;
            count++;
            break;
        }
    }
}
