/* modem.lib ecdcutil.obj: 10 ms timers and the link setup helpers of the error control layer. */
extern unsigned char BMRregisters[33];
extern unsigned char OISregisters[29];
extern unsigned char scm_main_phase;
extern unsigned short REQ_LINK;
extern unsigned char STATUS_BITS;
extern unsigned long TIM_10MS;
extern unsigned char Last_BMR27;
extern unsigned char Last_BMR29;
extern unsigned char ec_estab_phase;
extern unsigned char bit_oriented_mode;
extern unsigned char crc;
extern unsigned char encryption;

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define OIS(n) (*(unsigned char *)(OISregisters + (n)))

/* _configure_dce types that it passes on as type 0, async, with format 0xff or 0xfe and flow and brk 0 */
#define DCE_ASYNC_FORMAT_FF 100
#define DCE_ASYNC_FORMAT_FE 101

void _cmd_resp_to_host__FUc(unsigned char code);
void _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(unsigned char type, unsigned char speed,
    unsigned char format, unsigned char flow, unsigned char xon, unsigned char xoff,
    unsigned char esc, unsigned char esc2, unsigned char brk);
unsigned char _dte_speed_restriction__FUc(unsigned char speed);
void _TCI_sw_reset__Fv(void);
void _dce_set_interface__FUcT1T1T1T1T1T1(unsigned char type, unsigned char speed,
    unsigned char format, unsigned char flow, unsigned char xon, unsigned char xoff, unsigned char brk);
unsigned long _osifGet10msCount__Fv(void);

char _timer_expired__FUl(unsigned long when);
void _link_made__Fv(void);
void _re_configure_dce__Fv(void);
void _configure_dce__FUc(unsigned char type);
void _configure_dte__FUc(unsigned char type);

void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks)
{
    _timer_expired__FUl(0);
    *when = TIM_10MS + ticks;
}

char _timer_expired__FUl(unsigned long when)
{
    TIM_10MS = _osifGet10msCount__Fv();
    return when <= TIM_10MS;
}

void _utilStartMeasurementTimer__FPUl(unsigned long *start)
{
    *start = TIM_10MS;
}

unsigned long _utilReadMeasurementTimer__FUl(unsigned long start)
{
    start = TIM_10MS - start;
    return start;
}

void _ini_link__Fv(void)
{
    unsigned char m;

    if (STATUS_BITS & 0x20) {
        STATUS_BITS &= ~0x20;
        _link_made__Fv();
    } else if (!(REQ_LINK & 0x717)) {
        _TCI_sw_reset__Fv();
    } else if (STATUS_BITS & 0x10) {
        m = OIS(0) & 0x0f;
        if (m == 2 || m == 4 || m == 5) {
            STATUS_BITS &= ~0x10;
            _TCI_sw_reset__Fv();
        } else {
            _configure_dce__FUc(0);
            _link_made__Fv();
        }
    } else if ((REQ_LINK & 0x80) || (!(REQ_LINK & 0x40) && (OIS(9) & 0x20))) {
        ec_estab_phase = 0;
        scm_main_phase = 2;
    } else {
        if (REQ_LINK & 0x10) {
            if (OIS(6) & 0x40)
                BMR(28) |= 0x40;
            else
                BMR(28) |= 0x80;
        }
        _link_made__Fv();
    }
}

void _link_made__Fv(void)
{
    BMR(29) &= ~0x10;
    if ((OIS(11) & 0x10) && (!(BMR(27) & 0x80) || !(BMR(29) & 0x80) || !encryption))
        STATUS_BITS |= 0x20;
    BMR(27) &= ~8;
    STATUS_BITS |= 0x02;
    STATUS_BITS &= ~0x01;
    if (!(BMR(29) & 0x40))
        _re_configure_dce__Fv();
    REQ_LINK &= 0x71;
    scm_main_phase = 4;
    Last_BMR27 = BMR(27);
    Last_BMR29 = BMR(29);
    if (!(BMR(26) & 0x20))
        _cmd_resp_to_host__FUc(5);
}

void _re_configure_dce__Fv(void)
{
    if (BMR(27) & 0x80) {
        if (crc)
            _configure_dce__FUc(9);
        else
            _configure_dce__FUc(8);
    } else if (BMR(29) & 0x20) {
        if (bit_oriented_mode)
            _configure_dce__FUc(8);
        else
            _configure_dce__FUc(DCE_ASYNC_FORMAT_FE);
    } else if (BMR(28) & 0x40) {
        _configure_dce__FUc(3);
    } else if (BMR(28) & 0x80) {
        if (OIS(6) & 0x80)
            _configure_dce__FUc(2);
        else
            _configure_dce__FUc(1);
    } else {
        _configure_dce__FUc(0);
    }
}

void _configure_dce__FUc(unsigned char type)
{
    unsigned char speed = OIS(28);
    unsigned char format;
    unsigned char flow;
    unsigned char brk;

    if (type == 0) {
        format = 16;
        flow = 0;
        if ((OIS(11) & 0x40) && !(BMR(29) & 0x10)) {
            if (OIS(11) & 0x80)
                flow = 4;
            else
                flow = 2;
        }
        if (OIS(1) & 4)
            brk = 1;
        else
            brk = 0;
    } else {
        if (type == DCE_ASYNC_FORMAT_FE) {
            type = 0;
            format = 0xfe;
        } else if (type == DCE_ASYNC_FORMAT_FF) {
            type = 0;
            format = 0xff;
        } else {
            format = OIS(6) & 0x18;
        }
        flow = 0;
        brk = 0;
    }
    _dce_set_interface__FUcT1T1T1T1T1T1(type, speed, format, flow, OIS(14) & 0x7f, OIS(15) & 0x7f, brk);
}

void _re_configure_dte__Fv(void)
{
    if (!(STATUS_BITS & 4)) {
        if (BMR(28) & 0x40) {
            _configure_dte__FUc(3);
        } else if (BMR(28) & 0x80) {
            if (OIS(6) & 0x80)
                _configure_dte__FUc(2);
            else
                _configure_dte__FUc(1);
        } else {
            _configure_dte__FUc(0);
        }
    }
}

void _configure_dte__FUc(unsigned char type)
{
    unsigned char speed = OIS(28);
    unsigned char format;
    unsigned char flow;
    unsigned char brk;

    if (!speed)
        speed = 2;
    if (type == 0) {
        if (!(OIS(25) & 0x10))
            speed = OIS(27);
        format = OIS(6) & 0x3f;
        /* 0xa0, 0xc0 and 0xe0 leave flow unset, as in the SDK */
        switch (OIS(5) & 0xe0) {
        case 0:
            flow = 0;
            break;
        case 0x20:
            if (OIS(11) & 0x80)
                flow = 4;
            else
                flow = 2;
            break;
        case 0x40:
            flow = 5;
            break;
        case 0x60:
            flow = 1;
            break;
        case 0x80:
            flow = 3;
            break;
        }
        if (OIS(1) & 4)
            brk = 1;
        else
            brk = 0;
    } else {
        format = OIS(6) & 0x18;
        if (type == 7 && (OIS(4) & 0x80))
            flow = 5;
        else
            flow = 0;
        brk = 0;
    }
    _vxd_dte_set_interface__FUcT1T1T1T1T1T1T1T1(type, _dte_speed_restriction__FUc(speed), format, flow,
        OIS(16), OIS(17), OIS(12), OIS(13), brk);
}
