/* modem.lib util_mod.obj: modem reset, going on and off line, command mode and the DTR rules. */
typedef struct {
    unsigned short max, min;
} Span;

typedef struct {
    Span on1, off1, on2, off2;
} Cadence;

typedef struct {
    unsigned char name[32];
    unsigned short id;
    unsigned char toneLevel, toneTable, toneOn, toneOff;
    unsigned short pulseBreak, fastPulseBreak, pulsePause, fastPulsePause;
    unsigned char pulseFormat;
    Cadence busy, ringback, unobtainable, congested, dialtone;
    unsigned long firstDialtone, nextDialtone;
    unsigned char pumpOpt1, pumpOpt2, s35;
    unsigned short ringOff, ringOn;
    unsigned short blOptions, blDelayAfter, blDelaySecs, blBarAfter, blBarMins, blExpireMins;
    unsigned short blCountEvents, blReservedEvents, blClearNumber, blClearAll;
    unsigned short redialDelay, answerToneTime, blindDialDelay, muteDelay, unmuteDelay;
    unsigned short hookFlashTime, options, resetFlags, handshakeTones;
} country_st;

extern country_st *cur_cnt;
extern const unsigned char S_REG[80];
extern unsigned char Sregisters[80];
extern unsigned char BMRregisters[33];
extern unsigned char OISregisters[29];
extern unsigned char timer_at_4k8;
extern unsigned char PwrUpWithSpeed;
extern unsigned char Z_COMMAND;
extern unsigned char S3_THEN;
extern unsigned char S4_MASK;
extern unsigned char SS22;
extern unsigned char SS41;
extern unsigned char s27_copy;
extern unsigned char s31_copy;
extern unsigned char speed_of_AT;
extern unsigned char format_of_AT;
extern unsigned char speed_of_dce;
extern unsigned char fixed_dte_speed;
extern unsigned char fixed_dte_format;
extern unsigned char CMD_BUF[129];
extern unsigned short CMD_B_PT;
extern unsigned char dial_buffer[72];
extern unsigned long dp_mod_types;
extern unsigned char dp_max_rate;
extern unsigned char max_info_field;
extern unsigned char bit_oriented_mode;
extern unsigned char cmd_parameter_buffer[30];
extern unsigned char cmd_response_buffer[];
extern unsigned long TIM_10MS;
extern unsigned long ON_LI_TIM;
extern unsigned long OFF_HOOK_TIM;
extern unsigned long dtr_timer;
extern unsigned char maintain_phase;
extern char carrier_off;
extern unsigned char ties_phase;

#define SREG(n) (*(unsigned char *)(Sregisters + (n)))
#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define ORIGINATE (SREG(14) & 0x80)
#define ONLINE (BMR(6) & 0x08)

void _target_set_TCI_timer__FUs(unsigned short ticks);
void _target_dip_switch__FPUc(unsigned char *regs);
void _targetReadCurrentSregistersFile__Fv(void);
void _target_set_volume__FUc(unsigned char volume);
void _li_set_hook__FUc(unsigned char on);
void _li_set_mute__Fc(char on);
void _li_set_rj11__Fc(char on);
char _li_get_lcs__Fv(void);
void _eedrvTestEeprom__FPUc(unsigned char *regs);
void _set_dumb_bit__Fv(void);
void _vxd_dte_set_ri__Fc(char on);
void _vxd_dte_set_cts__Fc(char on);
void _vxd_dte_set_dcd__Fc(char on);
void _vxd_dte_set_dsr__Fc(char on);
void _dte_set_tst__Fc(char on);
char _vxd_dte_get_dtr__Fv(void);
void _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(unsigned char type, unsigned char speed, unsigned char format,
                                                 unsigned char flow, unsigned char escape, unsigned char guard,
                                                 unsigned char xon, unsigned char xoff, unsigned char breaks);
void _dce_set_interface__FUcT1T1T1T1T1T1(unsigned char type, unsigned char speed, unsigned char format,
                                         unsigned char flow, unsigned char xon, unsigned char xoff,
                                         unsigned char breaks);
void _TCI_got_format__FUcT1(unsigned char speed, unsigned char format);
void _restart_TIES__Fv(void);
void _dp_reset_data_pump__Fv(void);
void _dp_init_data_pump__FUcT1(unsigned char opt1, unsigned char opt2);
void _dp_get_avail_mod_type__FPUlPUc(unsigned long *types, unsigned char *rate);
unsigned long _dp_get_v8_status__Fv(void);
unsigned short _dp_read_round_trip_delay__Fv(void);
void _dp_off_hook__Fv(void);
void _dp_on_hook__Fv(void);
char _dp_test__Fv(void);
void _BL_Condition__FUc(unsigned char event);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);
void _cmd_START_DATA__Fv(void);
void _cmd_STOP_DATA__Fv(void);
void _cmd_HALT__Fv(void);
void _maintain__FUc(unsigned char online);
void _send_connect_message__Fv(void);
void _send_carrier_message__Fv(void);
void _send_coded_message__FUcPc(unsigned char code, const char *text);
void _message_byte_to_dte__FUc(unsigned char c);

void _update_SS22__Fv(void);
void _enter_escape_mode__Fv(void);
void _set_on_line_cmd__Fv(void);
void _set_command_mode__Fv(void);
void _set_dte_for_message__Fv(void);
void _GetXonXoffValues__FPUcT1(unsigned char *xon, unsigned char *xoff);

const unsigned char invert_byte_table[256] = {
#define R2(n) n, n + 0x80, n + 0x40, n + 0xc0
#define R4(n) R2(n), R2(n + 0x20), R2(n + 0x10), R2(n + 0x30)
#define R6(n) R4(n), R4(n + 0x08), R4(n + 0x04), R4(n + 0x0c)
    R6(0), R6(2), R6(1), R6(3)
};
#define COPYRIGHT "(C)COPYRIGHT TRISIGNAL COMMUNICATIONS INC. 1994, ALL RIGHTS RESERVED"
/* nothing reads utilCopyright, utilUnused or utilCopyright2 */
const char utilCopyright[] = COPYRIGHT;
/* terminal format by S23's parity field */
const unsigned char S23_to_fmt[4] = {12, 16, 13, 40};
static const unsigned char resultBits[8] = {0, 0x6a, 0x7e, 0x7e, 0x40, 0x50, 0x60, 0x70};
static const unsigned char linkModes[16] = {0, 1, 0, 0, 2, 3, 3, 3, 4, 7, 7, 7, 5, 6, 6, 6};
const unsigned char utilUnused[7] = {1, 8, 9};
const char utilCopyright2[] = COPYRIGHT;

#define RESET_KEEP_PUMP 0xfd
#define RESET_DTR_DROP 0xfe
#define RESET_POWER_UP 0xff

/* how: profile 0 to 3, or a RESET_ value; BMR(8) bit 2 or PwrUpWithSpeed overrides it with RESET_DTR_DROP */
void _modem_reset__FUc(unsigned char how)
{
    unsigned char i;
    unsigned char *to;
    const unsigned char *from;

    _target_set_TCI_timer__FUs(100);
    timer_at_4k8 = 0;
    _vxd_dte_set_ri__Fc(1);
    _vxd_dte_set_cts__Fc(0);
    _dte_set_tst__Fc(1);
    _li_set_hook__FUc(1);
    if ((BMR(8) & 0x04) || PwrUpWithSpeed) {
        how = RESET_DTR_DROP;
        PwrUpWithSpeed = 0;
    }
    to = BMRregisters;
    for (i = 0; i < (unsigned char)sizeof(BMRregisters); i++)
        *to++ = 0;
    from = S_REG;
    to = Sregisters;
    for (i = 0; i < 80; i++)
        *to++ = *from++;
    if (how < 4) {
        BMR(4) |= 0x20;
        Z_COMMAND = how;
    }
    _eedrvTestEeprom__FPUc(Sregisters);
    _target_dip_switch__FPUc(Sregisters);
    _targetReadCurrentSregistersFile__Fv();
    if (cur_cnt->options & 0x0100)
        _li_set_mute__Fc(0);
    _set_dumb_bit__Fv();
    S4_MASK = SREG(4) & 0x7f;
    S3_THEN = SREG(3);
    s27_copy = SREG(27);
    s31_copy = SREG(31);
    if (SREG(0) == 1 && (cur_cnt->resetFlags & 0x0001))
        SREG(0)++;
    if (SREG(0) == 2 && (cur_cnt->resetFlags & 0x2000))
        SREG(0)++;
    /* the country turns &D0 or &D1 into &D2; &D3 stays */
    if (!(SREG(21) & 0x10) && (cur_cnt->resetFlags & 0x0010)) {
        SREG(21) &= ~0x18;
        SREG(21) |= 0x10;
    }
    if (how >= 4) {
        speed_of_AT = SREG(20);
        format_of_AT = S23_to_fmt[(SREG(23) & 0x30) >> 4];
    } else {
        _TCI_got_format__FUcT1(speed_of_AT, format_of_AT);
    }
    fixed_dte_speed = speed_of_AT;
    fixed_dte_format = format_of_AT;
    CMD_BUF[0] = 'A';
    CMD_BUF[1] = 'T';
    CMD_BUF[2] = SREG(3);
    CMD_B_PT = 0;
    if (how != RESET_KEEP_PUMP) {
        _dp_reset_data_pump__Fv();
        _dp_get_avail_mod_type__FPUlPUc(&dp_mod_types, &dp_max_rate);
        _target_set_volume__FUc(0);
    }
    _dp_get_avail_mod_type__FPUlPUc(&dp_mod_types, &dp_max_rate);
    _update_SS22__Fv();
    _li_set_rj11__Fc(1);
    if (!_vxd_dte_get_dtr__Fv())
        BMR(16) |= 0x08;
    if (!(SREG(21) & 0x20))
        _vxd_dte_set_dcd__Fc(0);
    else
        _vxd_dte_set_dcd__Fc(1);
    if (SREG(21) & 0x02) {
        if (!(SREG(21) & 0x20))
            _vxd_dte_set_dsr__Fc(0);
        else
            _vxd_dte_set_dsr__Fc(1);
    } else {
        if (!(SREG(21) & 0x40))
            _vxd_dte_set_dsr__Fc(0);
        else
            _vxd_dte_set_dsr__Fc(1);
    }
    if (SREG(49) & 0x40)
        SREG(14) |= 0x04;
    dial_buffer[0] = SREG(3);
    if (how == RESET_POWER_UP && (SREG(27) & 0x04))
        BMR(11) |= 0x10;
}

/* pads with zeros to width; the SDK drops the last digit of a ten digit value */
void _convert_value_to_ascii__FUlUcT2Pc(unsigned long value, unsigned char base, unsigned char width, char *out)
{
    unsigned char n = 1;
    unsigned long scale = 1;
    char digit;

    while (value / scale > (unsigned long)(base - 1)) {
        scale = scale * base;
        n++;
    }
    while (n++ < width)
        *out++ = '0';
    n = 1;
    do {
        digit = value / scale;
        value -= digit * scale;
        scale /= base;
        if (digit >= 10)
            digit += 'A' - 10;
        else
            digit += '0';
        *out = digit;
        out++;
    } while (scale > 0 && n++ <= 8);
    *out = 0;
}

unsigned char _is_hex_number__FUc(unsigned char c)
{
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F'))
        return 1;
    return 0;
}

void _update_SS22__Fv(void)
{
    SS22 = resultBits[(SREG(22) & 0x70) >> 4] | (SS22 & 0x81);
}

/* S44 reports the protocol: 0 none, 2 to 5 that MNP class, 6 LAPM, 7 LAPM with V.42bis, 8 MNP with V.42bis */
void _update_S44__Fv(void)
{
    if (BMR(29) & 0x20) {
        if (BMR(29) & 0x80) {
            if (BMR(29) & 0x01)
                SREG(44) = 8;
            else
                SREG(44) = 5;
        } else if (max_info_field) {
            SREG(44) = 4;
        } else if (bit_oriented_mode) {
            SREG(44) = 3;
        } else {
            SREG(44) = 2;
        }
    } else if (BMR(27) & 0x80) {
        if (!(BMR(29) & 0x80))
            SREG(44) = 6;
        else
            SREG(44) = 7;
    } else {
        SREG(44) = 0;
    }
}

/* fills cmd_parameter_buffer with the 29 option bytes of error control, from the S registers and the modem's
   state, then a checksum byte that makes all 30 add up to 0 modulo 256 */
void _update_OIS__Fv(void)
{
    unsigned char v;
    unsigned char w;
    unsigned short wait;
    unsigned long v8;
    unsigned char *p;

    v8 = _dp_get_v8_status__Fv() & 1;
    v = 0xc0;
    if (SREG(27) & 0x03) {
        v |= 1;
    } else {
        w = SREG(36);
        if (v8 && ((SREG(36) & 0x08) || (SREG(36) & 0x80)))
            w &= 0x88;
        if (ORIGINATE)
            v |= linkModes[w & 0x0f];
        else
            v |= linkModes[(w & 0xf0) >> 4];
    }
    cmd_parameter_buffer[0] = v;
    v = 0;
    v = (SREG(28) & 0x03) << 4;
    if (SREG(24) & 0x02)
        v |= 0x40;
    if (SREG(24) & 0x01)
        v |= 0x80;
    v |= 0x08;
    if (!(SREG(39) & 0x20)) {
        if (SREG(39) & 0x10)
            v |= 0x02;
        else
            v |= 0x04;
    }
    if (SREG(42) & 0x02)
        v |= 0x01;
    cmd_parameter_buffer[1] = v;
    v = SREG(46) & 0x7f;
    if (SREG(24) & 0x04)
        v |= 0x80;
    cmd_parameter_buffer[2] = v;
    wait = (SREG(28) & 0x7c) >> 2;
    if (BMR(6) & 0x01) {
        wait += _dp_read_round_trip_delay__Fv() / 50;
        if (wait > 31)
            wait = 31;
    }
    cmd_parameter_buffer[3] = wait << 3;
    v = SREG(40);
    if (v > 127)
        v = 127;
    v |= 0x80;
    cmd_parameter_buffer[4] = v;
    v = 0;
    if (!(BMR(10) & 0x10) && (SREG(49) & 0x0f)) {
        if (SREG(49) & 0x04)
            v = 0x20;
        else if ((SREG(49) & 0x03) == 3)
            v = 0x60;
        else if (SREG(49) & 0x01)
            v = 0x40;
        else
            v = 0x80;
    }
    cmd_parameter_buffer[5] = v;
    v = 0x80;
    if (BMR(10) & 0x04)
        v |= 0x40;
    v |= 0x10;
    cmd_parameter_buffer[6] = v;
    v = 0;
    if (ORIGINATE)
        v |= 0x80;
    if (!speed_of_dce) {
        if (ORIGINATE)
            v |= 0x20;
        else
            v |= 0x40;
    }
    cmd_parameter_buffer[7] = v;
    cmd_parameter_buffer[8] = SREG(29);
    v = SREG(30) & ~0x40;
    if ((v & 0x1f) > 15)
        v = (v & ~0x1f) | 0x0f;
    if ((SREG(28) & 0x80) && !v8)
        v |= 0x40;
    cmd_parameter_buffer[9] = v;
    v = 0;
    if ((SREG(32) & 0x80) || SREG(16))
        v |= 0x40;
    v |= (SREG(32) & 0x0c) << 2;
    if (!(SREG(27) & 0x03)) {
        if ((ORIGINATE && (SREG(36) & 0x01) && !(SREG(36) & 0x02)) ||
            (!ORIGINATE && (SREG(36) & 0x10) && !(SREG(36) & 0x20)))
            v |= 0x08;
    }
    if (SREG(30) & 0x40)
        v |= 0x04;
    cmd_parameter_buffer[10] = v;
    v = 0;
    if (SREG(49) & 0x08)
        v |= 0x80;
    if (SREG(49) & 0x10)
        v |= 0x40;
    if (SREG(42) & 0x01)
        v |= 0x20;
    if (SREG(32) & 0x01)
        v |= 0x10;
    v |= (SREG(42) & 0xc0) >> 4;
    cmd_parameter_buffer[11] = v;
    _GetXonXoffValues__FPUcT1(&v, &w);
    cmd_parameter_buffer[12] = v;
    cmd_parameter_buffer[13] = w;
    v = 0;
    v = SREG(47) & 0x7f;
    cmd_parameter_buffer[14] = v;
    v = 0;
    v = SREG(48) & 0x7f;
    cmd_parameter_buffer[15] = v;
    if (SREG(49) & 0x40)
        cmd_parameter_buffer[16] = 0x80;
    else
        cmd_parameter_buffer[16] = SREG(2);
    cmd_parameter_buffer[17] = SREG(12);
    cmd_parameter_buffer[18] = SREG(38);
    cmd_parameter_buffer[19] = SREG(67);
    cmd_parameter_buffer[20] = SREG(10);
    cmd_parameter_buffer[21] = SREG(33);
    cmd_parameter_buffer[22] = SREG(37);
    v = 0;
    v |= SREG(39) & 0x80;
    v |= (SREG(32) & 0x10) << 2;
    v |= (BMR(26) & 0x80) >> 1;
    v |= (SREG(24) & 0x10) << 1;
    cmd_parameter_buffer[23] = v;
    cmd_parameter_buffer[24] = 30;
    v = 0;
    if (SREG(21) & 0x80)
        v |= 0x40;
    v |= (SREG(42) & 0x3c) >> 2;
    if (!(SREG(24) & 0x80))
        v |= 0x10;
    if (SREG(72) & 0x03)
        v |= 0x20;
    cmd_parameter_buffer[25] = v;
    cmd_parameter_buffer[26] = SREG(74);
    cmd_parameter_buffer[27] = speed_of_AT;
    cmd_parameter_buffer[28] = speed_of_dce;
    if ((cmd_parameter_buffer[0] & 0x0f) == 1) {
        cmd_parameter_buffer[0] &= ~0x0f;
        cmd_parameter_buffer[5] &= 0x1f;
        cmd_parameter_buffer[25] |= 0x10;
    }
    v = 0;
    w = sizeof(OISregisters);
    p = cmd_parameter_buffer;
    while (w--)
        v += *p++;
    cmd_parameter_buffer[29] = -v;
}

void _init_on_line__Fv(void)
{
    SREG(45) = 0;
    ON_LI_TIM = TIM_10MS;
    if (SREG(21) & 0x01)
        _li_set_rj11__Fc(0);
    else
        _li_set_rj11__Fc(1);
    if (!(BMR(9) & 0x80))
        _dp_init_data_pump__FUcT1(cur_cnt->pumpOpt1, cur_cnt->pumpOpt2);
    BMR(9) |= 0x80;
    _li_set_hook__FUc(0);
    _dp_off_hook__Fv();
    BMR(4) &= 0xef;
    if ((SREG(27) & 0x0c) > 2)
        BMR(4) |= 0x10;
}

void _umCarrierDetected__Fv(void)
{
    _send_carrier_message__Fv();
}

static void StartData(void);

void _connect__Fv(void)
{
    SS41 = 0;
    if (ORIGINATE)
        _BL_Condition__FUc(0x80);
    _update_S44__Fv();
    BMR(10) |= 0x20;
    _setup_timer__FPUlUl(&dtr_timer, SREG(25) * 100);
    _send_connect_message__Fv();
    StartData();
}

static void StartData(void)
{
    _restart_TIES__Fv();
    BMR(7) &= ~0x01;
    maintain_phase = 4;
    if (BMR(3) & 0x20) {
        /* a test pattern runs: stay in command mode */
        BMR(6) = (BMR(6) & 0xb8) | 0x08 | 0x04;
        _set_command_mode__Fv();
    } else {
        BMR(6) = (BMR(6) & 0xb8) | 0x08 | 0x02;
        _cmd_START_DATA__Fv();
    }
}

void _carrier_lost__Fv(void)
{
    carrier_off = 1;
    cmd_parameter_buffer[0] = 0;
    cmd_response_buffer[0] = 0xff;
    _cmd_HALT__Fv();
    maintain_phase = 6;
}

void _go_off_line__Fv(void)
{
    if (BMR(9) & 0x80) {
        if (ONLINE)
            ON_LI_TIM = TIM_10MS - ON_LI_TIM;
        _TCI_got_format__FUcT1(speed_of_AT, format_of_AT);
        _li_set_hook__FUc(1);
        BMR(9) &= ~0x80;
        _dce_set_interface__FUcT1T1T1T1T1T1(7, 8, 16, 0, 0, 0, 1);
        _dp_on_hook__Fv();
        _target_set_volume__FUc(0);
        BMR(3) &= ~0xe8;
        BMR(6) &= 0xf0;
        BMR(10) &= 0xfb;
        BMR(12) &= 0xde;
        BMR(16) &= 0x7f;
        BMR(16) &= 0xfd;
        BMR(20) &= 0x7f;
        BMR(21) &= (unsigned char)~0x50;
        BMR(26) &= 0x1f;
        BMR(27) &= ~0x80;
        BMR(29) &= ~0x20;
        SREG(16) &= 0x02;
        SREG(1) = 0;
        if (SREG(21) & 0x20)
            _vxd_dte_set_dcd__Fc(1);
        if (SREG(21) & 0x40)
            _vxd_dte_set_dsr__Fc(1);
        _vxd_dte_set_cts__Fc(0);
        _dte_set_tst__Fc(1);
        _setup_timer__FPUlUl(&OFF_HOOK_TIM, cur_cnt->redialDelay);
        _dp_test__Fv();
        BMR(11) &= 0xdf;
    }
    _maintain__FUc(0);
}

/* the force functions act as if the terminal had typed a command line */
#define RUN_COMMAND() \
    BMR(22) &= 0x7f; \
    BMR(7) |= 0x01; \
    BMR(6) |= 0x40

void _force_h0_cmd__Fv(void)
{
    if (ONLINE)
        _set_on_line_cmd__Fv();
    ties_phase = 0;
    RUN_COMMAND();
    BMR(5) |= 5;
}

void _force_a_cmd__Fv(void)
{
    _set_dte_for_message__Fv();
    RUN_COMMAND();
    BMR(5) |= 3;
}

void _force_d_cmd__Fv(void)
{
    _set_dte_for_message__Fv();
    ties_phase = 0;
    RUN_COMMAND();
    BMR(5) |= 9;
}

void _force_z_cmd__Fv(void)
{
    _set_dte_for_message__Fv();
    RUN_COMMAND();
    CMD_B_PT = 4;
    CMD_BUF[0] = 'A';
    CMD_BUF[1] = 'T';
    CMD_BUF[2] = 'Z';
    CMD_BUF[3] = S3_THEN;
}

void _force_DS_cmd__FUc(unsigned char slot)
{
    _set_dte_for_message__Fv();
    RUN_COMMAND();
    CMD_B_PT = 6;
    CMD_BUF[0] = 'A';
    CMD_BUF[1] = 'T';
    CMD_BUF[2] = 'D';
    CMD_BUF[3] = 'S';
    CMD_BUF[4] = '=';
    CMD_BUF[5] = slot + '0';
    CMD_BUF[6] = S3_THEN;
}

void _force_o_cmd__Fv(void)
{
    _set_dte_for_message__Fv();
    RUN_COMMAND();
    CMD_B_PT = 4;
    CMD_BUF[0] = 'A';
    CMD_BUF[1] = 'T';
    CMD_BUF[2] = 'O';
    CMD_BUF[3] = S3_THEN;
}

void _enter_escape_mode__Fv(void)
{
    _set_on_line_cmd__Fv();
    _message_byte_to_dte__FUc(SREG(3));
    _send_coded_message__FUcPc(0, 0);
    CMD_B_PT = 0;
    _set_command_mode__Fv();
}

void _set_on_line_cmd__Fv(void)
{
    if (!(BMR(6) & 0x04)) {
        BMR(6) = (BMR(6) & 0xf8) | 0x08 | 0x04;
        BMR(22) &= 0x7f;
        _cmd_STOP_DATA__Fv();
        _set_dte_for_message__Fv();
    }
}

/* terminal flow control from S49 */
#define GET_FLOW(flow) \
    if ((SREG(49) & 0x03) == 3) \
        flow = 1; \
    else if (SREG(49) & 0x01) \
        flow = 5; \
    else if (SREG(49) & 0x04) \
        flow = 2; \
    else \
        flow = 0

void _set_command_mode__Fv(void)
{
    unsigned char xon;
    unsigned char xoff;
    unsigned char flow;
    unsigned char type;

    BMR(6) &= ~0x40;
    if (SREG(49) & 0x40) {
        _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(7, speed_of_AT, format_of_AT, 0, SREG(2), SREG(12),
                                                    SREG(47), SREG(48), 0);
        BMR(22) &= 0x7f;
    } else {
        BMR(31) &= 0xfd;
        BMR(32) &= 0xbf;
        GET_FLOW(flow);
        _GetXonXoffValues__FPUcT1(&xon, &xoff);
        type = (s31_copy & 0x10) ? 6 : 11;
        _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(type, speed_of_AT, format_of_AT, flow, SREG(2), SREG(12),
                                                    xon, xoff, 0);
        BMR(22) |= 0x80;
    }
}

void _set_dte_for_message__Fv(void)
{
    unsigned char xon;
    unsigned char xoff;
    unsigned char flow;

    if (SREG(49) & 0x40)
        _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(7, speed_of_AT, format_of_AT, 0, SREG(2), SREG(12),
                                                    SREG(47), SREG(48), 0);
    BMR(32) &= 0xbf;
    BMR(22) &= 0x7f;
    BMR(31) &= 0xfd;
    GET_FLOW(flow);
    _GetXonXoffValues__FPUcT1(&xon, &xoff);
    _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(6, speed_of_AT, format_of_AT, flow, SREG(2), SREG(12),
                                                xon, xoff, 0);
}

void _adj_spk_level__Fv(void)
{
    if ((SREG(22) & 0x03) <= 1)
        _target_set_volume__FUc(1);
    else if ((SREG(22) & 0x03) == 2)
        _target_set_volume__FUc(2);
    else
        _target_set_volume__FUc(3);
}

void _redial_monitor__Fv(void)
{
    if (BMR(7) & 0x08) {
        SS41 = 0;
        BMR(1) &= 0xfe;
        return;
    }
    if (SS41) {
        if (!SREG(1) && !(BMR(1) & 0x01)) {
            if (_timer_expired__FUl(OFF_HOOK_TIM)) {
                /* another phone holds the line */
                if (!(BMR(9) & 0x80) && _li_get_lcs__Fv()) {
                    SS41 = 0;
                    BMR(1) &= 0xfe;
                    return;
                }
                SS41--;
                BMR(1) |= 0x01;
                _force_d_cmd__Fv();
            }
        }
    }
}

/* XON and XOFF from S47 and S48 with the parity bit that S23 asks for */
void _GetXonXoffValues__FPUcT1(unsigned char *xon, unsigned char *xoff)
{
    unsigned char odd1;
    unsigned char odd2;
    unsigned char c1;
    unsigned char c2;

#define COUNT_ONES(n, reg) \
    n = 0; \
    if (SREG(reg) & 0x01) n++; \
    if (SREG(reg) & 0x02) n++; \
    if (SREG(reg) & 0x04) n++; \
    if (SREG(reg) & 0x08) n++; \
    if (SREG(reg) & 0x10) n++; \
    if (SREG(reg) & 0x20) n++; \
    if (SREG(reg) & 0x40) n++; \
    if (SREG(reg) & 0x80) n++; \
    n &= 1
    COUNT_ONES(odd1, 47);
    COUNT_ONES(odd2, 48);
    if (!(SREG(23) & 0x30)) {
        if (odd1 == 0)
            c1 = SREG(47);
        else
            c1 = SREG(47) | 0x80;
        if (odd2 == 0)
            c2 = SREG(48);
        else
            c2 = SREG(48) | 0x80;
    } else if ((SREG(23) & 0x30) == 0x10) {
        c1 = SREG(47);
        c2 = SREG(48);
    } else if ((SREG(23) & 0x30) == 0x20) {
        if (odd1)
            c1 = SREG(47);
        else
            c1 = SREG(47) | 0x80;
        if (odd2)
            c2 = SREG(48);
        else
            c2 = SREG(48) | 0x80;
    } else {
        c1 = SREG(47) | 0x80;
        c2 = SREG(48) | 0x80;
    }
    *xon = c1;
    *xoff = c2;
}

static void HangUp(void)
{
    if (BMR(9) & 0x80)
        _force_h0_cmd__Fv();
}

/* acts on DTR as &D asks, but in a synchronous mode a drop hangs up whatever &D says, except &D1 in mode 1;
   returns 1 escape, 2 hang up, 3 reset, 4 dial, else 0 */
unsigned char _dtr_monitor__Fv(void)
{
    char off = _vxd_dte_get_dtr__Fv();
    char late = _timer_expired__FUl(dtr_timer);
    unsigned char sync;

    if (SREG(21) & 0x18) {
        if (SREG(21) & 0x02) {
            if (!(SREG(21) & 0x20)) {
                if (off) {
                    if ((BMR(16) & 0x04) && !(BMR(16) & 0x08) && late)
                        _vxd_dte_set_dcd__Fc(1);
                } else {
                    _vxd_dte_set_dcd__Fc(0);
                }
            }
            if (!(SREG(21) & 0x40)) {
                if (off) {
                    if ((BMR(16) & 0x04) && !(BMR(16) & 0x08) && late)
                        _vxd_dte_set_dsr__Fc(1);
                } else {
                    _vxd_dte_set_dsr__Fc(0);
                }
            }
        }
    }
    sync = SREG(27) & 0x03;
    if (sync == 0 || (!ONLINE && sync == 1)) {
        if (SREG(21) & 0x18) {
            if (off) {
                if (BMR(16) & 0x08) {
                    BMR(16) &= ~0x08;
                    BMR(16) |= 0x04;
                    _setup_timer__FPUlUl(&dtr_timer, SREG(25));
                    return 0;
                } else if ((BMR(16) & 0x04) && late) {
                    BMR(16) &= ~0x04;
                    switch (SREG(21) & 0x18) {
                    case 0x08:
                        if ((BMR(6) & 0x02) && !(BMR(3) & 0x20))
                            _enter_escape_mode__Fv();
                        return 1;
                    case 0x10:
                        HangUp();
                        return 2;
                    case 0x18:
                        _force_z_cmd__Fv();
                        BMR(8) |= 0x04;
                        return 3;
                    }
                }
            } else {
                BMR(16) |= 0x08;
            }
        }
    } else if (ONLINE) {
        if (BMR(10) & 0x20) {
            if (sync != 1 || late) {
                BMR(10) &= 0xdf;
                if (off)
                    BMR(16) &= ~0x08;
                else
                    BMR(16) |= 0x08;
            }
        } else if (!off) {
            BMR(16) |= 0x08;
        } else {
            if (BMR(16) & 0x08) {
                BMR(16) &= ~0x08;
                BMR(16) |= 0x04;
                _setup_timer__FPUlUl(&dtr_timer, SREG(25));
                return 0;
            }
            if ((BMR(16) & 0x04) && late) {
                BMR(16) &= ~0x04;
                if ((SREG(21) & 0x18) == 0x08 && sync == 1) {
                    if ((BMR(6) & 0x02) && !(BMR(3) & 0x20))
                        _enter_escape_mode__Fv();
                    return 1;
                }
                HangUp();
                return 2;
            }
            return 0;
        }
    } else if (!off) {
        if (!(BMR(16) & 0x08)) {
            BMR(16) |= 0x08;
            if (!(BMR(31) & 0x02)) {
                BMR(2) |= 0x04;
                _force_d_cmd__Fv();
                return 4;
            }
        }
    } else {
        BMR(16) &= ~0x08;
    }
    return 0;
}

void _escape_seq_monitor__Fv(void)
{
    if (BMR(14) & 0x10) {
        BMR(14) &= 0xef;
        _enter_escape_mode__Fv();
    } else if (BMR(21) & 0x20) {
        BMR(21) &= 0xdf;
        _set_on_line_cmd__Fv();
        BMR(6) |= 0x40;
        BMR(7) |= 0x01;
    }
}

void _rts_monitor__Fv(void)
{
}
