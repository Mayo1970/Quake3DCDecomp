/* modem.lib line_mon.obj: watches the line during a call and picks rate changes and retrains. */
extern unsigned char BMRregisters[33];
extern unsigned char Sregisters[80];
extern const char *const CodedMessages[134];
extern unsigned char ffwd_on;
extern unsigned char o1_cmd_retrain;
extern unsigned char remote_init_ret;
extern unsigned char line_monitor_phase;
extern unsigned char mon_ret_phase;
extern unsigned long mse_good_timer;
extern unsigned long mse_pace_timer;
extern unsigned long present_modulation;
extern unsigned char present_rx_rate;
extern unsigned long v32_v34_fbw_timer;
extern unsigned long TIM_10MS;
extern unsigned char fb_cntr;
extern unsigned char ffwd_suspended;
extern unsigned char initial_rx_rate;
extern unsigned long WAIT_TIM;
extern unsigned char test_phase;
extern unsigned char wish_rx_rate;
extern unsigned char speed_of_dce;
extern unsigned char v32_v34_ret_cntr;
extern unsigned long line_monitor_timer;
extern unsigned char ret_cntr;
extern unsigned long carrier_lost_timer;
extern unsigned char dp_max_rate;
extern unsigned long v32_v34_retw_timer;

void _umCarrierDetected__Fv(void);
void _setup_timer__FPUlUl(unsigned long *, unsigned long);
void _dp_get_modulation_type__FPUlPUcT2(unsigned long *, unsigned char *, unsigned char *);
unsigned short _dce_get_hdlc_rx_error_cnt__Fv(void);
char _timer_expired__FUl(unsigned long);
unsigned char _dp_snr_ratio__Fv(void);
char _dp_carrier_detect__Fv(void);
unsigned char _dp_detect_retrain__Fv(void);
void _dce_ignore_rx_async_data__Fc(char);
void _dp_init_rate_renegotiation__FUcT1(unsigned char, unsigned char);
void _dp_init_retrain__FUcT1T1T1(unsigned char, unsigned char, unsigned char, unsigned char);
unsigned char _dp_monitor_retrain__Fv(void);
void _update_dce_speed__Fv(void);
void _update_OIS__Fv(void);
void _cmd_OIS__Fv(void);
void _connect__Fv(void);
void _carrier_lost__Fv(void);
void _dce_clr_rx_buff__Fv(void);
unsigned long _dp_get_rate_sequence__Fv(void);
unsigned char _lestGetMaxRxRate__Fv(void);
unsigned char _lestGetMaxRate__Fv(void);
unsigned char _lestGetMinRxRate__Fv(void);
unsigned char _lestGetMinRate__Fv(void);
void dp_init_V90_fast_retrain(void);

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define SREG(n) (*(unsigned char *)(Sregisters + (n)))

/* line_monitor_phase */
#define L_START 0
#define L_RESTART 1
#define L_SETTLE 2
#define L_WATCH 3
#define L_ORDERED 4
#define L_RETRAIN_V22 5
#define L_RETRAIN 6
#define L_DONE 7
#define L_LOST 8

/* present_modulation */
#define V22BIS 0x10
#define V32BIS 0x40
#define V34 0x80
#define K56FLEX 0x100
#define V90 0x200

/* a rate code and its bit in the data pump's rate mask, or for V.32bis in v32bisMask's result */
typedef struct {
    long code;
    unsigned long bit;
} rate_t;

static const rate_t v32bisRates[] = {
    {6, 0x1}, {7, 0x2}, {8, 0x4}, {11, 0x8}, {12, 0x10}, {13, 0x20},
    {14, 0x40}
};
static const rate_t v34Rates[] = {
    {5, 0x1}, {6, 0x2}, {7, 0x4}, {8, 0x8}, {11, 0x10}, {12, 0x20},
    {13, 0x40}, {14, 0x80}, {21, 0x100}, {22, 0x200}, {23, 0x400}, {25, 0x800},
    {29, 0x1000}, {32, 0x2000}
};
static const rate_t v90Rates[] = {
    {24, 0x1}, {26, 0x2}, {28, 0x4}, {30, 0x8}, {31, 0x10}, {34, 0x20},
    {35, 0x40}, {36, 0x80}, {39, 0x100}, {40, 0x200}, {41, 0x400}, {43, 0x800},
    {44, 0x1000}, {45, 0x2000}, {47, 0x4000}, {48, 0x8000}, {49, 0x10000}, {51, 0x20000},
    {52, 0x40000}, {53, 0x80000}, {55, 0x100000}, {56, 0x200000}
};

unsigned char snr_window[16];
unsigned char snr_win_pnt;
unsigned char last_win_was_HIGH;
static unsigned short errorTicks;
static unsigned char badLine;
static unsigned char resumed;
static unsigned char fastNext;
static unsigned char fastDone;
static unsigned char leaveV90;
static unsigned char slower;
static unsigned long fastEnd;

static void carrierCheck(void);
static void dropInput(void);
static char rateUp(void);
static char rateDown(void);
static char stepRate(unsigned long mask, char down);
static unsigned long v32bisMask(unsigned long pump);
static void changeRate(void);
static void retrain(void);

#define BEGIN_WATCH(phase, good, pace) \
    ffwd_on = 0; \
    o1_cmd_retrain = 0; \
    resumed = 0; \
    remote_init_ret = 0; \
    BMR(7) |= 0x10; \
    line_monitor_phase = phase; \
    mon_ret_phase = 0; \
    _setup_timer__FPUlUl(&mse_good_timer, good); \
    _setup_timer__FPUlUl(&mse_pace_timer, pace); \
    _dp_get_modulation_type__FPUlPUcT2(&present_modulation, &tx, &present_rx_rate); \
    snr_win_pnt = 0; \
    for (i = 0; i < 16; i++) \
        snr_window[i] = 0; \
    last_win_was_HIGH = 0; \
    badLine = 0; \
    errorTicks = 0; \
    _dce_get_hdlc_rx_error_cnt__Fv()

void _line_monitor__Fv(void)
{
    unsigned char tx;
    unsigned char rx;
    unsigned short errors;
    unsigned short i;
    unsigned short sum;
    unsigned long ticks;

    if (!(BMR(6) & 0x06))
        return;
    switch (line_monitor_phase) {
    case L_START:
        v32_v34_fbw_timer = TIM_10MS;
        fb_cntr = 0;
        ffwd_suspended = 0;
        _setup_timer__FPUlUl(&fastEnd, 42000);
        fastNext = 0;
        fastDone = 0;
        leaveV90 = 0;
        slower = 1;
        _dp_get_modulation_type__FPUlPUcT2(&present_modulation, &tx, &initial_rx_rate);
        /* fall through */
    case L_RESTART:
        BEGIN_WATCH(L_SETTLE, 0, 4);
        break;
    case L_SETTLE:
        if (!_timer_expired__FUl(mse_good_timer) && fb_cntr < 1) {
            if (_timer_expired__FUl(mse_pace_timer)) {
                _setup_timer__FPUlUl(&mse_pace_timer, 4);
                snr_window[snr_win_pnt++] = _dp_snr_ratio__Fv();
                if (snr_win_pnt == 16) {
                    snr_win_pnt = 0;
                    for (i = 0, sum = 0; i < 16; i++)
                        sum += snr_window[i];
                    if (sum > 24) {
                        badLine = 1;
                        if (rateDown())
                            changeRate();
                        else
                            badLine = 0;
                    }
                }
            }
        } else {
            BEGIN_WATCH(L_WATCH, 6000, 300);
        }
        break;
    case L_WATCH:
        if (_dp_carrier_detect__Fv()) {
            if (_dp_detect_retrain__Fv()) {
                if (present_modulation == V22BIS)
                    line_monitor_phase = L_RETRAIN_V22;
                else
                    line_monitor_phase = L_RETRAIN;
                remote_init_ret = 1;
            } else {
                if (BMR(11) & 0x01) {
                    carrierCheck();
                } else {
                    if (_timer_expired__FUl(WAIT_TIM))
                        _dce_ignore_rx_async_data__Fc(0);
                    BMR(7) |= 0x10;
                }
                if (test_phase != 1)
                    break;
                if (!_timer_expired__FUl(mse_pace_timer))
                    break;
                _setup_timer__FPUlUl(&mse_pace_timer, 10);
                errorTicks++;
                if (errorTicks >= 100) {
                    errorTicks = 0;
                    badLine = 1;
                    errors = _dce_get_hdlc_rx_error_cnt__Fv();
                    if (errors > 10 && rateDown()) {
                        changeRate();
                        break;
                    }
                    badLine = 0;
                }
                snr_window[snr_win_pnt++] = _dp_snr_ratio__Fv();
                if (snr_win_pnt == 16) {
                    snr_win_pnt = 0;
                    for (i = 0, sum = 0; i < 16; i++)
                        sum += snr_window[i];
                    if (sum == 0) {
                        BMR(11) &= ~0x01;
                        last_win_was_HIGH = 0;
                        if ((SREG(39) & 0x80) && rateUp()) {
                            line_monitor_phase = L_RETRAIN;
                            _dce_ignore_rx_async_data__Fc(1);
                            _dp_init_rate_renegotiation__FUcT1(0, wish_rx_rate);
                            ffwd_on = 1;
                        }
                    } else if (sum < 24) {
                        BMR(11) &= ~0x01;
                        _setup_timer__FPUlUl(&mse_good_timer, 6000);
                        last_win_was_HIGH = 0;
                    } else if (speed_of_dce <= 3) {
                        if (sum == 48) {
                            BMR(11) |= 0x01;
                            dropInput();
                        } else if (present_modulation == V22BIS && (SREG(39) & 0x80)) {
                            line_monitor_phase = L_RETRAIN_V22;
                            _dp_init_retrain__FUcT1T1T1(5, 5, 0, 0);
                        }
                    } else if (sum != 48) {
                        _setup_timer__FPUlUl(&mse_good_timer, 6000);
                        if (SREG(52) & 0x80) {
                            last_win_was_HIGH = 0;
                            break;
                        } else if (!last_win_was_HIGH) {
                            last_win_was_HIGH = 1;
                        } else if (SREG(39) & 0x80) {
                            if (rateDown())
                                changeRate();
                            else
                                retrain();
                        }
                    } else {
                        _setup_timer__FPUlUl(&mse_good_timer, 6000);
                        if ((SREG(52) & 0x80) && !last_win_was_HIGH)
                            last_win_was_HIGH = 1;
                        else if ((SREG(39) & 0x80) && rateDown())
                            changeRate();
                        else
                            retrain();
                    }
                }
            }
        } else {
            carrierCheck();
        }
        break;
    case L_ORDERED:
        if (present_modulation == V22BIS) {
            line_monitor_phase = L_RETRAIN_V22;
            _dp_init_retrain__FUcT1T1T1(5, 5, 0, 0);
        } else {
            line_monitor_phase = L_RETRAIN;
            retrain();
        }
        o1_cmd_retrain = 1;
        resumed = 0;
        v32_v34_ret_cntr = 0;
        _dce_ignore_rx_async_data__Fc(1);
        break;
    case L_RETRAIN_V22:
        switch (mon_ret_phase) {
        case 0:
            _setup_timer__FPUlUl(&line_monitor_timer, 200);
            ret_cntr = 3;
            mon_ret_phase = 1;
            break;
        case 1:
            if (_timer_expired__FUl(line_monitor_timer)) {
                if (--ret_cntr == 0) {
                    line_monitor_phase = L_LOST;
                } else {
                    _setup_timer__FPUlUl(&line_monitor_timer, 200);
                    _dp_init_retrain__FUcT1T1T1(5, 5, 0, 0);
                }
            } else if (_dp_monitor_retrain__Fv() == 3) {
                line_monitor_phase = L_DONE;
            }
            break;
        }
        break;
    case L_RETRAIN:
        switch (mon_ret_phase) {
        case 0:
            if (present_modulation == V34 || present_modulation == V90 || present_modulation == K56FLEX)
                ticks = 2300;
            else
                ticks = 300;
            _setup_timer__FPUlUl(&line_monitor_timer, ticks);
            mon_ret_phase = 1;
            break;
        case 1:
            if (_dp_monitor_retrain__Fv() == 1) {
                if (_timer_expired__FUl(line_monitor_timer))
                    line_monitor_phase = L_LOST;
            } else {
                mon_ret_phase = 2;
                _setup_timer__FPUlUl(&line_monitor_timer, 6000);
            }
            break;
        case 2: {
            unsigned short st = _dp_monitor_retrain__Fv();

            if (st == 3 || st == 4)
                line_monitor_phase = L_DONE;
            else if (_timer_expired__FUl(line_monitor_timer) || st == 5)
                line_monitor_phase = L_LOST;
            break;
        }
        }
        break;
    case L_DONE:
        _update_dce_speed__Fv();
        _update_OIS__Fv();
        _cmd_OIS__Fv();
        _dp_get_modulation_type__FPUlPUcT2(&present_modulation, &tx, &rx);
        if (!ffwd_on || resumed) {
            _setup_timer__FPUlUl(&WAIT_TIM, 50);
            if (o1_cmd_retrain || resumed) {
                _umCarrierDetected__Fv();
                _connect__Fv();
                resumed = 0;
                o1_cmd_retrain = 0;
            }
            if (remote_init_ret == 1 && present_modulation != V34 && present_modulation != V90 && present_modulation != K56FLEX)
                initial_rx_rate = rx;
        } else if (wish_rx_rate != rx) {
            ffwd_suspended = 1;
        }
        line_monitor_phase = L_RESTART;
        break;
    case L_LOST:
        if (SREG(10) != 0xff) {
            _carrier_lost__Fv();
        } else {
            _dce_ignore_rx_async_data__Fc(1);
            if (_dp_carrier_detect__Fv())
                line_monitor_phase = L_RESTART;
        }
        break;
    }
}

/* S10 is the carrier loss time in 0.1 s; 255 never hangs up */
static void carrierCheck(void)
{
    dropInput();
    if (BMR(7) & 0x10) {
        BMR(7) &= ~0x10;
        _setup_timer__FPUlUl(&carrier_lost_timer, SREG(10) * 10);
    } else if (SREG(10) != 0xff && _timer_expired__FUl(carrier_lost_timer)) {
        SREG(45) = 0;
        line_monitor_phase = L_LOST;
    }
}

static void dropInput(void)
{
    if (!(BMR(27) & 0x80) && !(BMR(25) & 0x20)) {
        _dce_ignore_rx_async_data__Fc(1);
        _dce_clr_rx_buff__Fv();
    }
}

static char rateUp(void)
{
    if ((SREG(39) & 0x01) && present_rx_rate < initial_rx_rate && present_rx_rate < dp_max_rate && ffwd_suspended != 1) {
        if (!stepRate(_dp_get_rate_sequence__Fv(), 0))
            return 0;
        if (present_modulation == V34 && wish_rx_rate && wish_rx_rate > _lestGetMaxRxRate__Fv())
            return 0;
        else if (present_modulation == V32BIS && wish_rx_rate && wish_rx_rate > _lestGetMaxRate__Fv())
            return 0;
        if (_timer_expired__FUl(mse_good_timer) || resumed) {
            _setup_timer__FPUlUl(&mse_good_timer, 6000);
            return 1;
        }
    }
    return 0;
}

static char rateDown(void)
{
    char allowed;
    unsigned long mask;
    unsigned long mod;

    if ((SREG(24) & 0x10) || (SREG(24) & 0x08))
        allowed = 1;
    else
        allowed = 0;
    if (!((SREG(39) & 0x02) && allowed) && !badLine)
        return 0;
    if (fb_cntr >= 2 && !_timer_expired__FUl(v32_v34_fbw_timer))
        return 0;
    if (SREG(15) && present_modulation == V90 && !fastDone) {
        leaveV90 = 1;
        if (v32_v34_fbw_timer <= TIM_10MS) {
            _setup_timer__FPUlUl(&v32_v34_fbw_timer, 2000);
            fb_cntr = 1;
        } else {
            fb_cntr++;
        }
        return 0;
    } else {
        fastDone = 0;
    }
    mod = present_modulation;
    if (mod != V32BIS && mod != V34 && mod != K56FLEX && mod != V90)
        return 0;
    mask = _dp_get_rate_sequence__Fv();
    if (present_modulation == K56FLEX) {
        switch (present_rx_rate) {
        case 56: wish_rx_rate = 54; break;
        case 54: wish_rx_rate = 52; break;
        case 52: wish_rx_rate = 50; break;
        case 50: wish_rx_rate = 48; break;
        case 48: wish_rx_rate = 46; break;
        case 46: wish_rx_rate = 44; break;
        case 44: wish_rx_rate = 42; break;
        case 42: wish_rx_rate = 40; break;
        case 40: wish_rx_rate = 37; break;
        case 37: wish_rx_rate = 35; break;
        case 35: wish_rx_rate = 33; break;
        case 33: wish_rx_rate = 30; break;
        default: return 0;
        }
    } else if (!stepRate(mask, 1)) {
        return 0;
    }
    if ((present_modulation == V34 || present_modulation == K56FLEX || present_modulation == V90) && wish_rx_rate < _lestGetMinRxRate__Fv())
        return 0;
    else if (present_modulation == V32BIS && wish_rx_rate < _lestGetMinRate__Fv())
        return 0;
    return 1;
}

/* Sets wish_rx_rate to the nearest lower rate in mask or, if down is 0, to the next higher rate
   only if mask allows it. Returns 1, or 0 with wish_rx_rate unchanged. */
static char stepRate(unsigned long mask, char down)
{
    unsigned long bit;
    const rate_t *t;
    unsigned char n;
    unsigned char i;

    bit = 0;
    switch (present_modulation) {
    case V32BIS:
        t = v32bisRates;
        n = sizeof(v32bisRates) / sizeof(v32bisRates[0]);
        mask = v32bisMask(mask);
        break;
    case V34:
        t = v34Rates;
        n = sizeof(v34Rates) / sizeof(v34Rates[0]);
        break;
    case V90:
        t = v90Rates;
        n = sizeof(v90Rates) / sizeof(v90Rates[0]);
        break;
    default:
        return 0;
        break;
    }
    for (i = 0; i < n; i++) {
        if (present_rx_rate == t[i].code) {
            bit = t[i].bit;
            break;
        }
    }
    if (n == i)
        return 0;
    if (down) {
        while (bit && !((bit >>= 1) & mask)) {
        }
    } else {
        bit = (bit << 1) & mask;
    }
    if (!bit)
        return 0;
    for (i = 0; i < n; i++) {
        if (bit == t[i].bit) {
            wish_rx_rate = t[i].code;
            break;
        }
    }
    if (n == i)
        return 0;
    return 1;
}

static unsigned long v32bisMask(unsigned long pump)
{
    unsigned long mask;

    mask = 0;
    if (pump & 0x20)
        mask = 0x01;
    if (pump & 0x200)
        mask |= 0x02;
    if (pump & 0x40)
        mask |= 0x04;
    if (pump & 0x400)
        mask |= 0x08;
    if (pump & 0x1000)
        mask |= 0x10;
    if (pump & 0x2000)
        mask |= 0x20;
    if (pump & 0x4000)
        mask |= 0x40;
    return mask;
}

static void changeRate(void)
{
    line_monitor_phase = L_RETRAIN;
    _dp_init_rate_renegotiation__FUcT1(0, wish_rx_rate);
    if (v32_v34_fbw_timer <= TIM_10MS) {
        _setup_timer__FPUlUl(&v32_v34_fbw_timer, 2000);
        fb_cntr = 1;
    } else {
        fb_cntr++;
    }
    ffwd_suspended = 0;
}

#define MAX_RETRAINS 3
#define RETRAIN_WINDOW 9000 /* 90 s in 10 ms ticks */

/* at most MAX_RETRAINS full retrains in one RETRAIN_WINDOW; for 7 minutes after L_START, V.90 alternates
   full ones with fast ones, which don't count */
static void retrain(void)
{
    unsigned char rate;

    if (leaveV90) {
        fastDone = 1;
        dp_init_V90_fast_retrain();
    }
    fb_cntr = 0;
    _setup_timer__FPUlUl(&v32_v34_fbw_timer, 0);
    if (present_modulation == V90 && !o1_cmd_retrain && !_timer_expired__FUl(fastEnd)) {
        line_monitor_phase = L_RETRAIN;
        if (v32_v34_ret_cntr == MAX_RETRAINS && !_timer_expired__FUl(v32_v34_retw_timer)) {
            line_monitor_phase = L_LOST;
            return;
        }
        if (fastNext) {
            fastNext = 0;
            if (!slower) {
                slower = 1;
                if (stepRate(_dp_get_rate_sequence__Fv(), 1))
                    rate = wish_rx_rate;
                else
                    rate = present_rx_rate;
            } else {
                slower = 0;
                rate = initial_rx_rate;
            }
            _dp_init_retrain__FUcT1T1T1(_lestGetMinRate__Fv(), _lestGetMaxRate__Fv(), _lestGetMinRxRate__Fv(), rate);
        } else {
            fastNext = 1;
            dp_init_V90_fast_retrain();
            return;
        }
        if (_timer_expired__FUl(v32_v34_retw_timer)) {
            _setup_timer__FPUlUl(&v32_v34_retw_timer, RETRAIN_WINDOW);
            v32_v34_ret_cntr = 1;
        } else {
            v32_v34_ret_cntr++;
        }
    } else if (v32_v34_ret_cntr == MAX_RETRAINS && !_timer_expired__FUl(v32_v34_retw_timer)) {
        line_monitor_phase = L_LOST;
        return;
    } else {
        line_monitor_phase = L_RETRAIN;
        if ((SREG(24) & 0x10) || (SREG(24) & 0x08)) {
            if (present_modulation == V34 || present_modulation == V90 || present_modulation == K56FLEX)
                _dp_init_retrain__FUcT1T1T1(_lestGetMinRate__Fv(), _lestGetMaxRate__Fv(), _lestGetMinRxRate__Fv(), initial_rx_rate);
            else
                _dp_init_retrain__FUcT1T1T1(_lestGetMinRate__Fv(), initial_rx_rate, 0, 0);
        } else {
            _dp_init_retrain__FUcT1T1T1(present_rx_rate, present_rx_rate, present_rx_rate, present_rx_rate);
        }
        if (_timer_expired__FUl(v32_v34_retw_timer)) {
            _setup_timer__FPUlUl(&v32_v34_retw_timer, RETRAIN_WINDOW);
            v32_v34_ret_cntr = 1;
        } else {
            v32_v34_ret_cntr++;
        }
    }
}
