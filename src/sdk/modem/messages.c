/* modem.lib messages.obj: AT result texts and how they go to the terminal. */
extern unsigned char Sregisters[80];
extern unsigned char BMRregisters[33];
extern unsigned char S4_MASK;
extern unsigned char SS22;
extern unsigned char speed_of_dce;
extern unsigned char speed_of_AT;
extern unsigned char format_of_AT;

#define SREG(n) (*(unsigned char *)(Sregisters + (n)))
#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
/* format_of_AT values that set bit 7 for parity */
#define FORMAT_7EVEN 12
#define FORMAT_7ODD 13
#define FORMAT_7MARK 40
#define strcpy _builtin_strcpy

int sprintf(char *out, const char *format, ...);
char *strcpy(char *to, const char *from);
unsigned long strlen(const char *text);

unsigned char _dp_get_tx_bit_rate__Fv(void);
char _vxd_dte_tx_cmd_byte__FUc(unsigned char c);
unsigned char _dte_speed_restriction__FUc(unsigned char speed);
void _convert_value_to_ascii__FUlUcT2Pc(unsigned long value, unsigned char base, unsigned char width, char *out);
void _set_dte_for_message__Fv(void);

void _add_bis_secur__FPPc(char **out);
unsigned char _get_dte_spd_mess__Fv(void);
void _message_byte_to_dte__FUc(unsigned char c);
void _parity_adjust__FPUc(unsigned char *c);
void _send_message__FPc(const char *text);
void _send_message_in_current_mode__FPc(const char *text);
void _send_coded_message__FUcPc(unsigned char code, const char *text);
void _send_cr_lf__Fv(void);
unsigned long _ConvertTCISpeedToBps__FUc(unsigned char speed);
static void AddMnpClass(char **out);

/* the result texts by result number */
#define TEXTS \
    T(0, 4, "OK") T(1, 8, "CONNECT") T(2, 8, "RING") T(3, 12, "NO CARRIER") T(4, 8, "ERROR") \
    T(5, 16, "CONNECT 1200") T(6, 12, "NO DIALTONE") T(7, 8, "BUSY") T(8, 12, "NO ANSWER") \
    T(9, 12, "CONNECT 600") T(10, 16, "CONNECT 2400") T(11, 16, "CONNECT 4800") \
    T(12, 16, "CONNECT 9600") T(13, 16, "CONNECT 14400") T(14, 16, "CONNECT 19200") \
    T(15, 16, "CONNECT 38400") T(16, 16, "CONNECT 57600") T(17, 16, "CONNECT 115200") \
    T(18, 8, "RINGING") T(19, 16, "CONNECT 230400") T(20, 16, "CONNECT 48000") \
    T(21, 16, "CONNECT 64000") T(22, 12, "CONNECT 300") T(23, 16, "CARRIER 50000") \
    T(24, 16, "CONNECT 460800") T(25, 16, "CONNECT 691200") T(26, 16, "CONNECT 921600") \
    T(27, 16, "CONNECT 56000") T(28, 16, "CARRIER 52000") T(29, 16, "CARRIER 54000") \
    T(30, 16, "CARRIER 38400") T(31, 16, "CARRIER 48000") T(32, 16, "CARRIER 56000") \
    T(33, 16, "CARRIER 57600") T(34, 16, "CARRIER 64000") T(35, 16, "CARRIER 32000") \
    T(36, 16, "CARRIER 34000") T(37, 16, "CARRIER 36000") T(38, 16, "CARRIER 38000") \
    T(39, 16, "CARRIER 40000") T(40, 12, "CARRIER 300") T(41, 12, "CARRIER 600") \
    T(42, 16, "CARRIER 3600") T(43, 16, "CARRIER 42000") T(44, 16, "CARRIER 44000") \
    T(45, 16, "CARRIER 46000") T(46, 16, "CARRIER 1200") T(47, 16, "CARRIER 2400") \
    T(48, 16, "CARRIER 4800") T(49, 16, "CARRIER 7200") T(50, 16, "CARRIER 9600") \
    T(51, 16, "CARRIER 12000") T(52, 16, "CARRIER 14400") T(53, 16, "CARRIER 16800") \
    T(54, 16, "CARRIER 19200") T(55, 16, "CARRIER 21600") T(56, 16, "CARRIER 24000") \
    T(57, 16, "CARRIER 26400") T(58, 16, "CARRIER 28800") T(59, 16, "CONNECT 16800") \
    T(60, 16, "CONNECT 7200") T(61, 16, "CONNECT 12000") T(62, 20, "CONNECT 75TX/1200RX") \
    T(63, 20, "CONNECT 1200TX/75RX") T(64, 20, "CARRIER 75TX/1200RX") \
    T(65, 20, "CARRIER 1200TX/75RX") T(66, 16, "CONNECT 21600") T(67, 16, "CONNECT 24000") \
    T(68, 16, "CONNECT 26400") T(69, 16, "CONNECT 28800") T(70, 16, "PROTOCOL: NONE") \
    T(71, 16, "CONNECT 32000") T(72, 16, "CONNECT 34000") T(73, 16, "CONNECT 31200") \
    T(74, 16, "CONNECT 33600") T(75, 16, "CONNECT 36000") T(76, 16, "CONNECT 38000") \
    T(77, 16, "PROTOCOL: V42") T(78, 16, "CONNECT 40000") T(79, 20, "PROTOCOL: MNP REL") \
    T(80, 16, "CONNECT 42000") T(81, 16, "CONNECT 44000") T(82, 16, "PROTOCOL: X.25") \
    T(83, 16, "PROTOCOL: V.120") T(84, 16, "PROTOCOL: V.110") T(85, 16, "CARRIER 31200") \
    T(86, 16, "CARRIER 33600") T(87, 16, "PROTOCOL: PPP") T(88, 16, "PROTOCOL: MLPPP") \
    T(89, 16, "CONNECT 46000") T(90, 20, "AUTOLOGON FAILED ") \
    T(91, 28, "PROTOCOL: V.120 COMPRESSION") T(92, 16, "PROTOCOL: X.75") \
    T(93, 16, "CONNECT 50000") T(94, 16, "CONNECT 52000") T(95, 16, "CONNECT 54000") \
    T(96, 16, "CONNECT 128000") T(97, 12, "TEST FAILED") T(98, 12, "TEST PASSED") \
    T(99, 16, "CIRCUIT BUSY") T(100, 16, "PROTOCOL: HDLC") T(101, 16, "CARRIER 112000") \
    T(102, 16, "CARRIER 128000") T(103, 16, "PROTOCOL: PIAFS") T(104, 16, "CONNECT 28000") \
    T(105, 16, "CONNECT 29333") T(106, 16, "CONNECT 30666") T(107, 16, "CONNECT 33333") \
    T(108, 16, "CONNECT 34666") T(109, 16, "CONNECT 37333") T(110, 16, "CONNECT 38666") \
    T(111, 16, "CONNECT 41333") T(112, 16, "CONNECT 42666") T(113, 16, "CONNECT 45333") \
    T(114, 16, "CONNECT 46666") T(115, 16, "CONNECT 49333") T(116, 16, "CONNECT 50666") \
    T(117, 16, "CONNECT 53333") T(118, 16, "CONNECT 54666") T(119, 16, "CARRIER 28000") \
    T(120, 16, "CARRIER 29333") T(121, 16, "CARRIER 30666") T(122, 16, "CARRIER 33333") \
    T(123, 16, "CARRIER 34666") T(124, 16, "CARRIER 37333") T(125, 16, "CARRIER 38666") \
    T(126, 16, "CARRIER 41333") T(127, 16, "CARRIER 42666") T(128, 16, "CARRIER 45333") \
    T(129, 16, "CARRIER 46666") T(130, 16, "CARRIER 49333") T(131, 16, "CARRIER 50666") \
    T(132, 16, "CARRIER 53333") T(133, 16, "CARRIER 54666")

/* one record keeps the texts after the tables; each text is padded to a multiple of four bytes */
#define T(n, width, text) char t##n[width];
struct ResultTexts { TEXTS };
#undef T
static const struct ResultTexts resultTexts;

#define T(n, width, text) resultTexts.t##n,
const char *const CodedMessages[134] = { TEXTS };
#undef T

/* line rates by TCI speed number */
static const unsigned long tciBps[60] = {
    75, 300, 1200, 2400, 4800, 7200, 9600, 12000, 14400, 16800, 19200, 21600, 24000, 26400, 28000,
    28800, 29333, 30666, 31200, 32000, 33333, 33600, 34000, 34666, 36000, 37333, 38000, 38400,
    38666, 40000, 41333, 42000, 42666, 44000, 45333, 46000, 46666, 48000, 49333, 50000, 50666,
    52000, 53333, 54000, 54666, 56000, 57600, 64000, 72000, 76800, 96000, 115200, 128000, 230400,
    460800, 460800, 691200, 691200, 691200, 921600
};

#define T(n, width, text) text,
static const struct ResultTexts resultTexts = { TEXTS };
#undef T
static const char decimal[4] = "%d";
static const char bpsUnit[] = " BPS";

/* TCI speeds 2 to 26 and 28 to 45: R(speed, CONNECT result, CARRIER result) */
#define LOW_RATES \
    R(2, 5, 46) R(3, 10, 47) R(4, 11, 48) R(5, 60, 49) R(6, 12, 50) R(7, 61, 51) R(8, 13, 52) \
    R(9, 59, 53) R(10, 14, 54) R(11, 66, 55) R(12, 67, 56) R(13, 68, 57) R(14, 104, 119) \
    R(15, 69, 58) R(16, 105, 120) R(17, 106, 121) R(18, 73, 85) R(19, 71, 35) R(20, 107, 122) \
    R(21, 74, 86) R(22, 72, 36) R(23, 108, 123) R(24, 75, 37) R(25, 109, 124) R(26, 76, 38)
#define HIGH_RATES \
    R(28, 110, 125) R(29, 78, 39) R(30, 111, 126) R(31, 80, 43) R(32, 112, 127) R(33, 81, 44) \
    R(34, 113, 128) R(35, 89, 45) R(36, 114, 129) R(37, 20, 31) R(38, 115, 130) R(39, 93, 23) \
    R(40, 116, 131) R(41, 94, 28) R(42, 117, 132) R(43, 95, 29) R(44, 118, 133) R(45, 27, 32)

void _send_connect_message__Fv(void)
{
    unsigned char code;
    char line[60];
    char digits[12];
    char *out;
    const char *in;
    unsigned char rate;

    if (!(SS22 & 0x40)) {
        _send_coded_message__FUcPc(1, 0);
        return;
    }
    switch (speed_of_dce) {
    case 0:
        /* V.23: the caller sends at 75 bit/s */
        if (SREG(14) & 0x80)
            code = 62;
        else
            code = 63;
        break;
    case 1:
        code = 1;
        break;
#define R(speed, connect, carrier) case speed: code = connect; break;
    LOW_RATES
    HIGH_RATES
#undef R
    default:
        code = 1;
    }
    if ((BMR(32) & 0x40) || (BMR(10) & 0x10)) {
        _send_coded_message__FUcPc(code, 0);
        return;
    }
    out = line;
    if (!(SREG(24) & 0x40)) {
        /* W1: the protocol result goes before the CONNECT result */
        if (SREG(24) & 0x20) {
            if (BMR(27) & 0x80) {
                in = CodedMessages[77];
                while (*in != 0)
                    *out++ = *in++;
                _add_bis_secur__FPPc(&out);
                *out = 0;
                _send_coded_message__FUcPc(77, line);
            } else if (BMR(29) & 0x20) {
                in = CodedMessages[79];
                while (*in != 0)
                    *out++ = *in++;
                AddMnpClass(&out);
                *out = 0;
                _send_coded_message__FUcPc(79, line);
            } else {
                _send_coded_message__FUcPc(70, 0);
            }
        }
        _send_coded_message__FUcPc(_get_dte_spd_mess__Fv(), 0);
    } else {
        in = CodedMessages[code];
        while (*in != 0)
            *out++ = *in++;
        if (SREG(24) & 0x20) {
            rate = _dp_get_tx_bit_rate__Fv();
            if (rate) {
                *out++ = '/';
                sprintf(digits, decimal, (int)_ConvertTCISpeedToBps__FUc(rate));
                strcpy(out, digits);
                out += strlen(digits);
            }
        }
        if ((BMR(27) & 0x80) || (BMR(29) & 0x20)) {
            *out++ = '/';
            if (BMR(27) & 0x80) {
                *out++ = 'V';
                *out++ = '4';
                *out++ = '2';
                _add_bis_secur__FPPc(&out);
            } else {
                *out++ = 'R';
                *out++ = 'E';
                *out++ = 'L';
                *out++ = ' ';
                AddMnpClass(&out);
            }
        }
        *out = 0;
        _send_coded_message__FUcPc(code, line);
    }
}

void _add_bis_secur__FPPc(char **out)
{
    if (BMR(29) & 0x80) {
        *(*out)++ = 'B';
        *(*out)++ = 'I';
        *(*out)++ = 'S';
    }
}

static void AddMnpClass(char **out)
{
    if (!(BMR(29) & 1)) {
        *(*out)++ = ' ';
        *(*out)++ = SREG(44) + '0';
    }
    if (BMR(29) & 1) {
        *(*out)++ = ' ';
        *(*out)++ = '-';
        *(*out)++ = ' ';
        *(*out)++ = 'V';
        *(*out)++ = '4';
        *(*out)++ = '2';
        *(*out)++ = 'B';
        *(*out)++ = 'I';
        *(*out)++ = 'S';
    }
}

unsigned char _get_dte_spd_mess__Fv(void)
{
    unsigned char speed;

    if ((SREG(24) & 0x80) && !(BMR(10) & 0x10))
        speed = speed_of_AT;
    else
        speed = _dte_speed_restriction__FUc(speed_of_dce);
    switch (speed) {
    case 1:
        break;
#define R(speed, connect, carrier) case speed: return connect;
    LOW_RATES
    case 27: return 15;
    HIGH_RATES
#undef R
    case 46: return 16;
    case 47: return 21;
    case 51: return 17;
    case 52: return 96;
    case 53: return 19;
    case 54: return 24;
    case 56: return 25;
    case 59: return 26;
    }
    return 1;
}

void _send_carrier_message__Fv(void)
{
    unsigned char code;

    if (!(SS22 & 0x40) || !(SREG(24) & 0x20) || (SREG(24) & 0x40) || (BMR(32) & 0x40) || (BMR(10) & 0x10))
        return;
    switch (speed_of_dce) {
    case 0:
        if (SREG(14) & 0x80)
            code = 64;
        else
            code = 65;
        break;
    case 1:
        code = 40;
        break;
#define R(speed, connect, carrier) case speed: code = carrier; break;
    LOW_RATES
    HIGH_RATES
#undef R
    default:
        code = 47;
        break;
    }
    _send_coded_message__FUcPc(code, 0);
}

void _message_byte_to_dte__FUc(unsigned char c)
{
    _parity_adjust__FPUc(&c);
    _vxd_dte_tx_cmd_byte__FUc(c);
}

void _parity_adjust__FPUc(unsigned char *c)
{
    unsigned char bits = *c;
    unsigned char ones = 0;

    if (bits & 0x01) ones++;
    if (bits & 0x02) ones++;
    if (bits & 0x04) ones++;
    if (bits & 0x08) ones++;
    if (bits & 0x10) ones++;
    if (bits & 0x20) ones++;
    if (bits & 0x40) ones++;
    if (bits & 0x80) ones++;
    ones &= 1;
    switch (format_of_AT) {
    case FORMAT_7EVEN:
        if (ones)
            *c |= 0x80;
        break;
    case FORMAT_7ODD:
        if (!ones)
            *c |= 0x80;
        break;
    case FORMAT_7MARK:
        *c |= 0x80;
        break;
    }
}

void _send_message__FPc(const char *text)
{
    _set_dte_for_message__Fv();
    while (*text)
        _message_byte_to_dte__FUc(*text++);
}

void _send_message_in_current_mode__FPc(const char *text)
{
    while (*text)
        _message_byte_to_dte__FUc(*text++);
}

void _send_coded_message__FUcPc(unsigned char code, const char *text)
{
    char digits[4];
    unsigned char width;

    if (SREG(14) & 0x04)
        return;
    /* Q2: no results for a call this side answers */
    if ((SREG(14) & 0x10) && ((BMR(10) & 0x40) || (!(SREG(14) & 0x80) && (BMR(6) & 0x08)))) {
        BMR(10) &= ~0x40;
        return;
    }
    _set_dte_for_message__Fv();
    if (!text)
        text = CodedMessages[code];
    BMR(8) |= 1;
    if (!(SREG(14) & 0x08)) {
        width = 1;
        /* the SDK tests > 9 first, so codes above 99 also get width 2 */
        if (code > 9)
            width = 2;
        else if (code > 99)
            width = 3;
        _convert_value_to_ascii__FUlUcT2Pc(code, 10, width, digits);
        _send_message__FPc(digits);
        _message_byte_to_dte__FUc(SREG(3));
    } else {
        _send_cr_lf__Fv();
        while (*text)
            _message_byte_to_dte__FUc(*text++);
        _send_cr_lf__Fv();
    }
    BMR(8) &= ~1;
}

void _send_cr_lf__Fv(void)
{
    if (!(SREG(14) & 0x04)) {
        _message_byte_to_dte__FUc(SREG(3));
        _message_byte_to_dte__FUc(S4_MASK);
    }
}

void _send_bps_message__FUc(unsigned char speed)
{
    char digits[8];

    sprintf(digits, decimal, (int)_ConvertTCISpeedToBps__FUc(speed));
    _send_message__FPc(digits);
    _send_message_in_current_mode__FPc(bpsUnit);
}

unsigned long _ConvertTCISpeedToBps__FUc(unsigned char speed)
{
    /* the SDK bounds by bytes, so speeds 60 to 239 read past the table */
    if (speed < sizeof(tciBps))
        return tciBps[speed];
    return 115200;
}
