/* modem.lib dce_sync.obj: HDLC framing in software (bit stuffing, FCS-16/32), the synchronous receive loop,
   and the transmit loop that async and synchronous modes share. */
/* a line frame, as dce.obj queues it */
struct dce_frame {
    unsigned char status;
    unsigned short length;
    unsigned char data[280];
    unsigned short breaks[4];
};

extern unsigned short length;
extern unsigned char crc_length;
extern unsigned short tx_dce_buffer_wcnt;
extern unsigned char *tx_dce_buffer_wptr;
extern unsigned char tx_buffer_flag;
extern unsigned short DCE_INAC_TIM;
extern unsigned char *rx_dce_buffer_wptr;
extern unsigned short rx_dce_buffer_wcnt;
extern struct dce_frame dce_rx_buffer[8];
extern unsigned char dce_rx_write;
extern unsigned char dce_rx_buffer_available;
extern unsigned char tx_phase;
extern unsigned char rx_phase;

void _close_tx_buffer__Fv(void);
unsigned short dce_transmit_count(void);
void _open_tx_buffer__Fv(void);
void _close_rx_buffer__Fv(void);
void _open_rx_buffer__Fv(void);
void _dce_clr_tx_buff__Fv(void);
void _dce_clr_rx_buff__Fv(void);
char _dp_get_rx_data_byte__FPUc(unsigned char *);
void _data_pump_error__Fv(unsigned long);
char _dp_tx_irqs_enabled__Fv(void);
void _dp_disable_tx_irqs__Fv(void);
char _dp_ready_to_tx_data__Fv(void);
void _dp_tx_data_byte__FUc(unsigned char);
void _dp_enable_tx_irqs__Fv(void);

/* HDLC phases; the FIFO loops use IDLE and OCTETS only */
#define IDLE 8
#define FLAG 5
#define OCTETS 2
#define CHECK 6
#define ABORT 4
#define OPEN 7

typedef struct {
    unsigned char phase;
    unsigned char bits; /* to shift, not counting stuffed zeros, before the next switch on phase */
    unsigned char ones; /* sending: until a stuffed zero; receiving: seen in a row */
    unsigned short fcs16;
    unsigned long fcs32;
    unsigned long shift;
} Stream;

static unsigned short blockSize;
unsigned short crc_table[256];
unsigned short rx_crc16;
static unsigned long crc32Table[256];
static unsigned long spare; /* nothing reads it; the object's BSS has a word here */
static Stream txs;
static Stream rxs;
static unsigned char have16;
static unsigned char have32;
static unsigned long lost;

#define BUILD(table, poly) \
    for (i = 0; i <= 255; i++) { \
        v = i; \
        table[i] = 0; \
        for (j = 0; j <= 7; j++) { \
            low = table[i] & 1; \
            table[i] >>= 1; \
            if ((v & 1) != low) \
                table[i] ^= poly; \
            v >>= 1; \
        } \
    }

#define FCS_ADD(s, octet) \
    if (crc_length == 2) { \
        at = s.fcs16 ^ (octet); \
        s.fcs16 >>= 8; \
        s.fcs16 ^= crc_table[at]; \
    } else { \
        at = s.fcs32 ^ (octet); \
        s.fcs32 >>= 8; \
        s.fcs32 ^= crc32Table[at]; \
    }

/* what the FCS holds after a good frame and its own check bytes */
#define FCS16_RESIDUE 0xf0b8
#define FCS32_RESIDUE 0xdebb20e3UL

#define FCS_START(s) \
    s.fcs16 = 0xffff; \
    s.fcs32 = 0xffffffffUL

#define SKIP_FLAGS() \
    while (n >= 8 && (unsigned char)in == 0x7e) { \
        in >>= 8; \
        n -= 8; \
    }

static void Build16(void)
{
    unsigned short i, j;
    unsigned char v, low;

    if (!have16) {
        BUILD(crc_table, 0x8408)
        have16 = 1;
    }
}

static void Build32(void)
{
    unsigned short i, j;
    unsigned char v, low;

    if (!have32) {
        BUILD(crc32Table, 0xedb88320UL)
        have32 = 1;
    }
}

unsigned long _soft_hdlc_transmit__FUc(register unsigned char n)
{
    register unsigned char phase = txs.phase;
    register unsigned char bits = txs.bits;
    register unsigned char ones = txs.ones;
    register unsigned long shift = txs.shift;
    register unsigned long out; /* the SDK never sets it before the first shift */
    unsigned char at;

    while (n--) {
        out >>= 1;
        if (ones == 0) {
            ones = 5;
        } else {
            if (shift & 1) {
                ones--;
                out |= 0x80000000UL;
            } else {
                ones = 5;
            }
            shift >>= 1;
            bits--;
        }
        if (bits)
            continue;
        switch (phase) {
        case OCTETS:
        next:
            if (tx_dce_buffer_wcnt) {
                shift = *tx_dce_buffer_wptr++;
                tx_dce_buffer_wcnt--;
                bits = 8;
                FCS_ADD(txs, shift)
            } else {
                if (crc_length == 2) {
                    shift = ~txs.fcs16;
                    bits = 16;
                } else {
                    shift = ~txs.fcs32;
                    bits = 32;
                }
                phase = CHECK;
            }
            break;
        case CHECK:
            _close_tx_buffer__Fv();
            shift = 0x7e;
            bits = 4;
            phase = FLAG;
            break;
        case FLAG:
            /* The flag goes out in two halves with ones reset between them, so its six ones are not stuffed.
               ones is 5 only after the second half, which ends in a zero. */
            if (ones != 5) {
                bits = 4;
                ones = 5;
                break;
            }
            tx_dce_buffer_wcnt = 0;
            while (dce_transmit_count() && !tx_dce_buffer_wcnt) {
                _open_tx_buffer__Fv();
                if (!tx_dce_buffer_wcnt)
                    _close_tx_buffer__Fv();
            }
            if (tx_dce_buffer_wcnt) {
                FCS_START(txs);
                phase = OCTETS;
                goto next;
            } else {
                while (n > 8) {
                    out >>= 8;
                    out |= 0x7e000000UL;
                    n -= 8;
                }
                shift = 0x7e;
                bits = 4;
            }
            break;
        case ABORT:
            n = 0;
            out = 0xffffffffUL;
            shift = 0x7e;
            bits = 4;
            phase = FLAG;
            if (tx_buffer_flag != 0)
                _close_tx_buffer__Fv();
            break;
        }
    }
    txs.phase = phase;
    txs.bits = bits;
    txs.ones = ones;
    txs.shift = shift;
    return out;
}

void _soft_hdlc_receive__FUlUc(unsigned long data, unsigned char count)
{
    register unsigned char n = count;
    register unsigned long in = data;
    register unsigned char phase = rxs.phase;
    unsigned char bits = rxs.bits;
    register unsigned char ones = rxs.ones;
    register unsigned long shift = rxs.shift;
    unsigned char at;

    if (phase == FLAG)
        SKIP_FLAGS()
    while (n--) {
        if (in & 1) {
            shift = (shift >> 1) | 0x80;
            ones++;
            bits--;
            if (ones == 7) {
                bits = 0;
                phase = ABORT;
            }
        } else {
            if (ones < 5) {
                shift >>= 1;
                bits--;
            } else if (ones == 6) {
                DCE_INAC_TIM = 0;
                bits = 0;
                phase = FLAG;
            }
            ones = 0;
        }
        in >>= 1;
        if (bits)
            continue;
        switch (phase) {
        case OCTETS:
        store:
            FCS_ADD(rxs, shift)
            *rx_dce_buffer_wptr++ = shift;
            if (++rx_dce_buffer_wcnt > 276) {
                dce_rx_buffer[dce_rx_write].status |= 8;
                _close_rx_buffer__Fv();
                phase = IDLE;
            }
            break;
        case FLAG:
            phase = OPEN;
            if (rx_dce_buffer_wcnt > 0) {
                if (rx_dce_buffer_wcnt <= crc_length || (crc_length == 2 && rxs.fcs16 != FCS16_RESIDUE)
                    || (crc_length == 4 && rxs.fcs32 != FCS32_RESIDUE)) {
                    dce_rx_buffer[dce_rx_write].status |= 1;
                    _close_rx_buffer__Fv();
                    phase = IDLE;
                } else {
                    rx_dce_buffer_wcnt -= crc_length;
                    _close_rx_buffer__Fv();
                }
            }
            SKIP_FLAGS()
            break;
        case OPEN:
            _open_rx_buffer__Fv();
            if (dce_rx_buffer_available) {
                FCS_START(rxs);
                phase = OCTETS;
                goto store;
            }
            break;
        case ABORT:
            if (rxs.phase != IDLE) {
                _open_rx_buffer__Fv();
                if (dce_rx_buffer_available) {
                    dce_rx_buffer[dce_rx_write].status |= 2;
                    _close_rx_buffer__Fv();
                }
                rxs.phase = IDLE;
            }
            phase = IDLE;
            ones = 0;
            break;
        case IDLE:
            break;
        default:
            break;
        }
        shift = 0;
        bits = 8;
    }
    rxs.phase = phase;
    rxs.bits = bits;
    rxs.ones = ones;
    rxs.shift = shift;
}

void _init_dce_hdlc_rx__Fv(void)
{
    (void)spare;
    rx_dce_buffer_wcnt = 0;
    rxs.shift = 0;
    rxs.bits = 8;
    rxs.ones = 0;
    rxs.phase = IDLE;
}

void _init_dce_hdlc_tx__Fv(void)
{
    txs.phase = FLAG;
    txs.bits = 4;
    txs.ones = 5;
    txs.shift = 0x7e;
    tx_dce_buffer_wcnt = 0;
}

void _init_dce_hdlc__Fv(void)
{
    _dce_clr_tx_buff__Fv();
    _dce_clr_rx_buff__Fv();
    _init_dce_hdlc_rx__Fv();
    _init_dce_hdlc_tx__Fv();
    Build32();
    Build16();
}

void _init_dce_sync__FUc(unsigned char speed)
{
    _dce_clr_tx_buff__Fv();
    _dce_clr_rx_buff__Fv();
    tx_phase = IDLE;
    rx_phase = IDLE;
    /* bytes per block: 100 ms at 2400 to 14400 bit/s, a fixed size for other codes */
    switch (speed) {
    case 8: blockSize = 14400 / 80; break;
    case 7: blockSize = 12000 / 80; break;
    case 6: blockSize = 9600 / 80; break;
    case 5: blockSize = 7200 / 80; break;
    case 4: blockSize = 4800 / 80; break;
    case 3: blockSize = 2400 / 80; break;
    case 1: blockSize = 20; break;
    default: blockSize = 280;
    }
}

void _sync_receive__Fv(void)
{
    unsigned char c;
    register unsigned short budget = 500;

    while (_dp_get_rx_data_byte__FPUc(&c)) {
        if (budget-- == 0) {
            _data_pump_error__Fv(5140);
            return;
        }
        switch (rx_phase) {
        case IDLE:
            _open_rx_buffer__Fv();
            if (dce_rx_buffer_available == 1) {
                *rx_dce_buffer_wptr++ = c;
                rx_dce_buffer_wcnt++;
                rx_phase = OCTETS;
            } else {
                lost++;
            }
            break;
        case OCTETS:
            DCE_INAC_TIM = 0;
            *rx_dce_buffer_wptr++ = c;
            rx_dce_buffer_wcnt++;
            if (rx_dce_buffer_wcnt == blockSize) {
                _close_rx_buffer__Fv();
                rx_phase = IDLE;
            }
            break;
        }
    }
}

void _async_sync_transmit__Fv(void)
{
    register unsigned short budget = 500;
    char done = 0;

    while (!done) {
        if (budget-- == 0) {
            _data_pump_error__Fv(5160);
            return;
        }
        switch (tx_phase) {
        case IDLE:
            if (dce_transmit_count()) {
                _open_tx_buffer__Fv();
                if (tx_dce_buffer_wcnt)
                    tx_phase = OCTETS;
                else
                    _close_tx_buffer__Fv();
            } else {
                if (_dp_tx_irqs_enabled__Fv())
                    _dp_disable_tx_irqs__Fv();
                done = 1;
            }
            break;
        case OCTETS:
            if (_dp_ready_to_tx_data__Fv()) {
                _dp_tx_data_byte__FUc(*tx_dce_buffer_wptr++);
                tx_dce_buffer_wcnt--;
                if (!tx_dce_buffer_wcnt) {
                    _close_tx_buffer__Fv();
                    tx_phase = IDLE;
                }
            } else {
                if (!_dp_tx_irqs_enabled__Fv())
                    _dp_enable_tx_irqs__Fv();
                done = 1;
            }
            break;
        default:
            done = 1;
        }
    }
}

void _dceSetTxPhase__FUc(unsigned char phase)
{
    txs.phase = phase;
    tx_phase = phase;
}
