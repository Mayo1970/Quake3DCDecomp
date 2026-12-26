/* modem.lib target.obj: the board layer. Most hooks do nothing on the Dreamcast. */
typedef struct {
    unsigned char reg, init, min, max;
} Slimit;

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

/* the game supplies this table; the last slot returns its country database */
typedef struct {
    void *unused[3];
    unsigned char *(*openCountryDb)(void);
} OptApi;

typedef struct {
    unsigned char other[115];
    volatile unsigned char lcr;
} ComMem;

#define STRAPS (*(unsigned char *)0xa0600000)
#define PUMP_RESET (*(volatile unsigned char *)0xa0600480)
#define PUMP_BASE ((volatile unsigned char *)0xa0600400)

#define BRK_FROM_DTE 0x01
#define BRK_TO_DTE 0x02
#define BRK_FROM_DCE 0x04
#define BRK_TO_DCE 0x08
#define BRK_ENDED 0x10
#define BRK_TICKS 30

extern unsigned char next_dte_type, speed_bak, format_bak, flwctl_bak;
extern unsigned char S2_bak, S12_bak, XON_bak, XOFF_bak, rx_break_type_bak;
extern unsigned short DTE_BK_TIME, DTE_BRK_LEN, DCE_BK_TIME, DCE_BRK_LEN;
extern unsigned char BREAK_FLAGS;
extern ComMem Buffer_memory;

char _dp_test_ring__Fv(void);
void _dp_enter_local_digital_loop__Fv(void);
void _dp_stop_local_digital_loop__Fv(void);
void _dp_set_volume__FUc(unsigned char level);
char _dp_test__Fv(void);
char *_DspDbGetdpRamHeaderInfo__Fv(void);
char _vxd_message_buff_empty__Fv(void);
void _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(unsigned char type, unsigned char speed, unsigned char format,
                                                 unsigned char flow, unsigned char s2, unsigned char s12,
                                                 unsigned char xon, unsigned char xoff, unsigned char breakType);
void _vxd_send_next_dte_break__Fv(void);
void _vxd_end_of_dte_brk_rx__FUs(unsigned short len);
void _convert_value_to_ascii__FUlUcT2Pc(unsigned long value, unsigned char base, unsigned char width, char *out);
void _send_message__FPc(char *text);
void _send_cr_lf__Fv(void);
void _osifHookDataPumpIntr__FcPFPv_v(char on, void (*func)(void *));
void ModemIntrCall(void *arg);
void _CountryDbGetData__FUcPUcP10country_stP6Slimit(unsigned char code, unsigned char *db, country_st *c,
                                                    Slimit *lim);

#define NO_COUNTRY "Country Fail To Init"

/* never read; the record below has its own copy */
static const char noCountry[] = NO_COUNTRY;

/* initial values; callers see only those _CountryDbGetData doesn't overwrite */
static country_st country = {
    NO_COUNTRY, 181, 9, 2, 0, 0, 39, 33, 750, 900, 0,
    {{55, 20}, {55, 20}, {55, 20}, {55, 20}},
    {{250, 100}, {450, 380}, {250, 100}, {450, 380}},
    {{0, 0}, {0, 0}, {0, 0}, {0, 0}}, {{0, 0}, {0, 0}, {0, 0}, {0, 0}}, {{0, 0}, {0, 0}, {0, 0}, {0, 0}},
    80, 300, 43, 48, 10, 67, 15,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    500, 25, 300, 0, 4, 75, 0x188f, 0x200, 0
};
static Slimit limits[10] = {{6, 4, 4, 255}, {7, 31, 10, 60}, {11, 95, 95, 255}, {255, 0, 0, 0}};
static unsigned char savedCountry = 255;
static unsigned char hwFault = 0;
static char dpIrqOn = 0;
/* error codes that do not mean broken hardware */
static unsigned long softErrors[] = {1470, 3120, 3140, 3160, 3180, 3200, 3220, 5100, 5120, 5140,
                                     5160, 6100, 7100, 7120, 7140, 7160, 0};

OptApi *CountryApiPtr;

char _li_get_lcs__Fv(void)
{
    return 0;
}

char _li_get_ring__Fv(void)
{
    return _dp_test_ring__Fv();
}

void _li_set_hook__FUc(unsigned char on)
{
    (void)on;
}

void _target_dpNeedsHookControl__FUc(unsigned char on)
{
    (void)on;
}

void _li_set_mute__Fc(char on)
{
    (void)on;
}

void _li_set_pulse__FUc(unsigned char on)
{
    if (on) {
    }
}

void _li_set_rj11__Fc(char on)
{
    (void)on;
}

void _target_control__FUc(unsigned char on)
{
    if (on) {
    }
    if (next_dte_type != 0xfe && _vxd_message_buff_empty__Fv())
        _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(next_dte_type, speed_bak, format_bak, flwctl_bak, S2_bak,
                                                    S12_bak, XON_bak, XOFF_bak, rx_break_type_bak);
}

void _target_dip_switch__FPUc(unsigned char *regs)
{
    (void)regs;
}

void _target_dp_reset__Fc(char hold)
{
    if (hold == 1)
        PUMP_RESET &= ~1;
    else
        PUMP_RESET |= 1;
}

void _target_test_pin__FUcT1(unsigned char pin, unsigned char level)
{
    (void)pin;
    (void)level;
}

char _target_get_TD__Fv(void)
{
    return 1;
}

void _target_local_digital_loop__Fc(char on)
{
    if (on == 1)
        _dp_enter_local_digital_loop__Fv();
    else
        _dp_stop_local_digital_loop__Fv();
}

void _target_set_TCI_timer__FUs(unsigned short ticks)
{
    (void)ticks;
}

void _target_set_volume__FUc(unsigned char level)
{
    _dp_set_volume__FUc(level);
}

char _target_set_analog__FUc(unsigned char on)
{
    (void)on;
    return 0;
}

void _target_apply_extclk__FUcT1(unsigned char tx, unsigned char rx)
{
    (void)tx;
    (void)rx;
}

void _target_remove_extclk__Fv(void)
{
}

void _led_control__Fv(void)
{
}

void _break_check__Fv(void)
{
    if (BREAK_FLAGS & BRK_TO_DTE) {
        if (--DTE_BK_TIME == 0) {
            BREAK_FLAGS &= ~BRK_TO_DTE;
            _vxd_send_next_dte_break__Fv();
        }
    }
    if (BREAK_FLAGS & BRK_TO_DCE) {
        if (--DCE_BK_TIME == 0)
            BREAK_FLAGS &= ~BRK_TO_DCE;
    }
    if (BREAK_FLAGS & BRK_FROM_DTE) {
        if (DTE_BRK_LEN < 0xffff)
            DTE_BRK_LEN++;
        if ((Buffer_memory.lcr & 0x40) != 0x40 || (BREAK_FLAGS & BRK_ENDED)) {
            /* never true: a masked byte cannot be 0xffff (+ 0 only keeps gcc quiet) */
            if ((Buffer_memory.lcr & 0x40) + 0 == 0xffff)
                DTE_BRK_LEN = BRK_TICKS;
            BREAK_FLAGS &= ~BRK_FROM_DTE;
            _vxd_end_of_dte_brk_rx__FUs(DTE_BRK_LEN);
        }
    }
    if (BREAK_FLAGS & BRK_FROM_DCE) {
        if (DCE_BRK_LEN < 0xffff)
            DCE_BRK_LEN++;
        DCE_BRK_LEN = BRK_TICKS;
        BREAK_FLAGS &= ~BRK_FROM_DCE;
    }
}

void _set_direct_sync_interface__Fv(void)
{
}

void _set_direct_async_interface__Fv(void)
{
}

void _set_normal_interface__Fv(void)
{
}

void _set_v25bis_sync_interface__Fv(void)
{
}

void _disc_dce_clocks__Fv(void)
{
}

void _connect_dce_clocks__Fv(void)
{
}

void _disc_dce_tx_rx__Fv(void)
{
}

void _connect_dce_tx_rx__Fv(void)
{
}

void _SET_75BPS_TX__FUc(unsigned char on)
{
    (void)on;
}

void _SET_75BPS_RX__Fv(void)
{
}

void _RESTART_SYSTEM__Fv(void)
{
}

char *_target_id__Fv(void)
{
    return "";
}

char *_target_send_dp_version__Fv(void)
{
    return _DspDbGetdpRamHeaderInfo__Fv();
}

void _data_pump_error__Fv(unsigned long code)
{
    char text[20];
    unsigned char i = 0;
    char known = 0;

    _convert_value_to_ascii__FUlUcT2Pc(code, 16, 8, text);
    _send_message__FPc("Data Pump Error Code =   ");
    _send_message__FPc(text);
    _send_cr_lf__Fv();
    for (; softErrors[i]; i++) {
        if (softErrors[i] == code) {
            known = 1;
            break;
        }
    }
    if (!known)
        hwFault = 1;
}

void _target_message__FPc(char *text)
{
    (void)text;
}

char _target_test_dp__Fv(void)
{
    return _dp_test__Fv();
}

volatile unsigned char *_targetGetComMemInterfaceAddr__Fv(void)
{
    return PUMP_BASE;
}

void _targetSetComMemInterfaceAddr__FUl(unsigned long addr)
{
    (void)addr;
}

void _targetReadCurrentSregistersFile__Fv(void)
{
}

void _targetSaveCurrentSregistersFile__Fv(void)
{
}

void _targetReadCurrentFaxFrameFile__Fv(void)
{
}

void _targetSaveCurrentFaxFrameFile__Fv(void)
{
}

char targetIsDpIrqInstalled(void)
{
    return dpIrqOn;
}

void _target_InstallDpIrq__FPFv_v(void (*handler)(void))
{
    if (handler) {
        dpIrqOn = 1;
        _osifHookDataPumpIntr__FcPFPv_v(1, ModemIntrCall);
    } else {
        dpIrqOn = 0;
        _osifHookDataPumpIntr__FcPFPv_v(0, ModemIntrCall);
    }
}

unsigned char _target_HwFault__Fv(void)
{
    return hwFault;
}

void _targetClose__Fv(void)
{
    hwFault = 0;
    dpIrqOn = 0;
    _target_dp_reset__Fc(1);
}

void _targetOpen__Fv(void)
{
}

void _target_set_country__FUc(unsigned char code)
{
    /* never read; volatile keeps the store */
    volatile unsigned char now;

    now = code;
}

void _target_set_earth_relay__FUc(unsigned char on)
{
    (void)on;
}

char _target_check_country__FUc(unsigned char code)
{
    switch (code) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13:
    case 21: case 26: case 30: case 31: case 34:
    case 42: case 43: case 44:
        return 1;
    }
    return 0;
}

unsigned char _targetGetCountryCode__Fv(void)
{
    unsigned char s = STRAPS;

    s &= 0x0f;
    return s;
}

unsigned char _targetGetDAA_Type__Fv(void)
{
    unsigned char s = STRAPS;

    s &= 0x10;
    return s;
}

void _targetGetCountryInfo__FUcPP10country_stPP6Slimit(unsigned char code, country_st **c, Slimit **lim)
{
    unsigned char *db;
    Slimit *l;

    db = CountryApiPtr->openCountryDb();
    _CountryDbGetData__FUcPUcP10country_stP6Slimit(code, db, &country, l = limits);
    *c = &country;
    *lim = l;
}

void _targetSetOptApi__FP22SegaOptionalInterface(OptApi *api)
{
    CountryApiPtr = api;
}

/* A C++ static constructor; syStart runs it through the pointer at the end of this file. */
void _init_target_cc_f__Fv(void)
{
    (void)noCountry;
    (void)savedCountry;
    CountryApiPtr = 0;
}

#pragma section SG_INIT_
void (*__init_targetcc)(void) = _init_target_cc_f__Fv;
#pragma section
