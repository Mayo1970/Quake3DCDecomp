/* modem.lib atcom.obj: the AT command interpreter and the reports it sends to the terminal. */
#ifdef __GNUC__
/* Host build only: the layout needs char bit-fields. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
typedef struct {
    unsigned short max, min;
} span_t;

typedef struct {
    span_t on1, off1, on2, off2;
} cadence_t;

typedef struct {
    unsigned char name[32];
    unsigned short id;
    unsigned char toneLevel, toneTable, toneOn, toneOff;
    unsigned short pulseBreak, fastPulseBreak, pulsePause, fastPulsePause;
    unsigned char pulseFormat;
    cadence_t busy, ringback, unobtainable, congested, dialtone;
    unsigned long firstDialtone, nextDialtone;
    unsigned char pumpOpt1, pumpOpt2, s35;
    unsigned short ringOff, ringOn;
    unsigned short blOptions, blDelayAfter, blDelaySecs, blBarAfter, blBarMins, blExpireMins;
    unsigned short blCountEvents, blReservedEvents, blClearNumber, blClearAll;
    unsigned short redialDelay, answerToneTime, blindDialDelay, muteDelay, unmuteDelay;
    unsigned short hookFlashTime, options, resetFlags, handshakeTones;
} country_st;

typedef struct {
    unsigned char reserved : 5;
    unsigned char phase : 3;
} Interrogation;

/* at_com_result */
enum { AT_NEXT, AT_OK, AT_ERROR, AT_NO_CARRIER, AT_QUIET, AT_STARTED, AT_BUSY };

extern country_st *cur_cnt;
extern Interrogation interrogation;
extern unsigned char BMRregisters[33];
extern unsigned char Sregisters[80];
extern unsigned char CMD_BUF[129];
extern unsigned short CMD_B_PT;
extern unsigned char *ptr_CMD_ALT;
extern unsigned char at_com_result;
extern unsigned char last_s_used;
extern unsigned char S3_THEN;
extern unsigned char S4_MASK;
extern unsigned char SS41;
extern unsigned char s27_copy;
extern unsigned char s31_copy;
extern unsigned char line_length;
extern unsigned char fixed_dte_speed;
extern unsigned char fixed_dte_format;
extern unsigned char speed_of_AT;
extern unsigned char format_of_AT;
extern unsigned char speed_of_dce;
extern unsigned char maintain_phase;
extern unsigned char line_monitor_phase;
extern unsigned char test_phase;
extern unsigned char no_connection_yet;
extern unsigned char max_connection_tx_speed;
extern unsigned char max_connection_rx_speed;
extern unsigned char last_connection_tx_speed;
extern unsigned char last_connection_rx_speed;
extern unsigned char Last_BMR27;
extern unsigned char Last_BMR29;
extern unsigned char STATUS_BITS;
extern unsigned char cmd_parameter_buffer[30];
extern unsigned char cmd_response_buffer[];
extern unsigned char *dial_string_ptr;
extern unsigned char dial_buffer[72];
extern unsigned long at_command_timer;
extern unsigned long S18_timer;
extern unsigned long OFF_HOOK_TIM;
extern unsigned long ON_LI_TIM;
extern unsigned long CMD_ECHO_TIM;
extern unsigned long TIM_10MS;
extern const unsigned char S23_to_fmt[4];

#define SREG(n) (*(unsigned char *)(Sregisters + (n)))
#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define ONLINE (BMR(6) & 0x08)
#define OFF_HOOK (BMR(9) & 0x80)
#define PATTERN_TEST (BMR(3) & 0x20)
#define H9_OFF_HOOK (cur_cnt->options & 0x8000)
#define FAIL (at_com_result = AT_ERROR)

int sprintf(char *out, const char *format, ...);
unsigned long strlen(const char *s);
char _li_get_lcs__Fv(void);
void _li_set_hook__FUc(unsigned char on);
void _li_set_rj11__Fc(char on);
void _adj_spk_level__Fv(void);
unsigned char _BL_Checking__FPUc(unsigned char *number);
void _BL_Condition__FUc(unsigned char event);
void _BL_Dial_Delay__Fv(void);
void _cmd_HALT__Fv(void);
void _cmd_OIS__Fv(void);
void _CompiledTime__FPUc(unsigned char *out);
void _convert_value_to_ascii__FUlUcT2Pc(unsigned long value, unsigned char base, unsigned char width, char *out);
unsigned long _ConvertTCISpeedToBps__FUc(unsigned char speed);
void _country_CheckAllSregDefaults__FPUc(unsigned char *regs);
char _country_CheckCountry__FUc(unsigned char code);
void _country_CheckSregLimits__FUcPUc(unsigned char reg, unsigned char *value);
void _country_InitCountry__FUc(unsigned char code);
unsigned char _dce_tx_brk__FUsUc(unsigned short ticks, unsigned char queued);
void _dp_disable_rdl__Fv(void);
void _dp_enable_rdl__Fv(void);
void _dp_get_modulation_type__FPUlPUcT2(unsigned long *type, unsigned char *tx, unsigned char *rx);
unsigned char _dp_get_rx_bit_rate__Fv(void);
unsigned char _dp_get_tx_bit_rate__Fv(void);
void _dp_init_data_pump__FUcT1(unsigned char opt1, unsigned char opt2);
void _dp_off_hook__Fv(void);
unsigned short _dp_read_eqm__Fv(void);
unsigned short _dp_read_far_echo_level__Fv(void);
unsigned short _dp_read_near_echo_level__Fv(void);
unsigned long _dp_read_ram_location__FUs(unsigned short address);
unsigned short _dp_read_rec_level__Fv(void);
unsigned short _dp_read_round_trip_delay__Fv(void);
unsigned short _dp_report_fw__Fv(void);
void _dp_set_dtmf__FUcT1(unsigned char level, unsigned char table);
void _dp_start_sending_clear_down__Fv(void);
void _dp_transmit_PTT__FUcT1T1(unsigned char test, unsigned char guard, unsigned char level);
void _dte_set_tst__Fc(char on);
unsigned char _dte_speed_restriction__FUc(unsigned char speed);
void _eedrvSaveCountryCode__FUc(unsigned char code);
void _eeprom_read_data__FUsT1PUc(unsigned short from, unsigned short count, unsigned char *to);
char _get_ring_state__Fv(void);
unsigned short _GetLengthOfDialString__FUc(unsigned char slot);
void _go_off_line__Fv(void);
void _init_on_line__Fv(void);
unsigned char _lestConvertDpRate__FUc(unsigned char rate);
void _lnk_timeDisplayCompiledTime__Fv(void);
void _maintain__FUc(unsigned char online);
void _message_byte_to_dte__FUc(unsigned char c);
void _connect__Fv(void);
void _modem_reset__FUc(unsigned char how);
char _read_dial_and_logon_strings__FUcPPUc(unsigned char slot, unsigned char **out);
void _scm_set_PTT_homologation_phase__Fv(void);
void _select_dce_speed__Fc(char update);
void _send_bps_message__FUc(unsigned char speed);
void _send_coded_message__FUcPc(unsigned char code, const char *text);
void _send_cr_lf__Fv(void);
void _send_message__FPc(const char *text);
void _set_command_mode__Fv(void);
void _set_dte_for_message__Fv(void);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
void _target_control__FUc(unsigned char what);
char _target_get_TD__Fv(void);
char *_target_id__Fv(void);
void _target_local_digital_loop__Fc(char on);
char *_target_send_dp_version__Fv(void);
void _target_set_volume__FUc(unsigned char volume);
void _TCI_got_format__FUcT1(unsigned char speed, unsigned char format);
void _TCI_sw_reset__Fv(void);
char _timer_expired__FUl(unsigned long when);
void _umCarrierDetected__Fv(void);
void _update_OIS__Fv(void);
void _update_SS22__Fv(void);
unsigned char _v25terReadCommand__FPPUc(unsigned char **text);
void _v25terUpdateV25terPar__Fv(void);
char _vxd_dte_get_dtr__Fv(void);
void _vxd_dte_set_cts__Fc(char on);
void _vxd_dte_set_dcd__Fc(char on);
void _vxd_dte_set_dsr__Fc(char on);
char _vxd_dte_tx_buff_empty__Fc(char wait);
void _write_profile_to_eeprom__FUcPUc(unsigned char profile, unsigned char *regs);

void _answer_modem_on_pstn__Fv(void);
void _do_modem_dial_on_pstn__Fv(void);
unsigned char _get_dial_string__FPPUcPUccUs(unsigned char **from, unsigned char *to, char redial, unsigned short size);
void _set_data_carrier_detect_option__FUc(unsigned char option);
void _set_data_terminal_option__FUc(unsigned char option);
void _test_command__FUc(unsigned char test);
void _send_conf_to_dte__FPcUcT2(char *name, unsigned char value, unsigned char width);
void _send_dc_cr_lf__Fv(void);
unsigned char _read_number__Fv(void);
void _advance_ptr_and_eliminate_space__Fv(void);
char _copy_dial_string__FPUcT1(unsigned char *to, unsigned char *from);

const unsigned char S_range_min[80] = {
    0, 0, 0, 0, 0, 0, 2, 1, 0, 1, 1, 50, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
const unsigned char S_range_max[80] = {
    255, 0, 255, 127, 127, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    44, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 35, 9, 50, 255, 255, 255, 255,
    255, 10, 255, 255, 255, 255, 127, 127, 127, 255, 255, 255, 191, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
};
const unsigned char S_REG[80] = {
    0, 0, 43, 13, 10, 8, 2, 30, 2, 1, 14, 95, 50, 0, 138, 0, 0, 0, 0, 0,
    3, 48, 118, 23, 236, 5, 1, 64, 195, 0, 15, 0, 0, 26, 0, 10, 170, 255, 20, 130,
    0, 0, 235, 30, 0, 0, 13, 17, 19, 3, 0, 0, 63, 255, 7, 0, 0, 0, 0, 0,
    255, 0, 0, 0, 0, 0, 15, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
/* &F1 and &F2 */
static const unsigned char factory1[80] = {
    0, 0, 43, 13, 10, 8, 2, 30, 2, 1, 14, 95, 50, 0, 138, 0, 0, 0, 0, 0,
    3, 48, 118, 23, 156, 5, 1, 64, 195, 0, 15, 0, 0, 26, 0, 10, 102, 255, 20, 130,
    0, 0, 235, 30, 0, 0, 13, 17, 19, 3, 0, 0, 191, 255, 7, 0, 0, 0, 0, 0,
    255, 0, 0, 0, 0, 0, 15, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
static const unsigned char factory2[80] = {
    0, 0, 43, 13, 10, 8, 2, 30, 2, 1, 14, 95, 50, 0, 138, 0, 0, 0, 0, 0,
    3, 48, 118, 23, 156, 5, 1, 64, 195, 0, 15, 0, 0, 26, 0, 10, 34, 255, 20, 130,
    0, 0, 235, 30, 0, 0, 13, 17, 19, 3, 0, 0, 191, 255, 7, 0, 0, 0, 0, 0,
    255, 0, 0, 0, 0, 0, 15, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
static const unsigned char xToS22[8] = {0, 0x40, 0x50, 0x60, 0x70, 0x10, 0x20, 0x30};
static const unsigned char s22ToX[8] = {0, 5, 6, 7, 1, 2, 3, 4};
static const unsigned char s24ToN[4] = {0, 2, 1, 3};
static const unsigned char s24ToC[4] = {0, 2, 1, 2};
static const unsigned char breakToK[4] = {5, 3, 1, 0};
static const unsigned char s36ToN[16] = {8, 1, 0, 0, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7};
static const unsigned char s39ToE[8] = {0, 0, 0, 0, 1, 1, 2, 3};
/* S-registers in the report of a stored profile and of the active one; 255 ends each list */
static const unsigned char storedList[24] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 18, 25, 26, 36, 37, 38, 40, 41, 44, 46, 255};
static const unsigned char activeList[20] = {0, 1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 18, 25, 26, 36, 37, 38, 40, 255};
static const unsigned char portSpeeds[11] = {1, 46, 2, 3, 4, 6, 10, 27, 51, 53, 54};
const unsigned char atcomUnused[30] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 18, 19, 21, 27, 37, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54};

unsigned char second_dialing;
unsigned char use_keypad_ie;
unsigned char keypad_index;
unsigned char time_block_expired;
unsigned long IsdnRedialTimer;
static struct {
    unsigned char unused1[70];
    unsigned char last[71];
    unsigned char unused2[63];
} dialed;
/* ATZ waits for the transmit buffer to empty. On line, it first inserts an H command to hang up. */
static unsigned char pendingProfile;
static unsigned char hangUpInserted;
unsigned char atcomUnusedTail[6];

static void at_next(void);
static void at_loopOnly(void);
static void at_letter(void);
static void at_answer(void);
static void at_dial(void);
static unsigned char at_slot(unsigned char **text);
static void at_echoNumber(unsigned char *number);
static void at_hangUp(void);
static void at_dropLine(void);
static void at_hook(void);
static void at_seizeLine(void);
static void at_identify(unsigned char page);
static void at_volume(unsigned char level);
static void at_speaker(unsigned char mode);
static void at_applySpeaker(unsigned char mode);
static void at_online(unsigned char retrain);
static void at_resume(unsigned char retrain);
static void at_register(unsigned char reg);
static void at_phoneJack(void);
static void at_reset(unsigned char profile);
static void at_ampersand(void);
static void at_factory(unsigned char profile);
static void at_syncMode(unsigned char mode);
static void at_startTest(unsigned char test);
static void at_store(unsigned char profile);
static void at_percent(void);
static void at_countryByte(void);
static void at_memory(void);
static void at_lineReport(unsigned char page);
static unsigned char at_hexDigit(unsigned char c);
static void at_backslash(void);
static void at_errorControl(unsigned char mode);
static void at_tilde(void);
static void at_dollar(void);
static void at_star(void);
static void at_paren(void);
static void at_country(void);
static void at_hash(void);
static void at_plus(void);
static void at_plusResult(unsigned char result);
static void at_bang(void);
static void at_skip(void);
static char at_lineFree(void);
static void at_begin(void);
static void at_end(unsigned char unused);
static char at_barred(unsigned char *number);

void _at_commands__Fv(void)
{
    at_begin();
    while (at_com_result == AT_NEXT)
        at_next();
    at_end(0);
}

static void at_next(void)
{
    unsigned char *text;

    at_skip();
    text = ptr_CMD_ALT;
    if (*text == S3_THEN) {
        at_com_result = AT_OK;
        return;
    }
    /* during a pattern test, the only command accepted is &T0, or &T with no digit */
    if (PATTERN_TEST) {
        at_loopOnly();
    } else {
        switch (*text) {
        case '=':
        case '?': {
            unsigned char reg = last_s_used;
            at_register(reg);
            break;
        }
        case '!':
            at_bang();
            break;
        case '&':
            at_ampersand();
            break;
        case '%':
            at_percent();
            break;
        case '*':
            at_star();
            break;
        case '\\':
            at_backslash();
            break;
        case ')':
            at_paren();
            break;
        case '@':
            at_country();
            break;
        case '~':
            at_tilde();
            break;
        case '#':
            at_hash();
            break;
        case '+':
            at_plus();
            break;
        case '$':
            at_dollar();
            break;
        default:
            at_letter();
            break;
        }
    }
}

static void at_loopOnly(void)
{
    if (*ptr_CMD_ALT == '&') {
        _advance_ptr_and_eliminate_space__Fv();
        if (*ptr_CMD_ALT == 'T') {
            _advance_ptr_and_eliminate_space__Fv();
            if (*ptr_CMD_ALT < '0' || *ptr_CMD_ALT > '9' || *ptr_CMD_ALT == '0') {
                if (*ptr_CMD_ALT == '0')
                    ptr_CMD_ALT++;
                _test_command__FUc(0);
                return;
            }
        }
    }
    FAIL;
}

static void at_letter(void)
{
    unsigned char letter = *ptr_CMD_ALT;
    unsigned char value;

    _advance_ptr_and_eliminate_space__Fv();
    if (letter != 'D')
        value = _read_number__Fv();
    switch (letter) {
    case 'A':
        at_answer();
        break;
    case 'C':
        if (value != 1)
            FAIL;
        break;
    case 'D':
        at_dial();
        break;
    case 'E':
        if (value > 1)
            FAIL;
        else if (value == 0)
            SREG(14) &= ~0x02;
        else
            SREG(14) |= 0x02;
        break;
    case 'F':
        if (value != 1)
            FAIL;
        break;
    case 'G':
    case 'H':
        /* some countries go off hook with H9 and refuse H1 */
        if (H9_OFF_HOOK) {
            if (value != 0 && value != 9) {
                FAIL;
                break;
            }
            if (value == 9)
                value = 1;
        }
        if (value == 1)
            at_hook();
        else if (value == 0)
            at_hangUp();
        else
            FAIL;
        break;
    case 'I':
        at_identify(value);
        break;
    case 'L':
        at_volume(value);
        break;
    case 'M':
        at_speaker(value);
        break;
    case 'N':
        switch (value) {
        case 0:
            SREG(24) &= ~0x18;
            break;
        case 1:
            SREG(24) &= ~0x18;
            SREG(24) |= 0x10;
            break;
        case 2:
            SREG(24) &= ~0x18;
            SREG(24) |= 0x08;
            break;
        case 3:
            SREG(24) |= 0x18;
            break;
        default:
            FAIL;
            break;
        }
        break;
    case 'O':
        if (value > 1)
            FAIL;
        else
            at_online(value);
        break;
    case 'P':
        SREG(14) |= 0x20;
        break;
    case 'S':
        at_register(value);
        break;
    case 'T':
        SREG(14) &= ~0x20;
        break;
    case 'V':
        if (value == 0)
            SREG(14) &= ~0x08;
        else if (value == 1)
            SREG(14) |= 0x08;
        else
            FAIL;
        break;
    case 'W':
        if (value == 3) {
            int bits = value << 5;
            unsigned char *reg = &SREG(24);
            *reg = (*reg & ~0x60) | bits;
        } else {
            FAIL;
        }
        break;
    case 'X':
        if (value < 7) {
            SREG(22) = xToS22[value] | (SREG(22) & ~0x70);
            _update_SS22__Fv();
        } else {
            FAIL;
        }
        return;
    case 'Z':
        at_reset(value);
        break;
    default:
        FAIL;
        break;
    }
}

static void at_answer(void)
{
    SREG(1) = 0;
    _answer_modem_on_pstn__Fv();
}

void _answer_modem_on_pstn__Fv(void)
{
    if (_get_ring_state__Fv()) {
        at_com_result = AT_BUSY;
        return;
    }
    if (!_timer_expired__FUl(OFF_HOOK_TIM)) {
        BMR(11) |= 0x02;
        at_com_result = AT_BUSY;
        return;
    }
    BMR(5) &= 0xfd;
    BMR(5) &= 0xfe;
    if ((cur_cnt->options & 0x0010) && !at_lineFree())
        return;
    if (ONLINE) {
        FAIL;
        return;
    }
    _init_on_line__Fv();
    SREG(14) &= ~0x80;
    speed_of_dce = 8;
    maintain_phase = 2;
    at_com_result = AT_STARTED;
}

static void at_dial(void)
{
    if (!_timer_expired__FUl(OFF_HOOK_TIM) || SREG(1)) {
        BMR(11) |= 0x02;
        at_com_result = AT_BUSY;
        return;
    }
    _do_modem_dial_on_pstn__Fv();
}

void _do_modem_dial_on_pstn__Fv(void)
{
    unsigned char redial = BMR(5) & 0x08;
    unsigned char got = 1;

    BMR(5) &= 0xf7;
    BMR(5) &= 0xfe;
    BMR(13) &= 0xbf;
    if (!ONLINE) {
        if (cur_cnt->options & 0x0010) {
            if (!at_lineFree())
                return;
        }
        if (!(SREG(27) & 0x03) || !(SREG(27) & 0x02)) {
            if (BMR(16) & 0x80) {
                BMR(16) &= 0x7f;
                BMR(16) |= 0x02;
            }
            if (*ptr_CMD_ALT == 'L') {
                unsigned char *volatile p;
                at_echoNumber(dialed.last);
                _copy_dial_string__FPUcT1(dial_buffer, dialed.last);
                p = dialed.last;
                do {
                    if (*p == ';')
                        got = 2;
                    else if (*p != S3_THEN)
                        continue;
                    break;
                } while (*p++);
            } else if (!(BMR(1) & 0x01)) {
                got = _get_dial_string__FPPUcPUccUs(&ptr_CMD_ALT, dial_buffer, redial, 70);
                if (!got) {
                    FAIL;
                    return;
                }
                if (BMR(8) & 0x80) {
                    at_echoNumber(dial_buffer);
                    BMR(8) &= 0x7f;
                }
            }
        } else if (BMR(2) & 0x04) {
            BMR(2) &= ~0x04;
            got = _get_dial_string__FPPUcPUccUs(&ptr_CMD_ALT, dial_buffer, redial, 70);
            if (!got) {
                FAIL;
                return;
            }
        } else {
            at_com_result = AT_OK;
            return;
        }
        _copy_dial_string__FPUcT1(dialed.last, dial_buffer);
        if (at_barred(dial_buffer) == 1) {
            at_com_result = AT_QUIET;
        } else {
            SREG(14) |= 0x80;
            speed_of_dce = 8;
            dial_string_ptr = dial_buffer;
            if (S3_THEN == dial_buffer[0])
                BMR(16) |= 0x02;
            maintain_phase = 1;
            BMR(30) |= 0x04;
            if (got == 2)
                at_com_result = AT_BUSY;
            else
                at_com_result = AT_STARTED;
        }
    } else {
        FAIL;
    }
}

/* 0 bad slot, or a stored number that can't be read or doesn't fit; 1 whole string, or redial; 2 stopped at a
   semicolon; 3 full */
unsigned char _get_dial_string__FPPUcPUccUs(unsigned char **from, unsigned char *to, char redial, unsigned short size)
{
    unsigned char *in = *from;
    unsigned char *out = to;
    unsigned char used = 0;
    unsigned char slot;
    int room;

    BMR(8) &= 0x7f;
    if (redial) {
        if ((SREG(27) & 0x03) == 2) {
            BMR(13) |= 0x40;
            _read_dial_and_logon_strings__FUcPPUc(0, &out);
            BMR(8) &= 0x7f;
        }
        *out = S3_THEN;
        return 1;
    }
    do {
        /* inferred dead tests, here and after the loop */
        if (0) {
            if (S3_THEN && from) {
            }
        }
        room = size;
        if (*in == 'S') {
            in++;
            if (S3_THEN != ' ')
                while (*in == ' ')
                    in++;
            if (*in == '=') {
                in++;
                if (S3_THEN != ' ')
                    while (*in == ' ')
                        in++;
            }
            slot = at_slot(&in);
            if (slot >= 10) {
                *from = in;
                return 0;
            }
            BMR(13) |= 0x40;
            if (cur_cnt->resetFlags & 0x0040) {
                if (!_read_dial_and_logon_strings__FUcPPUc(slot, &out))
                    return 0;
            } else {
                if (_GetLengthOfDialString__FUc(slot) <= (room = room - used)) {
                    _read_dial_and_logon_strings__FUcPPUc(slot, &out);
                    used += _GetLengthOfDialString__FUc(slot);
                } else {
                    return 0;
                }
            }
            BMR(8) |= 0x80;
        } else {
            *out++ = *in;
            if (*in == S3_THEN) {
                *out++ = 0;
                *from = in;
                return 1;
            } else {
                in++;
                used++;
                if (used >= room || in[-1] == ';')
                    break;
            }
        }
    } while (1);
    if (0) {
        if (from) {
        }
    }
    *out = S3_THEN;
    if (used >= room) {
        *from = in;
        return 3;
    } else {
        *from = in;
        return 2;
    }
}

static unsigned char at_slot(unsigned char **text)
{
    unsigned char slot = 0;

    while (**text >= '0' && **text <= '9') {
        slot = slot * 10 + **text - '0';
        (*text)++;
        if (S3_THEN != ' ')
            while (**text == ' ')
                (*text)++;
    }
    return slot;
}

/* text in brackets stays hidden */
static void at_echoNumber(unsigned char *number)
{
    unsigned char hidden;

    if (!(SREG(14) & 0x04)) {
        hidden = 0;
        _send_dc_cr_lf__Fv();
        while (*number != SREG(3) && *number != 0) {
            if (hidden == 1) {
                if (*number == ']')
                    hidden = 0;
            } else if (*number == '[') {
                hidden = 1;
            } else {
                _message_byte_to_dte__FUc(*number);
            }
            number++;
        }
        _send_dc_cr_lf__Fv();
    }
}

static void at_hangUp(void)
{
    at_dropLine();
}

static void at_dropLine(void)
{
    if (ONLINE) {
        if (!(STATUS_BITS & 0x08))
            SREG(45) = 2;
        if (BMR(3) & 0x40) {
            test_phase = 6;
            at_com_result = AT_STARTED;
            if (BMR(5) & 0x04) {
                BMR(5) &= 0xfb;
                BMR(5) &= 0xfe;
            }
        } else {
            if ((BMR(27) & 0x80) || (BMR(29) & 0x20)) {
                cmd_parameter_buffer[0] = 1;
                cmd_response_buffer[0] = 0xff;
                _cmd_HALT__Fv();
                maintain_phase = 6;
            } else if (SREG(21) & 0x80) {
                _dce_tx_brk__FUsUc(400, 0);
                BMR(1) |= 0x40;
                _setup_timer__FPUlUl(&at_command_timer, 400);
                at_com_result = AT_BUSY;
                return;
            } else {
                _dp_start_sending_clear_down__Fv();
                maintain_phase = 8;
            }
            at_com_result = AT_BUSY;
        }
    } else {
        _go_off_line__Fv();
        if (BMR(5) & 0x04) {
            BMR(5) &= 0xfb;
            BMR(5) &= 0xfe;
            at_com_result = AT_OK;
        } else {
            at_com_result = AT_NEXT;
        }
    }
}

void _H0_common_section__Fv(void)
{
    BMR(16) &= 0x7f;
    BMR(11) &= ~0x10;
    _go_off_line__Fv();
    cmd_parameter_buffer[0] = 2;
    _cmd_HALT__Fv();
    BMR(1) &= 0x7f;
    BMR(1) &= 0xbf;
    if (BMR(5) & 0x04) {
        BMR(5) &= 0xfb;
        BMR(5) &= 0xfe;
        at_com_result = AT_OK;
    } else {
        at_com_result = AT_NEXT;
    }
}

static void at_hook(void)
{
    at_seizeLine();
}

static void at_seizeLine(void)
{
    if (!ONLINE) {
        if (!OFF_HOOK)
            _dp_init_data_pump__FUcT1(cur_cnt->pumpOpt1, cur_cnt->pumpOpt2);
        if (SREG(22) & 0x0c)
            _adj_spk_level__Fv();
        BMR(9) |= 0x80;
        _li_set_hook__FUc(0);
        _dp_off_hook__Fv();
        if (SREG(21) & 0x01)
            _li_set_rj11__Fc(0);
        else
            _li_set_rj11__Fc(1);
    }
}

static void at_identify(unsigned char page)
{
    char number[11];
    char built[32];
    unsigned short sum;
    int i;

    switch (page) {
    case 0:
        _send_dc_cr_lf__Fv();
        _send_message__FPc("932");
        _send_dc_cr_lf__Fv();
        break;
    case 1:
        sum = 0;
        _CompiledTime__FPUc((unsigned char *)built);
        for (i = 0; (unsigned long)i < strlen(built); i++)
            sum += (unsigned char)built[i];
        _send_dc_cr_lf__Fv();
        _convert_value_to_ascii__FUlUcT2Pc(sum, 10, 3, number);
        _send_message__FPc(number);
        _send_dc_cr_lf__Fv();
        break;
    case 2:
        _send_dc_cr_lf__Fv();
        _send_coded_message__FUcPc(0, 0);
        _send_dc_cr_lf__Fv();
        break;
    case 3:
        _send_dc_cr_lf__Fv();
        _send_message__FPc("Sega BuiltIn modem\n\rREV 1.0306");
        _send_dc_cr_lf__Fv();
        break;
    case 4:
        _send_dc_cr_lf__Fv();
        _send_message__FPc("a097840F284C6403F");
        _send_dc_cr_lf__Fv();
        _send_dc_cr_lf__Fv();
        _send_message__FPc("bF60430000");
        _send_dc_cr_lf__Fv();
        _send_dc_cr_lf__Fv();
        _send_message__FPc("r1031111111010000");
        _send_dc_cr_lf__Fv();
        _send_dc_cr_lf__Fv();
        _send_message__FPc("r3000111010000000");
        _send_dc_cr_lf__Fv();
        _send_dc_cr_lf__Fv();
        break;
    case 5:
        _send_dc_cr_lf__Fv();
        _send_message__FPc(_target_send_dp_version__Fv());
        _convert_value_to_ascii__FUlUcT2Pc(_dp_report_fw__Fv(), 16, 4, number);
        _send_message__FPc(number);
        _send_dc_cr_lf__Fv();
        break;
    case 6:
        break;
    case 7:
        _send_cr_lf__Fv();
        _send_message__FPc(_target_id__Fv());
        _send_cr_lf__Fv();
        break;
    case 8:
        _send_cr_lf__Fv();
        _send_message__FPc((char *)cur_cnt->name);
        _send_cr_lf__Fv();
        break;
    case 9:
        _lnk_timeDisplayCompiledTime__Fv();
        break;
    default:
        FAIL;
        break;
    }
}

static void at_volume(unsigned char level)
{
    if (level > 3) {
        FAIL;
    } else {
        if (level == 0)
            level++;
        SREG(22) = (SREG(22) & ~0x03) + level;
        at_applySpeaker(SREG(22) & 0x0c);
    }
}

static void at_speaker(unsigned char mode)
{
    if (mode > 3) {
        FAIL;
    } else {
        unsigned char bits = mode << 2;
        SREG(22) = (SREG(22) & ~0x0c) + bits;
        at_applySpeaker(bits);
    }
}

static void at_applySpeaker(unsigned char mode)
{
    if (OFF_HOOK) {
        if ((ONLINE && mode == 0x08) || (!ONLINE && mode))
            _adj_spk_level__Fv();
        else
            _target_set_volume__FUc(0);
    }
}

static void at_online(unsigned char retrain)
{
    at_resume(retrain);
}

static void at_resume(unsigned char retrain)
{
    if (BMR(12) & 0x01) {
        FAIL;
    } else if (BMR(16) & 0x80) {
        maintain_phase = 2;
        at_com_result = AT_STARTED;
    } else if (!ONLINE) {
        at_com_result = AT_NO_CARRIER;
    } else if (retrain != 0) {
        if (speed_of_dce >= 2 && !(BMR(3) & 0x40)) {
            if (BMR(3) & 0x40)
                FAIL;
            line_monitor_phase = 4;
            at_com_result = AT_STARTED;
        } else {
            FAIL;
        }
    } else {
        _v25terUpdateV25terPar__Fv();
        _update_OIS__Fv();
        _cmd_OIS__Fv();
        _umCarrierDetected__Fv();
        _connect__Fv();
        BMR(7) &= ~0x01;
        S3_THEN = SREG(3);
        at_com_result = AT_STARTED;
    }
}

static void at_register(unsigned char reg)
{
    unsigned char value;
    char number[11];
    unsigned char speed;
    unsigned char *at = &SREG(reg);

    if (reg >= 80) {
        FAIL;
        return;
    }
    at_skip();
    switch (*ptr_CMD_ALT) {
    case '?':
        _send_cr_lf__Fv();
        _convert_value_to_ascii__FUlUcT2Pc(*at, 10, 3, number);
        _send_message__FPc(number);
        _send_cr_lf__Fv();
        _advance_ptr_and_eliminate_space__Fv();
        last_s_used = reg;
        break;
    case '!':
        _send_cr_lf__Fv();
        _convert_value_to_ascii__FUlUcT2Pc(*at, 16, 2, number);
        _send_message__FPc(number);
        _send_cr_lf__Fv();
        _advance_ptr_and_eliminate_space__Fv();
        last_s_used = reg;
        break;
    case '=':
        _advance_ptr_and_eliminate_space__Fv();
        value = _read_number__Fv();
        if (value < S_range_min[reg] || value > S_range_max[reg]) {
            FAIL;
            break;
        }
        if (reg == 27 && ((SREG(27) ^ value) & 0x03)) {
            if (ONLINE) {
                FAIL;
                break;
            }
            BMR(16) &= ~0x08;
            BMR(16) &= ~0x04;
            if (_vxd_dte_get_dtr__Fv())
                BMR(16) |= 0x08;
        } else if (reg == 21 && ((SREG(21) ^ value) & 0x01)) {
            if (ONLINE)
                at_phoneJack();
        } else if (reg == 20 && SREG(20) != value) {
            if (value == 48 || value == 49 || value == 50 || value == 55 || value == 57 || value == 58) {
                FAIL;
                break;
            }
            if (value != _dte_speed_restriction__FUc(value)) {
                FAIL;
                return;
            }
            speed_of_AT = value;
            _TCI_got_format__FUcT1(speed_of_AT, format_of_AT);
        } else if ((reg == 23 && ((SREG(23) ^ value) & 0x0e)) || (reg == 39 && ((SREG(39) ^ value) & 0x0c))) {
            *at = value;
            if ((SREG(39) & 0x0c) == 0x0c)
                speed = 10;
            else if (SREG(39) & 0x04)
                speed = 8;
            else if (SREG(39) & 0x08)
                speed = 9;
            else
                speed = (SREG(23) & 0x0e) >> 1;
            speed_of_AT = portSpeeds[speed];
            SREG(20) = speed_of_AT;
            format_of_AT = S23_to_fmt[(SREG(23) & 0x30) >> 4];
        } else {
            /* carriage return, line feed and backspace (S3 to S5) must differ */
            if (reg == 3 && (value == SREG(4) || value == SREG(5))) {
                FAIL;
                break;
            } else if (reg == 4 && (value == SREG(3) || value == SREG(5))) {
                FAIL;
                break;
            }
            if (reg == 5 && (value == SREG(3) || value == SREG(4))) {
                FAIL;
                break;
            }
            if (reg == 0) {
                if (value == 1 && (cur_cnt->resetFlags & 0x0001))
                    value = 2;
                if (value == 2 && (cur_cnt->resetFlags & 0x2000))
                    value = 3;
            } else {
                if (reg == 35 && !(cur_cnt->options & 0x0080)) {
                    FAIL;
                    break;
                }
                if (reg == 56) {
                    if (_country_CheckCountry__FUc(value))
                        _eedrvSaveCountryCode__FUc(value);
                    else
                        FAIL;
                    break;
                }
            }
        }
        _country_CheckSregLimits__FUcPUc(reg, &value);
        *at = value;
        last_s_used = reg;
        S4_MASK = SREG(4) & 0x7f;
        _update_SS22__Fv();
        if (SREG(49) & 0x40)
            SREG(14) |= 0x04;
        break;
    }
}

static void at_phoneJack(void)
{
    if (SREG(21) & 0x01)
        _li_set_rj11__Fc(0);
    else
        _li_set_rj11__Fc(1);
}

static void at_reset(unsigned char profile)
{
    unsigned char *p;

    if (ONLINE && !hangUpInserted) {
        if (CMD_B_PT != 128) {
            p = CMD_BUF + CMD_B_PT;
            do {
                p--;
                p[1] = *p;
            } while (*p != 'Z' || p >= ptr_CMD_ALT);
            ptr_CMD_ALT = p;
            *ptr_CMD_ALT = 'H';
            CMD_B_PT++;
            hangUpInserted = 1;
            return;
        }
    }
    if (profile < 4) {
        _setup_timer__FPUlUl(&at_command_timer, 100);
        if (!_vxd_dte_tx_buff_empty__Fc(0)) {
            pendingProfile = profile;
            BMR(5) |= 0x10;
            at_com_result = AT_STARTED;
        } else {
            BMR(5) &= 0xef;
            hangUpInserted = 0;
            _target_control__FUc(0);
            _modem_reset__FUc(profile);
            _maintain__FUc(0);
            _TCI_sw_reset__Fv();
            _set_dte_for_message__Fv();
        }
    } else {
        FAIL;
    }
    return;
}

static void at_ampersand(void)
{
    unsigned char letter;
    unsigned char value;

    _advance_ptr_and_eliminate_space__Fv();
    letter = *ptr_CMD_ALT;
    _advance_ptr_and_eliminate_space__Fv();
    value = _read_number__Fv();
    switch (letter) {
    case 'C':
        _set_data_carrier_detect_option__FUc(value);
        break;
    case 'D':
        _set_data_terminal_option__FUc(value);
        break;
    case 'F':
        at_factory(value);
        break;
    case 'P':
        if (value == 0)
            SREG(22) &= ~0x80;
        else if (value == 1)
            SREG(22) |= 0x80;
        else
            FAIL;
        break;
    case 'Q':
        at_syncMode(value);
        break;
    case 'T':
        _test_command__FUc(value);
        break;
    case 'W':
        at_store(value);
        break;
    default:
        FAIL;
        break;
    }
}

void _set_data_carrier_detect_option__FUc(unsigned char option)
{
    if (option == 0) {
        SREG(31) &= 0xfb;
        SREG(21) &= 0xdf;
        if (!(SREG(21) & 0x02) || !(SREG(21) & 0x18))
            _vxd_dte_set_dcd__Fc(0);
    } else if (option == 1) {
        SREG(31) &= 0xfb;
        SREG(21) |= 0x20;
        if (!ONLINE)
            _vxd_dte_set_dcd__Fc(1);
    } else {
        FAIL;
    }
}

void _set_data_terminal_option__FUc(unsigned char option)
{
    if (option <= 3) {
        if (option < 2 && (cur_cnt->resetFlags & 0x0010))
            option = 2;
        BMR(16) &= ~0x04;
        BMR(16) &= ~0x08;
        if (!_vxd_dte_get_dtr__Fv())
            BMR(16) |= 0x08;
        option = option << 3;
        SREG(21) = (SREG(21) & ~0x18) + option;
    } else {
        FAIL;
    }
}

static void at_factory(unsigned char profile)
{
    const unsigned char *from;
    unsigned char *to;
    unsigned char s17, s20, s23, s31, s39;
    unsigned char i;

    if (ONLINE) {
        FAIL;
        return;
    }
    switch (profile) {
    case 0:
        from = S_REG;
        break;
    case 1:
        from = factory1;
        break;
    case 2:
        from = factory2;
        break;
    default:
        FAIL;
        return;
    }
    /* the terminal's port settings survive */
    s17 = SREG(17) & 0xf0;
    s20 = SREG(20);
    s23 = SREG(23);
    s31 = SREG(31);
    s39 = SREG(39);
    to = Sregisters;
    for (i = 0; i < 80; i++)
        *to++ = *from++;
    _update_SS22__Fv();
    S4_MASK = SREG(4) & 0x7f;
    SREG(17) = s17;
    SREG(20) = s20;
    SREG(23) = (SREG(23) & 0xc1) | (s23 & 0x3e);
    SREG(31) = (SREG(31) & 0xef) | (s31 & 0x10);
    SREG(39) = (SREG(39) & ~0x0c) | (s39 & 0x0c);
    _country_CheckAllSregDefaults__FPUc(Sregisters);
    _eeprom_read_data__FUsT1PUc(11, 1, &SREG(56));
    _vxd_dte_set_cts__Fc(0);
    if (SREG(21) & 0x40)
        _vxd_dte_set_dsr__Fc(1);
    else if (!(SREG(21) & 0x02) || !(SREG(21) & 0x18))
        _vxd_dte_set_dsr__Fc(0);
    if (SREG(21) & 0x20)
        _vxd_dte_set_dcd__Fc(1);
    else if (!(SREG(21) & 0x02) || !(SREG(21) & 0x18))
        _vxd_dte_set_dcd__Fc(0);
}

static void at_syncMode(unsigned char mode)
{
    if (mode > 7 || ONLINE) {
        FAIL;
        return;
    }
    if (mode >= 1 && mode <= 3) {
        FAIL;
        return;
    }
    /* never true after the test above */
    if (mode >= 1 && mode <= 3) {
        Sregisters[27] = (Sregisters[27] & 0xf4) | (mode & 0x03);
    } else {
        Sregisters[27] &= ~0x03;
        switch (mode) {
        case 0:
            Sregisters[36] = 0x22;
            break;
        case 4:
            Sregisters[36] = 0x11;
            break;
        case 7:
            Sregisters[36] = 0xaa;
            break;
        default:
            FAIL;
            break;
        }
    }
    BMR(16) &= ~0x04;
    BMR(16) &= ~0x08;
    if (!_vxd_dte_get_dtr__Fv())
        BMR(16) |= 0x08;
}

void _set_data_set_ready_options__FUc(unsigned char option)
{
    if (option == 1) {
        SREG(21) |= 0x40;
        if (!ONLINE)
            _vxd_dte_set_dsr__Fc(1);
        else
            _vxd_dte_set_dsr__Fc(0);
    } else if (option == 0) {
        SREG(21) &= 0xbf;
        if (!(SREG(21) & 0x02) || !(SREG(21) & 0x18))
            _vxd_dte_set_dsr__Fc(0);
    } else {
        FAIL;
    }
}

void _test_command__FUc(unsigned char test)
{
    at_startTest(test);
}

static void at_startTest(unsigned char test)
{
    if (test == 10) {
        SREG(39) &= ~0x40;
    } else if (test == 9) {
        SREG(39) |= 0x40;
    } else {
        int what = test;
        if (SREG(16) && what) {
            FAIL;
            return;
        }
        switch (what) {
        case 8:
            if (!(SREG(27) & 0x03) && (SREG(36) & 0x0d)) {
                FAIL;
                break;
            }
            /* fall through */
        case 1:
        case 2:
            if (ONLINE) {
                FAIL;
                break;
            }
            _dp_init_data_pump__FUcT1(cur_cnt->pumpOpt1, cur_cnt->pumpOpt2);
            _select_dce_speed__Fc(1);
            if (SREG(37) == 12) {
                FAIL;
                break;
            }
            SREG(16) = what == 8 ? 0x40 : 0x01;
            ON_LI_TIM = TIM_10MS;
            test_phase = 4;
            at_com_result = AT_STARTED;
            break;
        case 6:
        case 7:
            if (!ONLINE || speed_of_dce < 2 || _dp_get_tx_bit_rate__Fv() != _dp_get_rx_bit_rate__Fv()) {
                FAIL;
                break;
            }
            SREG(16) = what == 6 ? 0x10 : 0x20;
            test_phase = 5;
            at_com_result = AT_STARTED;
            break;
        case 5:
            SREG(23) &= ~0x01;
            if (ONLINE)
                _dp_disable_rdl__Fv();
            break;
        case 4:
            SREG(23) |= 0x01;
            if (ONLINE)
                _dp_enable_rdl__Fv();
            break;
        case 3:
            if ((BMR(29) & 0x20) || (BMR(27) & 0x80) || !ONLINE) {
                FAIL;
                break;
            }
            SREG(16) = 0x04;
            _target_local_digital_loop__Fc(1);
            BMR(12) |= 0x01;
            BMR(3) |= 0x08;
            _dte_set_tst__Fc(0);
            _setup_timer__FPUlUl(&S18_timer, (unsigned long)(SREG(18) * 100));
            test_phase = 3;
            at_com_result = AT_OK;
            break;
        case 0:
            if (BMR(3) & 0x08) {
                test_phase = 6;
                at_com_result = AT_STARTED;
            }
            break;
        default:
            FAIL;
            break;
        }
    }
}

#define REPORT(name, value) _send_conf_to_dte__FPcUcT2(name, value, 1)

void _send_configuration_to_dte__FUc(unsigned char stored)
{
    char label[8];
    char number[4];
    unsigned char option;
    const unsigned char *list;
    unsigned char width;
    char *digit;
    char *out;

    line_length = 0;
    REPORT("B", (SREG(27) & 0x40) >> 6);
    REPORT("E", (SREG(14) & 0x02) >> 1);
    REPORT("L", SREG(22) & 0x03);
    REPORT("M", (SREG(22) & 0x0c) >> 2);
    REPORT("N", s24ToN[(SREG(24) & 0x18) >> 3]);
    REPORT("Q", ((SREG(14) & 0x10) >> 3) + ((SREG(14) & 0x04) >> 2));
    REPORT("V", (SREG(14) & 0x08) >> 3);
    REPORT("W", (SREG(24) & 0x60) >> 5);
    REPORT("X", s22ToX[(SREG(22) & 0x70) >> 4]);
    REPORT("Y", (SREG(21) & 0x80) >> 7);
    REPORT("&B", (SREG(24) & 0x80) >> 7);
    REPORT("&C", (SREG(21) & 0x20) >> 5);
    REPORT("&D", (SREG(21) & 0x18) >> 3);
    REPORT("&E", s39ToE[((SREG(39) & 0x80) >> 5) | (SREG(39) & 0x03)]);
    REPORT("&G", (SREG(23) & 0xc0) >> 6);
    REPORT("&I", (SREG(39) & 0x30) >> 4);
    REPORT("&J", SREG(21) & 0x01);
    REPORT("&K", SREG(49) & 0x1f);
    REPORT("&L", (SREG(27) & 0x04) >> 2);
    REPORT("&N", SREG(24) & 0x01);
    REPORT("&O", (SREG(24) & 0x02) >> 1);
    REPORT("&P", (SREG(22) & 0x80) >> 7);
    if ((SREG(27) & 0x03) > 0)
        REPORT("&Q", SREG(27) & 0x03);
    else if ((SREG(36) & 0x04) && (SREG(36) & 0x08))
        REPORT("&Q", 6);
    else if (SREG(36) & 0x08)
        REPORT("&Q", 7);
    else if (SREG(36) & 0x04)
        REPORT("&Q", 5);
    else if (SREG(36) & 0x01)
        REPORT("&Q", 4);
    else
        REPORT("&Q", 0);
    REPORT("&R", (SREG(21) & 0x04) >> 2);
    REPORT("&S", (SREG(21) & 0x40) >> 6);
    REPORT("&U", (SREG(24) & 0x04) >> 2);
    REPORT("&X", (SREG(27) & 0x30) >> 4);
    if (stored) {
        _eeprom_read_data__FUsT1PUc(4, 1, &option);
        option &= 0x0f;
        REPORT("&Y", option);
    }
    REPORT("%C", (SREG(24) & 0x04) >> 2);
    _send_conf_to_dte__FPcUcT2("%D", SREG(38), 3);
    REPORT("\\A", SREG(28) & 0x03);
    REPORT("\\C", s24ToC[SREG(24) & 0x03]);
    _send_conf_to_dte__FPcUcT2("\\F", SREG(46), 3);
    REPORT("\\G", (SREG(49) & 0x10) >> 4);
    if (SREG(24) & 0x80)
        REPORT("\\J", 0);
    else
        REPORT("\\J", 1);
    REPORT("\\K", breakToK[(SREG(39) & 0x30) >> 4]);
    if ((SREG(27) & 0x03) > 0)
        REPORT("\\N", 1);
    else
        REPORT("\\N", s36ToN[SREG(36) & 0x0f]);
    if (!(SREG(24) & 0x20) && (SREG(24) & 0x40))
        REPORT("\\V", 1);
    else
        REPORT("\\V", 0);
    if (stored)
        _send_conf_to_dte__FPcUcT2("@C", SREG(56), 3);
    _send_dc_cr_lf__Fv();
    line_length = 0;
    if (stored)
        list = storedList;
    else
        list = activeList;
    while (*list != 255) {
        if (*list >= 100)
            width = 3;
        else
            width = 2;
        _convert_value_to_ascii__FUlUcT2Pc(*list, 10, width, number);
        out = label;
        digit = number;
        *out++ = 'S';
        while (width--)
            *out++ = *digit++;
        *out++ = '=';
        *out = 0;
        _send_conf_to_dte__FPcUcT2(label, Sregisters[*list++], 3);
    }
}

void _send_list_of_dial_string__FUcT1(unsigned char first, unsigned char last)
{
    unsigned short at;
    unsigned short end;
    unsigned char c;
    char number[2];
    unsigned char slot;

    _send_dc_cr_lf__Fv();
    _send_message__FPc("PHONE NUMBERS :");
    _send_dc_cr_lf__Fv();
    for (slot = first; slot <= last; slot++) {
        _eeprom_read_data__FUsT1PUc(slot * 2 + 12, 2, (unsigned char *)&at);
        _eeprom_read_data__FUsT1PUc((slot + 1) * 2 + 12, 2, (unsigned char *)&end);
        _send_message__FPc("&Z");
        _convert_value_to_ascii__FUlUcT2Pc(slot, 10, 1, number);
        _send_message__FPc(number);
        _send_message__FPc("=");
        while (at < end) {
            _eeprom_read_data__FUsT1PUc(at++, 1, &c);
            _message_byte_to_dte__FUc(c);
        }
        continue;
    }
}

void _send_conf_to_dte__FPcUcT2(char *name, unsigned char value, unsigned char width)
{
    char number[11];
    char *digit;

    if (line_length > 74) {
        line_length = 0;
        _send_dc_cr_lf__Fv();
    }
    while (*name != 0) {
        _message_byte_to_dte__FUc(*name++);
        line_length++;
    }
    _convert_value_to_ascii__FUlUcT2Pc(value, 10, width, number);
    digit = number;
    while (*digit != 0) {
        _message_byte_to_dte__FUc(*digit++);
        line_length++;
    }
    if (line_length <= 74) {
        _message_byte_to_dte__FUc(' ');
        line_length++;
    }
}

void _send_dc_cr_lf__Fv(void)
{
    _message_byte_to_dte__FUc(S3_THEN);
    _message_byte_to_dte__FUc(S4_MASK);
}

static void at_store(unsigned char profile)
{
    if (profile < 4)
        _write_profile_to_eeprom__FUcPUc(profile, Sregisters);
    else
        FAIL;
}

static void at_percent(void)
{
    unsigned char next;
    unsigned char letter;
    unsigned char value;

    _advance_ptr_and_eliminate_space__Fv();
    letter = ptr_CMD_ALT[0];
    next = ptr_CMD_ALT[1];
    _advance_ptr_and_eliminate_space__Fv();
    value = _read_number__Fv();
    switch (letter) {
    case 'C':
        if (value > 1) {
            FAIL;
        } else if (value == 0) {
            SREG(24) &= 0xfb;
        } else {
            SREG(24) |= 0x04;
            SREG(42) |= 0xc0;
        }
        break;
    case 'H':
        /* %H transmits test signals for PTT approval (homologation) */
        if (cur_cnt->resetFlags & 0x0400) {
            FAIL;
            return;
        }
        if (next == 'L') {
            at_countryByte();
            return;
        }
        at_hook();
        if (value <= 15) {
            _dp_set_dtmf__FUcT1(cur_cnt->toneLevel, cur_cnt->toneTable);
            _dp_transmit_PTT__FUcT1T1(value, (SREG(23) & 0xc0) >> 6, cur_cnt->toneLevel);
        } else {
            if (value >= 56)
                _scm_set_PTT_homologation_phase__Fv();
            _dp_transmit_PTT__FUcT1T1(value, (SREG(23) & 0xc0) >> 6, SREG(35));
        }
        break;
    case 'L':
        at_lineReport(value);
        break;
    default:
        FAIL;
        break;
    }
}

static void at_countryByte(void)
{
    char number[11];
    unsigned char index;
    unsigned char value;
    unsigned char *record;

    _advance_ptr_and_eliminate_space__Fv();
    index = _read_number__Fv();
    if (index > sizeof(*cur_cnt)) {
        FAIL;
        return;
    }
    record = (unsigned char *)cur_cnt;
    if (*ptr_CMD_ALT == '?') {
        _advance_ptr_and_eliminate_space__Fv();
        _convert_value_to_ascii__FUlUcT2Pc(record[index], 16, 2, number);
        _send_cr_lf__Fv();
        _send_message__FPc(number);
        _send_cr_lf__Fv();
    } else if (*ptr_CMD_ALT == '=') {
        _advance_ptr_and_eliminate_space__Fv();
        value = 0;
        do {
            value <<= 4;
            value += at_hexDigit(*ptr_CMD_ALT);
            _advance_ptr_and_eliminate_space__Fv();
        } while (*ptr_CMD_ALT != S3_THEN);
        record[index] = value;
    } else {
        FAIL;
    }
}

/* %L9Y<address> dumps one 32-bit word, or <count> words if T<count> follows;
   =<value> writes one word instead. All three numbers are hex. */
static void at_memory(void)
{
    volatile union {
        unsigned long value;
        unsigned long *word;
    } at;
    char number[11];
    unsigned long value;
    unsigned char count;
    unsigned char i;

    _send_cr_lf__Fv();
    _send_cr_lf__Fv();
    at.value = 0;
    count = 1;
    _advance_ptr_and_eliminate_space__Fv();
    do {
        at.value <<= 4;
        at.value += at_hexDigit(*ptr_CMD_ALT);
        _advance_ptr_and_eliminate_space__Fv();
    } while (*ptr_CMD_ALT != S3_THEN && *ptr_CMD_ALT != '=' && *ptr_CMD_ALT != 'T');
    at.value &= ~1;
    if (*ptr_CMD_ALT != '=') {
        if (*ptr_CMD_ALT == 'T') {
            _advance_ptr_and_eliminate_space__Fv();
            count = at_hexDigit(*ptr_CMD_ALT);
            _advance_ptr_and_eliminate_space__Fv();
            if (*ptr_CMD_ALT != S3_THEN) {
                count <<= 4;
                count += at_hexDigit(*ptr_CMD_ALT);
                _advance_ptr_and_eliminate_space__Fv();
            }
        }
        if (count == 255)
            count--;
        for (i = 1; i <= count; i++) {
            _convert_value_to_ascii__FUlUcT2Pc(*at.word, 16, 8, number);
            _send_message__FPc(" ");
            _send_message__FPc(number);
            at.word++;
            if (i > 0 && i % 8 == 0)
                _send_cr_lf__Fv();
        }
    } else {
        value = 0;
        _advance_ptr_and_eliminate_space__Fv();
        do {
            value <<= 4;
            value += at_hexDigit(*ptr_CMD_ALT);
            _advance_ptr_and_eliminate_space__Fv();
        } while (*ptr_CMD_ALT != S3_THEN);
        *at.word = value;
    }
    _send_cr_lf__Fv();
}

static void at_lineReport(unsigned char page)
{
    char number[11];
    char bps[12];
    unsigned char tx;
    unsigned char rx;
    unsigned long type;
    unsigned short address;
    char showRate;

    if (page == 9) {
        if (*ptr_CMD_ALT == 'Y') {
            at_memory();
        } else if (*ptr_CMD_ALT == 'X') {
            _send_cr_lf__Fv();
            _advance_ptr_and_eliminate_space__Fv();
            address = at_hexDigit(*ptr_CMD_ALT) << 12;
            _advance_ptr_and_eliminate_space__Fv();
            address += at_hexDigit(*ptr_CMD_ALT) << 8;
            _advance_ptr_and_eliminate_space__Fv();
            address += at_hexDigit(*ptr_CMD_ALT) << 4;
            _advance_ptr_and_eliminate_space__Fv();
            address += at_hexDigit(*ptr_CMD_ALT);
            _advance_ptr_and_eliminate_space__Fv();
            _convert_value_to_ascii__FUlUcT2Pc(_dp_read_ram_location__FUs(address), 16, 8, number);
            _send_message__FPc(number);
        } else {
            FAIL;
        }
    } else if (ONLINE && page == 0) {
        _send_cr_lf__Fv();
        _convert_value_to_ascii__FUlUcT2Pc(_dp_read_rec_level__Fv(), 10, 3, number);
        _send_message__FPc(number);
        _send_cr_lf__Fv();
    } else if (ONLINE && page == 1) {
        showRate = 0;
        _send_cr_lf__Fv();
        _dp_get_modulation_type__FPUlPUcT2(&type, &tx, &rx);
        _send_message__FPc("Modulation type: ");
        switch (type & ~0x800000UL) {
        case 0x01:
            if (rx == 2)
                _send_message__FPc("Bell 103");
            else
                _send_message__FPc("Bell 1200");
            break;
        case 0x02:
            _send_message__FPc("V21 300");
            break;
        case 0x04:
            if (tx == 2)
                _send_message__FPc("V23 75TX/1200RX");
            else
                _send_message__FPc("V23 1200TX/75RX");
            break;
        case 0x08:
            if (rx == 4)
                _send_message__FPc("V22 1200");
            else if (rx == 3)
                _send_message__FPc("V22 600");
            break;
        case 0x10:
            if (rx == 4)
                _send_message__FPc("V22bis 1200");
            else
                _send_message__FPc("V22bis 2400");
            break;
        case 0x20:
            if (rx == 6)
                _send_message__FPc("V32 4800");
            else if (rx == 8 && (type & 0x800000UL))
                _send_message__FPc("V32 9600 (treillis coded)");
            else
                _send_message__FPc("V32 9600 (uncoded)");
            break;
        case 0x40:
            if (rx == 6)
                _send_message__FPc("V32bis 4800");
            else if (rx == 7)
                _send_message__FPc("V32bis 7200");
            else if (rx == 8)
                _send_message__FPc("V32bis 9600");
            else if (rx == 11)
                _send_message__FPc("V32bis 12000");
            else if (rx == 12)
                _send_message__FPc("V32bis 14400");
            else if (rx == 13)
                _send_message__FPc("V32terbo 16800");
            else if (rx == 14)
                _send_message__FPc("V32terbo 19200");
            break;
        case 0x80:
            _send_message__FPc("V34 ");
            showRate = 1;
            break;
        case 0x100:
            _send_message__FPc("K56 ");
            showRate = 1;
            break;
        case 0x200:
            _send_message__FPc("V90 ");
            showRate = 1;
            break;
        default:
            _send_message__FPc("message not listed");
            break;
        }
        if (showRate == 1) {
            sprintf(bps, "%d", (int)_ConvertTCISpeedToBps__FUc(_lestConvertDpRate__FUc(rx)));
            _send_message__FPc(bps);
        }
        _send_cr_lf__Fv();
        _send_message__FPc("Receive level: -");
        _convert_value_to_ascii__FUlUcT2Pc(_dp_read_rec_level__Fv(), 10, 3, number);
        _send_message__FPc(number);
        _send_cr_lf__Fv();
        if (type == 0x02 || type == 0x04 || type == 0x01) {
            _send_cr_lf__Fv();
        } else {
            _send_message__FPc("DSP`s Receive mean square error: 0x");
            _convert_value_to_ascii__FUlUcT2Pc(_dp_read_eqm__Fv(), 16, 4, number);
            _send_message__FPc(number);
            _send_cr_lf__Fv();
            if (type == 0x20 || type == 0x40 || type == 0x80 || type == 0x100 || type == 0x200) {
                _send_message__FPc("Round trip delay: ");
                _convert_value_to_ascii__FUlUcT2Pc(_dp_read_round_trip_delay__Fv(), 10, 4, number);
                _send_message__FPc(number);
                _send_message__FPc(" ms");
                _send_cr_lf__Fv();
                _send_message__FPc("Near echo level: -");
                _convert_value_to_ascii__FUlUcT2Pc(_dp_read_near_echo_level__Fv(), 10, 3, number);
                _send_message__FPc(number);
                _send_message__FPc(" dbm");
                _send_cr_lf__Fv();
                _send_message__FPc("Far echo level: -");
                _convert_value_to_ascii__FUlUcT2Pc(_dp_read_far_echo_level__Fv(), 10, 3, number);
                _send_message__FPc(number);
                _send_message__FPc(" dbm");
                _send_cr_lf__Fv();
            }
            _send_cr_lf__Fv();
        }
    } else if (page == 2 && !no_connection_yet) {
        _send_cr_lf__Fv();
        _send_message__FPc("Termination reason.......... ");
        if (SREG(45) == 1 || ONLINE)
            _send_message__FPc("LOCAL REQUEST");
        else
            _send_message__FPc("LINK DISCONNECT");
        _send_cr_lf__Fv();
        _send_message__FPc("Last Tx data rate........... ");
        _send_bps_message__FUc(last_connection_tx_speed);
        _send_cr_lf__Fv();
        _send_message__FPc("Highest Tx data rate........ ");
        _send_bps_message__FUc(max_connection_tx_speed);
        _send_cr_lf__Fv();
        _send_message__FPc("Last Rx data rate........... ");
        _send_bps_message__FUc(last_connection_rx_speed);
        _send_cr_lf__Fv();
        _send_message__FPc("Highest Rx data rate........ ");
        _send_bps_message__FUc(max_connection_rx_speed);
        _send_cr_lf__Fv();
        _send_message__FPc("Error correction protocol... ");
        if (Last_BMR27 & 0x80)
            _send_message__FPc("LAPM");
        else if (Last_BMR29 & 0x20)
            _send_message__FPc("MNP");
        else
            _send_message__FPc("NONE");
        _send_cr_lf__Fv();
        _send_message__FPc("Data compression............ ");
        if (Last_BMR29 & 0x80)
            _send_message__FPc("V42Bis");
        else
            _send_message__FPc("NONE");
        _send_cr_lf__Fv();
        _send_message__FPc("Line quality................ ");
        _convert_value_to_ascii__FUlUcT2Pc(_dp_read_eqm__Fv() >> 8, 10, 3, number);
        _send_message__FPc(number);
        _send_cr_lf__Fv();
    } else {
        FAIL;
    }
}

static unsigned char at_hexDigit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        c -= '0';
    else if (c >= 'A' && c <= 'F')
        c -= 'A' - 10;
    else
        FAIL;
    return c;
}

static void at_backslash(void)
{
    unsigned char letter;
    unsigned char value;

    _advance_ptr_and_eliminate_space__Fv();
    letter = *ptr_CMD_ALT;
    _advance_ptr_and_eliminate_space__Fv();
    value = _read_number__Fv();
    switch (letter) {
    case 'N':
        if (!ONLINE)
            at_errorControl(value);
        else
            FAIL;
        break;
    default:
        FAIL;
        break;
    }
}

static void at_errorControl(unsigned char mode)
{
    SREG(27) &= ~0x03;
    if (mode >= 8)
        FAIL;
    else if (mode == 0)
        SREG(36) = 0x22;
    else if (mode == 1)
        SREG(36) = 0x11;
    else if (mode == 2 || mode == 3)
        FAIL;
    else
        SREG(36) = (mode << 1) + (mode << 5);
}

static void at_tilde(void)
{
    unsigned char letter;

    _advance_ptr_and_eliminate_space__Fv();
    letter = *ptr_CMD_ALT;
    _advance_ptr_and_eliminate_space__Fv();
    switch (letter) {
    default:
        FAIL;
        break;
    }
}

static void at_dollar(void)
{
    unsigned char letter;

    _advance_ptr_and_eliminate_space__Fv();
    letter = *ptr_CMD_ALT;
    _advance_ptr_and_eliminate_space__Fv();
    if (letter != 'K')
        _read_number__Fv();
    /* inferred dead code: the literals of the removed key commands remain */
    if (0) {
        _send_message__FPc("Enter new key :");
        _send_message__FPc("Retype for verification :");
    }
    switch (letter) {
    default:
        FAIL;
        break;
    }
}

/* ends the key prompts; nothing calls it */
void _at_finish_key__Fc(char ok)
{
    CMD_BUF[2] = S3_THEN;
    interrogation.phase = 0;
    if (ok)
        at_com_result = AT_OK;
    else
        FAIL;
}

static void at_star(void)
{
    unsigned char letter;

    _advance_ptr_and_eliminate_space__Fv();
    letter = *ptr_CMD_ALT;
    _advance_ptr_and_eliminate_space__Fv();
    if (letter != 'D')
        _read_number__Fv();
    switch (letter) {
    default:
        FAIL;
        break;
    }
}

void _hangup_voice_call__FUc(unsigned char mode)
{
    (void)mode;
}

static void at_paren(void)
{
    unsigned char letter;

    _advance_ptr_and_eliminate_space__Fv();
    letter = *ptr_CMD_ALT;
    _advance_ptr_and_eliminate_space__Fv();
    _read_number__Fv();
    switch (letter) {
    default:
        FAIL;
        break;
    }
}

static void at_country(void)
{
    char number[11];
    unsigned char letter;
    unsigned char value;
    unsigned short code;
    char first;

    _advance_ptr_and_eliminate_space__Fv();
    letter = *ptr_CMD_ALT;
    _advance_ptr_and_eliminate_space__Fv();
    value = _read_number__Fv();
    switch (letter) {
    case 'C':
        if (*ptr_CMD_ALT == '?') {
            _advance_ptr_and_eliminate_space__Fv();
            _send_cr_lf__Fv();
            _convert_value_to_ascii__FUlUcT2Pc(SREG(56), 10, 1, number);
            _send_message__FPc(number);
            _send_cr_lf__Fv();
        } else if (*ptr_CMD_ALT == '=') {
            ptr_CMD_ALT++;
            if (*ptr_CMD_ALT == '?') {
                _advance_ptr_and_eliminate_space__Fv();
                _set_dte_for_message__Fv();
                _send_cr_lf__Fv();
                _send_message__FPc("(");
                first = 1;
                for (code = 0; code < 255; code++) {
                    if (_country_CheckCountry__FUc(code)) {
                        if (first)
                            first = 0;
                        else
                            _send_message__FPc(",");
                        _convert_value_to_ascii__FUlUcT2Pc(code, 10, 1, number);
                        _send_message__FPc(number);
                    }
                }
                _send_message__FPc(")");
                _send_cr_lf__Fv();
            } else {
                FAIL;
            }
        } else if (_country_CheckCountry__FUc(value)) {
            _eedrvSaveCountryCode__FUc(value);
            _country_InitCountry__FUc(value);
            _country_CheckAllSregDefaults__FPUc(Sregisters);
            SREG(56) = value;
        } else {
            FAIL;
        }
        break;
    default:
        FAIL;
        break;
    }
}

static void at_hash(void)
{
    ptr_CMD_ALT++;
    FAIL;
}

static void at_plus(void)
{
    at_plusResult(_v25terReadCommand__FPPUc(&ptr_CMD_ALT));
}

static void at_plusResult(unsigned char result)
{
    if (result == 2 && *ptr_CMD_ALT == S3_THEN)
        at_com_result = AT_QUIET;
    else if (result == 5)
        at_com_result = AT_STARTED;
    else if (result == 3)
        FAIL;
    else if (result == 4)
        at_com_result = AT_BUSY;
    else if (*ptr_CMD_ALT == ';')
        ptr_CMD_ALT++;
}

static void at_bang(void)
{
    unsigned char *next = ptr_CMD_ALT + 1;
    unsigned char letter;

    if (S3_THEN != ' ')
        while (*next == ' ')
            next++;
    if (*next == S3_THEN) {
        at_register(last_s_used);
        return;
    }
    _advance_ptr_and_eliminate_space__Fv();
    letter = *ptr_CMD_ALT;
    _advance_ptr_and_eliminate_space__Fv();
    _read_number__Fv();
    switch (letter) {
    case '+':
    default:
        FAIL;
        break;
    }
}

unsigned char _read_number__Fv(void)
{
    unsigned char value = 0;

    while (*ptr_CMD_ALT >= '0' && *ptr_CMD_ALT <= '9') {
        value = value * 10 + *ptr_CMD_ALT - '0';
        _advance_ptr_and_eliminate_space__Fv();
    }
    return value;
}

static void at_skip(void)
{
    while ((*ptr_CMD_ALT == ',' || *ptr_CMD_ALT <= ' ' || *ptr_CMD_ALT > '~') && *ptr_CMD_ALT != S3_THEN)
        ptr_CMD_ALT++;
}

void _advance_ptr_and_eliminate_space__Fv(void)
{
    ptr_CMD_ALT++;
    if (S3_THEN != ' ')
        while (*ptr_CMD_ALT == ' ')
            ptr_CMD_ALT++;
}

char _isphonedigit__FUc(unsigned char c)
{
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'D') || c == '*' || c == '#';
}

static char at_lineFree(void)
{
    unsigned char *next = ptr_CMD_ALT;

    while (*next == ' ')
        next++;
    /* with this country flag, a bare ATA or ATD takes over the call of a phone
       on the line, and fails if no phone is using it */
    if (*next == SREG(3) && (cur_cnt->resetFlags & 0x0020)) {
        if (!_li_get_lcs__Fv()) {
            FAIL;
            return 0;
        }
    } else if (!OFF_HOOK && _li_get_lcs__Fv()) {
        _send_coded_message__FUcPc(99, 0);
        at_com_result = AT_QUIET;
        return 0;
    }
    return 1;
}

char _copy_dial_string__FPUcT1(unsigned char *to, unsigned char *from)
{
    unsigned char n = 0;

    while (*from != S3_THEN && *from != 0) {
        *to++ = *from++;
        if (++n > 70)
            return 0;
    }
    *to = S3_THEN;
    return 1;
}

static void at_begin(void)
{
    unsigned char letter;

    at_com_result = AT_BUSY;
    if (BMR(1) & 0x40) {
        if (_timer_expired__FUl(at_command_timer)) {
            _dp_start_sending_clear_down__Fv();
            maintain_phase = 8;
        }
        return;
    }
    if (BMR(5) & 0x10) {
        if (_vxd_dte_tx_buff_empty__Fc(0) || _timer_expired__FUl(at_command_timer)) {
            at_reset(pendingProfile);
            at_com_result = AT_OK;
        }
        return;
    }
    if (!(BMR(7) & 0x01))
        return;
    if (BMR(11) & 0x02) {
        if (((BMR(7) & 0x08) && !(BMR(4) & 0x10) && !(BMR(11) & 0x10) && ((SREG(14) & 0x80) || !(SREG(31) & 0x08))) ||
            !_target_get_TD__Fv()) {
            BMR(11) &= 0xfd;
            BMR(5) &= 0xfe;
            at_com_result = AT_OK;
            return;
        } else if (!_timer_expired__FUl(OFF_HOOK_TIM) || SREG(1)) {
            return;
        }
        BMR(11) &= 0xfd;
        if (!(BMR(5) & 0x01)) {
            letter = 0;
            while (letter != 'A' && letter != 'D')
                letter = *--ptr_CMD_ALT;
            at_com_result = AT_NEXT;
            return;
        }
    }
    if (BMR(5) & 0x01) {
        if (BMR(5) & 0x02) {
            if (_get_ring_state__Fv())
                return;
            at_answer();
        } else if (BMR(5) & 0x04) {
            at_hangUp();
        } else if (BMR(5) & 0x08) {
            at_dial();
        }
        return;
    }
    if (BMR(16) & 0x01) {
        BMR(16) &= ~0x01;
        at_com_result = AT_NEXT;
        return;
    }
    if (_timer_expired__FUl(CMD_ECHO_TIM)) {
        if (CMD_B_PT > 128) {
            FAIL;
            return;
        }
        ptr_CMD_ALT = CMD_BUF;
        BMR(7) &= ~0x08;
        if (ptr_CMD_ALT[1] != 'T' && ptr_CMD_ALT[1] != '/') {
            at_com_result = AT_QUIET;
            return;
        }
        ptr_CMD_ALT++;
        ptr_CMD_ALT++;
        at_com_result = AT_NEXT;
        _set_dte_for_message__Fv();
    }
}

static void at_end(unsigned char unused)
{
    (void)unused;
    switch (at_com_result) {
    case AT_OK:
        _send_coded_message__FUcPc(0, 0);
        break;
    case AT_ERROR:
        _send_coded_message__FUcPc(4, 0);
        SS41 = 0;
        break;
    case AT_NO_CARRIER:
        _send_coded_message__FUcPc(3, 0);
        SS41 = 0;
        break;
    }
    if (at_com_result != AT_STARTED && at_com_result != AT_BUSY) {
        BMR(6) &= ~0x40;
        S3_THEN = SREG(3);
        _v25terUpdateV25terPar__Fv();
        _update_OIS__Fv();
        _cmd_OIS__Fv();
        _set_command_mode__Fv();
    }
    if (at_com_result != AT_BUSY) {
        if (SREG(27) != s27_copy || SREG(31) != s31_copy) {
            s27_copy = SREG(27);
            s31_copy = SREG(31);
            if (!(BMR(6) & 0x02) && at_com_result != AT_STARTED)
                _set_command_mode__Fv();
        }
        if (SREG(31) & 0x10) {
            _TCI_got_format__FUcT1(fixed_dte_speed, fixed_dte_format);
            if (!(BMR(6) & 0x02) && at_com_result != AT_STARTED)
                _set_command_mode__Fv();
        }
        CMD_B_PT = 0;
        BMR(7) &= ~0x01;
        BMR(7) &= ~0x08;
    }
    at_com_result = AT_NEXT;
}

static char at_barred(unsigned char *number)
{
    unsigned char skip = 0;
    unsigned char state;

    if (*number >= 'I' && *number <= 'Z')
        skip = 1;
    state = _BL_Checking__FPUc(number + skip);
    if (state == 3 || state == 2) {
        if (!(SREG(14) & 0x08)) {
            _send_message__FPc("29");
            _message_byte_to_dte__FUc(SREG(3));
        } else if (state == 2) {
            _BL_Dial_Delay__Fv();
        } else {
            _send_cr_lf__Fv();
            _send_message__FPc("BLACKLISTED");
            _send_cr_lf__Fv();
        }
        return 1;
    }
    return 0;
}

void _atcomResetBlackList__Fv(void)
{
    _BL_Condition__FUc(0x80);
}
