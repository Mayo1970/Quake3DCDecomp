/* modem.lib dte_vxd.obj: the controller's side of the host port: data rings, breaks, escape codes and modem lines. */
typedef struct {
    volatile unsigned short status;
    volatile unsigned short length;
    volatile unsigned char data[128];
    union {
        volatile unsigned short slot[4];
        struct {
            volatile unsigned short b0, b1, b2, b3;
        } q;
    } brk;
} Packet;

typedef struct {
    volatile unsigned char other[60];
    volatile unsigned short mrblr;
    volatile unsigned char pad3e;
    volatile unsigned char rxIndex, txIndex;
    volatile unsigned char maskLo, maskHi;
    volatile unsigned char eventLo, eventHi;
    volatile unsigned char mdMask, mdIer;
    volatile unsigned char pad47, pad48;
    volatile unsigned char prioChar;
    volatile unsigned char stopFlags, stopChar;
    volatile unsigned char startFlags, startChar;
    volatile unsigned char escFlags, escChar;
    volatile unsigned char prioCount;
    volatile unsigned char prio[16];
    volatile unsigned char cmdCount;
    volatile unsigned char cmd[16];
    volatile unsigned char baud, lcr, mcr, msr, mode;
    Packet rx[8];
    Packet tx[8];
    volatile unsigned char speed;
    volatile unsigned char cmdTx[128];
    volatile unsigned char cmdRx[128];
} SccMem;

typedef struct {
    unsigned char tx, rx;
} Counts;

extern unsigned char BMRregisters[33];
extern unsigned long TIM_10MS;
extern unsigned char next_dte_type, speed_bak, format_bak, flwctl_bak;
extern unsigned char S2_bak, S12_bak, XON_bak, XOFF_bak, rx_break_type_bak;
extern unsigned char dte_type, dte_speed, dte_format, dte_flwctl;
extern unsigned char dte_S2, dte_S12, dte_xon, dte_xoff, dte_rx_break_type;
extern unsigned char remote_dialog_rx_ctr, remote_dialog_tx_ctr;
extern unsigned long dte_timer, dte_delay_timer;
extern unsigned short dte_char_length;
extern unsigned short DTE_BK_TIME;
extern unsigned short MESS_CNT;
extern unsigned char MESS_BUFFER[2000];
extern unsigned char *MESS_TOPP, *MESS_READ, *MESS_WRITE;
extern unsigned long ESC_TOUT;
extern unsigned char SCC_FLAGS, BREAK_FLAGS, FORGET_BREAKS, CC_FLAGS;
extern unsigned char dte_tx_cnt, dte_rx_cnt;
extern unsigned char dte_rx_read, dte_tx_read, dte_tx_write, dte_rx_write;
extern unsigned char MD_INT_MASK_MCR;
extern volatile unsigned char *status_esc_code_ptr;
extern unsigned char init_mem, close_port;

/* port types; _vxd_dte_set_interface also accepts 1 to 5 and 10 */
#define DTE_DATA 0
#define DTE_COMMAND 6
#define DTE_HELD 7
#define DTE_COMMAND_NEW_RATE 11 /* command after a rate change */
#define DTE_REMOTE_DIALOG 13
#define DTE_NO_CHANGE 0xfe /* as an argument, do nothing; in next_dte_type, no change is pending */

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))

void _TCI_dte_brk_rx__FUs(unsigned short len);
void _TCI_dte_esc_seq_found__Fv(void);
char _TIES_validation__FUc(unsigned char c);
void _save_rate__FUc(unsigned char baud);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);
void _Comm_Int__Fv(void);

void _vxd_dte_rx_data_done__Fv(void);
void _dte_set_async_cmd__Fv(void);
void _dte_set_async_data__FUcT1T1T1T1T1T1(unsigned char speed, unsigned char format, unsigned char flow,
    unsigned char esc, unsigned char guard, unsigned char xon, unsigned char xoff);
static void SetFlow(unsigned char format, unsigned char flow, unsigned char esc, unsigned char guard,
    unsigned char xon, unsigned char xoff);
void _vxd_do_escape_code__FPUcUc(volatile unsigned char *flags, unsigned char esc);
void _vxd_send_next_dte_break__Fv(void);
void _vxd_send_dte_break__FUs(unsigned short len);
char _vxd_message_buff_empty__Fv(void);
void _vxd_dte_set_cts__Fc(char on);
void _GenerateIRQ__FUs(unsigned short event);
char _check_and_set_int_event__FUs(unsigned short event);
void _send_interrupt__Fv(void);

SccMem Buffer_memory;
void (*pCallbackTx)(void);
void (*pCallbackRx)(void);
static unsigned char callbacksOn = 0;

void _vxd_dte_clr_rx_buff__Fv(void)
{
    unsigned char i, j;

    for (i = 8; i > 0; i--) {
        for (j = 0; j < 4; j++)
            Buffer_memory.rx[i - 1].brk.slot[j] = 0;
    }
    while (dte_rx_cnt)
        _vxd_dte_rx_data_done__Fv();
}

void _vxd_dte_clr_tx_buff__Fv(void)
{
    unsigned char i, j;

    for (i = 8; i > 0; i--) {
        Buffer_memory.tx[i - 1].status |= 3;
        Buffer_memory.tx[i - 1].length = 0;
        for (j = 0; j < 4; j++)
            Buffer_memory.tx[i - 1].brk.slot[j] = 0;
    }
    _GenerateIRQ__FUs(0x400);
    dte_tx_write = 0;
    dte_tx_read = 0;
    dte_tx_cnt = 0;
}

char _vxd_dte_get_rx_data__FPPUcPUs(unsigned char **buf, unsigned short *len)
{
    unsigned char i;

    if (dte_type == DTE_REMOTE_DIALOG) {
        if (remote_dialog_rx_ctr) {
            *len = remote_dialog_rx_ctr;
            *buf = (unsigned char *)Buffer_memory.cmdRx;
            return 1;
        }
        *len = 0;
        return 0;
    }
    if (Buffer_memory.rx[dte_rx_read].brk.slot[0] && !(Buffer_memory.rx[dte_rx_read].status & 2)) {
        for (i = 0; i != 4 && Buffer_memory.rx[dte_rx_read].brk.slot[i];) {
            _TCI_dte_brk_rx__FUs(Buffer_memory.rx[dte_rx_read].brk.slot[i]);
            Buffer_memory.rx[dte_rx_read].brk.slot[i++] = 0;
        }
        *len = 0;
        return 0;
    }
    if (!dte_rx_cnt) {
        *len = 0;
        if (!(Buffer_memory.mcr & 0x80) && !(Buffer_memory.mode & 0x02))
            return 1;
    } else {
        *buf = (unsigned char *)Buffer_memory.rx[dte_rx_read].data;
        *len = Buffer_memory.rx[dte_rx_read].length;
    }
    if (!*len)
        return 0;
    return 1;
}

void _vxd_dte_rx_data_done__Fv(void)
{
    if (dte_type == DTE_REMOTE_DIALOG) {
        remote_dialog_rx_ctr = 0;
        return;
    }
    if (!dte_rx_cnt)
        return;
    Buffer_memory.rx[dte_rx_read].status &= (unsigned char)~0x06;
    dte_rx_cnt--;
    Buffer_memory.rx[dte_rx_read].status |= 1;
    dte_rx_read = (dte_rx_read + 1) & 7;
    _GenerateIRQ__FUs(2);
}

void _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(unsigned char type, unsigned char speed,
    unsigned char format, unsigned char flow, unsigned char esc, unsigned char guard,
    unsigned char xon, unsigned char xoff, unsigned char brk)
{
    if (type == DTE_NO_CHANGE)
        return;
    next_dte_type = type;
    if (!_vxd_message_buff_empty__Fv()) {
        speed_bak = speed;
        format_bak = format;
        flwctl_bak = flow;
        S2_bak = esc;
        S12_bak = guard;
        XON_bak = xon;
        XOFF_bak = xoff;
        rx_break_type_bak = brk;
        return;
    }
    if (Buffer_memory.speed != speed) {
        Buffer_memory.speed = speed;
        _GenerateIRQ__FUs(0x800);
    }
    switch (type) {
    case DTE_DATA:
        _dte_set_async_data__FUcT1T1T1T1T1T1(speed, format, flow, esc, guard, xon, xoff);
        break;
    case DTE_HELD:
        Buffer_memory.mode |= 0x05;
        _GenerateIRQ__FUs(0x10);
        _vxd_dte_set_cts__Fc(0);
        dte_type = type;
        next_dte_type = DTE_NO_CHANGE;
        return;
    case DTE_COMMAND_NEW_RATE:
        _save_rate__FUc(Buffer_memory.baud);
        /* fall through */
    case DTE_COMMAND:
        _dte_set_async_cmd__Fv();
        break;
    case DTE_REMOTE_DIALOG:
        _dte_set_async_cmd__Fv();
        remote_dialog_tx_ctr = 0;
        remote_dialog_rx_ctr = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 10:
        break;
    default:
        return;
    }
    dte_type = type;
    dte_speed = speed;
    dte_format = format;
    dte_flwctl = flow;
    dte_S2 = esc;
    dte_S12 = guard;
    dte_xon = xon;
    dte_xoff = xoff;
    dte_rx_break_type = brk;
    next_dte_type = DTE_NO_CHANGE;
}

void _dte_set_async_cmd__Fv(void)
{
    if (Buffer_memory.mode & 0x02)
        return;
    Buffer_memory.mode |= 0x05;
    _GenerateIRQ__FUs(0x10);
    Buffer_memory.mode |= 0x02;
    _GenerateIRQ__FUs(0x10);
    Buffer_memory.mode &= (unsigned char)~0x04;
    Buffer_memory.mode &= (unsigned char)~0x01;
    _GenerateIRQ__FUs(0x10);
}

void _dte_set_async_data__FUcT1T1T1T1T1T1(unsigned char speed, unsigned char format, unsigned char flow,
    unsigned char esc, unsigned char guard, unsigned char xon, unsigned char xoff)
{
    unsigned short bits;

    if (dte_type == DTE_DATA) {
        if (dte_speed != speed)
            dte_speed = speed;
        if (dte_flwctl != flow)
            SetFlow(format, flow, esc, guard, xon, xoff);
        dte_speed = speed;
        dte_flwctl = flow;
        dte_S2 = esc;
        dte_S12 = guard;
        dte_xon = xon;
        dte_xoff = xoff;
        next_dte_type = DTE_NO_CHANGE;
        return;
    }
    Buffer_memory.mode |= 0x05;
    _GenerateIRQ__FUs(0x10);
    dte_speed = speed;
    /* 9 is a start bit, 7 data bits and a stop bit; the tests add one bit each,
     * in order, for parity, an 8th data bit and mark */
    bits = 9;
    if (format & 0x04)
        bits = 10;
    if ((format & 0x18) == 0x10)
        bits++;
    if (format & 0x20)
        bits++;
    dte_char_length = bits;
    SetFlow(format, flow, esc, guard, xon, xoff);
    if (Buffer_memory.mode & 0x02) {
        Buffer_memory.mode &= (unsigned char)~0x02;
        _GenerateIRQ__FUs(0x10);
    }
    Buffer_memory.mode &= (unsigned char)~0x04;
    Buffer_memory.mode &= (unsigned char)~0x01;
    _GenerateIRQ__FUs(0x10);
}

static void SetFlow(unsigned char format, unsigned char flow, unsigned char esc, unsigned char guard,
    unsigned char xon, unsigned char xoff)
{
    volatile unsigned char *flags;

    (void)format;
    (void)Buffer_memory.stopFlags;
    CC_FLAGS = 0;
    if (flow == 2) {
        Buffer_memory.stopFlags &= (unsigned char)~0x80;
        Buffer_memory.stopFlags |= 0x40;
        Buffer_memory.stopChar = xoff;
        Buffer_memory.startFlags &= (unsigned char)~0x80;
        Buffer_memory.startFlags |= 0x40;
        Buffer_memory.startChar = xon;
        Buffer_memory.escFlags &= (unsigned char)~0x40;
        flags = &Buffer_memory.escFlags;
        CC_FLAGS &= ~0x01;
        CC_FLAGS |= 0x02;
    } else if (flow == 4 || flow == 7) {
        Buffer_memory.stopFlags &= (unsigned char)~0x80;
        Buffer_memory.stopFlags &= (unsigned char)~0x40;
        Buffer_memory.stopChar = xoff;
        Buffer_memory.startFlags &= (unsigned char)~0x80;
        Buffer_memory.startFlags &= (unsigned char)~0x40;
        Buffer_memory.startChar = xon;
        Buffer_memory.escFlags &= (unsigned char)~0x40;
        flags = &Buffer_memory.escFlags;
        CC_FLAGS &= ~0x01;
        CC_FLAGS |= 0x02;
    } else {
        flags = &Buffer_memory.stopFlags;
        Buffer_memory.stopFlags &= (unsigned char)~0x40;
        Buffer_memory.startFlags |= 0x80;
        Buffer_memory.escFlags |= 0x80;
        CC_FLAGS |= 0x01;
        CC_FLAGS &= ~0x02;
    }
    _vxd_do_escape_code__FPUcUc(flags, esc);
    _GenerateIRQ__FUs(0x80);
    dte_S12 = guard;
}

void _vxd_do_escape_code__FPUcUc(volatile unsigned char *flags, unsigned char esc)
{
    status_esc_code_ptr = flags;
    if (esc <= 127) {
        flags++;
        *flags = esc;
        BMR(14) |= 0x20;
        *status_esc_code_ptr &= (unsigned char)~0x80;
    } else {
        *status_esc_code_ptr |= 0x80;
    }
    BMR(21) &= (unsigned char)~0x1f;
    BMR(14) &= (unsigned char)~0x03;
    ESC_TOUT = TIM_10MS;
}

void _vxd_esc_seq_timr__Fv(void)
{
    if (!(BMR(21) & 0x04))
        return;
    if ((SCC_FLAGS & 0x08) != 0 || (Buffer_memory.mcr & 0x80) == 0) {
    } else {
        if (TIM_10MS < ESC_TOUT + dte_S12 * 2U)
            return;
        BMR(21) &= (unsigned char)~0x04;
        _TCI_dte_esc_seq_found__Fv();
        BMR(21) &= (unsigned char)~0x0f;
        BMRregisters[14] &= ~0x23;
    }
    ESC_TOUT = TIM_10MS;
}

void _vxd_prog_esc_code__Fv(void)
{
    if ((dte_type == DTE_DATA || dte_type == 1 || dte_type == 2) && dte_S2 <= 127 && !(SCC_FLAGS & 0x08)) {
        if (!(BMRregisters[14] & 0x20)) {
            BMRregisters[14] |= 0x20;
            MD_INT_MASK_MCR |= 0x80;
            *status_esc_code_ptr &= (unsigned char)~0x80;
            _GenerateIRQ__FUs(0x80);
        }
    } else {
        BMRregisters[14] &= ~0x23;
        ESC_TOUT = TIM_10MS;
    }
}

void _vxd_stop_esc_code__Fv(void)
{
    unsigned short n;
    unsigned char *p;

    if (!(BMR(21) & 0x10)) {
        BMR(14) &= (unsigned char)~0x03;
        BMR(21) &= (unsigned char)~0x1f;
        if (Buffer_memory.mcr & 0x80) {
            _vxd_prog_esc_code__Fv();
        } else if (BMR(14) & 0x20) {
            BMR(14) &= (unsigned char)~0x20;
            *status_esc_code_ptr |= 0x80;
            _GenerateIRQ__FUs(0x80);
            MD_INT_MASK_MCR &= ~0x80;
        }
    } else {
        /* text right after the escape sequence keeps the escape only when it looks like an AT command */
        n = Buffer_memory.rx[dte_rx_write].length;
        p = (unsigned char *)Buffer_memory.rx[dte_rx_write].data;
        BMR(21) &= (unsigned char)~0x04;
        if (n <= 40) {
            while (n--) {
                if (!_TIES_validation__FUc(*p++))
                    goto bad;
            }
            BMR(21) |= 0x02;
        } else {
bad:
            BMR(14) &= (unsigned char)~0x03;
            BMR(21) &= (unsigned char)~0x1f;
        }
    }
}

unsigned short _vxd_dte_set_tx_data__FPPUc(unsigned char **buf)
{
    if (dte_type == DTE_REMOTE_DIALOG) {
        if (remote_dialog_tx_ctr) {
            return 0;
        } else {
            *buf = (unsigned char *)Buffer_memory.cmdTx;
            return 128;
        }
    }
    if (dte_tx_cnt >= 8)
        return 0;
    *buf = (unsigned char *)Buffer_memory.tx[dte_tx_write].data;
    return 128;
}

void _vxd_dte_tx_data_done__FUs(unsigned short len)
{
    if (len != 0) {
        if (dte_type == DTE_REMOTE_DIALOG) {
            remote_dialog_tx_ctr = len;
            return;
        }
        Buffer_memory.tx[dte_tx_write].length = len;
        if (Buffer_memory.tx[dte_tx_write].brk.slot[0] == 0) {
            dte_tx_cnt++;
            Buffer_memory.tx[dte_tx_write].status &= (unsigned short)~1;
            dte_tx_write = (dte_tx_write + 1) & 7;
            _GenerateIRQ__FUs(1);
        } else {
            dte_tx_write = (dte_tx_write + 1) & 7;
            dte_tx_cnt++;
        }
    }
}

unsigned short _vxd_dte_data_to_remote__FPPUc(unsigned char **buf)
{
    if (!remote_dialog_rx_ctr) {
        *buf = (unsigned char *)Buffer_memory.cmdRx;
        return 128;
    }
    return 0;
}

void _dte_data_to_remote_done__FUs(unsigned short len)
{
    remote_dialog_rx_ctr = len;
}

char _vxd_dte_data_from_remote__FPPUcPUs(unsigned char **buf, unsigned short *len)
{
    if (remote_dialog_tx_ctr) {
        *len = remote_dialog_tx_ctr;
        *buf = (unsigned char *)Buffer_memory.cmdTx;
        return 1;
    } else {
        *len = 0;
        return 0;
    }
}

void _dte_data_from_remote_done__Fv(void)
{
    remote_dialog_tx_ctr = 0;
}

void _dte_simulate_rx_break__FUs(unsigned short len)
{
    (void)len;
}

unsigned char _dte_speed_restriction__FUc(unsigned char speed)
{
    return speed;
}

char _vxd_dte_tx_brk__FUsUc(unsigned short len, unsigned char queued)
{
    unsigned char i;
    volatile Packet *p;

    if (!queued) {
        _vxd_send_dte_break__FUs(len);
        return 1;
    }
    for (i = 0; i != 4;) {
        if ((p = &Buffer_memory.tx[dte_tx_write])->brk.slot[i++] == 0) {
            p->brk.slot[i - 1] = len;
            if (dte_tx_cnt == 0 && (BREAK_FLAGS & 0x02) == 0)
                _vxd_send_next_dte_break__Fv();
            return 1;
        }
    }
    return 0;
}

void _vxd_send_next_dte_break__Fv(void)
{
    if (Buffer_memory.tx[dte_tx_read].brk.q.b0) {
        _vxd_send_dte_break__FUs(Buffer_memory.tx[dte_tx_read].brk.q.b0);
        Buffer_memory.tx[dte_tx_read].brk.q.b0 = Buffer_memory.tx[dte_tx_read].brk.q.b1;
        Buffer_memory.tx[dte_tx_read].brk.q.b1 = Buffer_memory.tx[dte_tx_read].brk.q.b2;
        Buffer_memory.tx[dte_tx_read].brk.q.b2 = Buffer_memory.tx[dte_tx_read].brk.q.b3;
        Buffer_memory.tx[dte_tx_read].brk.q.b3 = 0;
    } else if (Buffer_memory.tx[dte_tx_read].length) {
        Buffer_memory.tx[dte_tx_read].status &= (unsigned short)~1;
        _GenerateIRQ__FUs(1);
    }
}

void _vxd_send_dte_break__FUs(unsigned short len)
{
    if (BREAK_FLAGS & 0x02)
        return;
    if (len > 500U)
        len = 500U;
    DTE_BK_TIME = len;
    BREAK_FLAGS |= 0x02;
    _GenerateIRQ__FUs(0x100);
}

void _vxd_end_of_dte_brk_rx__FUs(unsigned short len)
{
    unsigned char i;

    if (dte_rx_break_type == 0) {
        _TCI_dte_brk_rx__FUs(len);
        return;
    }
    i = 0;
    do {
        if (!Buffer_memory.rx[dte_rx_write].brk.slot[i++]) {
            Buffer_memory.rx[dte_rx_write].brk.slot[i - 1] = len;
            break;
        }
    } while (i != 4);
    if (dte_rx_cnt == 8)
        FORGET_BREAKS = 0xff;
}

char _vxd_dte_tx_buff_empty__Fc(char wait)
{
    if (wait) {
        if (dte_tx_cnt)
            _setup_timer__FPUlUl(&dte_timer, 10);
        else if (_timer_expired__FUl(dte_timer))
            return 1;
    } else {
        if (next_dte_type != DTE_COMMAND_NEW_RATE && _vxd_message_buff_empty__Fv())
            return 1;
    }
    return 0;
}

char _vxd_message_buff_empty__Fv(void)
{
    if (!MESS_CNT && !Buffer_memory.prioCount && _timer_expired__FUl(dte_delay_timer))
        return 1;
    return 0;
}

char _vxd_dte_tx_cmd_byte__FUc(unsigned char c)
{
    int tries;

    if (close_port)
        return 1;
    if (MESS_CNT == 2000) {
        tries = 1000;
        while (--tries && MESS_CNT == 2000) {
        }
        if (!tries)
            return 0;
    }
    *MESS_WRITE = c;
    MESS_WRITE++;
    if (MESS_WRITE > MESS_TOPP)
        MESS_WRITE = MESS_BUFFER;
    MESS_CNT++;
    if (Buffer_memory.prioCount == 0) {
        Buffer_memory.prio[0] = *MESS_READ;
        MESS_READ++;
        if (MESS_READ > MESS_TOPP)
            MESS_READ = MESS_BUFFER;
        MESS_CNT--;
        Buffer_memory.prioCount = 1;
        _GenerateIRQ__FUs(4);
    }
    return 1;
}

char _dte_get_anl__Fv(void)
{
    return 1;
}

char _vxd_dte_get_dtr__Fv(void)
{
    int on = Buffer_memory.mcr & 0x01;

    on = !on;
    return on;
}

char _dte_get_rdl__Fv(void)
{
    return 1;
}

char _vxd_dte_get_rts__Fv(void)
{
    int on = Buffer_memory.mcr & 0x02;

    on = !on;
    return on;
}

/* the modem lines are active low */
void _vxd_dte_set_cts__Fc(char on)
{
    if (!on)
        Buffer_memory.msr |= 0x10;
    else
        Buffer_memory.msr &= (unsigned char)~0x10;
    _GenerateIRQ__FUs(0x20);
}

void _vxd_dte_set_dcd__Fc(char on)
{
    if (!on)
        Buffer_memory.msr |= 0x80;
    else
        Buffer_memory.msr &= (unsigned char)~0x80;
    _GenerateIRQ__FUs(0x20);
}

void _vxd_dte_set_dsr__Fc(char on)
{
    if (!on)
        Buffer_memory.msr |= 0x20;
    else
        Buffer_memory.msr &= (unsigned char)~0x20;
    _GenerateIRQ__FUs(0x20);
}

void _vxd_dte_set_ri__Fc(char on)
{
    if (!on)
        Buffer_memory.msr |= 0x40;
    else
        Buffer_memory.msr &= (unsigned char)~0x40;
    _GenerateIRQ__FUs(0x20);
}

void _dte_set_tst__Fc(char on)
{
    if (on) {
    }
}

void _GenerateIRQ__FUs(unsigned short event)
{
    if (!init_mem)
        return;
    if (close_port)
        return;
    _check_and_set_int_event__FUs(event);
}

char _check_and_set_int_event__FUs(unsigned short event)
{
    if (event > 0x80) {
        unsigned char hi = event >> 8;

        Buffer_memory.eventHi |= hi;
        if (hi & Buffer_memory.maskHi)
            return 1;
        else
            _send_interrupt__Fv();
    } else if (event <= 0x80) {
        Buffer_memory.eventLo |= event;
        if (!((unsigned char)event & Buffer_memory.maskLo))
            _send_interrupt__Fv();
    }
    return 1;
}

void _send_interrupt__Fv(void)
{
    _Comm_Int__Fv();
}

void _vxd_dte_dce_rx_idle__Fv(void)
{
}

int _vxd_dte_async_rx_direct_mode__FPUcT1(unsigned char *c, unsigned char *flags)
{
    (void)c;
    (void)flags;
    return 0;
}

void _vxd_dte_async_tx_direct_mode__FUc(unsigned char c)
{
    (void)c;
}

void _dteSetCallback__FPFv_vT1(void (*tx)(void), void (*rx)(void))
{
    pCallbackTx = tx;
    pCallbackRx = rx;
    callbacksOn = 1;
}

void _dteExecCallbackTx__Fv(void)
{
    if (callbacksOn == 1 && pCallbackTx)
        pCallbackTx();
}

void _dteExecCallbackRx__Fv(void)
{
    if (callbacksOn == 1 && pCallbackRx)
        pCallbackRx();
}

void _dteStopCallback__Fv(void)
{
    callbacksOn = 0;
}

Counts _dteGetStatus__Fv(void)
{
    Counts now, ret;
    Counts *to, *from;

    now.rx = dte_rx_cnt;
    now.tx = dte_tx_cnt;
    from = &now;
    to = &ret;
    to->tx = from->tx;
    to->rx = from->rx;
    return ret;
}
