/* modem.lib scm_main.obj: the controller's main loop and its phase machine. */
extern unsigned char BMRregisters[33];
extern unsigned char scm_main_phase;
extern unsigned char STATUS_BITS;
extern unsigned short DTE_INAC_TIM;
extern unsigned short DCE_INAC_TIM;
extern unsigned char fhud_failed;
extern unsigned long fhud_timer;
extern unsigned long data_pass_timer;
extern unsigned char cmd_parameter_buffer[30];
extern unsigned short TM_CNT;
extern unsigned char reason_code;
extern unsigned char user_code;
extern unsigned char Sregisters[];
extern unsigned char line_monitor_phase;
extern unsigned char no_connection_yet;

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define SREG(n) (*(unsigned char *)(Sregisters + (n)))

void _cmd_DIAG__Fv(void);
void _cmd_HALT__Fv(void);
void _ec_estab__Fv(void);
char _common_job_in_data_mode__Fv(void);
void _normal_data_mode__Fv(void);
void _v42__Fv(void);
void _v42bis__Fc(char tx);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);
void _ini_link__Fv(void);
void _TCI_sw_reset__Fv(void);
void _maintain__FUc(unsigned char online);
void _target_control__FUc(unsigned char on);
unsigned char _target_HwFault__Fv(void);
void _modem_reset__FUc(unsigned char how);
#define RESET_POWER_UP 0xff
void _go_off_line__Fv(void);
void _force_h0_cmd__Fv(void);
void _set_command_mode__Fv(void);
char _vxd_dte_get_rx_data__FPPUcPUs(unsigned char **buf, unsigned short *len);
char _vxd_dte_tx_buff_empty__Fc(char wait);
unsigned char _dce_tx_buff_empty__Fv(void);
void _BL_Reset__Fv(void);

void _scm_main_init__Fv(void);
void _scm_main_core__Fv(void);

const char *pstrDperror = "Problem accessing CardBus modem section.";

void _scm_main__Fv(void)
{
    _scm_main_init__Fv();
    for (;;)
        _scm_main_core__Fv();
}

char _rx_dte_empty__Fv(void)
{
    unsigned char *buf;
    unsigned short len;

    _vxd_dte_get_rx_data__FPPUcPUs(&buf, &len);
    if (len)
        return 0;
    return 1;
}

void _scm_main_init__Fv(void)
{
    no_connection_yet = 1;
    _target_control__FUc(0);
    _cmd_DIAG__Fv();
    fhud_failed = 0;
    _modem_reset__FUc(RESET_POWER_UP);
    _maintain__FUc(0);
    _TCI_sw_reset__Fv();
    _set_command_mode__Fv();
    _BL_Reset__Fv();
}

void _scm_set_PTT_homologation_phase__Fv(void)
{
    BMR(7) &= ~0x08;
    scm_main_phase = 8;
}

void _scm_main_core__Fv(void)
{
    if (_target_HwFault__Fv())
        return;
    _maintain__FUc(1);
    _target_control__FUc(1);
    switch (scm_main_phase) {
    case 0:
        _TCI_sw_reset__Fv();
        break;
    case 1:
        DTE_INAC_TIM = 0;
        DCE_INAC_TIM = 0;
        if (STATUS_BITS & 0x01)
            _ini_link__Fv();
        break;
    case 2:
        if (line_monitor_phase > 3)
            break;
        _ec_estab__Fv();
        break;
    case 3:
        if (!(BMR(27) & 0x80) && !(BMR(29) & 0x20)) {
            _TCI_sw_reset__Fv();
            break;
        }
        if (_rx_dte_empty__Fv() && !TM_CNT) {
            reason_code = 0xff;
            user_code = 0xff;
            if (!(STATUS_BITS & 0x20))
                _setup_timer__FPUlUl(&fhud_timer, 100);
            STATUS_BITS |= 0x20;
        }
        if (_timer_expired__FUl(fhud_timer)) {
            if (!(STATUS_BITS & 0x20))
                fhud_failed = 1;
            _TCI_sw_reset__Fv();
            break;
        }
        /* fall through */
    case 4:
        if (line_monitor_phase > 3)
            break;
        if (STATUS_BITS & 0x08) {
            _force_h0_cmd__Fv();
            DTE_INAC_TIM = 0;
            DCE_INAC_TIM = 0;
            STATUS_BITS &= ~0x08;
        }
        if (_common_job_in_data_mode__Fv())
            break;
        if (BMR(27) & 0x80) {
            if (BMR(29) & 0x80)
                _v42bis__Fc(1);
            _v42__Fv();
            if (BMR(29) & 0x80)
                _v42bis__Fc(0);
        } else if (BMR(29) & 0x20) {
            if (BMR(29) & 0x80) {
                if (BMR(29) & 0x01)
                    _v42bis__Fc(1);
            }
            if (BMR(29) & 0x80) {
                if (BMR(29) & 0x01)
                    _v42bis__Fc(0);
            }
        } else if (!(BMR(28) & 0xc0) && !(SREG(16) & 0x0c)) {
            _normal_data_mode__Fv();
        }
        break;
    case 5:
        if (_timer_expired__FUl(fhud_timer) || _vxd_dte_tx_buff_empty__Fc(1)) {
            if (!_vxd_dte_tx_buff_empty__Fc(1))
                fhud_failed = 1;
            _TCI_sw_reset__Fv();
        } else if (BMR(27) & 0x80) {
            if (BMR(29) & 0x80)
                _v42bis__Fc(1);
            _v42__Fv();
            if (BMR(29) & 0x80)
                _v42bis__Fc(0);
        } else if (BMR(29) & 0x20) {
            if (BMR(29) & 0x80) {
                if (BMR(29) & 0x01) {
                    _v42bis__Fc(1);
                } else {
                    /* kept to match: without this empty else, SHC picks different registers */
                }
            }
            if (BMR(29) & 0x80) {
                if (BMR(29) & 0x01)
                    _v42bis__Fc(0);
            }
        }
        return;
    case 6:
        if ((char)_dce_tx_buff_empty__Fv() || _timer_expired__FUl(data_pass_timer)) {
            if (BMR(28) & 0x20) {
                _setup_timer__FPUlUl(&data_pass_timer, 10);
                scm_main_phase = 7;
            } else if ((BMR(29) & 0x20) && reason_code == 0) {
                BMR(27) = 0;
                BMR(29) = 0;
                STATUS_BITS |= 0x01;
                _ini_link__Fv();
            } else if (STATUS_BITS & 0x20) {
                _TCI_sw_reset__Fv();
            } else {
                cmd_parameter_buffer[0] = 0;
                _cmd_HALT__Fv();
            }
        }
        break;
    case 7:
        if (_timer_expired__FUl(data_pass_timer))
            _TCI_sw_reset__Fv();
        break;
    case 8:
        if (BMR(7) & 0x08)
            _go_off_line__Fv();
        break;
    default:
        scm_main_phase = 0;
        break;
    }
}
