/* modem.lib command.obj: the commands that the AT layer sends to error control, and its replies. */
typedef struct {
    unsigned long ratio;
    unsigned short sent, received, resent, rejectsSent, timeouts, rejectsReceived;
    unsigned long linkEnd;
} Statistics;

typedef struct {
    unsigned int errorCorrected : 1;
    unsigned int crc32 : 1;
    unsigned int selectiveReject : 1;
    unsigned int maxInfoField : 1;
    unsigned int fixedHeader : 1;
    unsigned int protocol : 3;
    unsigned int maxString : 7;
    unsigned int compressTx : 1;
    unsigned int compressRx : 1;
    unsigned int : 15;
    unsigned short frameSize;
    unsigned short dictionarySize;
    unsigned char rxWindow;
    unsigned char txWindow;
} Status;

extern unsigned char BMRregisters[33];
extern unsigned char OISregisters[29];
extern unsigned char last_response;
extern unsigned char ecdc_self_test;
extern unsigned char fhud_failed;
extern unsigned long fhud_timer;
extern unsigned char scm_main_phase;
extern unsigned char STATUS_BITS;
extern unsigned short REQ_LINK;
extern unsigned short DTE_INAC_TIM;
extern unsigned short DCE_INAC_TIM;
extern unsigned char cmd_parameter_buffer[30];
extern unsigned char cmd_response_buffer[];
extern Statistics StatisticInfo;
extern Status StatusInfo;
extern unsigned short last_nb_out;
extern unsigned char reason_code;
extern unsigned char user_code;
extern unsigned char fixed_field_lt_la;
extern unsigned char max_info_field;
extern unsigned short n401;
extern unsigned char bit_oriented_mode;
extern unsigned char class_5;
extern unsigned char k;
extern unsigned char s_rej;
extern unsigned char crc;
extern unsigned short n401_tx;
extern unsigned short n401_tx_init;
extern unsigned char bis_accept;
extern unsigned short p0;
extern unsigned short p1;
extern unsigned short p2;
extern unsigned char win_k_rx;
extern unsigned char win_k_tx_used;

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define OIS(n) (*(unsigned char *)(OISregisters + (n)))
#define LINKING 0x01
#define CONNECTED 0x02
#define COMMAND_MODE 0x04
#define HALT_AFTER_TERMINAL_DATA 0
#define HALT_NOW 2
#define HALT_END_WAIT 3
#define RATE_300 1
#define LAPM_OR_MNP ((BMR(27) & 0x80) || (BMR(29) & 0x20))

void *memset(void *to, int value, unsigned long size);
void _TCI_tx_response__Fv(void);
void _TCI_sw_reset__Fv(void);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
void _dte_simulate_rx_break__FUs(unsigned short length);
void _re_configure_dce__Fv(void);
void _re_configure_dte__Fv(void);
void _configure_dte__FUc(unsigned char mode);

void _do_strt_data__Fv(void);
void _do_stop_data__Fv(void);
char _get_OIS__Fv(void);
void _configure_ECDC__Fv(void);

/* REQ_LINK values, indexed by the low 4 bits of OIS 0: offlineRequest
   applies while CONNECTED is clear, onlineRequest while it is set */
static const unsigned short offlineRequest[16] = {
    0x01, 0x10, 0x82, 0x83, 0x84, 0x86, 0x87, 0x85, 0x100, 0x200, 0x400
};
static const unsigned short onlineRequest[16] = {
    0x86, 0, 0x82, 0x82, 0x84, 0x86, 0x86, 0x84, 0x100, 0x200, 0x400
};

/* the self test reads the first code byte here */
void _start_of_ECDC_rom__Fv(void)
{
}

void _cmd_resp_to_host__FUc(unsigned char code)
{
    last_response = code;
    cmd_response_buffer[0] = code;
    switch (code) {
    case 6:
        cmd_response_buffer[1] = 0;
        if (fhud_failed == 1)
            cmd_response_buffer[1] = 1;
        fhud_failed = 0;
        break;
    case 5:
        break;
    }
    _TCI_tx_response__Fv();
}

void _cmd_ACC_LINK__Fv(void)
{
    if (STATUS_BITS & LINKING)
        return;
    if (!(STATUS_BITS & CONNECTED)) {
        _TCI_sw_reset__Fv();
    } else if (LAPM_OR_MNP) {
        _cmd_resp_to_host__FUc(5);
    } else if (!_get_OIS__Fv()) {
        REQ_LINK &= (unsigned short)~0x40;
        REQ_LINK |= 0x08;
        STATUS_BITS |= LINKING;
    }
}

void _cmd_DIAG__Fv(void)
{
    const char *rom = (const char *)(unsigned long)_start_of_ECDC_rom__Fv;
    unsigned char zero = 0;

    cmd_response_buffer[1] = zero;
    /* the first code byte is never 0, so the test always reports an error */
    if (*rom == 0) {
        ecdc_self_test = 2;
        _cmd_resp_to_host__FUc(2);
    } else {
        ecdc_self_test = 3;
        _cmd_resp_to_host__FUc(3);
    }
}

void _cmd_GET_ID__Fv(void)
{
    cmd_response_buffer[1] = 0;
    cmd_response_buffer[2] = 0;
    _cmd_resp_to_host__FUc(4);
}

void _cmd_GET_STAT__FP10Statistics(Statistics *to)
{
    const Statistics *from;

    if (last_nb_out)
        StatisticInfo.ratio = 102400 / last_nb_out;
    from = &StatisticInfo;
    to->ratio = from->ratio;
    to->sent = from->sent;
    to->received = from->received;
    to->resent = from->resent;
    to->rejectsSent = from->rejectsSent;
    to->timeouts = from->timeouts;
    to->rejectsReceived = from->rejectsReceived;
    to->linkEnd = from->linkEnd;
}

void _cmd_CLEAR_STAT__Fv(void)
{
    memset(&StatisticInfo, 0, sizeof(StatisticInfo));
}

Status *_cmd_GET_STATUS__Fv(void)
{
    memset(&StatusInfo, 0, sizeof(StatusInfo));
    if (STATUS_BITS & CONNECTED) {
        if (BMR(29) & 0x20) {
            if (fixed_field_lt_la)
                StatusInfo.fixedHeader = 1;
            if (max_info_field)
                StatusInfo.maxInfoField = 1;
            StatusInfo.frameSize = n401;
            if (bit_oriented_mode)
                StatusInfo.errorCorrected = 1;
            if (bit_oriented_mode)
                StatusInfo.protocol = 4;
            else
                StatusInfo.protocol = 3;
            if (class_5) {
                StatusInfo.compressRx = 1;
                StatusInfo.compressTx = 1;
            }
            StatusInfo.rxWindow = StatusInfo.txWindow = k;
        } else if (BMR(27) & 0x80) {
            if (s_rej)
                StatusInfo.selectiveReject = 1;
            if (crc)
                StatusInfo.crc32 = 1;
            if (n401_tx > n401_tx_init)
                StatusInfo.frameSize = n401_tx_init;
            else
                StatusInfo.frameSize = n401_tx;
            StatusInfo.errorCorrected = 1;
            StatusInfo.protocol = 5;
            StatusInfo.maxString = p2;
            if (bis_accept) {
                StatusInfo.compressTx = p0 ? 1 : 0;
                StatusInfo.compressRx = p0 ? 1 : 0;
                StatusInfo.dictionarySize = p1;
            }
            StatusInfo.rxWindow = win_k_rx;
            StatusInfo.txWindow = win_k_tx_used;
        } else if (!(BMR(28) & 0xc0)) {
            StatusInfo.protocol = 2;
        } else {
            StatusInfo.protocol = 1;
        }
    }
    return &StatusInfo;
}

/* cmd_parameter_buffer[0] is a HALT_ value; 1, or any other value, hangs up after the line's data */
void _cmd_HALT__Fv(void)
{
    unsigned char wait;

    if (!(STATUS_BITS & CONNECTED) || cmd_parameter_buffer[0] == HALT_NOW || (BMR(28) & 0xc0)) {
        _TCI_sw_reset__Fv();
        return;
    }
    if (cmd_parameter_buffer[0] == HALT_AFTER_TERMINAL_DATA) {
        if (STATUS_BITS & COMMAND_MODE) {
            _TCI_sw_reset__Fv();
            return;
        }
        wait = (OIS(25) & 0x0c) >> 2;
        scm_main_phase = 5;
    } else if (cmd_parameter_buffer[0] == HALT_END_WAIT) {
        wait = 0;
    } else {
        if (!(BMR(27) & 0x80) && !(BMR(29) & 0x20)) {
            _TCI_sw_reset__Fv();
            return;
        }
        BMR(28) |= 0x20;
        wait = OIS(25) & 0x03;
        scm_main_phase = 3;
    }
    switch (wait) {
    case 0:
        _setup_timer__FPUlUl(&fhud_timer, 0);
        break;
    case 1:
        fhud_timer = 0xffffffff;
        break;
    case 2:
        _setup_timer__FPUlUl(&fhud_timer, OIS(18) * 100U);
        break;
    }
}

void _cmd_INIT_LINK__Fv(void)
{
    if (STATUS_BITS & LINKING)
        return;
    if (!(STATUS_BITS & CONNECTED)) {
        _TCI_sw_reset__Fv();
    } else if (LAPM_OR_MNP) {
        _cmd_resp_to_host__FUc(5);
    } else if (!_get_OIS__Fv()) {
        REQ_LINK |= 0x40;
        STATUS_BITS |= LINKING;
    }
}

void _cmd_LOOP_TST__Fv(void)
{
    if (BMR(27) & 0x80) {
        BMR(27) |= 0x04;
    } else {
        cmd_response_buffer[1] = 0;
        _cmd_resp_to_host__FUc(12);
    }
}

void _cmd_MAKE_LINK__Fv(void)
{
    if (STATUS_BITS & LINKING)
        return;
    if (STATUS_BITS & CONNECTED) {
        _cmd_resp_to_host__FUc(5);
    } else if (!_get_OIS__Fv()) {
        if (OIS(7) & 0x80)
            REQ_LINK |= 0x40;
        STATUS_BITS |= LINKING;
    }
}

void _cmd_NORM_LINK__Fv(void)
{
    if (STATUS_BITS & LINKING)
        return;
    if (!(STATUS_BITS & CONNECTED)) {
        _TCI_sw_reset__Fv();
    } else if (LAPM_OR_MNP) {
        _cmd_resp_to_host__FUc(5);
    } else if (!_get_OIS__Fv()) {
        if (OIS(7) & 0x80)
            REQ_LINK |= 0x40;
        STATUS_BITS |= LINKING;
    }
}

void _cmd_OIS__Fv(void)
{
    if (!(STATUS_BITS & LINKING)) {
        if (_get_OIS__Fv())
            return;
        REQ_LINK &= 0x71;
    }
    _cmd_resp_to_host__FUc(9);
}

void _cmd_RESEND__Fv(void)
{
    _cmd_resp_to_host__FUc(last_response);
}

void _cmd_SND_BRK__Fv(void)
{
    if (!(STATUS_BITS & CONNECTED))
        _cmd_resp_to_host__FUc(9);
    else
        _dte_simulate_rx_break__FUs(cmd_parameter_buffer[0]);
}

void _cmd_START_DATA__Fv(void)
{
    if (STATUS_BITS & CONNECTED)
        _do_strt_data__Fv();
    _cmd_resp_to_host__FUc(9);
}

void _do_strt_data__Fv(void)
{
    if (STATUS_BITS & COMMAND_MODE) {
        STATUS_BITS &= ~COMMAND_MODE;
        _re_configure_dte__Fv();
    }
}

void _cmd_STOP_DATA__Fv(void)
{
    if (STATUS_BITS & CONNECTED)
        _do_stop_data__Fv();
    _cmd_resp_to_host__FUc(9);
}

void _do_stop_data__Fv(void)
{
    if (!(STATUS_BITS & COMMAND_MODE)) {
        STATUS_BITS |= COMMAND_MODE;
        _configure_dte__FUc(7);
    }
}

void _cmd_STOP_LINK__Fv(void)
{
    if (STATUS_BITS & (LINKING | CONNECTED)) {
        if ((STATUS_BITS & LINKING) || LAPM_OR_MNP) {
            reason_code = 0;
            user_code = 0;
            STATUS_BITS |= 0x20;
        } else {
            _cmd_resp_to_host__FUc(5);
        }
    } else {
        _TCI_sw_reset__Fv();
    }
}

/* copies the 29 option bytes and returns 0 when they and the checksum byte after them sum to 0 mod 256; else
   sends reply 1 and returns 1 */
char _get_OIS__Fv(void)
{
    unsigned char i;
    unsigned char sum;

    sum = 0;
    for (i = 0; i <= 29; i++)
        sum += cmd_parameter_buffer[i];
    if (sum) {
        _cmd_resp_to_host__FUc(1);
        return 1;
    }
    for (i = 0; i < 29; i++)
        OISregisters[i] = cmd_parameter_buffer[i];
    _configure_ECDC__Fv();
    return 0;
}

void _configure_ECDC__Fv(void)
{
    unsigned char mode;

    mode = OIS(0) & 0x0f;
    if (STATUS_BITS & CONNECTED)
        REQ_LINK = onlineRequest[mode];
    else
        REQ_LINK = offlineRequest[mode];
    if ((OIS(10) & 0x08) && (REQ_LINK & 0x01) && (REQ_LINK & 0x0c)) {
        REQ_LINK &= (unsigned short)~0x01;
        REQ_LINK |= 0x10;
    }
    /* 300 bit/s and below: no error control request stays, LAPM or other */
    if (OIS(28) <= RATE_300) {
        REQ_LINK |= 0x20;
        REQ_LINK &= (unsigned short)~0x04;
        REQ_LINK &= (unsigned short)~0x82;
    }
    DCE_INAC_TIM = 0;
    DTE_INAC_TIM = 0;
    if (STATUS_BITS & CONNECTED) {
        _re_configure_dce__Fv();
        if (!(STATUS_BITS & COMMAND_MODE))
            _re_configure_dte__Fv();
    }
}
