/* modem.lib data_tst.obj: the AT&T command's loopback tests, local analog and remote digital, and their report. */
extern unsigned char BMRregisters[33];
extern unsigned char Sregisters[80];
extern unsigned char line_monitor_phase;
extern unsigned char test_phase;
extern unsigned long WAIT_TIM;
extern unsigned long TIM_10MS;
extern unsigned long S18_timer;
extern unsigned char anl_phase;
extern unsigned long test_timer;
extern unsigned short error_cnt;
extern unsigned char rdl_phase;
extern unsigned char end_test_phase;
extern unsigned char cmd_parameter_buffer[30];

void _reset_test_vars__Fv(void);
unsigned char _dp_monitor_remote_rdl__Fv(void);
void _dce_ignore_rx_async_data__Fc(char);
void _dce_clr_rx_buff__Fv(void);
void _target_local_digital_loop__Fc(char);
void _dte_set_tst__Fc(char);
void _dce_clr_tx_buff__Fv(void);
void _set_on_line_cmd__Fv(void);
void _dp_enter_local_analog_loop__Fv(void);
void _setup_timer__FPUlUl(unsigned long *, unsigned long);
char _dp_monitor_local_analog_loop__FPUs(unsigned short *);
void _dp_enter_self_test__Fv(void);
void _update_dce_speed__Fv(void);
void _prepare_link__Fv(void);
char _timer_expired__FUl(unsigned long);
void _data_tst_error__Fv(void);
unsigned char _dce_tx_buff_empty__Fv(void);
void _send_coded_message__FUcPc(unsigned char, const char *);
void _set_command_mode__Fv(void);
void _dp_enter_remote_digital_loop__Fv(void);
unsigned char _dp_monitor_rdl_response__FPUs(unsigned short *);
void _connect__Fv(void);
void _set_dte_for_message__Fv(void);
void _send_cr_lf__Fv(void);
void _go_off_line__Fv(void);
void _cmd_HALT__Fv(void);
void _dp_stop_remote_digital_loop__Fv(void);
void _convert_value_to_ascii__FUlUcT2Pc(unsigned long, unsigned char, unsigned char, char *);
void _send_message__FPc(const char *);
void _vxd_dte_clr_tx_buff__Fv(void);

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define SREG(n) (*(unsigned char *)(Sregisters + (n)))

/* test_phase */
#define T_CLEAR 0
#define T_NONE 1
#define T_PEER 2 /* the peer loops through us */
#define T_RUNNING 3
#define T_ANALOG 4
#define T_DIGITAL 5
#define T_REPORT 6

void _data_test_manager__Fv(void)
{
    unsigned short state;
    unsigned char keep;
    char text[10];

    if (line_monitor_phase > 3)
        return;
    switch (test_phase) {
    case T_CLEAR:
        _reset_test_vars__Fv();
        break;
    case T_NONE:
        /* on line without error control, S23 bit 0 lets the peer start a loop */
        if ((BMR(6) & 0x06) && (SREG(23) & 0x01) && !(BMR(29) & 0x20) && !(BMR(27) & 0x80)) {
            state = _dp_monitor_remote_rdl__Fv();
            if (state != 0) {
                if (state == 1) {
                    WAIT_TIM = TIM_10MS + 10;
                    _dce_ignore_rx_async_data__Fc(1);
                    _dce_clr_rx_buff__Fv();
                } else {
                    SREG(16) = 0x08;
                    _target_local_digital_loop__Fc(1);
                    BMR(12) |= 0x01;
                    BMR(3) |= 0x08;
                    _dte_set_tst__Fc(0);
                    test_phase = T_PEER;
                }
            }
        }
        break;
    case T_PEER:
        if (_dp_monitor_remote_rdl__Fv() == 0) {
            WAIT_TIM = TIM_10MS + 100;
            _dce_ignore_rx_async_data__Fc(1);
            _target_local_digital_loop__Fc(0);
            line_monitor_phase = 0;
            _dce_clr_rx_buff__Fv();
            _dce_clr_tx_buff__Fv();
            _reset_test_vars__Fv();
        }
        break;
    case T_RUNNING:
        if (SREG(18) && S18_timer < TIM_10MS) {
            BMR(12) |= 0x20;
            _set_on_line_cmd__Fv();
            test_phase = T_REPORT;
        }
        break;
    case T_ANALOG:
        switch (anl_phase) {
        case 0:
            BMR(7) &= ~0x08;
            SREG(14) |= 0x80;
            BMR(9) |= 0x80;
            BMR(6) = (BMR(6) & 0xf8) | 0x09;
            _dp_enter_local_analog_loop__Fv();
            _setup_timer__FPUlUl(&test_timer, 2000);
            anl_phase = 1;
            break;
        case 1:
            if (_dp_monitor_local_analog_loop__FPUs(&error_cnt)) {
                BMR(3) |= 0x08;
                BMR(3) |= 0x40;
                _dte_set_tst__Fc(0);
                WAIT_TIM = TIM_10MS + 25;
                _dce_ignore_rx_async_data__Fc(1);
                if (SREG(16) == 0x40) {
                    BMR(3) |= 0x20;
                    _dp_enter_self_test__Fv();
                }
                S18_timer = (SREG(18) * 100) + TIM_10MS;
                _update_dce_speed__Fv();
                if (!(SREG(27) & 0x03) && (SREG(36) & 0x0c))
                    _dce_ignore_rx_async_data__Fc(0);
                _prepare_link__Fv();
                test_phase = T_RUNNING;
            } else if (_timer_expired__FUl(test_timer) || (BMR(7) & 0x08)) {
                _data_tst_error__Fv();
            }
            break;
        }
        break;
    case T_DIGITAL:
        switch (rdl_phase) {
        case 0:
            /* with V.42 up, a TEST frame replaces the remote digital loop */
            if (BMR(27) & 0x80) {
                _dte_set_tst__Fc(0);
                BMR(24) &= 0x3f;
                BMR(27) |= 0x04;
                _setup_timer__FPUlUl(&test_timer, 400);
                rdl_phase = 3;
            } else {
                rdl_phase = 4;
            }
            break;
        case 1: /* nothing selects phase 1, and only phase 1 selects phase 2 */
            if (_timer_expired__FUl(test_timer)) {
                _data_tst_error__Fv();
            } else if (!(BMR(29) & 0x20) && (char)_dce_tx_buff_empty__Fv()) {
                _setup_timer__FPUlUl(&test_timer, 10);
                rdl_phase = 2;
            }
            break;
        case 2:
            if (_timer_expired__FUl(test_timer))
                rdl_phase = 4;
            break;
        case 3:
            if (_timer_expired__FUl(test_timer) || (BMR(24) & 0xc0)) {
                if (BMR(24) & 0x80)
                    _send_coded_message__FUcPc(98, 0);
                else
                    _send_coded_message__FUcPc(97, 0);
                _reset_test_vars__Fv();
                _send_coded_message__FUcPc(0, 0);
                _set_command_mode__Fv();
            }
            break;
        case 4:
            _dce_ignore_rx_async_data__Fc(1);
            BMR(3) &= ~0xe8;
            BMR(12) &= 0xde;
            _dp_enter_remote_digital_loop__Fv();
            _setup_timer__FPUlUl(&WAIT_TIM, 400);
            _setup_timer__FPUlUl(&test_timer, 400);
            rdl_phase = 5;
            break;
        case 5:
            if (_dp_monitor_rdl_response__FPUs(&error_cnt)) {
                _dce_clr_rx_buff__Fv();
                BMR(3) |= 0x80;
                BMR(3) |= 0x08;
                _dte_set_tst__Fc(0);
                line_monitor_phase = 0;
                _setup_timer__FPUlUl(&test_timer, 100);
                rdl_phase = 6;
            } else if (_timer_expired__FUl(test_timer)) {
                _dce_clr_rx_buff__Fv();
                _reset_test_vars__Fv();
                _send_coded_message__FUcPc(4, 0);
                BMR(6) &= ~0x40;
                _set_command_mode__Fv();
            }
            break;
        case 6:
            if (_timer_expired__FUl(test_timer)) {
                S18_timer = (SREG(18) * 100) + TIM_10MS;
                if (SREG(16) == 0x20) {
                    BMR(3) |= 0x20;
                    _dp_enter_self_test__Fv();
                }
                _connect__Fv();
                _dce_ignore_rx_async_data__Fc(0);
                test_phase = T_RUNNING;
            }
            break;
        }
        break;
    case T_REPORT:
        switch (end_test_phase) {
        case 0:
            _set_dte_for_message__Fv();
            if (BMR(12) & 0x20)
                _send_cr_lf__Fv();
            if (BMR(3) & 0x40) {
                _dp_monitor_local_analog_loop__FPUs(&error_cnt);
                keep = BMR(3);
                _go_off_line__Fv();
                BMR(3) = keep;
                cmd_parameter_buffer[0] = 2;
                _cmd_HALT__Fv();
            } else {
                WAIT_TIM = TIM_10MS + 100;
                _dce_ignore_rx_async_data__Fc(1);
                line_monitor_phase = 0;
                if (BMR(3) & 0x80) {
                    _dp_monitor_rdl_response__FPUs(&error_cnt);
                    _dp_stop_remote_digital_loop__Fv();
                    end_test_phase = 2;
                    break;
                } else {
                    _target_local_digital_loop__Fc(0);
                }
            }
            /* fall through */
        case 1:
            if (BMR(3) & 0x20) {
                _send_cr_lf__Fv();
                _send_cr_lf__Fv();
                if (error_cnt > 255)
                    error_cnt = 255;
                _convert_value_to_ascii__FUlUcT2Pc(error_cnt, 10, 3, text);
                _send_message__FPc(text);
            }
            _reset_test_vars__Fv();
            _send_coded_message__FUcPc(0, 0);
            BMR(6) &= ~0x40;
            _set_command_mode__Fv();
            break;
        case 2:
            if (!_dp_monitor_rdl_response__FPUs(&state)) {
                _dce_clr_rx_buff__Fv();
                _vxd_dte_clr_tx_buff__Fv();
                end_test_phase = 1;
            }
            break;
        }
        break;
    }
}

void _data_tst_error__Fv(void)
{
    _reset_test_vars__Fv();
    _go_off_line__Fv();
    _send_coded_message__FUcPc(3, 0);
    _set_command_mode__Fv();
}

void _reset_test_vars__Fv(void)
{
    _dte_set_tst__Fc(1);
    SREG(16) = 0;
    test_phase = T_NONE;
    rdl_phase = 0;
    anl_phase = 0;
    end_test_phase = 0;
    BMR(3) &= ~0xe8;
    BMR(12) &= 0xde;
}
