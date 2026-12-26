/* modem.lib v14.obj: start/stop framing for the asynchronous line (V.14), and a receiver for whole bytes from
   the pump. */
extern unsigned char dce_n_bit_per_char;
extern unsigned short n_char_tx_since_last_removing;
extern unsigned char tx_dce_nstop;
extern unsigned char tx_break_flag;
extern unsigned char rx_dce_flow_flag;
extern unsigned char rx_dce_flow;
extern unsigned char dce_xoff;
extern unsigned char dce_xon;
extern unsigned char tx_dce_flow;
extern unsigned short tx_dce_buffer_wcnt;
extern unsigned char *tx_dce_buffer_wptr;
extern unsigned char number_of_char_between_stop_deletion;
extern unsigned char tx_buffer_flag;
extern unsigned long tx_break_timer;
extern unsigned char rx_break_flag;
extern unsigned short DCE_INAC_TIM;
extern unsigned char rx_n_stop_bit;
extern unsigned short rx_dce_buffer_wcnt;
extern unsigned long rx_break_timer;
extern unsigned long TIM_10MS;
extern unsigned char dce_rx_buffer_available;
extern unsigned char *rx_dce_buffer_wptr;
extern unsigned char tx_phase;
extern unsigned char type;

unsigned short dce_transmit_count(void);
int _vxd_dte_async_rx_direct_mode__FPUcT1(unsigned char *, unsigned char *);
char _timer_expired__FUl(unsigned long);
void _vxd_dte_dce_rx_idle__Fv(void);
void _vxd_dte_async_tx_direct_mode__FUc(unsigned char);
void _open_rx_buffer__Fv(void);
void _close_rx_buffer__Fv(void);
void _open_tx_buffer__Fv(void);
void _close_tx_buffer__Fv(void);
unsigned char _rx_buffer_low__Fv(void);
void _data_pump_error__Fv(unsigned long);
char _dp_get_rx_data_byte__FPUc(unsigned char *);
void _setup_timer__FPUlUl(unsigned long *, unsigned long);
char targetIsDpIrqInstalled(void);
void _target_InstallDpIrq__FPFv_v(void (*)(void));
void _dp_interrupt__Fv(void);

/* character phases: both directions use DATA and BREAK, only the transmitter START and STOP, only the receiver IDLE */
#define START 0
#define STOP 1
#define DATA 2
#define BREAK 3
#define IDLE 8

/* flowMode: obey the peer's XON and XOFF, and also pass them on as data */
#define FLOW_OBEY_AND_PASS 4
#define FORMAT_V42_DETECT 0xff
#define RX_SILENCE_TICKS 10 /* 10 ms each */

#define MARK 0x80000000UL
#define DIRECT_LINE (lineType == 1 || lineType == 2)
#define FILL_WITH_MARKS(w, n) (w) >>= (n); (w) = (w) | (0xffffffffUL << (32 - (n)))

unsigned short MRBLR_v14;
static struct {
    unsigned char phase, left, c;
} txs;
static struct {
    unsigned char phase, left;
    unsigned long c;
} rxs;
static unsigned char spare; /* nothing reads it; the object's BSS has a byte here */
static unsigned char lineType;
static unsigned char flowMode;
static unsigned char dropStop;
static unsigned char stopsLeft;
static unsigned char idleMarks;
void (*OpenRxBuffer)(void);
void (*CloseRxBuffer)(void);
void (*OpenTxBuffer)(void);
void (*CloseTxBuffer)(void);
unsigned char (*RxBufferLow)(void);
static unsigned long lastRx;

unsigned long _v14_transmit__FUc(register unsigned char bits)
{
    register unsigned long out = 0;
    register unsigned char phase = txs.phase;
    register unsigned char left = txs.left;
    register unsigned char c = txs.c;

    while (bits) {
        switch (phase) {
        case START:
            out = out >> 1;
            bits--;
            left = dce_n_bit_per_char;
            phase = DATA;
            break;
        case STOP:
            if (dropStop == 0) {
                out = out >> 1;
                out = out | MARK;
                bits--;
            } else {
                dropStop = 0;
                n_char_tx_since_last_removing = 0;
            }
            stopsLeft--;
            if (stopsLeft != 0)
                break;
            stopsLeft = tx_dce_nstop;
            if (tx_break_flag == 0) {
                phase = BREAK;
                break;
            }
            /* our own XON or XOFF; an SDK bug: waiting data overwrites it below, and it is lost */
            switch (lineType) {
            case 22:
            case 23:
            case 24:
            case 25:
                break;
            default:
                if (rx_dce_flow_flag) {
                    if (rx_dce_flow == 0)
                        c = dce_xoff;
                    else
                        c = dce_xon;
                    rx_dce_flow_flag = 0;
                    phase = START;
                }
            }
            if (tx_dce_flow == 1 || flowMode == 0) {
                if (tx_dce_buffer_wcnt) {
                    c = *tx_dce_buffer_wptr++;
                    tx_dce_buffer_wcnt--;
                    n_char_tx_since_last_removing++;
                    phase = START;
                    /* catch up on a slower line: leave out a stop bit now and then */
                    if (lineType == 18) {
                        if (dce_transmit_count() >= 3) {
                            if (n_char_tx_since_last_removing >= number_of_char_between_stop_deletion)
                                dropStop = 1;
                        }
                    }
                    break;
                }
                if (DIRECT_LINE) {
                    if ((char)_vxd_dte_async_rx_direct_mode__FPUcT1(&txs.c, &txs.phase)) {
                        phase = txs.phase;
                        c = txs.c;
                        break;
                    }
                } else {
                    if (tx_buffer_flag == 1) {
                        CloseTxBuffer();
                        tx_buffer_flag = 0;
                    }
                    OpenTxBuffer();
                    if (tx_buffer_flag == 2) {
                        phase = BREAK;
                        break;
                        break; /* dead, but needed to match the disc's branch layout */
                    } else if (tx_dce_buffer_wcnt) {
                        c = *tx_dce_buffer_wptr++;
                        tx_dce_buffer_wcnt--;
                        phase = START;
                        break;
                    }
                }
                FILL_WITH_MARKS(out, bits);
                bits = 0;
            } else if (tx_dce_flow == 0) {
                FILL_WITH_MARKS(out, bits);
                bits = 0;
            }
            break;
        case DATA:
            if (bits >= left) {
                out >>= left;
                out = out | (c << (32 - left));
                bits -= left;
                phase = STOP;
            } else {
                out >>= bits;
                out = out | (c << (32 - bits));
                left -= bits;
                c >>= bits;
                bits = 0;
            }
            break;
        case BREAK:
            out >>= 1;
            bits--;
            if (_timer_expired__FUl(tx_break_timer)) {
                tx_break_flag = 0xff;
                phase = STOP;
            }
            break;
        }
    }
    txs.phase = phase;
    txs.left = left;
    txs.c = c;
    return out;
}

void _v14_receive__FUlUc(unsigned long data, register unsigned char bits)
{
    register unsigned long in;
    register unsigned char phase = rxs.phase;
    register unsigned char left = rxs.left;
    register unsigned long c = rxs.c;
    register unsigned char n;

    in = data;
    while (bits) {
        switch (phase) {
        case IDLE:
            if (!(in & 1)) {
                /* a start bit; after two null characters, neither followed by
                 * a mark, it opens a break */
                if (rx_break_flag == 2) {
                    phase = BREAK;
                } else {
                    DCE_INAC_TIM = 0;
                    left = dce_n_bit_per_char;
                    c = 0;
                    phase = DATA;
                    rx_n_stop_bit = 0;
                    if (!rx_dce_buffer_wcnt)
                        OpenRxBuffer();
                }
                in = in >> 1;
                bits--;
            } else {
                n = (unsigned char)in == 0xff ? 8 : 1;
                rx_break_flag = 0;
                rx_n_stop_bit += n;
                if (rx_n_stop_bit >= idleMarks) {
                    if (!rx_dce_flow) {
                        if ((char)RxBufferLow()) {
                            rx_dce_flow = 1;
                            rx_dce_flow_flag = 1;
                        }
                    }
                    if (DIRECT_LINE) {
                        _vxd_dte_dce_rx_idle__Fv();
                    } else if (rx_dce_buffer_wcnt) {
                        CloseRxBuffer();
                    } else {
                        /* empty in the SDK; it changes the branch layout */
                    }
                }
                in = in >> n;
                bits -= n;
            }
            break;
        case DATA:
            if (left > bits) {
                c >>= bits;
                c = c | (in << (dce_n_bit_per_char - bits));
                left -= bits;
                bits = 0;
            } else {
                c >>= left;
                c |= in << (dce_n_bit_per_char - left);
                in >>= left;
                c &= 0xff;
                bits -= left;
                if (DIRECT_LINE) {
                    _vxd_dte_async_tx_direct_mode__FUc(c);
                    phase = IDLE;
                    break;
                }
                if (!c) {
                    rx_break_flag++;
                    rx_break_timer = TIM_10MS;
                } else {
                    rx_break_flag = 0;
                }
                if (dce_rx_buffer_available) {
                    *rx_dce_buffer_wptr++ = c;
                    rx_dce_buffer_wcnt++;
                }
                /* the peer's XON and XOFF */
                switch (lineType) {
                case 22:
                case 23:
                case 24:
                case 25:
                    break;
                default:
                    if (flowMode != 0 && (c == dce_xoff || c == dce_xon)) {
                        if (c == dce_xoff)
                            tx_dce_flow = 0;
                        else
                            tx_dce_flow = 1;
                        if (flowMode != FLOW_OBEY_AND_PASS) {
                            if (dce_rx_buffer_available) {
                                rx_dce_buffer_wptr--;
                                rx_dce_buffer_wcnt--;
                            }
                        }
                    }
                    break;
                }
                if (rx_dce_buffer_wcnt >= MRBLR_v14)
                    CloseRxBuffer();
                phase = IDLE;
            }
            break;
        case BREAK:
            if (in & 1) {
                /* an empty test of the time since the last null */
                if ((unsigned short)(TIM_10MS - rx_break_timer)) {
                }
                if (rx_dce_buffer_wcnt)
                    CloseRxBuffer();
                rx_break_flag = 0;
                phase = IDLE;
            }
            in = in >> 1;
            bits--;
        }
    }
    rxs.phase = phase;
    rxs.left = left;
    rxs.c = c;
}

void _v14InitializeTx__Fv(void)
{
    txs.phase = STOP;
    tx_phase = STOP;
    tx_dce_flow = 1;
    tx_buffer_flag = 0;
    tx_break_flag = 0xff;
    stopsLeft = tx_dce_nstop;
    tx_dce_buffer_wcnt = 0;
    n_char_tx_since_last_removing = 0;
    dropStop = 0;
    txs.c = 0xff;
    txs.left = 0;
}

void _v14InitializeRx__Fv(void)
{
    (void)spare;
    rxs.phase = IDLE;
    rx_dce_buffer_wcnt = 0;
    rx_dce_flow_flag = 0;
    rx_dce_flow = 1;
    rx_break_flag = 0;
}

void _v14Initialize__FUcT1T1T1(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow)
{
    lineType = type;
    flowMode = flow;
    tx_dce_nstop = 1;
    _v14InitializeTx__Fv();
    _v14InitializeRx__Fv();
    if (format == 8)
        dce_n_bit_per_char = 7;
    else
        dce_n_bit_per_char = 8;
    if (lineType == 2 || lineType == 24)
        number_of_char_between_stop_deletion = 4;
    else
        number_of_char_between_stop_deletion = 8;
    /* a faster line needs more marks in a row to count as idle */
    if (speed <= 2)
        idleMarks = 11;
    else if (speed <= 27)
        idleMarks = 55;
    else
        idleMarks = 242;
    if (format == 0xfe) {
        MRBLR_v14 = 280;
    } else if (format == FORMAT_V42_DETECT) {
        /* nine stop bits, and shorter blocks up to speed code 12 */
        tx_dce_nstop = 9;
        switch (speed) {
        case 0:
        case 1:
        case 2: MRBLR_v14 = 6; break;
        case 3: MRBLR_v14 = 12; break;
        case 4: MRBLR_v14 = 24; break;
        case 5: MRBLR_v14 = 36; break;
        case 6: MRBLR_v14 = 48; break;
        case 7: MRBLR_v14 = 60; break;
        case 8: MRBLR_v14 = 72; break;
        case 9: MRBLR_v14 = 84; break;
        case 10: MRBLR_v14 = 96; break;
        case 11: MRBLR_v14 = 108; break;
        case 12: MRBLR_v14 = 120; break;
        default: MRBLR_v14 = 128; break;
        }
    } else {
        MRBLR_v14 = 128;
    }
    switch (lineType) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        OpenRxBuffer = _open_rx_buffer__Fv;
        CloseRxBuffer = _close_rx_buffer__Fv;
        OpenTxBuffer = _open_tx_buffer__Fv;
        CloseTxBuffer = _close_tx_buffer__Fv;
        RxBufferLow = _rx_buffer_low__Fv;
        break;
    }
}

void _async_receive__Fv(void)
{
    register unsigned short budget = 500;
    char done = 0;
    unsigned char c;

    while (!done) {
        if (!budget--) {
            _data_pump_error__Fv(6100);
            return;
        }
        switch (rxs.phase) {
        case IDLE:
            _open_rx_buffer__Fv();
            rxs.phase = DATA;
            break;
        case DATA:
            if (_dp_get_rx_data_byte__FPUc(&c)) {
                DCE_INAC_TIM = 0;
                if (dce_rx_buffer_available == 1) {
                    *rx_dce_buffer_wptr++ = c;
                    rx_dce_buffer_wcnt++;
                    _setup_timer__FPUlUl(&lastRx, 0);
                    if (rx_dce_buffer_wcnt == MRBLR_v14) {
                        _close_rx_buffer__Fv();
                        rxs.phase = IDLE;
                    }
                } else {
                    rxs.phase = IDLE;
                }
            } else {
                done = 1;
            }
            break;
        default:
            done = 1;
        }
    }
}

void _async_receive_idle_timeout__Fv(void)
{
    char hooked;

    /* inferred: this loop never runs, but it changes which scratch register the compiler picks */
    while (0) {
    }
    if ((hooked = targetIsDpIrqInstalled()) != 0)
        _target_InstallDpIrq__FPFv_v(0);
    /* hand over a partial block once the line has been silent this long */
    if (rx_dce_buffer_wcnt && _timer_expired__FUl(lastRx + RX_SILENCE_TICKS)) {
        _close_rx_buffer__Fv();
        rxs.phase = IDLE;
    }
    if (hooked)
        _target_InstallDpIrq__FPFv_v(_dp_interrupt__Fv);
}

void _sendv14_dce_break__FUs(unsigned short ticks)
{
    if (txs.phase == BREAK)
        return;
    _setup_timer__FPUlUl(&tx_break_timer, ticks);
    tx_break_flag = 0;
}
