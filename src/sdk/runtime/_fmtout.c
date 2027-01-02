/* Hitachi SH C runtime (sh4nlfzn). Print engine under sprintf and vsprintf. Mode 1 writes a string, mode 0 a
   stream through put. */

#define VA_ARG(ap, type) (*((ap) = ((unsigned long)((ap) + 4) & 3) ? (ap) + 8 : (ap) + 4, \
    (type *)(((unsigned long)((ap) - 4) & 3) ? (ap) - 8 : (ap) - 4)))
#define FPSCR_PR 0x80000 /* set: double precision; clear: single */
#define isdigit(c) (_ctype[(c) & 0xff] & 4)

struct fn_file {
    unsigned char *bufptr;
    long bufcnt;
    unsigned char *bufbase;
    long buflen;
    char flag;
};

struct fn_out {
    int mode;
    void *ptr;
    int count;
    int (*put)(int, struct fn_file *);
};

/* One directive. Its text goes out as three runs, each followed by its zeros: up to s1, s1 to s2, and s2 on. */
struct fn_spec {
    char flags;
    char padc;
    short s02;
    int width;
    int prec;
    int size;
    char *s1;
    char *s2;
    char *s3;
    int z1;
    int z2;
    int z3;
    int pad;
};

extern volatile int errno;
extern unsigned char _ctype[];
typedef unsigned long size_t;
size_t strlen(const char *s);
void *memcpy(void *s1, const void *s2, size_t n);
int _builtin_get_fpscr(void);
void _builtin_set_fpscr(int cr);
void _xtostr(char **ap, char *buf, int conv, struct fn_spec *sp);

void Printf_FormatInteger(long v, char *out, int conv, struct fn_spec *sp);
void Printf_Write(const char *s, int n, struct fn_out *o);
void Printf_Terminate(struct fn_out *o);
int Printf_StreamError(struct fn_out *o);

int _fmtout(int mode, int (*put)(int, struct fn_file *), void *p, const char *fmt, char *ap)
{
    struct fn_out o;
    struct fn_spec sp;
    char buf[128];
    char *bp;
    int len;
    char zero;
    char *str;
    const char *q;
    int *np;
    int d;
    int done;
    int n;
    int cr;
    struct fn_out *po = &o;
    struct fn_spec *ps = &sp;

    po->mode = 0;
    po->ptr = 0;
    po->count = 0;
    ps->flags = 0;
    ps->padc = 0;
    ps->s02 = 0;
    ps->width = 0;
    ps->prec = 0;
    ps->s1 = 0;
    ps->s2 = 0;
    ps->s3 = 0;
    ps->z1 = 0;
    ps->z2 = 0;
    ps->z3 = 0;
    ps->pad = 0;
    if (mode == 0) {
        if (p == 0) {
            errno = 0x452;
            return -1;
        }
        if (!(((struct fn_file *)p)->flag & 7)) {
            errno = 0x514;
            return -1;
        }
        if (!(((struct fn_file *)p)->flag & 4) && (((struct fn_file *)p)->flag & 1)) {
            errno = 0x516;
            return -1;
        }
        /* Inferred dead store: without it SHC gives other registers to the varargs reads. */
        if (0) {
            mode = (int)(long)put;
        }
        po->put = put;
    }
    po->mode = mode;
    po->ptr = p;
    po->count = 0;
    ps->flags = 0;
    zero = '0';
    if (Printf_StreamError(po)) {
        return -1;
    }
    /* %c and %% store through this copy of buf's address; storing to buf[0] directly changes the code. */
    bp = &buf[0];
    while (*fmt && !Printf_StreamError(po) && !(ps->flags & 1)) {
        if (*fmt == '%') {
            fmt++;
            ps->flags = 0;
            ps->s1 = buf;
            ps->s2 = buf;
            ps->s3 = 0;
            ps->z1 = 0;
            ps->z2 = 0;
            ps->z3 = 0;
            ps->pad = 0;
            while (*fmt == '-' || *fmt == '+' || *fmt == ' ' || *fmt == '#') {
                switch (*fmt) {
                case '-':
                    ps->flags |= 2;
                    break;
                case '+':
                    ps->flags |= 8;
                    break;
                case ' ':
                    if (!(ps->flags & 8)) {
                        ps->flags |= 16;
                    }
                    break;
                case '#':
                    ps->flags |= 4;
                    break;
                }
                fmt++;
            }
            ps->padc = ' ';
            if (*fmt == '0') {
                ps->padc = '0';
                fmt++;
            }
            ps->width = 0;
            if (*fmt == '*') {
                ps->width = VA_ARG(ap, int);
                if (ps->width < 0) {
                    ps->flags |= 2;
                    ps->width = -(unsigned int)ps->width;
                }
                if (ps->width > 512) {
                    ps->flags |= 1;
                    errno = 0x518;
                }
                fmt++;
            }
            if (isdigit(*fmt)) {
                ps->width = 0;
                while (isdigit(*fmt)) {
                    d = *fmt - '0';
                    if ((512 - d) / 10 >= ps->width) {
                        ps->width = (ps->width * 10) + d;
                    } else {
                        ps->flags |= 1;
                        errno = 0x518;
                    }
                    fmt++;
                }
            }
            ps->prec = -1;
            if (*fmt == '.') {
                if (*++fmt == '*') {
                    ps->prec = VA_ARG(ap, int);
                    if (ps->prec < 0) {
                        ps->prec = -1;
                    }
                    if (ps->prec > 512) {
                        ps->flags |= 1;
                        errno = 0x518;
                    }
                    fmt++;
                }
                if (isdigit(*fmt)) {
                    ps->prec = 0;
                    while (isdigit(*fmt)) {
                        d = *fmt - '0';
                        if ((512 - d) / 10 >= ps->prec) {
                            ps->prec = (ps->prec * 10) + d;
                        } else {
                            ps->flags |= 1;
                            errno = 0x518;
                        }
                        fmt++;
                    }
                }
            }
            ps->size = ' ';
            if (*fmt == 'h' || *fmt == 'l' || *fmt == 'L') {
                ps->size = (int)*fmt;
                fmt++;
            }
            switch (*fmt) {
            case 'd':
            case 'i':
            case 'o':
            case 'u':
            case 'x':
            case 'X': {
                long v;

                if (ps->size == 'l') {
                    v = VA_ARG(ap, long);
                } else if (ps->size == 'h') {
                    if (*fmt == 'u' || *fmt == 'X' || *fmt == 'x' || *fmt == 'o') {
                        v = (unsigned short)VA_ARG(ap, int);
                    } else {
                        v = (short)VA_ARG(ap, int);
                    }
                } else {
                    if (*fmt == 'u' || *fmt == 'X' || *fmt == 'x' || *fmt == 'o') {
                        v = VA_ARG(ap, unsigned int);
                    } else {
                        v = VA_ARG(ap, int);
                    }
                }
                if (ps->prec == -1) {
                    ps->prec = 1;
                }
                Printf_FormatInteger(v, buf, *fmt, ps);
                str = buf;
                len = strlen(str);
                break;
            }
            case 'f':
            case 'e':
            case 'E':
            case 'g':
            case 'G':
                _xtostr(&ap, buf, *fmt, ps);
                /* Back to single precision. */
                cr = _builtin_get_fpscr();
                cr = cr & ~FPSCR_PR;
                _builtin_set_fpscr(cr);
                str = buf;
                len = strlen(str);
                break;
            case 'c':
                *bp = VA_ARG(ap, int);
                str = buf;
                len = 1;
                ps->s2 = buf;
                ps->z2 = 0;
                ps->pad = (int)((unsigned int)ps->width - 1);
                break;
            case 's':
                str = VA_ARG(ap, char *);
                len = strlen(str);
                if (ps->prec != -1 && ps->prec < len) {
                    len = ps->prec;
                }
                ps->s2 = buf;
                ps->z2 = 0;
                ps->pad = (int)((unsigned int)ps->width - len);
                break;
            case 'p': {
                long v = (long)VA_ARG(ap, void *);

                if (ps->prec == -1) {
                    ps->prec = 1;
                }
                Printf_FormatInteger(v, buf, 'x', ps);
                str = buf;
                len = strlen(str);
                break;
            }
            case 'n':
                np = VA_ARG(ap, int *);
                *np = po->count;
                break;
            case '%':
                *bp = '%';
                str = buf;
                len = 1;
                ps->s2 = buf;
                ps->z2 = 0;
                ps->pad = (int)((unsigned int)ps->width - 1);
                break;
            default:
                errno = 0x518;
                ps->flags |= 1;
                break;
            }
            if (*fmt != 'n' && !(ps->flags & 1)) {
                if (!(ps->flags & 2) && ps->pad > 0) {
                    while (ps->pad > 0) {
                        Printf_Write(&ps->padc, 1, po);
                        ps->pad--;
                    }
                }
                if (ps->z1 == 0 && ps->z2 == 0 && ps->z3 == 0) {
                    Printf_Write(str, len, po);
                } else {
                    n = ps->s1 - str;
                    done = n;
                    if (n > 0) {
                        Printf_Write(str, n, po);
                    }
                    while (ps->z1 > 0) {
                        Printf_Write(&zero, 1, po);
                        ps->z1--;
                    }
                    n = ps->s2 - ps->s1;
                    done += n;
                    if (n > 0) {
                        Printf_Write(ps->s1, n, po);
                    }
                    while (ps->z2 > 0) {
                        Printf_Write(&zero, 1, po);
                        ps->z2--;
                    }
                    Printf_Write(ps->s2, len - done, po);
                    while (ps->z3 > 0) {
                        Printf_Write(&zero, 1, po);
                        ps->z3--;
                    }
                }
                if ((ps->flags & 2) && ps->pad > 0) {
                    while (ps->pad > 0) {
                        Printf_Write(&ps->padc, 1, po);
                        ps->pad--;
                    }
                }
            }
            fmt++;
        } else {
            for (q = fmt; *q != '\0' && *q != '%'; q++) {
            }
            Printf_Write(fmt, q - fmt, po);
            fmt = q;
        }
    }
    Printf_Terminate(po);
    return po->count;
}

/* Integer text: sign, space or 0x, then the digits. Sets s2, z2 and pad for the zeros and padding that the
   caller adds. With # and no sign or space, d, i and u leave s2 unset. */
void Printf_FormatInteger(long v, char *out, int conv, struct fn_spec *sp)
{
    char *start;
    int n;
    int len;
    int total;
    int base;
    unsigned long u;
    char tmp[12];
    int i;
    int k;

    start = out;
    *start = '\0';
    switch (conv) {
    case 'd':
    case 'i':
    case 'u':
        base = 10;
        break;
    case 'o':
        base = 8;
        break;
    case 'x':
    case 'X':
        base = 16;
        break;
    }
    if ((conv == 'd' || conv == 'i') && v < 0) {
        u = -(unsigned long)v;
    } else {
        u = v;
    }
    n = 0;
    len = 0;
    if (u == 0 && sp->prec != 0) {
        tmp[0] = '0';
        n = 1;
    } else {
        while (u > 0) {
            tmp[n] = u % base;
            if (tmp[n] <= 9) {
                tmp[n] += '0';
            } else if (conv == 'x') {
                tmp[n] += 'a' - 10;
            } else {
                tmp[n] += 'A' - 10;
            }
            u = u / base;
            n++;
        }
    }
    if (sp->flags & 4) {
        switch (conv) {
        case 'o':
            if (v != 0) {
                tmp[n++] = '0';
            }
            break;
        case 'x':
        case 'X':
            if (v != 0) {
                *out++ = '0';
                *out++ = conv;
                len = 2;
            }
            break;
        }
    }
    /* The copy loop needs its own count; reusing n changes the code. */
    k = n;
    len += n;
    if ((conv == 'd' || conv == 'i') && (sp->prec != 0 || v != 0)) {
        if (v >= 0) {
            if (sp->flags & 8) {
                len++;
                *out++ = '+';
            } else if (sp->flags & 16) {
                len++;
                *out++ = ' ';
            }
        } else {
            len++;
            *out++ = '-';
        }
    }
    if (*start == '+' || *start == '-' || *start == ' ') {
        sp->s2 = start + 1;
    } else if (sp->flags & 4) {
        switch (conv) {
        case 'X':
        case 'x':
            sp->s2 = start + 2;
            break;
        case 'o':
            sp->s2 = start + 1;
            break;
        default:
            break;
        }
    } else {
        sp->s2 = start;
    }
    if (sp->prec > len) {
        total = sp->prec;
        sp->z2 = sp->prec - len;
    } else {
        total = len;
        sp->z2 = 0;
    }
    if ((*start == '+' || *start == '-' || *start == ' ') && sp->width > total && sp->padc == '0') {
        sp->z2 += sp->width - total;
        sp->pad = 0;
    } else if (sp->width > total) {
        sp->pad = sp->width - total;
    } else {
        sp->pad = 0;
    }
    for (i = k - 1; i >= 0;) {
        *out++ = tmp[i--];
    }
    *out = '\0';
}

/* Writes n bytes and counts them. A stream stops at the first byte put refuses with -1. */
void Printf_Write(const char *s, int n, struct fn_out *o)
{
    int i;

    if (o->mode == 1) {
        memcpy(o->ptr, s, n);
        o->ptr = (char *)o->ptr + n;
        o->count += n;
    } else {
        for (i = 0; i < n; i++) {
            if (o->put(*s++, o->ptr) == -1) {
                return;
            }
            o->count++;
        }
    }
}

void Printf_Terminate(struct fn_out *o)
{
    if (o->mode == 1) {
        *(char *)o->ptr = '\0';
    }
}

int Printf_StreamError(struct fn_out *o)
{
    if (o->mode == 1) {
        return 0;
    }
    return ((struct fn_file *)o->ptr)->flag & 64;
}
