/* modem.lib maintain.obj: the modem's main state machine and its on-line, off-line, ring, lease line and DTE
   test monitors. */
typedef struct {
    unsigned short max, min;
} span_t;

typedef struct {
    span_t on1, off1, on2, off2;
} cadence_t;

/* one country's record, as countrydb.obj fills it */
struct country_st {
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
};

extern unsigned char BMRregisters[33];
extern unsigned char Sregisters[80];
extern unsigned char maintain_phase;
extern unsigned char test_phase;
extern unsigned char line_monitor_phase;
extern unsigned char dial_phase;
extern unsigned char line_estab_phase;
extern unsigned char ring_monitor_phase;
extern unsigned char logon_phase;
extern unsigned char ties_phase;
extern struct country_st *cur_cnt;
extern unsigned long BL_clock_parse_tmr;
extern char carrier_off;
extern unsigned short CMD_B_PT;
extern unsigned char cmd_response_buffer[8];
extern unsigned long WAIT_TIM;
extern unsigned char cmd_parameter_buffer[30];
extern unsigned char at_com_result;
extern unsigned char STATUS_BITS;
extern unsigned long OFF_HOOK_TIM;
extern unsigned long ring_timer;
extern unsigned char SS41;
extern unsigned long lease_line_timer;
extern unsigned char v24_anl_previous;
extern unsigned char v24_rdl_previous;

void _dp_set_ring_periods__FUcT1(unsigned char, unsigned char);
void _setup_timer__FPUlUl(unsigned long *, unsigned long);
void _dp_analyzer__Fv(void);
void _off_line_maintain__Fv(void);
unsigned char _dtr_monitor__Fv(void);
void _BL_Condition__FUc(unsigned char);
unsigned char _dialing__Fv(void);
void _go_off_line__Fv(void);
void _dialing_error__FUc(unsigned char);
void _set_command_mode__Fv(void);
void _line_estab__Fv(void);
void _on_line_maintain__Fv(void);
char _target_get_TD__Fv(void);
void _cmd_HALT__Fv(void);
void _send_coded_message__FUcPc(unsigned char, const char *);
void _vxd_dte_rx_data_done__Fv(void);
void _line_monitor__Fv(void);
void _dp_start_sending_clear_down__Fv(void);
char _dp_is_clear_down_sent__Fv(void);
void _H0_common_section__Fv(void);
void _GenerateIRQ__FUs(unsigned short);
void _at_commands__Fv(void);
void _dte_tests_monitor__Fv(void);
void _ring_monitor__Fv(void);
void _redial_monitor__Fv(void);
void _lease_line_monitor__Fv(void);
void _data_test_manager__Fv(void);
void _force_h0_cmd__Fv(void);
void _rts_monitor__Fv(void);
void _escape_seq_monitor__Fv(void);
char _timer_expired__FUl(unsigned long);
void _connect__Fv(void);
void _dce_ignore_rx_async_data__Fc(char);
char _get_ring_state__Fv(void);
void _vxd_dte_set_ri__Fc(char);
char _vxd_dte_get_dtr__Fv(void);
void _force_a_cmd__Fv(void);
char _dp_test_ring__Fv(void);
void _force_d_cmd__Fv(void);
void _test_command__FUc(unsigned char);
char _dte_get_anl__Fv(void);
char _dte_get_rdl__Fv(void);
void _BL_analyser__Fv(void);

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define SREG(n) (*(unsigned char *)(Sregisters + (n)))

/* maintain_phase */
#define M_OFF_LINE 0
#define M_DIALING 1
#define M_LINE_EST 2
#define M_CONNECTING 3
#define M_ON_LINE 4
#define M_LEAVING 6
#define M_CLEARING 8

/* ring_monitor_phase */
#define R_QUIET 0
#define R_BURST1 1
#define R_PULSE 2
#define R_COUNT 3
#define R_AUTO 4
#define R_ANSWER 5
#define R_PAUSE 7
#define R_BURST2 8

#define RING_MEMORY 800

static unsigned char idlePolls = 0;
static unsigned long pauseEnd, burstEnd, pulseEnd;
static unsigned char lastS0;

void _maintain__FUc(unsigned char on)
{
    unsigned char ret;

    if (!on) {
        idlePolls = 0;
        maintain_phase = M_OFF_LINE;
        test_phase = 0;
        line_monitor_phase = 0;
        dial_phase = 0;
        line_estab_phase = 0;
        ring_monitor_phase = R_QUIET;
        logon_phase = 0;
        ties_phase = 0;
        _dp_set_ring_periods__FUcT1(cur_cnt->ringOn, cur_cnt->ringOff);
        _setup_timer__FPUlUl(&BL_clock_parse_tmr, 100);
        return;
    }
    _dp_analyzer__Fv();
    _BL_analyser__Fv();
    switch (maintain_phase) {
    case M_OFF_LINE:
        _off_line_maintain__Fv();
        carrier_off = 0;
        break;
    case M_DIALING:
        if (_dtr_monitor__Fv() != 0) {
            maintain_phase = M_OFF_LINE;
            _BL_Condition__FUc(2);
            break;
        }
        ret = _dialing__Fv();
        if (ret == 1) {
            maintain_phase = M_LINE_EST;
        } else if (ret == 2) {
            _maintain__FUc(0);
        } else if (ret != 0) {
            _go_off_line__Fv();
            CMD_B_PT = 0;
            BMR(7) &= ~0x01;
            _dialing_error__FUc(ret);
            _set_command_mode__Fv();
        }
        /* inferred: the disc tests the result once more and does nothing */
        if (ret != 0) {
        }
        break;
    case M_LINE_EST:
        if (_dtr_monitor__Fv()) {
            BMR(6) &= 0xf0;
            maintain_phase = M_OFF_LINE;
            if (SREG(14) & 0x80)
                _BL_Condition__FUc(2);
        } else {
            _line_estab__Fv();
        }
        break;
    case M_CONNECTING:
        _on_line_maintain__Fv();
        if (cmd_response_buffer[0] == 5) {
            BMR(16) |= 0x40;
            _setup_timer__FPUlUl(&WAIT_TIM, 0);
            maintain_phase = M_ON_LINE;
        }
        if (!_target_get_TD__Fv() || ((BMR(7) & 0x08) && !(BMR(11) & 0x10) && ((SREG(14) & 0x80) || !(SREG(31) & 0x08))) || cmd_response_buffer[0] == 6) {
            _go_off_line__Fv();
            cmd_parameter_buffer[0] = 2;
            _cmd_HALT__Fv();
            _send_coded_message__FUcPc(3, 0);
            _set_command_mode__Fv();
        }
        break;
    case M_ON_LINE:
        if (!(BMR(6) & 0x08)) {
            _go_off_line__Fv();
            cmd_parameter_buffer[0] = 2;
            _cmd_HALT__Fv();
            _set_command_mode__Fv();
            return;
        }
        if (BMR(10) & 0x04)
            _vxd_dte_rx_data_done__Fv();
        _on_line_maintain__Fv();
        break;
    case M_LEAVING:
        if (!carrier_off)
            _line_monitor__Fv();
        if (cmd_response_buffer[0] == 6) {
            if (carrier_off == 1 || cmd_response_buffer[1] == 1) {
                if (!(SREG(14) & 0x80))
                    BMR(10) |= 0x40;
                _go_off_line__Fv();
                _send_coded_message__FUcPc(3, 0);
                _set_command_mode__Fv();
                BMR(7) &= ~0x01;
                BMR(6) &= ~0x40;
                CMD_B_PT = 0;
            } else {
                _dp_start_sending_clear_down__Fv();
                maintain_phase = M_CLEARING;
            }
        }
        break;
    case M_CLEARING:
        if (_dp_is_clear_down_sent__Fv()) {
            _H0_common_section__Fv();
            if (at_com_result == 1) {
                _send_coded_message__FUcPc(0, 0);
                _set_command_mode__Fv();
                BMR(7) &= ~0x01;
                BMR(6) &= ~0x40;
                CMD_B_PT = 0;
            } else {
                BMR(16) |= 0x01;
            }
        }
    }
    if (maintain_phase == M_OFF_LINE && !(BMR(7) & 0x01)) {
        if (++idlePolls == 2) {
            _GenerateIRQ__FUs(0x2000);
            idlePolls = 0;
        }
    } else {
        idlePolls = 0;
    }
}

void _off_line_maintain__Fv(void)
{
    _at_commands__Fv();
    _dtr_monitor__Fv();
    _dte_tests_monitor__Fv();
    _ring_monitor__Fv();
    _redial_monitor__Fv();
    _lease_line_monitor__Fv();
    _data_test_manager__Fv();
}

void _on_line_maintain__Fv(void)
{
    if (BMR(6) & 0x08) {
        if (STATUS_BITS & 0x08) {
            SREG(45) = 4;
            _force_h0_cmd__Fv();
        }
        if (BMR(7) & 0x80) {
            _go_off_line__Fv();
            cmd_parameter_buffer[0] = 2;
            _cmd_HALT__Fv();
            _send_coded_message__FUcPc(3, 0);
            _set_command_mode__Fv();
            BMR(7) &= ~0x80;
            CMD_B_PT = 0;
            return;
        }
        _dtr_monitor__Fv();
        _rts_monitor__Fv();
        _dte_tests_monitor__Fv();
        _escape_seq_monitor__Fv();
        if (_timer_expired__FUl(WAIT_TIM)) {
            if (BMR(16) & 0x40) {
                BMR(16) |= 0x10;
                BMR(16) &= ~0x40;
                _connect__Fv();
            }
            if (line_monitor_phase == 3)
                _dce_ignore_rx_async_data__Fc(0);
        }
        _at_commands__Fv();
        _data_test_manager__Fv();
        _line_monitor__Fv();
    }
}

void _ring_monitor__Fv(void)
{
    unsigned char s0;

    if (_timer_expired__FUl(OFF_HOOK_TIM) && !(SREG(27) & 0x04) && !(BMR(9) & 0x80)) {
        if (SREG(1) && (BMR(32) & 0x20)) {
            BMR(32) &= ~0x20;
            ring_monitor_phase = R_ANSWER;
        }
        /* S1 counts rings: if S0 changes to a number already reached, don't wait for another */
        if ((s0 = SREG(0)) != lastS0 && s0) {
            if (SREG(1) >= s0)
                ring_monitor_phase = R_AUTO;
        }
        lastS0 = SREG(0);
        switch (ring_monitor_phase) {
        case R_QUIET:
            if (_timer_expired__FUl(ring_timer)) {
                BMR(31) &= ~0x01;
                SREG(1) = 0;
            }
            if (_get_ring_state__Fv()) {
                _setup_timer__FPUlUl(&ring_timer, cur_cnt->ringback.on1.min);
                _setup_timer__FPUlUl(&burstEnd, cur_cnt->ringback.on1.max);
                _setup_timer__FPUlUl(&pulseEnd, 30);
                _setup_timer__FPUlUl(&pauseEnd, 200);
                _vxd_dte_set_ri__Fc(0);
                ring_monitor_phase = R_BURST1;
            }
            break;
        case R_BURST1:
        case R_BURST2:
            if (!_get_ring_state__Fv()) {
                _vxd_dte_set_ri__Fc(1);
                if (!_timer_expired__FUl(ring_timer)) {
                    if (_timer_expired__FUl(pulseEnd) && (cur_cnt->resetFlags & 0x0200)) {
                        ring_monitor_phase = R_PULSE;
                    } else {
                        ring_monitor_phase = R_QUIET;
                        _setup_timer__FPUlUl(&ring_timer, RING_MEMORY);
                    }
                } else if (_timer_expired__FUl(burstEnd)) {
                    ring_monitor_phase = R_QUIET;
                    _setup_timer__FPUlUl(&ring_timer, RING_MEMORY);
                } else if (cur_cnt->ringback.off1.min != cur_cnt->ringback.off2.min && ring_monitor_phase == R_BURST1) {
                    _setup_timer__FPUlUl(&ring_timer, cur_cnt->ringback.off1.min);
                    _setup_timer__FPUlUl(&pauseEnd, cur_cnt->ringback.off1.max);
                    ring_monitor_phase = R_PAUSE;
                } else {
                    ring_monitor_phase = R_COUNT;
                }
            }
            break;
        case R_PAUSE:
            if (_get_ring_state__Fv()) {
                _vxd_dte_set_ri__Fc(0);
                if (!_timer_expired__FUl(ring_timer)) {
                    ring_monitor_phase = R_QUIET;
                    _setup_timer__FPUlUl(&ring_timer, RING_MEMORY);
                } else {
                    _setup_timer__FPUlUl(&ring_timer, cur_cnt->ringback.on2.min);
                    _setup_timer__FPUlUl(&burstEnd, cur_cnt->ringback.on1.max);
                    ring_monitor_phase = R_BURST2;
                }
            } else if (_timer_expired__FUl(pauseEnd)) {
                ring_monitor_phase = R_QUIET;
                _setup_timer__FPUlUl(&ring_timer, RING_MEMORY);
            }
            break;
        case R_PULSE:
            if (_timer_expired__FUl(pauseEnd) && !_get_ring_state__Fv())
                ring_monitor_phase = R_COUNT;
            break;
        case R_COUNT:
            SREG(1)++;
            _setup_timer__FPUlUl(&ring_timer, RING_MEMORY);
            if (CMD_B_PT == 0) {
                BMR(10) |= 0x40;
                _send_coded_message__FUcPc(2, 0);
                _set_command_mode__Fv();
            }
            if (!s0 || SREG(1) < s0) {
                ring_monitor_phase = R_QUIET;
                break;
            }
            /* fall through */
        case R_AUTO:
            if ((BMR(31) & 0x01) || (((SREG(27) & 0x02) || (SREG(21) & 0x18) == 0x10) && _vxd_dte_get_dtr__Fv())) {
                ring_monitor_phase = R_QUIET;
                _set_command_mode__Fv();
                break;
            }
            /* fall through */
        case R_ANSWER:
            SREG(1) = 0;
            SS41 = 0;
            _force_a_cmd__Fv();
            ring_monitor_phase = R_QUIET;
            break;
        }
    }
}

char _get_ring_state__Fv(void)
{
    return _dp_test_ring__Fv();
}

void _lease_line_monitor__Fv(void)
{
    if (!(BMR(11) & 0x10)) {
        BMR(11) &= ~0x20;
    } else if (CMD_B_PT >= 2) {
        BMR(11) &= ~0x10;
        BMR(11) &= ~0x20;
    } else if (!(BMR(11) & 0x20)) {
        _setup_timer__FPUlUl(&lease_line_timer, 300);
        BMR(11) |= 0x20;
    } else if (_timer_expired__FUl(lease_line_timer) && _timer_expired__FUl(OFF_HOOK_TIM)) {
        if (SREG(14) & 0x80)
            _force_d_cmd__Fv();
        else
            _force_a_cmd__Fv();
        BMR(11) &= ~0x20;
    }
}

/* the test command must not change the result of the AT command in progress */
#define RUN_TEST(n) \
    do { \
        keep = at_com_result; \
        _test_command__FUc(n); \
        at_com_result = keep; \
    } while (0)

/* follows the DTE's local (ANL) and remote (RDL) loop test lines */
void _dte_tests_monitor__Fv(void)
{
    unsigned char keep;

    if (!(SREG(39) & 0x40) || (BMR(6) & 0x40))
        return;
    if (!_dte_get_anl__Fv()) {
        if (!v24_anl_previous && !SREG(16) && !(BMR(6) & 0x08))
            RUN_TEST(1);
        v24_anl_previous = 1;
    } else {
        if (v24_anl_previous && SREG(16) == 0x01)
            RUN_TEST(0);
        v24_anl_previous = 0;
    }
    if (!_dte_get_rdl__Fv()) {
        if (!v24_rdl_previous && !SREG(16) && (BMR(6) & 0x08))
            RUN_TEST(6);
        v24_rdl_previous = 1;
    } else {
        if (v24_rdl_previous && SREG(16) == 0x10)
            RUN_TEST(0);
        v24_rdl_previous = 0;
    }
}
