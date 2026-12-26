/* modem.lib dialing.obj: runs the dial string (tones, pulses, pauses, hook flashes, and waits for dial tone or
   silence). */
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
extern unsigned long dial_timer;
extern unsigned char NoSilenceFor210ms;
extern unsigned long dial_timer2;
extern unsigned char SS41;
extern unsigned char dial_phase;
extern struct country_st *cur_cnt;
extern unsigned char SS22;
extern unsigned long OFF_HOOK_TIM;
extern unsigned char mute_is_on;
extern unsigned long last_digit_timer;
extern unsigned char dial_exec_phase;
extern unsigned char *dial_string_ptr;
extern unsigned char S3_THEN;
extern const char *const CodedMessages[134];
extern unsigned long dt_valid_tim;
extern unsigned long dt_timer;
extern unsigned long wfdt_timer;
extern unsigned long TIM_10MS;

void _setup_timer__FPUlUl(unsigned long *, unsigned long);
void _init_busy_ringback_detector__Fv(void);
char _dial_line_est_abort__Fv(void);
void _BL_Condition__FUc(unsigned char);
char _timer_expired__FUl(unsigned long);
void _init_on_line__Fv(void);
void _adj_spk_level__Fv(void);
void _init_dial_tone_detector__FUcUl(unsigned char, unsigned long);
unsigned char _detect_dialtone__Fv(void);
void _setup_in_pulse__Fv(void);
void _setup_in_dtmf__Fv(void);
void _dp_set_dial_mode__Fv(void);
unsigned char _detect_busy_ringback__Fv(void);
char _dp_ready_to_dial__Fv(void);
void _target_set_earth_relay__FUc(unsigned char);
void _stop_mute__Fv(void);
unsigned char _dp_energy_on_line__FUc(unsigned char);
void _li_set_hook__FUc(unsigned char);
void _dp_on_hook__Fv(void);
void _dp_off_hook__Fv(void);
unsigned char _execute_dial_string__Fv(void);
void _dial_number__FUc(unsigned char);
void _li_set_mute__Fc(char);
unsigned char _country_convert_pulse_format__FUc(unsigned char);
void _dp_dial_number__FUc(unsigned char);
char _target_get_TD__Fv(void);
void _send_coded_message__FUcPc(unsigned char, const char *);
void _dp_set_make_break_ratio__FUsT1T1(unsigned short, unsigned short, unsigned short);
void _dp_set_pulse__Fv(void);
void _dp_set_dtmf__FUcT1(unsigned char, unsigned char);
void _dp_set_dtmf_duration__FUsT1(unsigned short, unsigned short);
void _dp_set_handshake_tone_detector__FUcT1(unsigned short, unsigned char);
void _country_InitDialtoneDetection__Fv(void);
unsigned char _dp_filter_test__Fv(void);
char _country_DialtoneTest__FUcUl(unsigned char, unsigned long);

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define SREG(n) (*(unsigned char *)(Sregisters + (n)))

/* cur_cnt->options: a clear bit means the country forbids it */
#define OPT_TONE 0x0001
#define OPT_PULSE 0x0002
#define OPT_BLIND_DIAL 0x0004
#define OPT_AUTO_PULSE 0x0008

/* results of _dialing__Fv() */
#define R_BUSY_DIALING 0
#define R_DONE 1
#define R_COMMAND 2
#define R_ABORT 3
#define R_NO_CARRIER 4
#define R_NO_DIALTONE 5
#define R_BUSY 6
#define R_NO_ANSWER 7

/* results of _detect_dialtone__Fv() */
#define DT_WAITING 0
#define DT_CAN_DIAL 1
#define DT_TIMEOUT 2 /* no dial tone came in time */

/* steps of the dial string */
#define S_AUTO_PULSE 0
#define S_PAUSE 1
#define S_SILENCE 2
#define S_FLASH 3
#define S_DIALTONE 4
#define S_DIGIT_GAP 6
#define S_NEXT 7
#define S_EARTH 8
#define S_MUTE 9
#define S_UNMUTE 10

/* The dial tone detector; times are in 10 ms ticks. tone is the filter output,
   held on for 70 ms after it drops. span is the time between tone's last two edges. */
static unsigned char tone;
static unsigned char lastTone;
static unsigned long span;
static unsigned long lastEdge;
static unsigned char lastRaw;
static char holding;
static unsigned long holdEnd;
static unsigned long holdTicks;

#define WAIT_FOR_SILENCE() \
    do { \
        _setup_timer__FPUlUl(&dial_timer, 22); \
        NoSilenceFor210ms = 0; \
        _setup_timer__FPUlUl(&dial_timer2, SREG(7) * 100); \
        _init_busy_ringback_detector__Fv(); \
    } while (0)

unsigned char _dialing__Fv(void)
{
    unsigned char ret = R_BUSY_DIALING;
    unsigned short st;

    if (_dial_line_est_abort__Fv()) {
        SS41 = 0;
        _BL_Condition__FUc(0);
        return R_ABORT;
    }
    switch (dial_phase) {
    case 0:
        if (!(cur_cnt->options & OPT_TONE))
            SREG(14) |= 0x20;
        if (!(cur_cnt->options & OPT_PULSE)) {
            SREG(14) &= ~0x20;
            SS22 &= ~0x04;
        }
        if (!(cur_cnt->options & OPT_BLIND_DIAL))
            SS22 |= 0x10;
        if (!(cur_cnt->options & OPT_AUTO_PULSE))
            SS22 &= ~0x04;
        if (!_timer_expired__FUl(OFF_HOOK_TIM))
            break;
        _init_on_line__Fv();
        mute_is_on = 0;
        st = SREG(22) & 0x0c;
        if (st == 0x04 || st == 0x08)
            _adj_spk_level__Fv();
        _setup_timer__FPUlUl(&last_digit_timer, 0);
        BMR(7) &= ~0x08;
        BMR(7) &= ~0x20;
        BMR(8) &= ~0x40;
        BMR(16) &= ~0x80;
        if (BMR(1) & 0x01)
            BMR(1) &= ~0x01;
        else
            SS41 = SREG(41);
        _init_dial_tone_detector__FUcUl(SREG(6), cur_cnt->firstDialtone);
        dial_phase = 1;
        dial_exec_phase = S_NEXT;
        break;
    case 1:
        st = _detect_dialtone__Fv();
        if (st == DT_CAN_DIAL) {
            if ((SREG(14) & 0x20) && !(SS22 & 0x04))
                _setup_in_pulse__Fv();
            else
                _setup_in_dtmf__Fv();
            _dp_set_dial_mode__Fv();
            dial_phase = 2;
            dial_exec_phase = S_NEXT;
        } else if (st == DT_TIMEOUT) {
            ret = R_NO_DIALTONE;
        }
        if (!((SREG(22) & 0x40) && (SREG(22) & 0x20) && !(SREG(22) & 0x10))) {
            if (_detect_busy_ringback__Fv() == 2) {
                SS41 = 0;
                ret = R_BUSY;
            }
        }
        break;
    case 2:
        if (!_dp_ready_to_dial__Fv()) {
            if (BMR(18) & 0x04)
                _setup_timer__FPUlUl(&last_digit_timer, 75);
            else if (cur_cnt->toneOn > 0)
                _setup_timer__FPUlUl(&last_digit_timer, cur_cnt->toneOff / 8U);
            else
                _setup_timer__FPUlUl(&last_digit_timer, SREG(11) / 8U);
            return R_BUSY_DIALING;
        }
        switch (dial_exec_phase) {
        case S_AUTO_PULSE:
            /* dial tone after the first tone digit, or the end of a blind dial wait: the line wants pulses, so send
               the digit again as pulses */
            if (!(BMR(7) & 0x20)) {
                BMR(7) |= 0x20;
                _init_dial_tone_detector__FUcUl(1, cur_cnt->firstDialtone);
            } else {
                st = _detect_dialtone__Fv();
                if (st == DT_CAN_DIAL) {
                    _setup_in_pulse__Fv();
                    dial_string_ptr--;
                    dial_exec_phase = S_NEXT;
                } else if (st == DT_TIMEOUT) {
                    dial_exec_phase = S_NEXT;
                }
            }
            break;
        case S_PAUSE:
            if (_timer_expired__FUl(dial_timer))
                dial_exec_phase = S_NEXT;
            break;
        case S_EARTH:
            if (_timer_expired__FUl(dial_timer)) {
                _target_set_earth_relay__FUc(0);
                dial_exec_phase = S_NEXT;
            }
            break;
        case S_SILENCE:
            /* '@': wait for 220 ms of sound, then 5 s of silence */
            if (mute_is_on) {
                if (_timer_expired__FUl(dial_timer)) {
                    _stop_mute__Fv();
                    WAIT_FOR_SILENCE();
                }
            } else {
                if (NoSilenceFor210ms == 1) {
                    if ((char)_dp_energy_on_line__FUc(25)) {
                        _setup_timer__FPUlUl(&dial_timer, 500);
                    } else if (_timer_expired__FUl(dial_timer)) {
                        dial_exec_phase = S_NEXT;
                        break;
                    }
                    if (_detect_busy_ringback__Fv() == 2) {
                        SS41 = 0;
                        ret = R_BUSY;
                        break;
                    }
                } else {
                    if (!(char)_dp_energy_on_line__FUc(25)) {
                        _setup_timer__FPUlUl(&dial_timer, 22);
                    } else if (_timer_expired__FUl(dial_timer)) {
                        NoSilenceFor210ms = 1;
                        _setup_timer__FPUlUl(&dial_timer, 500);
                    }
                }
                if (_timer_expired__FUl(dial_timer2)) {
                    if (SS22 & 0x40)
                        ret = R_NO_ANSWER;
                    else
                        ret = R_NO_CARRIER;
                }
            }
            break;
        case S_FLASH:
            if (_timer_expired__FUl(last_digit_timer)) {
                if (!_timer_expired__FUl(dial_timer))
                    break;
                if (BMR(9) & 0x80) {
                    if (BMR(2) & 0x40) {
                        dial_exec_phase = S_NEXT;
                        break;
                    }
                    BMR(9) &= ~0x80;
                    _li_set_hook__FUc(1);
                    _dp_on_hook__Fv();
                    BMR(2) |= 0x40;
                } else {
                    BMR(9) |= 0x80;
                    _li_set_hook__FUc(0);
                    _dp_off_hook__Fv();
                }
            }
            _setup_timer__FPUlUl(&dial_timer, cur_cnt->hookFlashTime);
            break;
        case S_DIALTONE:
            if (mute_is_on) {
                if (_timer_expired__FUl(dial_timer)) {
                    _stop_mute__Fv();
                    if (cur_cnt->resetFlags & 0x0008)
                        _init_dial_tone_detector__FUcUl(SREG(6), cur_cnt->nextDialtone);
                    else
                        _init_dial_tone_detector__FUcUl(SREG(7), cur_cnt->nextDialtone);
                }
            } else {
                st = _detect_dialtone__Fv();
                if (st == DT_CAN_DIAL) {
                    dial_exec_phase = S_NEXT;
                } else if (st == DT_TIMEOUT) {
                    if (SS22 & 0x40)
                        ret = R_NO_DIALTONE;
                    else
                        ret = R_NO_CARRIER;
                }
                if (_detect_busy_ringback__Fv() == 2) {
                    SS41 = 0;
                    ret = R_BUSY;
                }
            }
            break;
        case S_MUTE:
            if (_timer_expired__FUl(dial_timer))
                dial_exec_phase = S_NEXT;
            break;
        case S_UNMUTE:
            if (_timer_expired__FUl(dial_timer))
                dial_exec_phase = S_NEXT;
            _stop_mute__Fv();
            break;
        case S_DIGIT_GAP:
            /* SDK bug: the test is reversed, so this step ends while the timer runs, not once it has expired */
            if (!_timer_expired__FUl(last_digit_timer))
                dial_exec_phase = S_NEXT;
            break;
        case S_NEXT:
            switch (_execute_dial_string__Fv()) {
            case R_DONE:
                dial_phase = 3;
                break;
            case R_COMMAND:
                ret = R_COMMAND;
                break;
            }
            break;
        }
        break;
    case 3:
        ret = R_DONE;
        break;
    }
    return ret;
}

unsigned char _execute_dial_string__Fv(void)
{
    unsigned char ret = R_BUSY_DIALING;
    unsigned char c;

    switch (*dial_string_ptr) {
    case ' ':
    case '-':
    case '.':
        break;
    case 'T':
        if ((BMR(7) & 0x20) && (SREG(14) & 0x20) && !_timer_expired__FUl(last_digit_timer))
            dial_exec_phase = S_DIGIT_GAP;
        if (!(cur_cnt->options & OPT_TONE))
            break;
        _setup_in_dtmf__Fv();
        BMR(7) |= 0x20;
        SREG(14) &= ~0x20;
        break;
    case 'P':
        if (!(cur_cnt->options & OPT_PULSE))
            break;
        _setup_in_pulse__Fv();
        BMR(7) |= 0x20;
        SREG(14) |= 0x20;
        break;
    case 'R':
        SREG(14) &= ~0x80;
        break;
    case ',':
        _setup_timer__FPUlUl(&dial_timer, SREG(8) * 100);
        dial_exec_phase = S_PAUSE;
        break;
    case '>':
        if (cur_cnt->resetFlags & 0x0002) {
            _setup_timer__FPUlUl(&dial_timer, SREG(59));
            _target_set_earth_relay__FUc(1);
            dial_exec_phase = S_EARTH;
        } else {
            dial_exec_phase = S_NEXT;
        }
        break;
    case '=':
        _setup_timer__FPUlUl(&dial_timer, SREG(8) * 200);
        dial_exec_phase = S_PAUSE;
        break;
    case ';':
        BMR(16) |= 0x80;
        BMR(16) |= 0x01;
        SS41 = 0;
        ret = R_COMMAND;
        break;
    case '@':
        if (mute_is_on)
            _setup_timer__FPUlUl(&dial_timer, cur_cnt->unmuteDelay);
        else
            WAIT_FOR_SILENCE();
        dial_exec_phase = S_SILENCE;
        break;
    case '!':
        if (cur_cnt->resetFlags & 0x0800)
            break;
        BMR(2) &= ~0x40;
        _setup_timer__FPUlUl(&dial_timer, cur_cnt->hookFlashTime);
        dial_exec_phase = S_FLASH;
        break;
    case 'W':
        if (mute_is_on)
            _setup_timer__FPUlUl(&dial_timer, cur_cnt->unmuteDelay);
        else if (cur_cnt->resetFlags & 0x0008)
            _init_dial_tone_detector__FUcUl(SREG(6), cur_cnt->nextDialtone);
        else
            _init_dial_tone_detector__FUcUl(SREG(7), cur_cnt->nextDialtone);
        dial_exec_phase = S_DIALTONE;
        break;
    case '^':
        if (!(cur_cnt->options & 0x0040))
            BMR(8) |= 0x40;
        break;
    case '$':
        _setup_timer__FPUlUl(&dial_timer, 50);
        if ((BMR(7) & 0x20) && (SREG(14) & 0x20) && !_timer_expired__FUl(last_digit_timer))
            dial_exec_phase = S_DIGIT_GAP;
        _setup_in_dtmf__Fv();
        BMR(7) |= 0x20;
        SREG(14) &= ~0x20;
        dial_exec_phase = S_PAUSE;
        break;
    default:
        if (*dial_string_ptr == S3_THEN) {
            if (mute_is_on)
                _setup_timer__FPUlUl(&dial_timer, cur_cnt->unmuteDelay);
            else
                _setup_timer__FPUlUl(&dial_timer, 75);
            ret = R_DONE;
        } else {
            c = *dial_string_ptr;
            if (c >= '0' && c <= '9') {
                c -= '0';
            } else if (!(BMR(18) & 0x04)) {
                if (c >= 'A' && c <= 'D')
                    c -= 'A' - 10;
                else if (c == '*')
                    c = 14;
                else if (c == '#')
                    c = 15;
                else
                    c = 255;
            } else {
                c = 255;
            }
            if (c != 255)
                _dial_number__FUc(c);
        }
        break;
    }
    dial_string_ptr++;
    return ret;
}

void _dial_number__FUc(unsigned char n)
{
    if (cur_cnt->options & 0x0100) {
        if (BMR(18) & 0x04) {
            if (!mute_is_on) {
                _li_set_mute__Fc(1);
                mute_is_on = 1;
                _setup_timer__FPUlUl(&dial_timer, cur_cnt->muteDelay);
                dial_exec_phase = S_MUTE;
            }
        } else if (mute_is_on) {
            _setup_timer__FPUlUl(&dial_timer, cur_cnt->unmuteDelay);
            dial_exec_phase = S_UNMUTE;
        }
    }
    if (BMR(18) & 0x04) {
        n = _country_convert_pulse_format__FUc(n);
        _dp_dial_number__FUc(n);
    } else {
        _dp_dial_number__FUc(n);
    }
    if (!(BMR(7) & 0x20)) {
        if (SS22 & 0x04)
            dial_exec_phase = S_AUTO_PULSE;
        else
            BMR(7) |= 0x20;
    }
}

char _dial_line_est_abort__Fv(void)
{
    if (!_target_get_TD__Fv())
        return 1;
    /* a byte from the host aborts, unless S31 bit 3 protects an answering modem */
    if ((BMR(7) & 0x08) && !(BMR(11) & 0x10) && !(BMR(4) & 0x10) && !(BMR(6) & 0x02)) {
        if (SREG(14) & 0x80)
            return 1;
        else if (!(((const unsigned char *)&Sregisters)[31] & 0x08))
            return 1;
    }
    return 0;
}

void _dialing_error__FUc(unsigned char code)
{
    switch (code) {
    case R_ABORT: code = 0; break;
    case R_NO_CARRIER: code = 3; break;
    case R_NO_DIALTONE: code = 6; break;
    case R_BUSY: code = 7; break;
    case R_NO_ANSWER: code = 8; break;
    case 8: code = 99; break;
    }
    _send_coded_message__FUcPc(code, 0);
}

#define PULSE_PERIOD_MS 100 /* open plus closed; the fast rate halves both */

void _setup_in_pulse__Fv(void)
{
    unsigned short gap;
    unsigned short open;
    unsigned short closed = PULSE_PERIOD_MS;

    if (SREG(22) & 0x80) {
        open = cur_cnt->fastPulseBreak;
        closed -= cur_cnt->fastPulseBreak;
        open /= 2;
        closed /= 2;
        gap = cur_cnt->fastPulsePause;
        gap = gap / 2 < 600 ? 600 : gap / 2;
    } else {
        open = cur_cnt->pulseBreak;
        closed -= cur_cnt->pulseBreak;
        gap = cur_cnt->pulsePause;
    }
    /* 6 percent longer, rounded */
    if (cur_cnt->resetFlags & 0x1000) {
        open = open + (((open * 6 / 10) + 5) / 10);
        closed = closed + (((closed * 6 / 10) + 5) / 10);
    }
    _dp_set_make_break_ratio__FUsT1T1(open, closed, gap);
    _dp_set_pulse__Fv();
    BMR(18) |= 0x04;
}

void _setup_in_dtmf__Fv(void)
{
    BMR(18) &= ~0x04;
    _dp_set_dtmf__FUcT1(cur_cnt->toneLevel, cur_cnt->toneTable);
    if (cur_cnt->toneOn > 0)
        _dp_set_dtmf_duration__FUsT1(cur_cnt->toneOn, cur_cnt->toneOff);
    else
        _dp_set_dtmf_duration__FUsT1(SREG(11), SREG(11));
}

void _stop_mute__Fv(void)
{
    _li_set_mute__Fc(0);
    mute_is_on = 0;
}

void _init_dial_tone_detector__FUcUl(unsigned char secs, unsigned long valid)
{
    _dp_set_handshake_tone_detector__FUcT1(cur_cnt->handshakeTones, 0);
    if (cur_cnt->dialtone.on1.max > 0)
        _country_InitDialtoneDetection__Fv();
    dt_valid_tim = valid;
    _setup_timer__FPUlUl(&dt_timer, dt_valid_tim);
    if (!(SS22 & 0x10) && (cur_cnt->resetFlags & 0x0004))
        _setup_timer__FPUlUl(&wfdt_timer, cur_cnt->blindDialDelay);
    else
        _setup_timer__FPUlUl(&wfdt_timer, secs * 100);
}

unsigned char _detect_dialtone__Fv(void)
{
    if (BMR(16) & 0x02) {
        BMR(16) &= ~0x02;
        return DT_CAN_DIAL;
    }
    if (dial_exec_phase != S_DIALTONE) {
        if ((SREG(27) & 0x04) || (SREG(27) & 0x03) == 3)
            return DT_CAN_DIAL;
        /* blind dialing, or no dial tone test to run: can dial once wfdt_timer expires */
        if (!(SS22 & 0x10) || (dt_valid_tim == 0 && !(cur_cnt->dialtone.on1.max > 0))) {
            if (_timer_expired__FUl(wfdt_timer))
                return DT_CAN_DIAL;
            else
                return DT_WAITING;
        }
    }
    tone = _dp_filter_test__Fv();
    if (tone == 0 && lastRaw == 1) {
        _setup_timer__FPUlUl(&holdEnd, 7);
        tone = 1;
        lastRaw = 0;
        holding = 1;
        holdTicks = 0;
    } else if (tone == 0 && lastRaw == 0 && holding) {
        if (_timer_expired__FUl(holdEnd)) {
            tone = 0;
            lastRaw = 0;
            holding = 0;
            holdTicks = 7;
        } else {
            tone = 1;
            holdTicks = 0;
        }
    } else {
        lastRaw = tone;
        holding = 0;
        holdTicks = 0;
    }
    if (cur_cnt->dialtone.on1.max > 0) {
        if (tone != lastTone) {
            span = TIM_10MS - lastEdge - holdTicks;
            lastEdge = TIM_10MS - holdTicks;
            lastTone = tone;
            if (_country_DialtoneTest__FUcUl(tone, span))
                return DT_CAN_DIAL;
        }
    }
    if (dt_valid_tim > 0) {
        if (!holding) {
            if (tone) {
                if (_timer_expired__FUl(dt_timer))
                    return DT_CAN_DIAL;
            } else {
                _setup_timer__FPUlUl(&dt_timer, dt_valid_tim);
            }
        }
    }
    if (_timer_expired__FUl(wfdt_timer))
        return DT_TIMEOUT;
    return DT_WAITING;
}
