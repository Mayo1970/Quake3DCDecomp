/* modem.lib data_mod.obj: byte pump between the host and the line while online. */
extern unsigned char BMRregisters[];
extern unsigned char scm_main_phase;
extern unsigned char STATUS_BITS;
extern unsigned long data_pass_timer;

#define MAX_DRAIN_TICKS 100 /* one second; a tick is 10 ms */

char _vxd_dte_get_rx_data__FPPUcPUs(unsigned char **buf, unsigned short *len);
void _vxd_dte_rx_data_done__Fv(void);
unsigned short _vxd_dte_set_tx_data__FPPUc(unsigned char **buf);
void _vxd_dte_tx_data_done__FUs(unsigned short len);
unsigned char _dce_get_rx_data__FPPUcPUs(unsigned char **buf, unsigned short *len);
void _dce_rx_data_done__Fv(void);
unsigned short _dce_set_tx_data__FPPUc(unsigned char **buf);
void _dce_tx_data_done__FUsc(unsigned short len, char flush);
void _setup_timer__FPUlUl(unsigned long *timer, unsigned long ticks);
void _ini_link__Fv(void);

char _common_job_in_data_mode__Fv(void)
{
    if (STATUS_BITS & 1) {
        _ini_link__Fv();
        return 1;
    }
    if (BMRregisters[27] & 2) {
        _setup_timer__FPUlUl(&data_pass_timer, MAX_DRAIN_TICKS);
        scm_main_phase = 6;
        return 1;
    }
    return 0;
}

void _normal_data_mode__Fv(void)
{
    unsigned char *src;
    unsigned char *dst;
    unsigned short n;
    unsigned short count;

    _vxd_dte_get_rx_data__FPPUcPUs(&src, &n);
    if (n) {
        if (_dce_set_tx_data__FPPUc(&dst) >= n) {
            count = n;
            while (count--)
                *dst++ = *src++;
            _dce_tx_data_done__FUsc(n, 1);
            _vxd_dte_rx_data_done__Fv();
        }
    }
    _dce_get_rx_data__FPPUcPUs(&src, &n);
    if (n) {
        if (_vxd_dte_set_tx_data__FPPUc(&dst) >= n) {
            count = n;
            while (count--)
                *dst++ = *src++;
            _vxd_dte_tx_data_done__FUs(n);
            _dce_rx_data_done__Fv();
        }
    }
}
