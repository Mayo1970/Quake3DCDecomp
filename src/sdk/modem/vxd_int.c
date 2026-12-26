/* modem.lib vxd_int.obj: the controller's side of the shared serial port, run when the host raises an event. */
typedef struct {
    volatile unsigned short status;
    volatile unsigned short length;
    volatile unsigned char data[128];
    volatile unsigned short brk0, brk1, brk2, brk3;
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

extern SccMem Buffer_memory;
extern unsigned char BMRregisters[33];
extern unsigned long TIM_10MS;
extern unsigned short DTE_INAC_TIM;
extern unsigned char format_of_AT;
extern unsigned char next_dte_type, speed_bak, format_bak, flwctl_bak;
extern unsigned char S2_bak, S12_bak, XON_bak, XOFF_bak, rx_break_type_bak;
extern unsigned char dte_S2, dte_S12;
extern unsigned short DTE_BRK_LEN;
extern unsigned short MESS_CNT;
extern unsigned char MESS_BUFFER[2000];
extern unsigned char *MESS_TOPP, *MESS_READ, *MESS_WRITE;
extern unsigned long ESC_TOUT;
extern unsigned char BREAK_FLAGS;
extern unsigned char dte_tx_cnt, dte_rx_cnt;
extern unsigned char dte_rx_read, dte_tx_read, dte_tx_write, dte_rx_write;
extern unsigned char MD_INT_MASK_MCR;
extern unsigned char init_mem, close_port;

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))

void _break_check__Fv(void);
void _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(unsigned char type, unsigned char speed,
    unsigned char format, unsigned char flow, unsigned char esc, unsigned char guard,
    unsigned char xon, unsigned char xoff, unsigned char brk);
void _vxd_send_next_dte_break__Fv(void);
void _vxd_prog_esc_code__Fv(void);
void _vxd_stop_esc_code__Fv(void);
void _GenerateIRQ__FUs(unsigned short event);
void _dteExecCallbackTx__Fv(void);
void _dteExecCallbackRx__Fv(void);
void _TCI_got_format__FUcT1(unsigned char speed, unsigned char format);
void _TCI_dte_rx_cmd_byte__FUc(unsigned char c);
char _TIES_validation__FUc(unsigned char c);
void _parity_adjust__FPUc(unsigned char *c);

void _init_com_memory__Fv(void);
void _empty_messg_buffer__Fv(void);
void _update_PC_rx_cnt__Fv(void);
void _update_PC_tx_cnt__Fv(void);
void _rx_cmd_buff_rdy__Fv(void);
void _save_rate__FUc(unsigned char baud);
void _save_LCR__Fv(void);
void _get_format_from_PC__Fv(void);
void _check_break_rx_from_PC__Fv(void);
void _save_MCR__Fv(void);
void _escape_code__Fv(void);
void _reset_esc_seq__Fv(void);

unsigned char PCRWER_SHADDOW;
unsigned char MD_IER_SHADDOW;
unsigned char RATE_SHADDOW;
unsigned char LCR_SHADDOW;
unsigned char MCR_SHADDOW;

void __com_memory_interrupt__Fv(void)
{
    unsigned char *ier = &MD_IER_SHADDOW;
    volatile SccMem *mem = &Buffer_memory;

    *ier = mem->mdIer;
    if (*ier == 0xff) {
        init_mem = 0;
        _init_com_memory__Fv();
        mem->mdIer = 0;
        return;
    }
    mem->mdIer = 0;
    if (!(mem->mdMask & 0x40) && (*ier & 0x40)) {
        if (RATE_SHADDOW != mem->baud)
            _save_rate__FUc(mem->baud);
        if (MCR_SHADDOW != mem->mcr)
            _save_MCR__Fv();
    }
    if (!(mem->mdMask & 0x01) && (*ier & 0x01))
        _update_PC_rx_cnt__Fv();
    if (!(mem->mdMask & 0x02) && (*ier & 0x02))
        _update_PC_tx_cnt__Fv();
    if (!(mem->mdMask & 0x08) && (*ier & 0x08))
        _vxd_stop_esc_code__Fv();
    if (!(mem->mdMask & 0x10) && (*ier & 0x10))
        _empty_messg_buffer__Fv();
    if (!(mem->mdMask & 0x20) && (*ier & 0x20))
        _rx_cmd_buff_rdy__Fv();
    if (!(mem->mdMask & 0x80) && (*ier & 0x80))
        _save_LCR__Fv();
}

void _init_com_memory__Fv(void)
{
    unsigned char i;

    close_port = 0;
    Buffer_memory.mrblr = 128;
    Buffer_memory.pad3e = 0;
    Buffer_memory.mdMask = 0;
    Buffer_memory.pad48 = 0;
    Buffer_memory.stopChar = 0xff;
    Buffer_memory.stopFlags = 0xbf;
    Buffer_memory.startChar = 0xff;
    Buffer_memory.startFlags = 0xbf;
    Buffer_memory.escChar = 0xff;
    Buffer_memory.escFlags = 0xbf;
    Buffer_memory.prioCount = 0;
    Buffer_memory.msr = 0x10;
    Buffer_memory.mode = 2;
    for (i = 0; i < 16; i++)
        Buffer_memory.prio[i] = 0;
    MESS_READ = MESS_BUFFER;
    MESS_WRITE = MESS_BUFFER;
    MESS_TOPP = MESS_BUFFER + 1999;
    MESS_CNT = 0;
    for (i = 0; i < 8; i++) {
        Buffer_memory.tx[i].status = 0xfb;
        Buffer_memory.tx[i].length = 0;
    }
    dte_rx_cnt = 0;
    dte_rx_read = 0;
    dte_rx_write = 0;
    dte_tx_cnt = 0;
    dte_tx_read = 0;
    dte_tx_write = 0;
    RATE_SHADDOW = 23;
    LCR_SHADDOW = 3;
    MCR_SHADDOW = 0;
    Buffer_memory.eventLo = 0;
    Buffer_memory.eventHi = 0;
    init_mem = 1;
}

void _empty_messg_buffer__Fv(void)
{
    volatile SccMem *mem;
    unsigned char i;

    DTE_INAC_TIM = 0;
    mem = &Buffer_memory;
    mem->prioCount = 0;
    if (!MESS_CNT) {
        if (next_dte_type == 11)
            _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(next_dte_type, speed_bak, format_bak, flwctl_bak,
                S2_bak, S12_bak, XON_bak, XOFF_bak, rx_break_type_bak);
        return;
    }
    i = 0;
    while (i < 16 && MESS_CNT) {
        mem->prio[i++] = *MESS_READ;
        MESS_READ++;
        if (MESS_READ > MESS_TOPP)
            MESS_READ = MESS_BUFFER;
        MESS_CNT--;
    }
    mem->prioCount = i;
    _GenerateIRQ__FUs(4);
}

void _update_PC_rx_cnt__Fv(void)
{
    unsigned char last;
    register unsigned short len;
    volatile SccMem *mem;
    register volatile Packet *p;

    mem = &Buffer_memory;
    p = &mem->rx[dte_rx_write];
    len = p->length;
    last = p->data[len - 1];
    DTE_INAC_TIM = 0;
    if ((mem->rx[dte_rx_write].status & 4) && (last & 0x7f) == dte_S2)
        _escape_code__Fv();
    else
        _vxd_stop_esc_code__Fv();
    if (!(BMR(21) & 0x01) && ((BMR(14) & 0x20) || !(MD_INT_MASK_MCR & 0x80)) && (last & 0x7f) == dte_S2)
        BMR(14) |= 0x01;
    if (((BMR(14) & 0x01) || (BMR(14) & 0x02)) && (last & 0x7f) != dte_S2 && (BMR(21) & 0x04)) {
        BMR(14) &= ~0x03;
        BMR(21) &= ~0x1f;
    }
    dte_rx_write = (dte_rx_write + 1) & 7;
    dte_rx_cnt++;
    _dteExecCallbackRx__Fv();
}

void _update_PC_tx_cnt__Fv(void)
{
    Buffer_memory.tx[dte_tx_read].length = 0;
    DTE_INAC_TIM = 0;
    dte_tx_read = (dte_tx_read + 1) & 7;
    if (dte_tx_cnt)
        dte_tx_cnt--;
    if (Buffer_memory.tx[dte_tx_read].brk0 != 0)
        _vxd_send_next_dte_break__Fv();
    _dteExecCallbackTx__Fv();
}

void _rx_cmd_buff_rdy__Fv(void)
{
    unsigned char line[17]; /* a count byte, then the characters */
    unsigned char i;

    if (Buffer_memory.cmdCount ? 1 : 0) {
        DTE_INAC_TIM = 0;
        for (i = 0; i < Buffer_memory.cmdCount; i++)
            line[i + 1] = Buffer_memory.cmd[i];
        line[0] = Buffer_memory.cmdCount;
        for (i = 1; i <= line[0]; i++) {
            _parity_adjust__FPUc(&line[i]);
            _TCI_dte_rx_cmd_byte__FUc(line[i]);
        }
        _GenerateIRQ__FUs(8);
    }
}

void _save_rate__FUc(unsigned char baud)
{
    unsigned char *rate;
    volatile SccMem *mem;

    _TCI_got_format__FUcT1(baud, format_of_AT);
    mem = &Buffer_memory;
    rate = &RATE_SHADDOW;
    *rate = mem->baud;
    mem->speed = *rate;
    _GenerateIRQ__FUs(0x800);
}

void _save_LCR__Fv(void)
{
    volatile SccMem *mem = &Buffer_memory;

    if ((mem->lcr & 0x40) == (LCR_SHADDOW & 0x40))
        _get_format_from_PC__Fv();
    else if (!(mem->mode & 2))
        _check_break_rx_from_PC__Fv();
    LCR_SHADDOW = mem->lcr;
}

#define FORMAT_7BITS 8
#define FORMAT_7EVEN 12
#define FORMAT_7ODD 13
#define FORMAT_8BITS 16

/* 7 bits with mark parity gives FORMAT_7BITS; with space parity, FORMAT_8BITS */
void _get_format_from_PC__Fv(void)
{
    unsigned char format = FORMAT_8BITS;
    unsigned char lcr = Buffer_memory.lcr;

    if (!(lcr & 0x01) && (lcr & 0x02)) {
        if (!(lcr & 0x20) && (lcr & 0x08)) {
            if (lcr & 0x10)
                format = FORMAT_7EVEN;
            else
                format = FORMAT_7ODD;
        } else if (!(lcr & 0x08) || !(lcr & 0x10)) {
            format = FORMAT_7BITS;
        }
    }
    if (format != format_of_AT)
        _TCI_got_format__FUcT1(Buffer_memory.baud, format);
}

void _check_break_rx_from_PC__Fv(void)
{
    if (Buffer_memory.lcr & 0x40) {
        _vxd_stop_esc_code__Fv();
        DTE_INAC_TIM = 0;
        if (!(BREAK_FLAGS & 0x01)) {
            BREAK_FLAGS |= 0x01;
            DTE_BRK_LEN = 0;
            BREAK_FLAGS &= ~0x10;
        }
    } else if ((BREAK_FLAGS & 0x01) == 0x01) {
        BREAK_FLAGS |= 0x10;
        _break_check__Fv();
    }
}

void _save_MCR__Fv(void)
{
    volatile SccMem *mem = &Buffer_memory;

    if ((mem->mcr & 0x80) != (MCR_SHADDOW & 0x80) && (mem->mcr & 0x80) && !(MD_INT_MASK_MCR & 0x80))
        _vxd_prog_esc_code__Fv();
    MCR_SHADDOW = mem->mcr;
}

/* counts the escape characters of +++ and starts the guard time after the third */
void _escape_code__Fv(void)
{
    unsigned long now;
    unsigned char limit;
    unsigned char last;

    if (now = TIM_10MS, BMR(21) & 0x01) {
        limit = ESC_TOUT + dte_S12 * 2;
        if (limit > now) {
            ESC_TOUT = now;
            return;
        }
        if (limit <= now)
            BMR(21) &= ~0x01;
    }
    if (BMR(21) & 0x02) {
        volatile Packet *p;
        unsigned short len = (p = &Buffer_memory.rx[dte_rx_write])->length;

        last = p->data[len - 1];
        if (_TIES_validation__FUc(last))
            return;
        if (!_TIES_validation__FUc(last)) {
            BMR(14) &= ~0x03;
            BMR(21) &= ~0x1f;
            BMR(14) |= 0x01;
            return;
        }
    }
    if (BMR(14) & 0x02) {
        if (BMR(21) & 0x08) {
            _reset_esc_seq__Fv();
            return;
        }
        ESC_TOUT = TIM_10MS;
        BMR(21) |= 0x1c;
    } else if (BMR(14) & 0x01) {
        BMR(14) |= 0x02;
    } else {
        BMR(14) |= 0x01;
    }
}

void _reset_esc_seq__Fv(void)
{
    BMR(21) &= ~0x10;
    _vxd_stop_esc_code__Fv();
    BMR(21) |= 0x01;
    ESC_TOUT = TIM_10MS;
}
