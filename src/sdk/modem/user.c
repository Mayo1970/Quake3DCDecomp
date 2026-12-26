/* modem.lib user.obj: test and error reports to the host, the reset of LAPM state, and the division of
   host_t401 by bps. */
/* the va that goes with vs and vr; v42def.obj names it lapm_va, and va itself is a function */
extern unsigned char lapm_va;
extern unsigned char cmd_response_buffer[8];
extern unsigned short TM_CNT;
extern unsigned char *TM_BUFFER;
extern unsigned char TM_BUFFER_ARRAY[4096];
extern unsigned char RR_BUFFER[4096];
extern unsigned short RR_CNT;
extern unsigned char srej_buffer[1036];
extern unsigned short srej_buff_cntr;
extern unsigned short srej_frame_length;
extern unsigned char vs_srej;
extern unsigned char srej_condition;
extern unsigned char srej_to_send;
extern unsigned char srej_on;
extern unsigned short tm_cnt_temp;
extern unsigned short rm_frame_length;
extern unsigned char ch;
extern unsigned char ns_rx;
extern unsigned char nr_rx;
extern unsigned char vs;
extern unsigned char vr;
extern unsigned char previous_va;
extern unsigned char nrb_tx;
extern unsigned char vrb;
extern unsigned char vsb;
extern unsigned char nsb_tx;
extern unsigned char tx_brk;
extern unsigned char fn;
extern unsigned long timer_t401_max;
extern unsigned long timer_t401_offset;
extern unsigned long timer_t403_offset;
extern unsigned long timer_test_offset;
extern unsigned char timer_t401_run;
extern unsigned char timer_t403_run;
extern unsigned char n400;
extern unsigned char retransmission_count;
extern unsigned char tx_frame_number;
extern unsigned char tx_code_number;
extern unsigned char pf_rx;
extern unsigned char cr_rx;
extern unsigned char pf_tx;
extern unsigned char cr_tx;
extern unsigned char tx_address;
extern unsigned char break_handling_option_s;
extern unsigned char break_handling_option_d;
extern unsigned char break_sequence_number_rx;
extern unsigned char break_length;
extern unsigned char tx_break_length;
extern unsigned char break_option;
extern unsigned char brk_sent;
extern unsigned char destructive;
extern unsigned char break_or_sabme_sent;
extern unsigned char same_nr_as_previous;
extern unsigned char timer_recovery_condition;
extern unsigned char reject_condition;
extern unsigned char remote_busy;
extern unsigned char own_busy;
extern unsigned char break_type;
extern unsigned char ans_org;
extern unsigned char tr_full;
extern unsigned char recover_with_rej;
extern unsigned char xid_sent;
extern unsigned char xid_rec;
extern unsigned char sabme_sent;
extern unsigned char enter_disconnect;
extern unsigned char no_connect_possible;
extern unsigned char disc_sent;
extern unsigned char test_sent;
extern unsigned char remote_is_mma;
extern unsigned char group_length;
extern unsigned char group_identifier;
extern unsigned char parameter_identifier;
extern unsigned char parameter_length;
extern unsigned short n401_tx;
extern unsigned short n401_tx_init;
extern unsigned short n401_rx;
extern unsigned short n401_rx_init;
extern unsigned char win_k_tx;
extern unsigned char win_k_rx;
extern unsigned char win_k_tx_init;
extern unsigned char win_k_rx_init;
extern unsigned char win_k_tx_used;
extern unsigned char hdlc[4];
extern unsigned long connect_timer;
extern unsigned char seq;
extern unsigned char adj_cnt;
extern unsigned char num_adj_obsv;
extern unsigned char countx;
extern unsigned char received_work;
extern unsigned char comp;
extern unsigned char comp_val1;
extern unsigned char comp_val2;
extern unsigned char comp_val2a;
extern unsigned char valid_tx;
extern unsigned char lapm_established;
extern unsigned char bis_accept;
extern unsigned char get_ready;
extern unsigned short p0;
extern unsigned short p0_init;
extern unsigned short p1;
extern unsigned short p1_init;
extern unsigned short p2;
extern unsigned short p2_init;
extern unsigned char crc_init;
extern unsigned char crc;
extern unsigned char s_rej_init;
extern unsigned char s_rej;
extern unsigned char loopb_init;
extern unsigned char loopb;
extern unsigned short tx_max_packet_size;
extern unsigned short test_packet_size;
extern unsigned short dce_in_cntr;
extern unsigned char encryption;
extern unsigned short RxBreakLength[4];
extern unsigned short TxBreakLength[4];
extern unsigned long host_t401;
extern unsigned short bps;

void _cmd_resp_to_host__FUc(unsigned char);

#define CLEAR(p, count) for (n = (count); n > 0; n--) *p++ = 0

void _remote_err__Fv(void)
{
    _cmd_resp_to_host__FUc(7);
}

void _local_err__Fv(void)
{
    _cmd_resp_to_host__FUc(8);
}

void _test_good__Fv(void)
{
    _cmd_resp_to_host__FUc(11);
}

void _test_bad__FUc(unsigned char why)
{
    if (why == 1)
        cmd_response_buffer[1] = 0x40;
    else if (why == 2)
        cmd_response_buffer[1] = 0x80;
    else
        cmd_response_buffer[1] = 0xc0;
    _cmd_resp_to_host__FUc(12);
}

void _clear_EC_ram__Fv(void)
{
    int n;
    unsigned char *b;
    unsigned short *w;

    /* the transmit, receive and selective reject buffers */
    TM_CNT = 0;
    TM_BUFFER = TM_BUFFER_ARRAY;
    b = TM_BUFFER;
    CLEAR(b, 4096);
    b = RR_BUFFER;
    CLEAR(b, 4096);
    RR_CNT = 0;
    b = srej_buffer;
    CLEAR(b, 1036);
    srej_buff_cntr = 0;
    srej_frame_length = 0;
    vs_srej = 0;
    srej_condition = 0;
    srej_to_send = 0;
    srej_on = 0;

    tm_cnt_temp = 0;
    rm_frame_length = 0;
    ch = 0;
    ns_rx = 0;
    nr_rx = 0;
    lapm_va = 0;
    vs = 0;
    vr = 0;
    previous_va = 0;
    nrb_tx = 0;
    vrb = 0;
    vsb = 0;
    nsb_tx = 0;
    tx_brk = 0;
    fn = 0;

    /* timers and retries */
    timer_t401_max = 0;
    timer_t401_offset = 0;
    timer_t403_offset = 0;
    timer_test_offset = 0;
    timer_t401_run = 0;
    timer_t403_run = 0;
    n400 = 0;
    retransmission_count = 0;

    /* frame headers and break handling */
    tx_frame_number = 0;
    tx_code_number = 0;
    pf_rx = 0;
    cr_rx = 0;
    pf_tx = 0;
    cr_tx = 0;
    tx_address = 0;
    break_handling_option_s = 0;
    break_handling_option_d = 0;
    break_sequence_number_rx = 0;
    break_length = 0;
    tx_break_length = 0;
    break_option = 0;
    brk_sent = 0;
    destructive = 0;
    break_or_sabme_sent = 0;

    /* link conditions */
    same_nr_as_previous = 0;
    timer_recovery_condition = 0;
    reject_condition = 0;
    remote_busy = 0;
    own_busy = 0;
    break_type = 0;
    ans_org = 0;
    tr_full = 0;
    recover_with_rej = 0;
    xid_sent = 0;
    xid_rec = 0;
    sabme_sent = 0;
    enter_disconnect = 0;
    no_connect_possible = 0;
    disc_sent = 0;
    test_sent = 0;
    remote_is_mma = 0;

    /* XID negotiation, then the remaining connection state */
    group_length = 0;
    group_identifier = 0;
    parameter_identifier = 0;
    parameter_length = 0;
    n401_tx = 0;
    n401_tx_init = 0;
    n401_rx = 0;
    n401_rx_init = 0;
    win_k_tx = 0;
    win_k_rx = 0;
    win_k_tx_init = 0;
    win_k_rx_init = 0;
    win_k_tx_used = 0;
    b = hdlc;
    CLEAR(b, 4U);
    connect_timer = 0;
    seq = 0;
    adj_cnt = 0;
    num_adj_obsv = 0;
    countx = 0;
    received_work = 0;
    comp = 0;
    comp_val1 = 0;
    comp_val2 = 0;
    comp_val2a = 0;
    valid_tx = 0;
    lapm_established = 0;
    bis_accept = 0;
    get_ready = 0;
    p0 = 0;
    p0_init = 0;
    p1 = 0;
    p1_init = 0;
    p2 = 0;
    p2_init = 0;
    crc_init = 0;
    crc = 0;
    s_rej_init = 0;
    s_rej = 0;
    loopb_init = 0;
    loopb = 0;
    tx_max_packet_size = 0;
    test_packet_size = 0;
    dce_in_cntr = 0;
    encryption = 0;

    /* queued breaks */
    w = RxBreakLength;
    CLEAR(w, 4);
    w = TxBreakLength;
    CLEAR(w, 4);
}

void _divide_t401__Fv(void)
{
    host_t401 /= bps;
}
