/* Hitachi SH C runtime (sh4nlfzn). Scan engine under sscanf: the entry, the integer, float and set readers and
   the input steps. */

/* SHC's va_arg(ap, char *), modelled on the project's VA_START */
#define VA_ARG_PTR(ap) \
    (*(char **)((ap) = ((unsigned long)((ap) + 4) & 3) ? (ap) + 8 : (ap) + 4, \
                ((unsigned long)((ap) - 4) & 3) ? (ap) - 8 : (ap) - 4))

#define C_UPPER 0x01
#define C_LOWER 0x02
#define C_DIGIT 0x04
#define C_WHITE 0x40

#define F_UNLIMITED 1
#define F_OVERFLOW 2
#define F_STREAM 4
#define F_STOP 8
#define F_STRING_END 16

typedef struct {
    unsigned char *bufptr;
    long bufcnt;
    unsigned char *bufbase;
    long buflen;
    char ioflag1;
} FILE_;

struct scan_state {
    union {
        char c;
        unsigned char u;
    } cur;
    char length;
    char conv;
    char flags;
    union {
        const char *text;
        FILE_ *fp;
    } in;
    unsigned int count;
    int width;
    int (*read)(FILE_ *);
};

extern volatile int errno;
extern const unsigned char _ctype[];
float _stf(int sign, const char *digits, int exp, char range);

static int Scanf_ReadInteger(int radix, void *dst, struct scan_state *st);
static int Scanf_ReadFloat(char conv, void *dst, struct scan_state *st);
static int Scanf_ReadSet(const char **fmt, char *dst, struct scan_state *st);
static void Scanf_GetChar(struct scan_state *st);
static void Scanf_UngetChar(struct scan_state *st);

#define AVAIL(st) (((st)->flags & F_UNLIMITED) || (st)->width > 0)
#define LOWER(st) ((_ctype[(st)->cur.u] & C_UPPER) ? (st)->cur.c + 32 : (st)->cur.c)

int _fmtin(int mode, int (*read)(FILE_ *), const void *input,
                const char *fmt_in, char *ap)
{
    struct scan_state storage;
    struct scan_state *st = &storage;
    int saved_width;
    const char *fmt;
    int radix;
    int n;
    char *dst;

    saved_width = 0;
    fmt = 0;
    st->cur.c = 0;
    st->flags = 0;
    st->length = 0;
    st->conv = 0;
    st->in.text = 0;
    st->count = 0;
    if (!mode) {
        if (!input) {
            errno = 0x452;
            return -1;
        }
        if (!(((const FILE_ *)input)->ioflag1 & 7)) {
            errno = 0x514;
            return -1;
        }
        if (!(((const FILE_ *)input)->ioflag1 & 4) &&
            (((const FILE_ *)input)->ioflag1 & 2)) {
            errno = 0x516;
            return -1;
        }
        st->read = read;
    }
    st->cur.c = 0;
    st->in.text = input;
    fmt = fmt_in;
    st->flags = 0;
    st->count = 0;
    n = 0;
    if (!mode)
        st->flags |= F_STREAM;
    Scanf_GetChar(st);
    if (st->cur.c == -1)
        n = -1;
    while (*fmt && st->cur.c != -1 && !(st->flags & F_STOP)) {
        if (*fmt == ' ' || *fmt == '\t' || *fmt == '\n') {
            while (*fmt == ' ' || *fmt == '\t' || *fmt == '\n')
                ++fmt;
            while (_ctype[st->cur.u] & C_WHITE)
                Scanf_GetChar(st);
        } else if (*fmt != '%') {
            if (*fmt != st->cur.c) {
                st->flags |= F_STOP;
                errno = 0x518;
            } else {
                ++fmt;
                Scanf_GetChar(st);
            }
        } else {
            ++fmt;
            switch (*fmt) {
            case '*':
                ++fmt;
                /* fall through */
            case '%':
                dst = 0;
                break;
            default:
                dst = VA_ARG_PTR(ap);
                break;
            }
            st->width = 0;
            if (_ctype[(unsigned char)*fmt] & C_DIGIT) {
                st->flags &= ~F_UNLIMITED;
                while (_ctype[(unsigned char)*fmt] & C_DIGIT) {
                    int d = *fmt - '0';
                    if ((512 - d) / 10 >= st->width)
                        st->width = st->width * 10 + d;
                    else {
                        st->flags |= F_STOP;
                        errno = 0x518;
                    }
                    ++fmt;
                }
                saved_width = st->width;
            } else
                st->flags |= F_UNLIMITED;
            st->length = *fmt;
            if (st->length == 'h' || st->length == 'l' || st->length == 'L')
                ++fmt;
            else
                st->length = ' ';
            if (*fmt != 'c' && *fmt != '[' && *fmt != 'n') {
                while (_ctype[st->cur.u] & C_WHITE)
                    Scanf_GetChar(st);
            }
            st->width = saved_width;
            switch (*fmt) {
            case 'd':
            case 'u':
            case 'i':
            case 'o':
            case 'x':
            case 'X':
                st->conv = *fmt;
                if (*fmt == 'd' || *fmt == 'u')
                    radix = 10;
                if (*fmt == 'i')
                    radix = 0;
                if (*fmt == 'o')
                    radix = 8;
                if (*fmt == 'x' || *fmt == 'X')
                    radix = 16;
                if (Scanf_ReadInteger(radix, dst, st))
                    st->flags |= F_STOP;
                break;
            case 's':
                st->flags &= ~F_STRING_END;
                if (st->cur.c == -1)
                    st->flags |= F_STOP;
                while (AVAIL(st) && st->cur.c != -1 && !(st->flags & F_STRING_END)) {
                    if (!(st->flags & F_UNLIMITED)) {
                        while (st->width > 0 && st->cur.c != -1) {
                            if (dst)
                                *dst++ = st->cur.c;
                            Scanf_GetChar(st);
                        }
                    } else {
                        while (st->cur.c != -1 && st->cur.c != ' ' &&
                               st->cur.c != '\n' && st->cur.c != '\t') {
                            if (dst)
                                *dst++ = st->cur.c;
                            Scanf_GetChar(st);
                        }
                        st->flags |= F_STRING_END;
                    }
                }
                if (dst)
                    *dst = 0;
                break;
            case 'c':
                if (st->flags & F_UNLIMITED)
                    st->width = 1;
                if (st->cur.c == -1)
                    st->flags |= F_STOP;
                while (st->width > 0 && st->cur.c != -1) {
                    if (dst)
                        *dst++ = st->cur.c;
                    Scanf_GetChar(st);
                }
                break;
            case 'e':
            case 'E':
            case 'f':
            case 'g':
            case 'G':
                if (Scanf_ReadFloat(*fmt, dst, st))
                    st->flags |= F_STOP;
                break;
            case 'p':
                if (Scanf_ReadInteger(16, dst, st))
                    st->flags |= F_STOP;
                break;
            case 'n':
                if (dst)
                    *(int *)dst = st->count;
                break;
            case '[':
                if (Scanf_ReadSet(&fmt, dst, st))
                    st->flags |= F_STOP;
                break;
            case '%':
                if (st->cur.c != '%') {
                    st->flags |= F_STOP;
                    errno = 0x518;
                } else
                    Scanf_GetChar(st);
                break;
            default:
                errno = 0x518;
                st->flags |= F_STOP;
                break;
            }
            if (!(st->flags & F_STOP) && *fmt != 'n' && dst)
                ++n;
            ++fmt;
        }
    }
    if (st->cur.c != -1)
        Scanf_UngetChar(st);
    return n;
}

static int Scanf_ReadInteger(int radix, void *dst, struct scan_state *st)
{
    unsigned long result;
    unsigned long acc;
    unsigned char digit;
    char last;
    int sign = 1;
    int matched;

    matched = result = 0;
    if (st->length == 'L') {
        errno = 0x518;
        return -1;
    }
    if (AVAIL(st) && (st->cur.c == '+' || st->cur.c == '-')) {
        if (st->cur.c == '-')
            sign = -1;
        Scanf_GetChar(st);
    }
    if (!radix) {
        if (AVAIL(st) && st->cur.c == '0') {
            Scanf_GetChar(st);
            if (AVAIL(st) && LOWER(st) == 'x') {
                Scanf_GetChar(st);
                radix = 16;
            } else {
                radix = 8;
                matched = 1;
            }
        } else
            radix = 10;
    } else if (radix == 16) {
        if (AVAIL(st) && st->cur.c == '0') {
            Scanf_GetChar(st);
            if (AVAIL(st) && LOWER(st) == 'x')
                Scanf_GetChar(st);
            else
                matched = 1;
        }
    }
    last = radix > 10 ? 'a' - 11 + radix : '0' - 1 + radix;
    if (AVAIL(st) && (_ctype[st->cur.u] & (C_UPPER | C_LOWER | C_DIGIT)) &&
        LOWER(st) <= last) {
        matched = 1;
        while (AVAIL(st) && st->cur.c == '0')
            Scanf_GetChar(st);
        st->flags &= ~F_OVERFLOW;
        acc = 0;
        while (AVAIL(st) && (_ctype[st->cur.u] & (C_UPPER | C_LOWER | C_DIGIT)) &&
               LOWER(st) <= last) {
            if (!(st->flags & F_OVERFLOW)) {
                if (_ctype[st->cur.u] & C_DIGIT)
                    digit = st->cur.c - '0';
                else
                    digit = ((_ctype[st->cur.c & 0xff] & C_UPPER) ? st->cur.c + 32 : st->cur.c)
                        - 'a' + 10;
                switch (st->length) {
                case 'h':
                    if (acc > (65535UL - digit) / radix) {
                        st->flags |= F_OVERFLOW;
                        switch (st->conv) {
                        case 'd':
                        case 'i':
                            if (sign == 1)
                                result = 32767;
                            else
                                result = (unsigned long)-32768L;
                            break;
                        case 'x':
                        case 'X':
                        case 'o':
                        case 'u':
                            result = 65535;
                        }
                    } else
                        acc = acc * radix + digit;
                    break;
                case 'l':
                    if (acc > (0xffffffffUL - digit) / radix) {
                        st->flags |= F_OVERFLOW;
                        switch (st->conv) {
                        case 'd':
                        case 'i':
                            if (sign == 1)
                                result = 0x7fffffffUL;
                            else
                                result = 0x80000000UL;
                            break;
                        case 'x':
                        case 'X':
                        case 'o':
                        case 'u':
                            result = 0xffffffffUL;
                        }
                    } else
                        acc = acc * radix + digit;
                    break;
                case ' ':
                    if (acc > (0xffffffffU - digit) / radix) {
                        st->flags |= F_OVERFLOW;
                        switch (st->conv) {
                        case 'd':
                        case 'i':
                            if (sign == 1)
                                result = 0x7fffffffUL;
                            else
                                result = 0x80000000UL;
                            break;
                        case 'x':
                        case 'X':
                        case 'o':
                        case 'u':
                            result = 0xffffffffU;
                        }
                    } else
                        acc = acc * radix + digit;
                    break;
                }
            }
            Scanf_GetChar(st);
        }
        if (!(st->flags & F_OVERFLOW)) {
            if (sign == 1)
                result = acc;
            else
                result = -acc;
        } else
            errno = 0x44c;
    }
    if (matched == 1) {
        if (AVAIL(st) && LOWER(st) == 'u') {
            Scanf_GetChar(st);
            if (AVAIL(st) && LOWER(st) == 'l')
                Scanf_GetChar(st);
        } else if (AVAIL(st) && LOWER(st) == 'l') {
            Scanf_GetChar(st);
            if (AVAIL(st) && LOWER(st) == 'u')
                Scanf_GetChar(st);
        }
    }
    if (dst) {
        switch (st->length) {
        case 'h':
            *(short *)dst = result;
            break;
        case 'l':
            *(long *)dst = result;
            break;
        default:
            *(int *)dst = result;
        }
    }
    if (matched)
        return 0;
    return 1;
}

static int Scanf_ReadFloat(char conv, void *dst, struct scan_state *st)
{
    char digits[17];
    char edigits[3];
    unsigned char zero[8];
    union {
        unsigned long w[2];
        struct {
            unsigned long pad;
            char range;
        } s;
    } wide;
    struct {
        union {
            unsigned long bits;
            float f;
        } inf;
        int range;
    } lim;
    float conv_f;
    char *res;
    int nd;
    unsigned int before;
    int ne;
    int sign;
    int esign;
    int matched;
    int exp;
    int i;
    unsigned char *clr;
    unsigned long *w;

    (void)conv;
    clr = zero;
    do {
        *clr = 0;
        clr++;
    } while (clr < zero + 8);
    w = wide.w;
    w[0] = 0;
    w[1] = 2047UL << 20;
    {
        unsigned long *p = &lim.inf.bits;

        *p = 255UL << 23;
    }
    nd = 0;
    ne = 0;
    sign = 1;
    esign = 1;
    before = 0;
    lim.range = 0;
    matched = 0;
    if (AVAIL(st) && (st->cur.c == '+' || st->cur.c == '-')) {
        if (st->cur.c == '-')
            sign = -1;
        Scanf_GetChar(st);
    }
    while (AVAIL(st) && st->cur.c == '0') {
        matched = 1;
        Scanf_GetChar(st);
    }
    while (AVAIL(st) && (_ctype[st->cur.u] & C_DIGIT)) {
        matched = 1;
        if (nd < 17)
            digits[nd++] = st->cur.c;
        else
            errno = 0x4b2;
        Scanf_GetChar(st);
        ++before;
    }
    if (AVAIL(st) && st->cur.c == '.') {
        Scanf_GetChar(st);
        if (!nd) {
            while (AVAIL(st) && st->cur.c == '0') {
                matched = 1;
                Scanf_GetChar(st);
                --before;
            }
        }
        while (AVAIL(st) && (_ctype[st->cur.u] & C_DIGIT)) {
            matched = 1;
            if (nd < 17)
                digits[nd++] = st->cur.c;
            else
                errno = 0x4b2;
            Scanf_GetChar(st);
        }
    }
    if (!nd) {
        res = (char *)zero;
        if (matched == 1) {
            if (AVAIL(st) && LOWER(st) == 'e') {
                Scanf_GetChar(st);
                if (AVAIL(st) && (st->cur.c == '+' || st->cur.c == '-'))
                    Scanf_GetChar(st);
                while (AVAIL(st) && (_ctype[st->cur.u] & C_DIGIT))
                    Scanf_GetChar(st);
            }
        }
        if (AVAIL(st) && (LOWER(st) == 'f' || LOWER(st) == 'l'))
            Scanf_GetChar(st);
        goto store;
    }
    if (AVAIL(st) && LOWER(st) == 'e') {
        Scanf_GetChar(st);
        if (AVAIL(st) && (st->cur.c == '+' || st->cur.c == '-')) {
            if (st->cur.c == '-')
                esign = -1;
            Scanf_GetChar(st);
        }
        while (AVAIL(st) && st->cur.c == '0')
            Scanf_GetChar(st);
        while (AVAIL(st) && (_ctype[st->cur.u] & C_DIGIT)) {
            if (ne < 3)
                edigits[ne++] = st->cur.c;
            else {
                errno = 0x4b4;
                lim.range = esign;
            }
            Scanf_GetChar(st);
        }
    }
    if (AVAIL(st) && (LOWER(st) == 'f' || LOWER(st) == 'l')) {
        if (((_ctype[st->cur.c & 0xff] & C_UPPER) ? st->cur.c + 32 : st->cur.c) == 'l')
            wide.s.range = 3;
        else
            wide.s.range = 1;
        Scanf_GetChar(st);
    } else
        wide.s.range = 2;
    if (!lim.range) {
        while (nd < 17)
            digits[nd++] = '0';
        exp = 0;
        for (i = 0; i < ne; ++i)
            exp = exp * 10 + edigits[i] - '0';
        if (esign == -1)
            exp = -exp;
        exp += before - 1;
        if (exp >= 1000) {
            errno = 0x4b6;
            lim.range = 1;
        } else if (exp <= -1000) {
            errno = 0x4b6;
            lim.range = -1;
        }
    }
    switch (lim.range) {
    case 1:
        switch (st->length) {
        default:
            res = (char *)&lim;
            break;
        }
        if (sign == -1)
            res[7] |= 0x80;
        break;
    case -1:
        res = (char *)zero;
        if (sign == -1)
            res[7] |= 0x80;
        break;
    case 0:
        switch (st->length) {
        default:
            conv_f = _stf(sign, digits, exp, wide.s.range);
            res = (char *)&conv_f;
            break;
        }
        break;
    }
store:
    if (dst) {
        if (st->length == 'L')
            *(long double *)dst = *(float *)res;
        else if (st->length == 'l')
            *(double *)dst = *(float *)res;
        else
            *(float *)dst = *(float *)res;
    }
    return !matched;
}

static int Scanf_ReadSet(const char **fmt, char *dst, struct scan_state *st)
{
    const char *begin;
    const char *p;
    char invert;

    ++*fmt;
    if (**fmt == '^') {
        invert = 1;
        ++*fmt;
    } else
        invert = 0;
    begin = *fmt;
    while (**fmt != ']' && **fmt != '\0')
        ++*fmt;
    if (**fmt == '\0') {
        errno = 0x518;
        return 1;
    }
    if (st->cur.c == -1)
        return 1;
    while (AVAIL(st) && st->cur.c != -1) {
        for (p = begin; p < *fmt; ++p) {
            if (st->cur.c == *p)
                break;
        }
        if (invert == 0) {
            if (p >= *fmt)
                break;
        } else if (p < *fmt)
            break;
        if (dst)
            *dst++ = st->cur.c;
        Scanf_GetChar(st);
    }
    if (dst)
        *dst = 0;
    return 0;
}

static void Scanf_GetChar(struct scan_state *st)
{
    if (!(st->flags & F_STREAM)) {
        if (!(st->cur.c = *st->in.text++))
            st->cur.c = -1;
    } else
        st->cur.c = st->read(st->in.fp);
    if (st->cur.c != -1) {
        ++st->count;
        st->width = (unsigned int)st->width - 1;
    }
}

static void Scanf_UngetChar(struct scan_state *st)
{
    if (!(st->flags & F_STREAM))
        --st->in.text;
    else {
        ++st->in.fp->bufcnt;
        --st->in.fp->bufptr;
    }
}
