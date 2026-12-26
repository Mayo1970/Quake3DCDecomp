/* modem.lib tci_ecdc.obj: breaks, escapes, reset and the 10 ms tick between the AT layer and error control. */
extern unsigned char BMRregisters[33];
extern unsigned char OISregisters[29];
extern unsigned char scm_main_phase;
extern unsigned short REQ_LINK;
extern unsigned char STATUS_BITS;
extern unsigned short DTE_INAC_TIM;
extern unsigned short DCE_INAC_TIM;
extern unsigned char prsc_1;
extern unsigned short TxBreakLength[4];

/* the SDK reads and writes the BMR registers through a volatile byte pointer */
#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define OIS(n) (*(unsigned char *)(OISregisters + (n)))

#define LONG_BREAK 160U /* 1.6 s in 10 ms units */

void _cmd_resp_to_host__FUc(unsigned char code);
void _cmd_HALT__Fv(void);
void _configure_dce__FUc(unsigned char mode);
void _configure_dte__FUc(unsigned char mode);
void _vxd_dte_clr_rx_buff__Fv(void);
void _vxd_dte_clr_tx_buff__Fv(void);
char _vxd_dte_tx_brk__FUsUc(unsigned short len, unsigned char expedited);
void _dce_clr_rx_buff__Fv(void);
void _dce_clr_tx_buff__Fv(void);
unsigned char _dce_tx_brk__FUsUc(unsigned short len, unsigned char expedited);

#pragma inline(FlushAll)
static void FlushAll(void)
{
    _vxd_dte_clr_rx_buff__Fv();
    _vxd_dte_clr_tx_buff__Fv();
    _dce_clr_rx_buff__Fv();
    _dce_clr_tx_buff__Fv();
}

void _TCI_dce_brk_rx__FUs(unsigned short len)
{
    if (!(BMR(27) & 0x80) && !(BMR(29) & 0x30) && !(BMR(28) & 0x80)) {
        _cmd_resp_to_host__FUc(18);
        if (!(OIS(1) & 6))
            FlushAll();
        /* a long break hangs up when OIS 25 asks for it */
        if (len >= LONG_BREAK && (OIS(25) & 0x40)) {
            _cmd_HALT__Fv();
        } else {
            if (!(OIS(1) & 8))
                len = 30;
            _vxd_dte_tx_brk__FUsUc(len, (OIS(1) & 4) ? 1 : 0);
        }
    }
}

void _TCI_dte_brk_rx__FUs(unsigned short len)
{
    unsigned char i;

    if (!(OIS(1) & 1)) {
        _cmd_resp_to_host__FUc(17);
        return;
    }
    if (!(OIS(1) & 8))
        len = 30;
    if (!(BMR(27) & 0x80) && !(BMR(29) & 0x20) && !(BMR(28) & 0x80)) {
        if (!(OIS(1) & 6))
            FlushAll();
        _dce_tx_brk__FUsUc(len, (OIS(1) & 4) ? 1 : 0);
    } else {
        /* queue it for error control; drop it when all four slots are full */
        for (i = 0; TxBreakLength[i]; i++) {
            if (i == 3)
                return;
        }
        TxBreakLength[i] = len;
        BMR(25) |= 8;
        /* inferred: this dead load makes SHC assign r6 and r7 as on the disc */
        if (0)
            i = BMR(25);
    }
}

unsigned short _TCI_get_dte_brk__Fv(void)
{
    unsigned short len = TxBreakLength[0];

    TxBreakLength[0] = TxBreakLength[1];
    TxBreakLength[1] = TxBreakLength[2];
    TxBreakLength[2] = TxBreakLength[3];
    TxBreakLength[3] = 0;
    if (!TxBreakLength[0])
        BMR(25) &= ~8;
    return len;
}

void _TCI_dte_esc_seq_found__Fv(void)
{
    _cmd_resp_to_host__FUc(16);
}

void _TCI_sw_reset__Fv(void)
{
    unsigned char *status;

    REQ_LINK = 0;
    /* the store through a pointer gives the disc's register choice */
    status = &STATUS_BITS;
    *status = 4;
    BMR(28) &= 0x10;
    BMR(27) = 0;
    BMR(29) = 0;
    _configure_dte__FUc(7);
    _configure_dce__FUc(7);
    scm_main_phase = 1;
    FlushAll();
    _cmd_resp_to_host__FUc(6);
}

void _TCI_timer_10ms__Fv(void)
{
    int mins;

    if (++prsc_1 >= 100) {
        prsc_1 = 0;
        if (STATUS_BITS & 4) {
            DTE_INAC_TIM = 0;
        } else {
            DTE_INAC_TIM++;
            mins = OIS(4) & ~0x80;
            if (mins && mins * 60 <= DTE_INAC_TIM)
                STATUS_BITS |= 8;
        }
        DCE_INAC_TIM++;
        mins = OIS(3) & 7;
        if (mins && mins * 60 <= DCE_INAC_TIM)
            STATUS_BITS |= 8;
    }
}
