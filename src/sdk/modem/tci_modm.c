/* modem.lib tci_modm.obj: takes command characters from the terminal and checks commands that follow a
   time-independent escape sequence (TIES). */
typedef struct {
    unsigned char ok, max;
} TiesLimit;

extern unsigned char Sregisters[];
/* Sregisters[49] under a name of its own: the code loads its address directly */
extern unsigned char S49_options;
extern unsigned char BMRregisters[33];
extern unsigned char last_s_used;
extern unsigned char CMD_BUF[];
extern unsigned short CMD_B_PT;
extern unsigned char S3_THEN;
extern unsigned char S4_MASK;
extern unsigned char maintain_phase;
extern char carrier_off;
extern unsigned long CMD_ECHO_TIM;
extern unsigned long dcd_timer;
extern unsigned char speed_of_AT;
extern unsigned char format_of_AT;
extern unsigned char prsc_100;
extern unsigned long TIM_208US;
extern unsigned char timer_at_4k8;
extern unsigned char ties_cmd_buff[41];
extern unsigned char ties_cmd_ptr;
extern unsigned char ties_phase;
extern unsigned char ties_s_reg;
extern unsigned char ties_upper_range;
extern const TiesLimit *ties_cmd_tbl_ptr;
extern unsigned char cmd_response_buffer[8];
extern const unsigned char S_range_min[];
extern const unsigned char S_range_max[];

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define S49 (*(volatile unsigned char *)&S49_options)
#define SREG(n) (*(unsigned char *)(Sregisters + (n)))

void _cmd_STOP_DATA__Fv(void);
void _message_byte_to_dte__FUc(unsigned char c);
void _connect__Fv(void);
void _force_o_cmd__Fv(void);
char _vxd_dte_tx_buff_empty__Fc(char wait);
char _vxd_dte_tx_cmd_byte__FUc(unsigned char c);
void _vxd_dte_set_dcd__Fc(char on);
void _vxd_dte_set_dsr__Fc(char on);
void _TCI_timer_10ms__Fv(void);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);

char _TIES_validation__FUc(unsigned char c);
char _ties_analysis__FUc(unsigned char c);
char _get_cmd_prefix__FUc(unsigned char c);
char _get_cmd_argument__FUcPUc(unsigned char c, unsigned char *num);
void _restart_TIES__Fv(void);

enum { T_OFF, T_CMD, T_LETTER, T_ARG, T_SREG, T_SVAL, T_PLUS, T_FAX, T_SPARE };

#define LINE_MAX 128
#define ECHO_DELAY 13

#define RATE_IN_S39 254
#define RATE_NONE 255

/* S23 rate bits by speed code. RATE_NONE and RATE_IN_S39 both put 6 in S23; RATE_IN_S39 also puts the rate in
   S39 bits 2 and 3, which every other code clears. */
static const unsigned char rateBits[60] = {
    6, 0, 4, 6, 8, RATE_NONE, 10, RATE_NONE, RATE_NONE, RATE_NONE,
    12, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE,
    RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, 14, RATE_NONE, RATE_NONE,
    RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE,
    RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, 2, RATE_NONE, RATE_NONE, RATE_NONE,
    RATE_NONE, RATE_IN_S39, RATE_NONE, RATE_IN_S39, RATE_IN_S39, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE, RATE_NONE
};

/* per letter A..Z: NO is not a command; TO(n) takes a number up to n, or no number if n is 0.
   Plain S is TO(0), but _ties_analysis__FUc reads its register number. */
#define NO {0, 255}
#define TO(n) {1, n}
static const TiesLimit plainCmds[26] = {
    NO, TO(1), NO, NO, TO(255), NO, NO, TO(255), TO(6), NO, NO, TO(3), TO(3),
    TO(255), TO(255), TO(0), TO(2), NO, TO(0), TO(0), NO, TO(1), TO(3), TO(7), TO(1), TO(3)
};
static const TiesLimit ampCmds[26] = {
    TO(255), TO(1), TO(1), TO(3), TO(255), NO, TO(2), NO, TO(2), TO(255), TO(20), TO(1), TO(0),
    TO(255), TO(255), TO(255), NO, TO(1), TO(1), TO(10), TO(255), TO(255), TO(3), TO(2), TO(3), NO
};
static const TiesLimit percentCmds[26] = {
    NO, TO(64), TO(255), TO(255), TO(255), NO, TO(31), NO, NO, NO, TO(15), TO(9), NO,
    NO, NO, TO(255), TO(255), TO(255), TO(255), TO(255), NO, TO(4), TO(63), NO, TO(255), NO
};
static const TiesLimit slashCmds[26] = {
    TO(3), TO(9), TO(2), NO, NO, NO, TO(255), NO, NO, TO(255), TO(5), NO, NO,
    NO, NO, NO, NO, NO, TO(255), NO, NO, TO(255), NO, NO, TO(0), TO(0)
};
static const TiesLimit starCmds[26] = {
    NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO
};
static const TiesLimit atCmds[26] = {
    NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO
};

void _TCI_got_format__FUcT1(unsigned char speed, unsigned char format)
{
    unsigned char bits;

    format_of_AT = format;
    speed_of_AT = speed;
    SREG(20) = speed;
    bits = rateBits[speed];
    if (bits == RATE_NONE) {
        bits = 6;
        SREG(39) &= ~0x0c;
    } else if (bits == RATE_IN_S39) {
        bits = 6;
        switch (speed) {
        case 51:
            SREG(39) = (SREG(39) & 0xf7) | 0x04;
            break;
        case 53:
            SREG(39) = (SREG(39) & 0xfb) | 0x08;
            break;
        case 54:
            SREG(39) |= 0x0c;
            break;
        default:
            SREG(39) &= 0xf3;
            break;
        }
    } else {
        SREG(39) &= 0xf3;
    }
    bits |= SREG(23) & 0xc1;
    if (format == 13)
        bits |= 0x20;
    else if (format == 40)
        bits |= 0x30;
    else if (format != 12)
        bits |= 0x10;
    SREG(23) = bits;
}

void _TCI_dte_rx_cmd_byte__FUc(unsigned char c)
{
    unsigned char raw;
    char echo;
    unsigned int n;
    int at;
    unsigned char *cr;
    unsigned short *pos;

    raw = c;
    if ((SREG(23) & 0x30) != 0x10 || CMD_B_PT < 2)
        c &= 0x7f;
    if (SREG(14) & 0x02) {
        if (!(BMR(32) & 0x40) || !(BMR(31) & 0x02))
            echo = 1;
        else
            echo = 0;
    } else {
        echo = 0;
    }
    if (c != S4_MASK)
        BMR(7) |= 0x08;
    /* a command is running: don't buffer what comes in, but echo it until CMD_ECHO_TIM expires */
    if (BMR(7) & 0x01) {
        if (!_timer_expired__FUl(CMD_ECHO_TIM))
            _message_byte_to_dte__FUc(c);
        return;
    }
    if (!(BMR(22) & 0x80))
        return;
    if (BMR(6) & 0x01)
        return;
    if (S49 & 0x40)
        return;
    if ((BMR(6) & 0x04) && !_TIES_validation__FUc(c))
        return;
    BMR(21) &= 0xdf;
    pos = &CMD_B_PT;
    if (!(SREG(31) & 0x80) && CMD_B_PT < 2 && c != 'a' && c != 'A') {
        if (CMD_B_PT == 0 || (c != 't' && c != 'T' && c != '/')) {
            *pos = 0;
            return;
        }
    }
    if (!(SREG(31) & 0x10) && *pos == 0 && !_vxd_dte_tx_buff_empty__Fc(0))
        return;
    n = *pos;
    if (c == SREG(5)) {
        if (BMR(32) & 0x40) {
            if (n == 0)
                return;
        } else if ((int)n <= 2) {
            return;
        }
        --*pos;
        if (echo) {
            _message_byte_to_dte__FUc(SREG(5));
            _message_byte_to_dte__FUc(' ');
            _message_byte_to_dte__FUc(SREG(5));
        }
        return;
    }
    cr = &S3_THEN;
    at = n;
    if (at >= LINE_MAX - 1) {
        if (c != *cr) {
            c = *cr;
            *pos += 2;
        }
    }
    if (c == *cr) {
        *cr = SREG(3);
        BMR(20) &= 0xf7;
        if (BMR(32) & 0x40) {
            BMR(32) |= 0x80;
        } else {
            BMR(22) &= 0x7f;
            BMR(7) |= 0x01;
            BMR(6) |= 0x40;
            if (echo)
                _setup_timer__FPUlUl(&CMD_ECHO_TIM, ECHO_DELAY);
        }
    }
    at = *pos;
    if (at > LINE_MAX)
        return;
    if (!(BMR(31) & 0x02) && !(BMR(20) & 0x20) && echo && !(BMR(6) & 0x02)) {
        if (at < 2)
            _vxd_dte_tx_cmd_byte__FUc(raw);
        else
            _message_byte_to_dte__FUc(c);
    }
    if (c >= 'a' && c <= 'z' && c != S3_THEN)
        c -= 'a' - 'A';
    if (!(BMR(32) & 0x40) && CMD_B_PT == 1) {
        if (c == 'A')
            return;
        if (c == '/') {
            BMR(22) &= 0x7f;
            BMR(7) |= 0x01;
            BMR(6) |= 0x40;
            if (echo)
                _setup_timer__FPUlUl(&CMD_ECHO_TIM, ECHO_DELAY);
        }
    }
    CMD_BUF[*pos] = c;
    ++*pos;
}

char _TIES_validation__FUc(unsigned char c)
{
    unsigned char i;

    if (!ties_phase)
        return 1;
    if ((SREG(23) & 0x30) != 0x10)
        c &= 0x7f;
    if (c >= 'a' && c <= 'z' && c != S3_THEN && c != SREG(5))
        c -= 'a' - 'A';
    if (c == SREG(5)) {
        if (ties_cmd_ptr < 2) {
            goto bad;
        } else if (ties_cmd_ptr == 2) {
            return 1;
        } else {
            --ties_cmd_ptr;
            if (ties_cmd_ptr == 2) {
                ties_phase = T_CMD;
            } else {
                /* go back to the start of the last command and parse it again */
                i = ties_cmd_ptr - 1;
                while ((ties_cmd_buff[i] >= '0' && ties_cmd_buff[i] <= '9') || ties_cmd_buff[i] == '=')
                    --i;
                if (_get_cmd_prefix__FUc(ties_cmd_buff[i - 1]))
                    --i;
                ties_phase = T_CMD;
                while (i != ties_cmd_ptr)
                    _ties_analysis__FUc(ties_cmd_buff[i++]);
            }
            return 1;
        }
    }
    if (c == ' ' || c == ',' || c > '~' || (c < ' ' && c != '\r')) {
        return 1;
    } else {
        if (c == '\r' && S3_THEN != c)
            return 1;
        /* the size is checked only after the store */
        ties_cmd_buff[ties_cmd_ptr++] = c;
        if (ties_cmd_ptr > (int)sizeof(ties_cmd_buff))
            goto bad;
        if (ties_cmd_ptr == 1) {
            if (ties_cmd_buff[0] != 'A')
                goto bad;
            return 1;
        }
        if (ties_cmd_ptr == 2) {
            if (ties_cmd_buff[1] == 'T')
                return 1;
            if (ties_cmd_buff[1] != 'A')
                goto bad;
            --ties_cmd_ptr;
            return 1;
        }
        if (!_ties_analysis__FUc(c)) {
            goto bad;
        } else if (S3_THEN == c) {
            ties_phase = T_OFF;
            BMR(21) |= 0x20;
            CMD_B_PT = 0;
            while (ties_cmd_ptr--) {
                CMD_BUF[CMD_B_PT] = ties_cmd_buff[CMD_B_PT];
                ++CMD_B_PT;
            }
        }
        return 1;
    }
bad:
    _restart_TIES__Fv();
    if (BMRregisters[6] & 0x04)
        _force_o_cmd__Fv();
    return 0;
}

char _ties_analysis__FUc(unsigned char c)
{
    unsigned char num;
    int byteOffset;
    const TiesLimit *lim;

    switch (ties_phase) {
    case T_CMD:
    again:
        if (S3_THEN == c || c == '?')
            break;
        if (c == '!')
            break;
        if (c == '=') {
            ties_s_reg = last_s_used;
            ties_phase = T_SVAL;
            break;
        }
        if (_get_cmd_prefix__FUc(c))
            break;
        /* fall through */
    case T_LETTER:
        if (c < 'A' || c > 'Z')
            goto bad;
        byteOffset = (c - 'A') * sizeof(*lim);
        lim = (const TiesLimit *)((const unsigned char *)ties_cmd_tbl_ptr + (unsigned char)byteOffset);
        if (!lim->ok)
            goto bad;
        ties_upper_range = lim->max;
        if (ties_upper_range == 0) {
            if (plainCmds == ties_cmd_tbl_ptr && (unsigned char)byteOffset == ('S' - 'A') * (int)sizeof(*lim))
                ties_phase = T_SREG;
        } else {
            ties_phase = T_ARG;
        }
        break;
    case T_ARG:
        if (_get_cmd_argument__FUcPUc(c, &num)) {
            if (num > ties_upper_range) {
                goto bad;
            } else {
                ties_cmd_tbl_ptr = plainCmds;
                ties_phase = T_LETTER;
                goto again;
            }
        }
        break;
    case T_SREG:
        if (_get_cmd_argument__FUcPUc(c, &num)) {
            if (c == '=') {
                if (num > 51)
                    goto bad;
                ties_s_reg = num;
                ties_phase = T_SVAL;
            } else {
                ties_cmd_tbl_ptr = plainCmds;
                goto again;
            }
        }
        break;
    case T_SVAL:
        if (_get_cmd_argument__FUcPUc(c, &num)) {
            if (num < S_range_min[ties_s_reg] || num > S_range_max[ties_s_reg])
                goto bad;
            ties_cmd_tbl_ptr = plainCmds;
            goto again;
        }
        break;
    case T_PLUS:
        if (c == 'F')
            ties_phase = T_FAX;
        else
            goto bad;
        break;
    case T_FAX:
    case T_SPARE:
    default:
        break;
    }
    goto good;
bad:
    return 0;
good:
    return 1;
}

char _get_cmd_prefix__FUc(unsigned char c)
{
    switch (c) {
    case '&':
        ties_cmd_tbl_ptr = ampCmds;
        break;
    case '%':
        ties_cmd_tbl_ptr = percentCmds;
        break;
    case '*':
        ties_cmd_tbl_ptr = starCmds;
        break;
    case '\\':
        ties_cmd_tbl_ptr = slashCmds;
        break;
    case '@':
        ties_cmd_tbl_ptr = atCmds;
        break;
    case '+':
        ties_phase = T_PLUS;
        break;
    default:
        return 0;
    }
    return 1;
}

char _get_cmd_argument__FUcPUc(unsigned char c, unsigned char *num)
{
    unsigned char i;
    unsigned char n;

    if (c >= '0' && c <= '9')
        return 0;
    /* c ends the number; find its first digit after any leading zeros */
    i = ties_cmd_ptr - 2;
    while (ties_cmd_buff[i] >= '0' && ties_cmd_buff[i] <= '9')
        --i;
    do {
        ++i;
    } while (ties_cmd_buff[i] == '0');
    n = 0;
    while (ties_cmd_buff[i] >= '0' && ties_cmd_buff[i] <= '9') {
        n = n * 10 + ties_cmd_buff[i] - '0';
        ++i;
    }
    *num = n;
    return 1;
}

void _restart_TIES__Fv(void)
{
    ties_phase = T_CMD;
    ties_cmd_ptr = 0;
    ties_cmd_tbl_ptr = plainCmds;
}

void _TCI_timer__Fv(void)
{
    if (timer_at_4k8) {
        ++TIM_208US;
        if (++prsc_100 != 10)
            return;
        prsc_100 = 0;
    }
    if (BMR(16) & 0x10) {
        if (!(BMR(16) & 0x20)) {
            if (_vxd_dte_tx_buff_empty__Fc(0)) {
                BMR(16) |= 0x20;
                _setup_timer__FPUlUl(&dcd_timer, SREG(9) * 10);
            }
        } else if (_timer_expired__FUl(dcd_timer)) {
            _vxd_dte_set_dcd__Fc(0);
            if (SREG(21) & 0x02)
                _vxd_dte_set_dsr__Fc(0);
            BMR(16) &= 0xce;
        }
    }
    _TCI_timer_10ms__Fv();
}

void _TCI_tx_response__Fv(void)
{
    if (cmd_response_buffer[0] == 16)
        BMR(14) |= 0x10;
    if (cmd_response_buffer[0] == 5) {
        if (maintain_phase == 4) {
            _cmd_STOP_DATA__Fv();
            _connect__Fv();
        }
    } else if (cmd_response_buffer[0] == 6) {
        if (maintain_phase == 4 && !carrier_off)
            BMR(7) |= 0x80;
    } else if (cmd_response_buffer[0] == 19) {
        SREG(45) = 19;
        BMR(7) |= 0x80;
    }
}
