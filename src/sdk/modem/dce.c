/* modem.lib dce.obj: the line side frame rings and the data pump interrupt that fills and drains them. */
typedef struct {
    unsigned char status;
    unsigned short len;
    unsigned char data[280];
    unsigned short breaks[4];
} Frame;

typedef struct {
    union {
        unsigned long word;
        unsigned char byte[4];
    } u;
    unsigned short cnt;
} DpBuffer;

typedef struct {
    signed char frames;
    unsigned short len;
} SyncMarker;

extern unsigned char dce_type, dce_speed, dce_format, dce_xon, dce_xoff, dce_rx_break_type;
extern SyncMarker dceRxSyncMarker;
extern unsigned char dflwctl;
extern unsigned char tx_phase, tx_buffer_flag, tx_break_flag;
extern unsigned short tx_dce_buffer_wcnt;
extern unsigned char *tx_dce_buffer_wptr;
extern unsigned long tx_break_timer;
extern unsigned char rx_phase;
extern unsigned short rx_dce_buffer_wcnt;
extern unsigned char *rx_dce_buffer_wptr;
extern unsigned char rx_dce_flow, rx_dce_flow_flag, dce_rx_buffer_available;

void *memset(void *dst, int c, unsigned long n);
void _TCI_dce_brk_rx__FUs(unsigned short len);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);
char targetIsDpIrqInstalled(void);
void _target_InstallDpIrq__FPFv_v(void (*handler)(void));
void _data_pump_error__Fv(unsigned long code);
void _dp_interrupt__Fv(void);
void _dp_set_sync_mode__FUc(unsigned char mode);
void _dp_set_async_mode__Fv(void);
void _dp_enable_data_mode__FUcT1T1(unsigned char mode, unsigned char option, unsigned char speed);
void _dp_disable_data_mode__Fv(void);
char _dp_get_rx_data_byte__FPUc(unsigned char *c);
char _dp_ready_to_tx_data__Fv(void);
void _dp_tx_data_byte__FUc(unsigned char c);
void _dp_fill_tx_fifo__Fv(void);
void _dp_enable_tx_irqs__Fv(void);
char _dp_tx_irqs_enabled__Fv(void);
unsigned long _dp_get_tx_fifo_empty_time__Fv(void);
unsigned long _v14_transmit__FUc(unsigned char bits);
void _v14_receive__FUlUc(unsigned long word, unsigned char bits);
void _v14InitializeTx__Fv(void);
void _v14InitializeRx__Fv(void);
void _v14Initialize__FUcT1T1T1(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow);
void _async_receive__Fv(void);
void _async_receive_idle_timeout__Fv(void);
void _sync_receive__Fv(void);
void _async_sync_transmit__Fv(void);
unsigned long _soft_hdlc_transmit__FUc(unsigned char bits);
void _soft_hdlc_receive__FUlUc(unsigned long word, unsigned char bits);
void _init_dce_hdlc_rx__Fv(void);
void _init_dce_hdlc_tx__Fv(void);
void _init_dce_hdlc__Fv(void);
void _init_dce_sync__FUc(unsigned char speed);
void _dceSetTxPhase__FUc(unsigned char phase);

void _dce_rx_data_done__Fv(void);
unsigned short dce_transmit_count(void);

unsigned char dce_rx_read;
unsigned char dce_tx_read;
unsigned char dce_rx_write;
unsigned char dce_tx_write;
DpBuffer DpTxBuffer;
DpBuffer DpRxBuffer;
unsigned char drx_break_type;
unsigned char crc_length;
Frame dce_rx_buffer[8];
Frame dce_tx_buffer[8];

static unsigned short rxIn, rxOut;
static unsigned short txIn, txOut;
static unsigned long txIdle;
static char ignoreAsync;
static unsigned short hdlcErrors;
static unsigned char overrun;
static unsigned char txByIrq;

static void NoteOverrun(void);
static unsigned short RxCount(void);

#define RX_HEAD dce_rx_buffer[dce_rx_read]
#define TX_HEAD dce_tx_buffer[dce_tx_read]
#define RX_TAIL dce_rx_buffer[dce_rx_write]
#define TX_TAIL dce_tx_buffer[dce_tx_write]

#define DROP_BREAK(f, i) \
    for (i = 1; i <= 3; i++) \
        (f).breaks[i - 1] = (f).breaks[i]; \
    (f).breaks[3] = 0
#define LOOPBACK 18 /* a dce_type */

#pragma inline(ClearRing)
static void ClearRing(Frame *ring)
{
    memset(ring, 0, 8 * sizeof(Frame));
}

void _dce_clr_rx_buff__Fv(void)
{
    char irq;

    if ((irq = targetIsDpIrqInstalled()) != 0)
        _target_InstallDpIrq__FPFv_v(0);
    dce_rx_read = 0;
    dce_rx_write = 0;
    rxIn = 0;
    rxOut = 0;
    ClearRing(dce_rx_buffer);
    switch (dce_type) {
    case 0:
    case 1:
    case 2:
        DpRxBuffer.cnt = 0;
        _v14InitializeRx__Fv();
        break;
    case 12:
        rx_phase = 8;
        break;
    case 8:
    case 9:
        DpRxBuffer.cnt = 0;
        _init_dce_hdlc_rx__Fv();
        break;
    }
    if (irq)
        _target_InstallDpIrq__FPFv_v(_dp_interrupt__Fv);
}

void _dce_clr_tx_buff__Fv(void)
{
    char irq;

    if ((irq = targetIsDpIrqInstalled()) != 0)
        _target_InstallDpIrq__FPFv_v(0);
    dce_tx_read = 0;
    dce_tx_write = 0;
    txIn = 0;
    txOut = 0;
    ClearRing(dce_tx_buffer);
    switch (dce_type) {
    case 0:
    case 1:
    case 2:
        DpTxBuffer.cnt = 4;
        _v14InitializeTx__Fv();
        break;
    case 12:
        tx_phase = 8;
        break;
    case 8:
    case 9:
        DpTxBuffer.cnt = 4;
        _init_dce_hdlc_tx__Fv();
        break;
    }
    if (irq)
        _target_InstallDpIrq__FPFv_v(_dp_interrupt__Fv);
}

/* supervisory frames are this many bytes or less; anything longer is taken for an information frame */
#define SUPERVISORY_MAX 64

/* Empties the queued information frames, and aborts an HDLC frame with more than SUPERVISORY_MAX bytes left to
   send. An emptied frame stays in dce_transmit_count until the transmitter skips it. */
void _dce_del_info_frms__Fv(void)
{
    unsigned char i;

    switch (dce_type) {
    case 26:
    case 27:
        break;
    default:
        if (tx_dce_buffer_wcnt > SUPERVISORY_MAX)
            _dceSetTxPhase__FUc(4);
        break;
    }
    for (i = 0; i <= 7; i++) {
        if (dce_tx_buffer[i].len > SUPERVISORY_MAX) {
            dce_tx_buffer[i].status = 0;
            dce_tx_buffer[i].len = 0;
        }
    }
}

unsigned char _dce_get_amount_of_frames__Fv(void)
{
    return dce_transmit_count();
}

unsigned char _dce_get_rx_data__FPPUcPUs(unsigned char **buf, unsigned short *len)
{
    unsigned char i;
    unsigned char status;

    switch (dce_type) {
    case 0:
    case 1:
    case 2:
    case LOOPBACK:
        if (dce_speed <= 1)
            _async_receive_idle_timeout__Fv();
        break;
    }
    if (!(RX_HEAD.status & 0x04)) {
        while (RX_HEAD.breaks[0]) {
            _TCI_dce_brk_rx__FUs(RX_HEAD.breaks[0]);
            DROP_BREAK(RX_HEAD, i);
        }
    }
    *len = 0;
    if (RxCount()) {
        *buf = RX_HEAD.data;
        *len = RX_HEAD.len;
    } else {
        return 0;
    }
    status = RX_HEAD.status;
    if (!(status & 0x0b)) {
        return 0;
    } else {
        if (dce_type != 26) {
            *len = 0;
            _dce_rx_data_done__Fv();
            hdlcErrors++;
        }
        if (status & 0x01)
            status = 1;
        else if (status & 0x02)
            status = 2;
        else if (status & 0x08)
            status = 3;
        else if (status & 0x10)
            status = 4;
        else if (status & 0x20)
            status = 5;
        return status;
    }
}

unsigned short _dce_get_hdlc_rx_error_cnt__Fv(void)
{
    unsigned short n;

    if (dce_type != 8 && dce_type != 9)
        return 0;
    n = hdlcErrors;
    hdlcErrors = 0;
    return n;
}

void _dce_rx_data_done__Fv(void)
{
    if (RxCount()) {
        RX_HEAD.status = 0;
        RX_HEAD.len = 0;
        dce_rx_read = (dce_rx_read + 1) & 7;
        rxOut++;
    }
}

void _dce_set_interface__FUcT1T1T1T1T1T1(unsigned char type, unsigned char speed, unsigned char format,
    unsigned char flow, unsigned char xon, unsigned char xoff, unsigned char brk)
{
    if (type == 0 || type == 27)
        dflwctl = flow;
    else
        dflwctl = 0;
    drx_break_type = brk;
    _dp_disable_data_mode__Fv();
    txByIrq = 0;
    switch (dce_type = type) {
    case 0:
    case 1:
    case 2:
    case LOOPBACK:
    case 101:
        dce_speed = speed;
        if (speed <= 1) {
            _dp_set_async_mode__Fv();
            _v14Initialize__FUcT1T1T1(type, speed, format, dflwctl);
            _dceSetTxPhase__FUc(8);
            _dp_enable_data_mode__FUcT1T1(1, 0, speed);
            txByIrq = 1;
        } else {
            DpRxBuffer.cnt = 0;
            DpTxBuffer.cnt = 4;
            _v14Initialize__FUcT1T1T1(type, speed, format, dflwctl);
            _dp_enable_data_mode__FUcT1T1(0, 0, speed);
        }
        break;
    case 8:
    case 9:
    case 29:
        hdlcErrors = 0;
        if (type == 8)
            crc_length = 2;
        else
            crc_length = 4;
        DpTxBuffer.cnt = 4;
        DpRxBuffer.cnt = 0;
        _init_dce_hdlc__Fv();
        _dp_enable_data_mode__FUcT1T1(0, 0, speed);
        break;
    case 3:
    case 7:
        break;
    case 12:
        _dp_set_sync_mode__FUc(0);
        _init_dce_sync__FUc(speed);
        _dp_enable_data_mode__FUcT1T1(3, 0, speed);
        txByIrq = 1;
        break;
    case 26:
    case 27:
        break;
    default:
        _data_pump_error__Fv(3100);
        break;
    }
    dce_format = format;
    dce_speed = speed;
    dce_rx_break_type = brk;
    dce_xon = xon;
    dce_xoff = xoff;
}

unsigned short _dce_set_tx_data__FPPUc(unsigned char **buf)
{
    if (dce_transmit_count() <= 7) {
        *buf = TX_TAIL.data;
        return 280;
    }
    return 0;
}

unsigned char _dce_tx_brk__FUsUc(unsigned short len, unsigned char queued)
{
    unsigned char i;

    if (!queued) {
        _setup_timer__FPUlUl(&tx_break_timer, len);
        tx_break_flag = 0;
        return 1;
    }
    for (i = 0; i <= 3; i++) {
        if (TX_TAIL.breaks[i] == 0) {
            TX_TAIL.breaks[i] = len;
            if (dce_transmit_count() == 8)
                TX_TAIL.status |= 0x04;
            return 1;
        }
    }
    return 0;
}

unsigned char _dce_tx_buff_empty__Fv(void)
{
    if (dce_transmit_count())
        return 0;
    if (_timer_expired__FUl(txIdle + _dp_get_tx_fifo_empty_time__Fv()))
        return 1;
    return 0;
}

void _dce_tx_data_done__FUsc(unsigned short len, char flush)
{
    (void)flush;
    if (len != 0) {
        TX_TAIL.len = len;
        dce_tx_write = (dce_tx_write + 1) & 7;
        txIn++;
        switch (dce_type) {
        case 26:
        case 27:
            break;
        default:
            if (txByIrq && !_dp_tx_irqs_enabled__Fv())
                _dp_enable_tx_irqs__Fv();
            break;
        }
    }
}

void _dce_mark_current_rx_state__Fv(void)
{
    char irq;

    if (dce_type != 12)
        return;
    if ((irq = targetIsDpIrqInstalled()) != 0)
        _target_InstallDpIrq__FPFv_v(0);
    dceRxSyncMarker.frames = RxCount();
    dceRxSyncMarker.len = rx_dce_buffer_wcnt;
    if (irq)
        _target_InstallDpIrq__FPFv_v(_dp_interrupt__Fv);
}

void _dce_get_marked_rx_data__FPPUcPUs(unsigned char **buf, unsigned short *len)
{
    if (dce_type != 12 || dceRxSyncMarker.frames < 0) {
        *len = 0;
        return;
    }
    *buf = RX_HEAD.data;
    if (dceRxSyncMarker.frames-- == 0)
        *len = dceRxSyncMarker.len;
    else
        *len = RX_HEAD.len;
}

void _send_next_dce_break__Fv(void)
{
}

void _dce_sync_tx_direct_mode__Fv(void)
{
}

void _dce_sync_rx_direct_mode__Fv(void)
{
}

void _end_of_dce_brk_rx__FUs(unsigned short len)
{
    (void)len;
}

void _dce_ignore_rx_async_data__Fc(char on)
{
    ignoreAsync = on;
}

void _open_tx_buffer__Fv(void)
{
    unsigned char i;

    switch (dce_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        /* never true: the SDK has | where the break test needs & */
        if ((TX_HEAD.status | 0x04) == 0) {
            if (TX_HEAD.breaks[0]) {
                tx_buffer_flag = 2;
                tx_break_flag = 1;
                _setup_timer__FPUlUl(&tx_break_timer, TX_HEAD.breaks[0]);
                DROP_BREAK(TX_HEAD, i);
            }
        } else if (dce_transmit_count()) {
            tx_buffer_flag = 1;
            TX_HEAD.status = 0;
            tx_dce_buffer_wptr = TX_HEAD.data;
            tx_dce_buffer_wcnt = TX_HEAD.len;
        } else {
            tx_buffer_flag = 0;
            tx_dce_buffer_wcnt = 0;
        }
        break;
    }
}

void _close_tx_buffer__Fv(void)
{
    switch (dce_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        TX_HEAD.status = 0;
        TX_HEAD.len = 0;
        dce_tx_read = (dce_tx_read + 1) & 7;
        txOut++;
        _setup_timer__FPUlUl(&txIdle, 0);
        break;
    }
}

void _open_rx_buffer__Fv(void)
{
    switch (dce_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        dce_rx_buffer_available = 0;
        if (ignoreAsync == 1) {
            switch (dce_type) {
            case 0:
            case 1:
            case 2:
                return;
            }
        }
        switch (dce_type) {
        case LOOPBACK:
            /* received bytes go straight into the transmit ring */
            if (dce_transmit_count() < 8) {
                rx_dce_buffer_wcnt = 0;
                rx_dce_buffer_wptr = TX_TAIL.data;
                TX_TAIL.status &= 0x04;
                dce_rx_buffer_available = 1;
                overrun = 0;
            } else {
                NoteOverrun();
            }
            break;
        default:
            if (RxCount() < 8) {
                rx_dce_buffer_wcnt = 0;
                rx_dce_buffer_wptr = RX_TAIL.data;
                RX_TAIL.status &= 0x04;
                dce_rx_buffer_available = 1;
                overrun = 0;
            } else {
                NoteOverrun();
            }
            break;
        }
        break;
    }
}

void _close_rx_buffer__Fv(void)
{
    switch (dce_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        if (dce_type == LOOPBACK) {
            TX_TAIL.len = rx_dce_buffer_wcnt;
            rx_dce_buffer_wcnt = 0;
            dce_tx_write = (dce_tx_write + 1) & 7;
            txIn++;
        } else {
            RX_TAIL.len = rx_dce_buffer_wcnt;
            rx_dce_buffer_wcnt = 0;
            dce_rx_write = (dce_rx_write + 1) & 7;
            rxIn++;
        }
        if (dflwctl != 0) {
            if (rx_dce_flow == 1) {
                if (RxCount() >= 6) {
                    rx_dce_flow = 0;
                    rx_dce_flow_flag = 1;
                }
            }
        }
        break;
    }
}

void _dce_interrupt__Fv(void)
{
    /* most bytes the loops below move per interrupt, received and sent together; a pump still ready after
       that is taken to be stuck, and reported as an error */
    register unsigned short budget = 500;
    register unsigned short n;

    switch (dce_type) {
    case 0:
    case LOOPBACK:
        if (dce_speed <= 1) {
            _async_receive__Fv();
            _async_sync_transmit__Fv();
        } else {
            n = DpRxBuffer.cnt;
            while (_dp_get_rx_data_byte__FPUc(&DpRxBuffer.u.byte[n])) {
                if (budget-- == 0) {
                    _data_pump_error__Fv(3120);
                    return;
                }
                if (++n == 4) {
                    _v14_receive__FUlUc(DpRxBuffer.u.word, 32);
                    n = 0;
                }
            }
            DpRxBuffer.cnt = n;
            n = DpTxBuffer.cnt;
            while (_dp_ready_to_tx_data__Fv()) {
                if (budget-- == 0) {
                    _data_pump_error__Fv(3140);
                    return;
                }
                if (n == 4) {
                    if (dce_transmit_count()) {
                        DpTxBuffer.u.word = _v14_transmit__FUc(32);
                        n = 0;
                    } else {
                        _dp_fill_tx_fifo__Fv();
                        break;
                    }
                }
                _dp_tx_data_byte__FUc(DpTxBuffer.u.byte[n++]);
            }
            DpTxBuffer.cnt = n;
        }
        break;
    case 8:
    case 9:
    case 29:
        if (dce_speed == 1) {
            while (_dp_get_rx_data_byte__FPUc(DpRxBuffer.u.byte)) {
                if (budget-- == 0) {
                    _data_pump_error__Fv(3160);
                    return;
                }
                _soft_hdlc_receive__FUlUc(DpRxBuffer.u.word, 8);
            }
        } else {
            n = DpRxBuffer.cnt;
            while (_dp_get_rx_data_byte__FPUc(&DpRxBuffer.u.byte[n])) {
                if (budget-- == 0) {
                    _data_pump_error__Fv(3180);
                    return;
                }
                if (++n == 4) {
                    _soft_hdlc_receive__FUlUc(DpRxBuffer.u.word, 32);
                    n = 0;
                }
            }
            DpRxBuffer.cnt = n;
        }
        if (dce_speed == 1) {
            while (_dp_ready_to_tx_data__Fv()) {
                if (budget-- == 0) {
                    _data_pump_error__Fv(3200);
                    return;
                }
                DpTxBuffer.u.word = _soft_hdlc_transmit__FUc(8);
                _dp_tx_data_byte__FUc(DpTxBuffer.u.byte[3]);
            }
        } else {
            n = DpTxBuffer.cnt;
            while (_dp_ready_to_tx_data__Fv()) {
                if (budget-- == 0) {
                    _data_pump_error__Fv(3220);
                    return;
                }
                if (n == 4) {
                    DpTxBuffer.u.word = _soft_hdlc_transmit__FUc(32);
                    n = 0;
                }
                _dp_tx_data_byte__FUc(DpTxBuffer.u.byte[n++]);
            }
            DpTxBuffer.cnt = n;
        }
        break;
    case 12:
        _sync_receive__Fv();
        _async_sync_transmit__Fv();
        break;
    }
}

void _dce_Open__Fv(void)
{
}

void _dce_Close__Fv(void)
{
}

static void NoteOverrun(void)
{
    if (!overrun)
        overrun = 1;
}

void _dceUnderrun__Fv(void)
{
}

unsigned char _rx_buffer_low__Fv(void)
{
    unsigned char low = 0;

    if (RxCount() <= 4)
        low = 1;
    return low;
}

static unsigned short RxCount(void)
{
    return rxIn - rxOut;
}

unsigned short dce_transmit_count(void)
{
    return txIn - txOut;
}
