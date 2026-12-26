/* modem.lib line_est.obj: establishes the link once dialing ends or the call is answered; picks modulations and
   rates. */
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
extern unsigned char SS41;
extern unsigned char line_estab_phase;
extern unsigned long line_estab_timer;
extern unsigned long dial_timer;
extern unsigned char mute_is_on;
extern unsigned char max_connection_tx_speed;
extern unsigned char max_connection_rx_speed;
extern unsigned char no_connection_yet;
extern unsigned long invalid_data_timer;
extern unsigned char timer_at_4k8;
extern struct country_st *cur_cnt;
extern unsigned long dp_mod_types;
extern unsigned char speed_of_dce;
extern unsigned char speed_of_AT;
extern unsigned char dp_max_rate;
extern unsigned char last_connection_tx_speed;
extern unsigned char last_connection_rx_speed;
extern unsigned char busy_cntr;
extern unsigned long busy_rb_timer;
extern unsigned long TIM_10MS;
extern unsigned char previous_filter_state;
extern unsigned char SS22;
extern unsigned long timer_1300hz;
extern unsigned long timer_2100hz;
extern unsigned long timer_2225_2250hz;
extern unsigned long ct_timer;
extern unsigned char calling_tone_on;
extern unsigned char cmd_response_buffer[8];
extern unsigned char maintain_phase;

char _dial_line_est_abort__Fv(void);
void _BL_Condition__FUc(unsigned char);
void _adj_spk_level__Fv(void);
void _dce_ignore_rx_async_data__Fc(char);
void _setup_timer__FPUlUl(unsigned long *, unsigned long);
void _init_busy_ringback_detector__Fv(void);
void _init_answer_tone_detector__Fv(void);
char _timer_expired__FUl(unsigned long);
void _li_set_mute__Fc(char);
unsigned char _detect_busy_ringback__Fv(void);
void _send_coded_message__FUcPc(unsigned char, const char *);
char _detect_answer_tone__Fv(void);
unsigned char _dp_monitor_handshake__Fv(void);
void _dp_start_sending_clear_down__Fv(void);
char _dp_get_dsr__Fv(void);
void _vxd_dte_set_dsr__Fc(char);
char _dp_is_clear_down_sent__Fv(void);
void _update_dce_speed__Fv(void);
void _target_set_volume__FUc(unsigned char);
void _prepare_link__Fv(void);
void _go_off_line__Fv(void);
void _set_command_mode__Fv(void);
void _target_set_TCI_timer__FUs(unsigned short);
void _dp_set_v8_ci__Fc(char);
void _dp_disable_v25_answer_tone__Fv(void);
void _dp_set_originate__Fv(void);
void _dp_set_answer__Fv(void);
void _select_dce_speed__Fc(char);
void _dp_set_tx_level__FUc(unsigned char);
void _dp_set_ceq__FUc(unsigned char);
void _dp_enable_rdl__Fv(void);
void _dp_disable_rdl__Fv(void);
void _dp_set_guard_tone__FUc(unsigned char);
void _dp_set_v13__Fv(void);
void _dp_init_handshake__Fv(void);
void _dp_set_v8_parameters__FUc(unsigned char);
void _dp_set_v34_parameters__FUl(unsigned long);
unsigned char _lestConvertDpRate__FUc(unsigned char);
void _dp_set_modulation_type__FUlUcT2T2T2(unsigned long, unsigned char, unsigned char, unsigned char, unsigned char);
void _dp_get_modulation_type__FPUlPUcT2(unsigned long *, unsigned char *, unsigned char *);
void _dp_get_avail_mod_type__FPUlPUc(unsigned long *, unsigned char *);
void _v25terRemoveModNotAuthorised__FPUlUcT2T2T2(unsigned long *, unsigned char, unsigned char, unsigned char, unsigned char);
unsigned long _v25terFindMaxBit__FUl(unsigned long);
void _dp_set_handshake_tone_detector__FUcT1(unsigned short, unsigned char);
void _country_InitCallProgress__Fv(void);
unsigned char _dp_filter_test__Fv(void);
char _country_BusyTest__FUcUl(unsigned char, unsigned long);
char _country_RingbackTest__FUcUl(unsigned char, unsigned long);
char _country_CongestedTest__FUcUl(unsigned char, unsigned long);
char _country_UnobtainableTest__FUcUl(unsigned char, unsigned long);
unsigned char _dp_answer_tone_filter_test__Fv(void);
void _dp_start_tone_generator__FUs(unsigned short);
void _dp_stop_tone_generator__Fv(void);
void _dp_set_sync_mode__FUc(unsigned char);
void _vxd_dte_set_cts__Fc(char);
void _send_carrier_message__Fv(void);
void _update_OIS__Fv(void);
void _cmd_MAKE_LINK__Fv(void);

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define SREG(n) (*(unsigned char *)(Sregisters + (n)))
#define BMR8_NO_CALLING_TONE 0x40
#define ORIGINATE (SREG(14) & 0x80)
/* _dp_monitor_handshake__Fv result */
#define HANDSHAKE_TRAINING 1

/* modulation bits: V.23's two rates are fixed; V.34, K56 and V.90 can train at a different rate each way */
#define M_V23 0x004
#define M_V34 0x080
#define M_K56 0x100
#define M_V90 0x200

/* S36's low nibble is for the originator, its high nibble for the answerer.
   Both tests are false for an originator in a synchronous mode. */
#define S36_HAS(lo, hi) (((!(SREG(27) & 0x03) && ORIGINATE) && (SREG(36) & (lo))) || (!ORIGINATE && (SREG(36) & (hi))))
#define S36_DIRECT \
    (((!(SREG(27) & 0x03) && ORIGINATE) && (SREG(36) & 0x0f) == 1) || (!ORIGINATE && (SREG(36) & 0xf0) == 0x10))

/* the allowed modulations, and the lowest and highest pump rate each way;
   RatesOk reads a highest rate of 0 as the pump's best */
static unsigned long mods;
static unsigned char txLow;
static unsigned char txHigh;
static unsigned char rxLow;
static unsigned char rxHigh;

static void Fail(unsigned char code);
static void Handshake(void);
static char RatesOk(void);
static void GetRates(unsigned long *mask, unsigned char *txMin, unsigned char *txMax, unsigned char *rxMin,
                     unsigned char *rxMax, char again);
static void PickOne(unsigned long *mask, unsigned char *txMax, unsigned char *rxMax, char again);
static unsigned char PortRate(unsigned char speed);
static unsigned long S37Mods(unsigned char s37);
static unsigned char S37Rate(unsigned char s37);
static void CallToneStart(void);
static void CallToneStep(void);
static void SetSync(void);

void _line_estab__Fv(void)
{
    unsigned short st;

    if (_dial_line_est_abort__Fv()) {
        SS41 = 0;
        Fail(3);
        if (ORIGINATE)
            _BL_Condition__FUc(0x01);
        return;
    }
    switch (line_estab_phase) {
    case 0:
        GetRates(&mods, &txLow, &txHigh, &rxLow, &rxHigh, 0);
        if (SREG(22) & 0x0c)
            _adj_spk_level__Fv();
        BMR(7) &= ~0x80;
        BMR(10) &= 0x6b;
        BMR(11) &= 0xf6;
        BMR(12) &= 0xfe;
        BMR(14) &= 0xef;
        BMR(16) &= 0x0c;
        _dce_ignore_rx_async_data__Fc(1);
        BMR(6) = (BMR(6) & 0xf8) | 0x09;
        if (!ORIGINATE) {
            _setup_timer__FPUlUl(&line_estab_timer, 200);
            if (SREG(27) & 0x04)
                Handshake();
            else
                line_estab_phase = 2;
        } else if (SREG(27) & 0x04) {
            Handshake();
        } else {
            _init_busy_ringback_detector__Fv();
            _init_answer_tone_detector__Fv();
            line_estab_phase = 3;
            _setup_timer__FPUlUl(&line_estab_timer, SREG(7) * 100);
        }
        break;
    case 3:
        if (_timer_expired__FUl(dial_timer)) {
            line_estab_phase = 4;
            CallToneStart();
            if (mute_is_on) {
                _li_set_mute__Fc(0);
                mute_is_on = 0;
            }
        }
        /* fall through */
    case 4:
        st = _detect_busy_ringback__Fv();
        if (st == 2) {
            Fail(7);
            if (ORIGINATE)
                _BL_Condition__FUc(0x08);
            return;
        } else if (st == 3) {
            Fail(99);
            return;
        } else if (st == 4) {
            Fail(7);
            return;
        } else if (st == 1) {
            _send_coded_message__FUcPc(18, 0);
        } else if (_detect_answer_tone__Fv()) {
            Handshake();
            if (ORIGINATE)
                _BL_Condition__FUc(0x40);
            return;
        }
        if (line_estab_phase == 4)
            CallToneStep();
        if (_timer_expired__FUl(line_estab_timer)) {
            SREG(45) = 2;
            Fail(3);
            if (ORIGINATE)
                _BL_Condition__FUc(0x10);
        }
        break;
    case 2:
        if (_timer_expired__FUl(line_estab_timer))
            Handshake();
        break;
    case 5:
        if (_timer_expired__FUl(line_estab_timer)) {
            SREG(45) = 2;
            Fail(3);
            if (ORIGINATE) {
                _BL_Condition__FUc(0x04);
            } else {
                /* empty in the SDK; it changes the branch layout */
            }
            break;
        }
        st = _dp_monitor_handshake__Fv();
        if (st == 5) {
            Fail(3);
            return;
            break; /* dead; it changes the register choice */
        } else if (st == HANDSHAKE_TRAINING) {
        } else if (st == 3) {
            if (RatesOk()) {
                line_estab_phase = 6;
            } else {
                _dp_start_sending_clear_down__Fv();
                line_estab_phase = 9;
                return;
            }
        }
        if (_dp_get_dsr__Fv())
            _vxd_dte_set_dsr__Fc(0);
        break;
    case 9:
        if (_dp_is_clear_down_sent__Fv())
            Fail(3);
        break;
    case 6:
        max_connection_tx_speed = 0;
        max_connection_rx_speed = 0;
        no_connection_yet = 0;
        _update_dce_speed__Fv();
        if (ORIGINATE)
            _BL_Condition__FUc(0x80);
        _setup_timer__FPUlUl(&invalid_data_timer, 0);
        if ((SREG(22) & 0x0c) != 0x08)
            _target_set_volume__FUc(0);
        if (S36_HAS(0x0c, 0xc0)) {
            _dce_ignore_rx_async_data__Fc(0);
            _prepare_link__Fv();
        } else {
            line_estab_phase = 7;
        }
        break;
    case 7:
        if (_timer_expired__FUl(invalid_data_timer)) {
            _dce_ignore_rx_async_data__Fc(0);
            _prepare_link__Fv();
        }
        break;
    }
}

static void Fail(unsigned char code)
{
    _go_off_line__Fv();
    _send_coded_message__FUcPc(code, 0);
    _set_command_mode__Fv();
}

void _set_fax_is_on__Fv(void)
{
    _target_set_TCI_timer__FUs(100);
    timer_at_4k8 = 0;
}

static void Handshake(void)
{
    unsigned char level;

    _dp_set_v8_ci__Fc(0);
    if (SREG(27) & 0x04) {
        BMR(11) |= 0x10;
        _dp_disable_v25_answer_tone__Fv();
    }
    if (ORIGINATE)
        _dp_set_originate__Fv();
    else
        _dp_set_answer__Fv();
    _select_dce_speed__Fc(0);
    if (SREG(27) & 0x04)
        level = SREG(58);
    else
        level = (SREG(32) & 0x10) ? (signed char)SREG(33) : (signed char)SREG(35);
    _dp_set_tx_level__FUc(level);
    _dp_set_ceq__FUc(!(SREG(49) & 0x80));
    if (SREG(23) & 0x01)
        _dp_enable_rdl__Fv();
    else
        _dp_disable_rdl__Fv();
    /* S23 picks the guard tone unless the country does */
    if (!(cur_cnt->options & 0x0200)) {
        if (SREG(23) & 0x80)
            _dp_set_guard_tone__FUc(2);
        else if (SREG(23) & 0x40)
            _dp_set_guard_tone__FUc(1);
        else
            _dp_set_guard_tone__FUc(0);
    } else if (cur_cnt->options & 0x0400) {
        _dp_set_guard_tone__FUc(2);
    } else {
        _dp_set_guard_tone__FUc(1);
    }
    if (SREG(27) & 0x03) {
        SetSync();
        if (SREG(31) & 0x04)
            _dp_set_v13__Fv();
    }
    _dp_init_handshake__Fv();
    line_estab_phase = 5;
    _setup_timer__FPUlUl(&line_estab_timer, 6000);
}

void _select_dce_speed__Fc(char again)
{
    unsigned long v34;
    unsigned char v8;

    if (dp_mod_types & M_V34) {
        v8 = SREG(55);
        v34 = (SREG(53) << 8) + (SREG(54) << 16) + ((unsigned long)SREG(50) << 24) + SREG(52);
        if (S36_HAS(0x08, 0x80))
            v8 |= 0x08;
        else
            v8 &= 0xf7;
        if (S36_DIRECT)
            v34 &= ~0x01;
        _dp_set_v8_parameters__FUc(v8);
        _dp_set_v34_parameters__FUl(v34);
    }
    if (again)
        GetRates(&mods, &txLow, &txHigh, &rxLow, &rxHigh, 1);
    speed_of_dce = _lestConvertDpRate__FUc(txHigh);
    _dp_set_modulation_type__FUlUcT2T2T2(mods, txLow, txHigh, rxLow, rxHigh);
}

unsigned char _lestGetMinRate__Fv(void)
{
    return txLow;
}

unsigned char _lestGetMaxRate__Fv(void)
{
    return txHigh;
}

unsigned char _lestGetMinRxRate__Fv(void)
{
    return rxLow;
}

unsigned char _lestGetMaxRxRate__Fv(void)
{
    return rxHigh;
}

unsigned long _lestGetModulationMask__Fv(void)
{
    return mods;
}

void lestUpdateModRates(void)
{
    GetRates(&mods, &txLow, &txHigh, &rxLow, &rxHigh, 0);
}

/* 0 when the pump trained at a modulation or rate the settings do not allow */
static char RatesOk(void)
{
    unsigned long got;
    unsigned char best;
    unsigned char tx;
    unsigned char rx;
    unsigned long avail;
    unsigned char rxTop;
    unsigned char txTop;

    _dp_get_modulation_type__FPUlPUcT2(&got, &tx, &rx);
    _dp_get_avail_mod_type__FPUlPUc(&avail, &best);
    txTop = txHigh ? (signed char)txHigh : (signed char)best;
    rxTop = rxHigh ? (signed char)rxHigh : (signed char)best;
    if (!(got & mods)) {
        if (got != mods || got)
            return 0;
    }
    if (txTop < tx || txLow > tx)
        return 0;
    if (got & (M_V34 | M_K56 | M_V90)) {
        if (rxTop < rx || rxLow > rx)
            return 0;
    }
    return 1;
}

/* With S24 bits 3 and 4 both set, settings come from V.25ter +MS (S60 to S66), and the port speed caps them
   when S37 is 0xff. Otherwise they come from S37 and the port speed. */
static void GetRates(unsigned long *mask, unsigned char *txMin, unsigned char *txMax, unsigned char *rxMin,
                     unsigned char *rxMax, char again)
{
    unsigned long avail;

    if ((SREG(24) & 0x08) && (SREG(24) & 0x10)) {
        *mask = (SREG(61) << 8 | SREG(60));
        *txMin = SREG(62);
        *rxMin = SREG(64);
        if (SREG(37) == 0xff) {
            *txMax = PortRate(speed_of_AT);
            *rxMax = *txMax;
            if (*txMax > SREG(63) && SREG(63) > 0)
                *txMax = SREG(63);
            if (*rxMax > SREG(65) && SREG(65) > 0)
                *rxMax = SREG(65);
        } else {
            *txMax = SREG(63);
            *rxMax = SREG(65);
        }
        if (again || *mask <= 0x07) {
            _v25terRemoveModNotAuthorised__FPUlUcT2T2T2(mask, *txMin, *txMax, *rxMin, *rxMax);
            PickOne(mask, txMax, rxMax, again);
            *txMin = *txMax;
            *rxMin = *rxMax;
        } else {
            if (SREG(66) & 0x80)
                *mask = _v25terFindMaxBit__FUl(*mask);
            _v25terRemoveModNotAuthorised__FPUlUcT2T2T2(mask, *txMin, *txMax, *rxMin, *rxMax);
            if (*txMin > *txMax)
                *txMin = *txMax;
            if (*rxMin > *rxMax)
                *rxMin = *rxMax;
        }
    } else {
        avail = dp_mod_types & 0x3ff;
        if ((SREG(24) & 0x10) && !(SREG(27) & 0x04) && !again) {
            *mask = avail;
            if (SREG(37) == 0xff)
                *txMax = PortRate(speed_of_AT);
            else
                *txMax = 0;
            *txMin = 0;
            *rxMin = 0;
            *rxMax = *txMax;
            _v25terRemoveModNotAuthorised__FPUlUcT2T2T2(mask, *txMin, *txMax, *rxMin, *rxMax);
        } else {
            if (SREG(37) == 0 || SREG(37) == 0xff) {
                *mask = avail;
                *txMax = PortRate(speed_of_AT);
            } else {
                *mask = S37Mods(SREG(37));
                *txMax = S37Rate(SREG(37));
            }
            *rxMax = *txMax;
            PickOne(mask, txMax, rxMax, again);
            if ((SREG(24) & 0x08) && !again) {
                /* fallback: also every modulation in dp_mod_types with a lower bit */
                if (*mask)
                    *mask += (*mask - 1) & dp_mod_types;
                *txMin = 0;
                *rxMin = 0;
            } else {
                *txMin = *txMax;
                *rxMin = *rxMax;
            }
            _v25terRemoveModNotAuthorised__FPUlUcT2T2T2(mask, *txMin, *txMax, *rxMin, *rxMax);
        }
    }
}

#define LIMIT(p, top) do { if (*p > (top)) *p = (top); } while (0)

/* reduces the low ten bits of mask to the highest modulation whose minimum rate fits, else 0x01, and fits the
   rates to it. A maximum of 0 means no limit; again rules out V.90, K56 and V.23. */
static void PickOne(unsigned long *mask, unsigned char *txMax, unsigned char *rxMax, char again)
{
    unsigned long rest = *mask & ~0x3ff;

    if (*txMax == 0)
        *txMax = 0xff;
    if (*rxMax == 0)
        *rxMax = 0xff;
    if ((*mask & M_V90) && *rxMax >= 24 && !again) {
        LIMIT(txMax, 32);
        LIMIT(rxMax, 56);
        *mask = M_V90;
    } else if ((*mask & M_K56) && *rxMax >= 30 && !again) {
        LIMIT(txMax, 32);
        LIMIT(rxMax, 56);
        *mask = M_K56;
    } else if ((*mask & M_V34) && *txMax >= 5) {
        LIMIT(txMax, 32);
        LIMIT(rxMax, 32);
        *mask = M_V34;
    } else if ((*mask & 0x40) && *txMax >= 6) {
        LIMIT(txMax, 12);
        *mask = 0x40;
    } else if ((*mask & 0x20) && *txMax >= 6) {
        LIMIT(txMax, 8);
        *mask = 0x20;
    } else if ((*mask & 0x10) && *txMax >= 4) {
        LIMIT(txMax, 5);
        *mask = 0x10;
    } else if ((*mask & 0x08) && *txMax >= 4) {
        LIMIT(txMax, 4);
        *mask = 0x08;
    } else if ((*mask & M_V23) && !again) {
        *mask = M_V23;
        if (ORIGINATE) {
            *txMax = 1;
            *rxMax = 4;
        } else {
            *txMax = 4;
            *rxMax = 1;
        }
    } else if (*mask & 0x02) {
        *txMax = 2;
        *mask = 0x02;
    } else {
        if (*txMax > 2)
            *txMax = 4;
        else
            *txMax = 2;
        *mask = 0x01;
    }
    *mask |= rest;
}

/* host port speed code to pump rate code, at most dp_max_rate */
static unsigned char PortRate(unsigned char speed)
{
    switch (speed) {
    case 0: speed = 1; break;
    case 1: speed = 2; break;
    case 2: speed = 4; break;
    case 3: speed = 5; break;
    case 4: speed = 6; break;
    case 5: speed = 7; break;
    case 6: speed = 8; break;
    case 7: speed = 11; break;
    case 8: speed = 12; break;
    case 9: speed = 13; break;
    case 10: speed = 14; break;
    case 11: speed = 21; break;
    case 12: speed = 22; break;
    case 13: speed = 23; break;
    case 14: speed = 24; break;
    case 15: speed = 25; break;
    case 16: speed = 26; break;
    case 17: speed = 28; break;
    case 18: speed = 29; break;
    case 19: speed = 30; break;
    case 20: speed = 31; break;
    case 21: speed = 32; break;
    case 22: speed = 33; break;
    case 23: speed = 34; break;
    case 24: speed = 35; break;
    case 25: speed = 36; break;
    case 26: speed = 37; break;
    case 27: speed = 37; break;
    case 28: speed = 39; break;
    case 29: speed = 40; break;
    case 30: speed = 41; break;
    case 31: speed = 42; break;
    case 32: speed = 43; break;
    case 33: speed = 44; break;
    case 34: speed = 45; break;
    case 35: speed = 46; break;
    case 36: speed = 47; break;
    case 37: speed = 48; break;
    case 38: speed = 49; break;
    case 39: speed = 50; break;
    case 40: speed = 51; break;
    case 41: speed = 52; break;
    case 42: speed = 53; break;
    case 43: speed = 54; break;
    case 44: speed = 55; break;
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54: speed = 56; break;
    }
    if (speed > dp_max_rate)
        return dp_max_rate;
    return speed;
}

static unsigned long S37Mods(unsigned char s37)
{
    if (s37 >= 47)
        return M_V90;
    else if (s37 >= 34)
        return M_K56;
    else if (s37 >= 20)
        return M_V34;
    else if (s37 >= 13)
        return 0x40;
    switch (s37) {
    case 9:
        return 0x800000UL | 0x20;
    case 7:
    case 10:
        return 0x20;
    case 12:
        BMR(8) |= BMR8_NO_CALLING_TONE; /* V.23 has no calling tone */
        return M_V23;
        break; /* dead; it changes the register choice */
    case 5:
        if (SREG(27) & 0x40)
            return 0x01;
        /* fall through */
    case 6:
        return 0x10;
    default:
        if (SREG(27) & 0x40)
            return 0x01;
        /* fall through */
    case 11:
        return 0x02;
    }
}

static unsigned char S37Rate(unsigned char s37)
{
    unsigned char rate;

    switch (s37) {
    case 1:
    case 2:
    case 3:
    case 11: rate = 2; break;
    case 12:
        /* V.23: the originator sends at 75 bit/s, the answerer at 1200 */
        if (ORIGINATE)
            rate = 1;
        else
            rate = 4;
        break;
    case 5: rate = 4; break;
    case 6:
    case 20: rate = 5; break;
    case 7:
    case 15:
    case 21: rate = 6; break;
    case 16:
    case 22: rate = 7; break;
    case 9:
    case 10:
    case 17:
    case 23: rate = 8; break;
    case 18:
    case 24: rate = 11; break;
    case 19:
    case 25: rate = 12; break;
    case 26: rate = 13; break;
    case 27: rate = 14; break;
    case 28: rate = 21; break;
    case 29: rate = 22; break;
    case 30: rate = 23; break;
    case 31: rate = 25; break;
    case 32: rate = 29; break;
    case 33: rate = 32; break;
    case 34:
    case 50: rate = 30; break;
    case 35: rate = 33; break;
    case 36:
    case 53: rate = 35; break;
    case 37: rate = 37; break;
    case 38:
    case 56: rate = 40; break;
    case 39: rate = 42; break;
    case 40:
    case 59: rate = 44; break;
    case 41: rate = 46; break;
    case 42:
    case 62: rate = 48; break;
    case 43: rate = 50; break;
    case 44:
    case 65: rate = 52; break;
    case 45: rate = 54; break;
    case 46:
    case 68: rate = 56; break;
    case 47: rate = 24; break;
    case 48: rate = 26; break;
    case 49: rate = 28; break;
    case 51: rate = 31; break;
    case 52: rate = 34; break;
    case 54: rate = 36; break;
    case 55: rate = 39; break;
    case 57: rate = 41; break;
    case 58: rate = 43; break;
    case 60: rate = 45; break;
    case 61: rate = 47; break;
    case 63: rate = 49; break;
    case 64: rate = 51; break;
    case 66: rate = 53; break;
    case 67: rate = 55; break;
    default: rate = 0xff; break;
    }
    return rate;
}

/* pump rate to host port speed, the reverse of PortRate: the lowest speed that shares the rate, or 0 when there
   is none */
unsigned char _lestConvertDpRate__FUc(unsigned char rate)
{
    switch (rate) {
    case 56: return 45;
    case 55: return 44;
    case 54: return 43;
    case 53: return 42;
    case 52: return 41;
    case 51: return 40;
    case 50: return 39;
    case 49: return 38;
    case 48: return 37;
    case 47: return 36;
    case 46: return 35;
    case 45: return 34;
    case 44: return 33;
    case 43: return 32;
    case 42: return 31;
    case 41: return 30;
    case 40: return 29;
    case 39: return 28;
    case 37: return 26;
    case 36: return 25;
    case 35: return 24;
    case 34: return 23;
    case 33: return 22;
    case 32: return 21;
    case 31: return 20;
    case 30: return 19;
    case 29: return 18;
    case 28: return 17;
    case 26: return 16;
    case 25: return 15;
    case 24: return 14;
    case 23: return 13;
    case 22: return 12;
    case 21: return 11;
    case 14: return 10;
    case 13: return 9;
    case 12: return 8;
    case 11: return 7;
    case 8: return 6;
    case 7: return 5;
    case 6: return 4;
    case 5: return 3;
    case 4: return 2;
    case 2: return 1;
    }
    return 0;
}

void _update_dce_speed__Fv(void)
{
    unsigned long mask;
    unsigned char tx;
    unsigned char rx;

    _dp_get_modulation_type__FPUlPUcT2(&mask, &tx, &rx);
    last_connection_tx_speed = _lestConvertDpRate__FUc(tx);
    speed_of_dce = last_connection_rx_speed = _lestConvertDpRate__FUc(rx);
    if (last_connection_tx_speed > max_connection_tx_speed)
        max_connection_tx_speed = last_connection_tx_speed;
    if (last_connection_rx_speed > max_connection_rx_speed)
        max_connection_rx_speed = last_connection_rx_speed;
    if (mask & M_V23)
        speed_of_dce = 0;
}

void _init_busy_ringback_detector__Fv(void)
{
    _dp_set_handshake_tone_detector__FUcT1(cur_cnt->handshakeTones, 1);
    _country_InitCallProgress__Fv();
    busy_cntr = 0;
    BMR(2) &= 0x7f;
    busy_rb_timer = TIM_10MS;
}

/* 1 ringback, 2 busy, 3 congested, 4 number unobtainable, 0 none. Each change of the tone filter feeds the
   country's cadence tests. */
unsigned char _detect_busy_ringback__Fv(void)
{
    unsigned char on = _dp_filter_test__Fv();
    unsigned long len;

    if (on != previous_filter_state) {
        len = TIM_10MS - busy_rb_timer;
        busy_rb_timer = TIM_10MS;
        previous_filter_state = on;
        if ((SS22 & 0x20) && _country_BusyTest__FUcUl(on, len))
            return 2;
        if ((SS22 & 0x08) && _country_RingbackTest__FUcUl(on, len))
            return 1;
        if (_country_CongestedTest__FUcUl(on, len))
            return 3;
        if (cur_cnt->unobtainable.off1.max != 0 && _country_UnobtainableTest__FUcUl(on, len))
            return 4;
    } else if (on && (cur_cnt->options & 0x4000) && !cur_cnt->unobtainable.off1.max) {
        /* number unobtainable is one steady tone in this country */
        if (TIM_10MS - busy_rb_timer >= cur_cnt->unobtainable.on1.max)
            return 4;
    }
    return 0;
}

void _init_answer_tone_detector__Fv(void)
{
    _setup_timer__FPUlUl(&timer_1300hz, 30);
    _setup_timer__FPUlUl(&timer_2100hz, 25);
    _setup_timer__FPUlUl(&timer_2225_2250hz, 30);
}

char _detect_answer_tone__Fv(void)
{
    unsigned short tone = _dp_answer_tone_filter_test__Fv();

    if (tone == 1) {
        if (_timer_expired__FUl(timer_2100hz)) {
            return 1;
        } else {
            /* empty in the SDK; it changes the branch layout */
        }
        _setup_timer__FPUlUl(&timer_1300hz, 30);
        _setup_timer__FPUlUl(&timer_2225_2250hz, 30);
    } else if (tone == 2) {
        if (_timer_expired__FUl(timer_2225_2250hz))
            return 1;
        _setup_timer__FPUlUl(&timer_1300hz, 30);
        _setup_timer__FPUlUl(&timer_2100hz, cur_cnt->answerToneTime);
    } else if (!speed_of_dce && tone == 3) {
        if (_timer_expired__FUl(timer_1300hz))
            return 1;
        _setup_timer__FPUlUl(&timer_2100hz, cur_cnt->answerToneTime);
        _setup_timer__FPUlUl(&timer_2225_2250hz, 30);
    } else {
        _setup_timer__FPUlUl(&timer_2100hz, cur_cnt->answerToneTime);
        _setup_timer__FPUlUl(&timer_1300hz, 30);
        _setup_timer__FPUlUl(&timer_2225_2250hz, 30);
    }
    return 0;
}

static void CallToneStart(void)
{
    if ((cur_cnt->options & 0x0020) && !(BMR(8) & BMR8_NO_CALLING_TONE)) {
        _dp_set_tx_level__FUc(SREG(35));
        _dp_start_tone_generator__FUs(1300);
        _setup_timer__FPUlUl(&ct_timer, 60);
        calling_tone_on = 1;
    }
    /* the V.8 call indicator, when no calling tone runs */
    if ((SREG(55) & 0x20) && (dp_mod_types & M_V34) && !calling_tone_on)
        _dp_set_v8_ci__Fc(2);
    else
        _dp_set_v8_ci__Fc(0);
}

/* 600 ms on, 1750 ms off */
static void CallToneStep(void)
{
    if ((cur_cnt->options & 0x0020) && !(BMR(8) & BMR8_NO_CALLING_TONE) && _timer_expired__FUl(ct_timer)) {
        if (!calling_tone_on) {
            calling_tone_on = 1;
            _dp_start_tone_generator__FUs(1300);
            _setup_timer__FPUlUl(&ct_timer, 60);
        } else {
            calling_tone_on = 0;
            _dp_stop_tone_generator__Fv();
            _setup_timer__FPUlUl(&ct_timer, 175);
        }
    }
}

static void SetSync(void)
{
    if (SREG(27) & 0x20)
        _dp_set_sync_mode__FUc(2);
    else if (SREG(27) & 0x10)
        _dp_set_sync_mode__FUc(1);
    else
        _dp_set_sync_mode__FUc(0);
}

void _prepare_link__Fv(void)
{
    BMR(10) &= 0xfb;
    BMR(10) &= ~0x10;
    if (SREG(27) & 0x03) {
        BMR(10) |= 0x04;
        BMR(10) |= 0x10;
        BMR(16) |= 0x10;
        if (SREG(21) & 0x04)
            _vxd_dte_set_cts__Fc(0);
        else
            _vxd_dte_set_cts__Fc(1);
    } else if (S36_DIRECT) {
        BMR(10) |= 0x10;
    } else {
        _vxd_dte_set_cts__Fc(0);
    }
    _send_carrier_message__Fv();
    cmd_response_buffer[0] = 0xff;
    _update_OIS__Fv();
    _cmd_MAKE_LINK__Fv();
    maintain_phase = 3;
    _target_set_TCI_timer__FUs(100);
    timer_at_4k8 = 0;
}
