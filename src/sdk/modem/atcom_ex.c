/* modem.lib atcom_ex.obj: parsers for AT command parameters (numbers and strings). */
#ifdef __GNUC__
/* Host build only: nothing uses unusedWork, but the original object contains it. */
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif
void _send_message__FPc(char *text);

static unsigned char unusedWork[84];

static char IsDigitOf(char c, unsigned char kind);
static char IsAlnum(char c);
static unsigned long ParseNumber(char *s, unsigned char kind);

/* Returns 0 for a value, 1 for an empty field (just a comma), 2 for anything else. Only 0 sets
 * *value. Takes at most 8 digits, and leaves *cursor at the first character it didn't take. */
unsigned char _read_parameter_fv__FPUlPPcc(unsigned long *value, char **cursor, char kind)
{
    char *s;
    char digits[20];
    unsigned char n;
    unsigned char ret;

    /* the SDK checks its arguments here but does nothing on failure */
    if (!cursor || !*cursor || !value) {
    }
    s = *cursor;
    while (*s == ' ')
        s++;
    if (IsDigitOf(*s, kind)) {
        for (n = 0; IsDigitOf(*s, kind) && n < 8; n++)
            digits[n] = *s++;
        digits[n] = 0;
        while (*s == ' ')
            s++;
        if (*s == ',')
            s++;
        *value = ParseNumber(digits, kind);
        ret = 0;
    } else if (*s == ',') {
        s++;
        ret = 1;
    } else {
        ret = 2;
    }
    *cursor = s;
    return ret;
}

unsigned char _read_string__FPcPPcUc(char *out, char **cursor, unsigned char width)
{
    char *s;
    unsigned char n;
    unsigned char ret;

    if (!cursor || !*cursor || !out) {
    }
    s = *cursor;
    while (*s == ' ')
        s++;
    if (IsAlnum(*s)) {
        for (n = 0; n < width; n++) {
            if (IsAlnum(*s))
                *out = *s++;
            else
                *out = ' ';
            out++;
        }
        *out = 0;
        while (*s == ' ')
            s++;
        if (*s == ',')
            s++;
        ret = 0;
    } else if (*s == ',') {
        s++;
        ret = 1;
    } else {
        ret = 2;
    }
    *cursor = s;
    return ret;
}

static char IsDigitOf(char c, unsigned char kind)
{
    if ((kind == 'd' || kind == 'z' || kind == 'l' || kind == 'n') && c >= '0' && c <= '9')
        return 1;
    else if ((kind == 'h' || kind == 'm' || kind == 's')
             && ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F')))
        return 1;
    return 0;
}

static char IsAlnum(char c)
{
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
        return 1;
    return 0;
}

static unsigned long ParseNumber(char *s, unsigned char kind)
{
    unsigned long v;
    unsigned long hi;

    while (*s == ' ' || *s == '\t')
        s++;
    if (kind == 'd' || kind == 'z' || kind == 'l' || kind == 'n') {
        v = 0;
        while (IsDigitOf(*s, 'd'))
            v = v * 10 + *s++ - '0';
    } else if (kind == 'h' || kind == 'm' || kind == 's') {
        v = 0;
        while (IsDigitOf(*s, 'h')) {
            hi = v * 16;
            if (IsDigitOf(*s, 'd'))
                v = hi + *s++ - '0';
            else
                v = hi + *s++ - 'A' + 10;
        }
    } else {
        /* v stays unset on this path, as in the SDK */
        _send_message__FPc("invalid type of number ");
    }
    return v;
}
