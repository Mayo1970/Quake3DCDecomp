/* modem.lib v42.obj: V.42 error control (LAPM): frames, windows, XID negotiation, selective reject and breaks. */
struct EcdcStatistics {
    unsigned long ratio;
    unsigned short sent, received, resent, rejectsSent, timeouts, rejectsReceived;
    unsigned long linkEnd;
};

/* the ring pointer; the poll for terminal data also dumps a length here */
union lapm_receive_scratch {
    unsigned char *p;
    unsigned short len;
};

/* V(A); v42def.obj calls it lapm_va because the plain name, va, belongs to a function */
extern unsigned char lapm_va;
extern unsigned char BMRregisters[33];
extern unsigned char OISregisters[29];
extern unsigned char tx_frame_number;
extern unsigned char tx_code_number;
extern unsigned char cr_tx;
extern unsigned char pf_tx;
extern unsigned char ans_org;
extern unsigned char timer_recovery_condition;
extern unsigned long timer_t401_offset;
extern unsigned long TIM_10MS;
extern unsigned char lapm_established;
extern unsigned char bis_accept;
extern unsigned short p0;
extern unsigned char *dce_in_pntr;
extern unsigned short dce_in_cntr;
extern unsigned char enter_disconnect;
extern unsigned char fn;
extern unsigned char overflow_cnt;
extern unsigned char *pwork0;
extern unsigned char overflow_buffer[28];
extern unsigned char overflow_read;
extern unsigned char tr_full;
extern unsigned char destructive;
extern unsigned short RR_CNT;
extern unsigned char own_busy;
extern unsigned char srej_condition;
extern unsigned short srej_buff_cntr;
extern unsigned char recover_with_rej;
extern unsigned char reject_condition;
extern unsigned char break_option;
extern unsigned char break_or_sabme_sent;
extern unsigned short TM_CNT;
extern unsigned char nsb_tx;
extern unsigned char vsb;
extern unsigned char tx_break_length;
extern unsigned char tx_brk;
extern unsigned char timer_t403_run;
extern unsigned char vs;
extern unsigned char nr_rx;
extern unsigned char s_rej;
extern unsigned short tm_cnt_temp;
extern unsigned char previous_va;
extern unsigned short *tm_frame_length;
extern unsigned short tm_cnt_shadow;
extern unsigned char *TM_READ;
extern unsigned char *TM_BUFFER;
extern unsigned short *tm_frame_address;
extern unsigned char *TM_TOPP;
extern unsigned char valid_tx;
extern unsigned char win_k_tx_used;
extern unsigned char xid_sent;
extern unsigned char sabme_sent;
extern unsigned char disc_sent;
extern unsigned long timer_t401_max;
extern unsigned char retransmission_count;
extern struct EcdcStatistics StatisticInfo;
extern unsigned char n400;
extern unsigned char STATUS_BITS;
extern unsigned char timer_t401_run;
extern unsigned char srej_to_send;
extern unsigned char xid_rec;
extern unsigned long timer_t403_offset;
extern unsigned char vr;
extern unsigned char remote_busy;
extern unsigned char ns_rx;
extern unsigned char *rm_read_temp;
extern unsigned short rm_frame_length;
extern unsigned char cr_rx;
extern unsigned char pf_rx;
extern unsigned char same_nr_as_previous;
extern union lapm_receive_scratch pwork1;
extern unsigned char *RR_WRITE;
extern unsigned char *RR_TOPP;
extern unsigned char RR_BUFFER[4096];
extern unsigned char win_k_rx;
extern unsigned char no_connect_possible;
extern unsigned char break_type;
extern unsigned char brk_sent;
extern unsigned char break_sequence_number_rx;
extern unsigned char break_handling_option_d;
extern unsigned char break_handling_option_s;
extern unsigned char break_length;
extern unsigned char vrb;
extern unsigned char nrb_tx;
extern unsigned char parameter_identifier;
extern unsigned char parameter_length;
extern unsigned char group_length;
extern unsigned char hdlc[4];
extern unsigned char s_rej_init;
extern unsigned char loopb;
extern unsigned char loopb_init;
extern unsigned char crc;
extern unsigned char crc_init;
extern unsigned short n401_rx;
extern unsigned short n401_rx_init;
extern unsigned short n401_tx;
extern unsigned short n401_tx_init;
extern unsigned short tx_max_packet_size;
extern unsigned char win_k_rx_init;
extern unsigned char win_k_tx;
extern unsigned char win_k_tx_init;
extern unsigned short test_packet_size;
extern unsigned char group_identifier;
extern unsigned short p0_init;
extern unsigned short p1;
extern unsigned short p1_init;
extern unsigned short p2;
extern unsigned short p2_init;
extern unsigned char remote_is_mma;
extern unsigned char encryption;
extern unsigned char key_string[8];
extern unsigned char test_sent;
extern unsigned char vs_srej;
extern unsigned char tx_address;
extern unsigned char ns;
extern unsigned char *tm_read_temp;
extern unsigned char overflow_write;
extern unsigned char ENCRYPT_KEY[8];
extern unsigned char *TM_WRITE;
extern unsigned char TM_BUFFER_ARRAY[4096];
extern unsigned char *tm_shadow_ptr;
extern unsigned char *RR_READ;
extern unsigned char *rr_shadow_ptr;
extern unsigned short rr_cnt_shadow;
extern unsigned short retrans_array[2 * 128];
extern unsigned short comp_in_cntr_bak;
extern unsigned char *srej_buff_read;
extern unsigned char *srej_buff_topp;
extern unsigned char srej_buffer[1036];
extern unsigned short srej_frame_length;
extern unsigned char *srej_buff_write;
extern unsigned long timer_test_offset;
extern unsigned char *RxBreakPointer[4];
extern unsigned short tm_lnt;
extern unsigned short RxBreakLength[4];

void _pass_RR_to_dte__Fv(void);
void _pass_dte_to_TM__Fv(void);
unsigned char _dce_tx_buff_empty__Fv(void);
char _timer_expired__FUl(unsigned long);
void _configure_dce__FUc(unsigned char);
void _transmit_frame__Fv(void);
void _v42_empty_rx__Fv(void);
void _rx_flow_control__Fv(void);
void _break_control__Fv(void);
void _manager__Fv(void);
void _test_manager__Fv(void);
void _tx_flow_control__Fv(void);
void _setup_for_originate__Fv(void);
unsigned char _dce_get_rx_data__FPPUcPUs(unsigned char **, unsigned short *);
unsigned char _decode_command__Fv(void);
void _fn_manager__Fv(void);
void _execute_command__Fv(void);
void _dce_rx_data_done__Fv(void);
unsigned short _dce_set_tx_data__FPPUc(unsigned char **);
void _dce_tx_data_done__FUsc(unsigned short, char);
unsigned char _dce_get_amount_of_frames__Fv(void);
void _pass_srej_buffer__Fv(void);
void _scrap_srej_buff__Fv(void);
unsigned short _TCI_get_dte_brk__Fv(void);
void _establishment_procedure__Fv(void);
void _remote_err__Fv(void);
void _info__Fv(void);
void _rr__Fv(void);
void _rnr__Fv(void);
void _rej__Fv(void);
void _srej__Fv(void);
void _sabme__Fv(void);
void _dm__Fv(void);
void _ui__Fv(void);
void _disc__Fv(void);
void _ua__Fv(void);
void _frmr__Fv(void);
void _xid__Fv(void);
void _test__Fv(void);
void _unid__Fv(void);
void _store_in_srej_buff__Fv(void);
void _reset__Fv(void);
void _cmd_resp_to_host__FUc(unsigned char);
char _vxd_dte_tx_brk__FUsUc(unsigned short, unsigned char);
void _buff_rx_EC_brk__FUs(unsigned short);
void _raz__FUsT1T1(unsigned short, unsigned short, unsigned short);
void _setup_timer__FPUlUl(unsigned long *, unsigned long);
void _test_good__Fv(void);
void _test_bad__FUc(unsigned char);
void _dce_del_info_frms__Fv(void);
void _local_err__Fv(void);
void _tx_information__Fv(void);
void _tx_supervisory__Fv(void);
void _tx_unnumbered__Fv(void);
void _tx_ui__Fv(void);
void _tx_xid__Fv(void);
void _tx_test__Fv(void);
void _re_transmit_srej__Fv(void);
char _vxd_dte_get_rx_data__FPPUcPUs(unsigned char **, unsigned short *);
void _vxd_dte_clr_rx_buff__Fv(void);
void _vxd_dte_clr_tx_buff__Fv(void);
void _cmd_CLEAR_STAT__Fv(void);
unsigned short _vxd_dte_set_tx_data__FPPUc(unsigned char **);
void _vxd_dte_tx_data_done__FUs(unsigned short);
unsigned short _get_EC_brk_length__Fv(void);
void _vxd_dte_rx_data_done__Fv(void);

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define OIS(n) (*(unsigned char *)(OISregisters + (n)))

/* frame kinds, as fn and tx_frame_number hold them */
#define F_NONE 0
#define F_INFO 1
#define F_RR 2
#define F_RNR 3
#define F_REJ 4
#define F_SREJ 5
#define F_SABME 6
#define F_DM 7
#define F_UI 8
#define F_DISC 9
#define F_UA 10
#define F_FRMR 11
#define F_XID 12
#define F_TEST 13
#define F_BAD 14

/* control octets, and the P/F bit of an unnumbered one */
#define C_RR 0x01
#define C_UI 0x03
#define C_RNR 0x05
#define C_REJ 0x09
#define C_SREJ 0x0d
#define C_DM 0x0f
#define C_DISC 0x43
#define C_UA 0x63
#define C_SABME 0x6f
#define C_FRMR 0x87
#define C_XID 0xaf
#define C_TEST 0xe3
#define PF 0x10
#define BREAK_DESTRUCTIVE 0xc0 /* the D and S bits, 0x80 and 0x40 */
#define RR_RESUME 2048 /* bytes in RR_BUFFER below which the peer may send again */

#define QUEUE(kind, ctl) \
    tx_frame_number = kind; \
    tx_code_number = ctl
#define HEAD(cr, pf) \
    cr_tx = cr; \
    pf_tx = pf
/* the disc assigns the pointer twice in one statement; the cast keeps host compilers quiet about it */
#define STEP_BACK(p) (*(char **)&(p) -= 1)
#define NEXT_SEQ(n) (((n) + 1) & 127)
#define ADDRESS(cr) ((((cr) ^ !ans_org) << 1) + 1)
#define RESTART_T401() \
    timer_recovery_condition = 0; \
    timer_t401_offset = TIM_10MS

/* newFcs is 1 once an XID agrees on the 32-bit FCS. The change waits until
   dce's transmit buffer is empty and the newFcsAt timer has expired. */
static char newFcs;
static unsigned long newFcsAt;

void _v42__Fv(void)
{
    if (lapm_established) {
        /* V.42bis moves the data of the directions it compresses */
        if (!bis_accept) {
            _pass_RR_to_dte__Fv();
            if (!(BMR(25) & 0x08))
                _pass_dte_to_TM__Fv();
        } else if (!(p0 & 2)) {
            _pass_RR_to_dte__Fv();
        } else if (!(p0 & 1)) {
            if (!(BMR(25) & 0x08))
                _pass_dte_to_TM__Fv();
        }
        if (newFcs == 1) {
            if ((char)_dce_tx_buff_empty__Fv()) {
                if (!_timer_expired__FUl(newFcsAt))
                    return;
                newFcs = 0;
                _configure_dce__FUc(9);
                _transmit_frame__Fv();
            } else {
                return;
            }
        }
        _v42_empty_rx__Fv();
        if (newFcs == 0) {
            _rx_flow_control__Fv();
            _transmit_frame__Fv();
            _break_control__Fv();
            _transmit_frame__Fv();
            _manager__Fv();
            _transmit_frame__Fv();
            _test_manager__Fv();
            _transmit_frame__Fv();
            _tx_flow_control__Fv();
            tx_frame_number = F_INFO;
            _transmit_frame__Fv();
        }
    } else {
        newFcs = 0;
        newFcsAt = 0;
        lapm_established = 1;
        if (ans_org == 1) {
            _setup_for_originate__Fv();
            _transmit_frame__Fv();
        }
    }
}

void _v42_empty_rx__Fv(void)
{
    /* a nonzero result marks a bad frame that dce has dropped */
    while (_dce_get_rx_data__FPPUcPUs(&dce_in_pntr, &dce_in_cntr)) {
    }
    while (dce_in_cntr && !enter_disconnect) {
        fn = _decode_command__Fv();
        _fn_manager__Fv();
        _transmit_frame__Fv();
        _execute_command__Fv();
        if (newFcs == 0)
            _transmit_frame__Fv();
        _dce_rx_data_done__Fv();
        dce_in_cntr = 0;
        if (!newFcs) {
            do {
            } while (_dce_get_rx_data__FPPUcPUs(&dce_in_pntr, &dce_in_cntr));
        }
    }
}

/* send frames from overflow_buffer until dce refuses one, then set tr_full if data must wait;
   _rx_flow_control clears tr_full */
void _tx_flow_control__Fv(void)
{
    unsigned char n;
    unsigned char len;
    unsigned char busy;

    while (overflow_cnt && _dce_set_tx_data__FPPUc(&pwork0)) {
        n = overflow_buffer[overflow_read++];
        if (overflow_read >= 28)
            overflow_read = 0;
        len = n;
        while (n--) {
            *pwork0++ = overflow_buffer[overflow_read++];
            if (overflow_read >= 28)
                overflow_read = 0;
        }
        overflow_cnt -= len + 1;
        _dce_tx_data_done__FUsc(len, 1);
    }
    if (overflow_cnt)
        tr_full = 1;
    if (destructive)
        tr_full = 1;
    busy = _dce_get_amount_of_frames__Fv();
    if (RR_CNT < 384) {
        if (busy >= 4)
            tr_full = 1;
    } else if (busy >= 1) {
        tr_full = 1;
    }
}

/* clear tr_full; when busy with no selective reject pending, wait until the receive ring is under half full,
   then pass on the frames held in srej_buffer or, if none are held, leave the busy state with an RR or REJ */
void _rx_flow_control__Fv(void)
{
    tx_frame_number = F_NONE;
    tr_full = 0;
    if (own_busy && !srej_condition) {
        if (srej_buff_cntr) {
            if (RR_CNT < RR_RESUME)
                _pass_srej_buffer__Fv();
        } else if (RR_CNT < RR_RESUME) {
            own_busy = 0;
            if (!recover_with_rej || reject_condition) {
                QUEUE(F_RR, C_RR);
                HEAD(1, 0);
                recover_with_rej = 0;
            } else {
                _scrap_srej_buff__Fv();
                reject_condition = 1;
                QUEUE(F_REJ, C_REJ);
                HEAD(1, 0);
                recover_with_rej = 0;
            }
        }
    }
}

/* turn a break from the host into a UI frame */
void _break_control__Fv(void)
{
    break_option = 0;
    if (!break_or_sabme_sent && (BMR(25) & 0x08)) {
        /* an in-sequence break waits until the peer has acknowledged all the data in TM */
        if ((((unsigned char *)&OISregisters)[1] & 0x06) == 0x04 && TM_CNT)
            return;
        break_or_sabme_sent = 1;
        QUEUE(F_UI, C_UI);
        HEAD(1, 0);
        nsb_tx = vsb;
        if (!(OIS(1) & 0x04))
            break_option = 0x40;
        if (!(unsigned short)(OIS(1) & 0x06))
            break_option = BREAK_DESTRUCTIVE;
        if (OIS(11) & 0x20)
            tx_break_length = _TCI_get_dte_brk__Fv();
        else
            tx_break_length = 0;
        tx_brk = 1;
    }
}

/* take N(R) of an information or supervisory frame as the new V(A); an SREJ leaves V(A) alone, and is an error if
   its N(R) is V(S). N(R) outside V(A)..V(S) is an error only without selective reject; with it, N(R) is ignored */
void _fn_manager__Fv(void)
{
    unsigned char sent;
    unsigned char hi;
    unsigned char at;

    if (fn > F_NONE && fn < F_BAD) {
        timer_t403_run = 0;
        if (fn < F_SABME) {
            hi = vs;
            sent = hi;
            if (hi < lapm_va)
                hi += 128;
            if (nr_rx >= lapm_va)
                at = nr_rx;
            else
                at = nr_rx + 128;
            if (at <= hi && at >= lapm_va) {
                if (fn != F_SREJ) {
                    lapm_va = nr_rx;
                } else if (nr_rx == sent) {
                    _establishment_procedure__Fv();
                    BMR(23) |= 0x80;
                    _remote_err__Fv();
                }
            } else if (!s_rej) {
                _establishment_procedure__Fv();
                BMR(23) |= 0x80;
                _remote_err__Fv();
            }
        }
    }
}

/* release acknowledged data and run the timers */
void _manager__Fv(void)
{
    unsigned char hi;

    while (previous_va != lapm_va) {
        tm_cnt_temp -= tm_frame_length[previous_va];
        TM_CNT -= tm_frame_length[previous_va];
        tm_cnt_shadow -= tm_frame_length[previous_va];
        TM_READ = TM_BUFFER + tm_frame_address[previous_va];
        TM_READ += tm_frame_length[previous_va];
        if (TM_READ > TM_TOPP)
            TM_READ = STEP_BACK(TM_READ) - (char *)TM_TOPP + TM_BUFFER;
        tm_frame_length[previous_va] = 0;
        previous_va = NEXT_SEQ(previous_va);
    }
    valid_tx = 0;
    hi = vs;
    if (hi < lapm_va)
        hi += 128;
    if (hi - lapm_va < win_k_tx_used)
        valid_tx = 1;
    if (xid_sent || sabme_sent || disc_sent) {
        /* no answer to a link command: send it again, at most N400 times; n400 == 0 sets no limit */
        if (TIM_10MS - timer_t401_offset > timer_t401_max) {
            timer_t401_offset = TIM_10MS;
            if (!timer_recovery_condition) {
                timer_recovery_condition = 1;
                retransmission_count = 0;
            } else {
                retransmission_count++;
                StatisticInfo.timeouts++;
            }
            if (n400 && retransmission_count >= n400) {
                BMR(27) |= 0x02;
                STATUS_BITS |= 0x10;
                StatisticInfo.linkEnd = 3;
            } else {
                if (xid_sent) {
                    QUEUE(F_XID, C_XID);
                    HEAD(1, 1);
                }
                if (sabme_sent) {
                    QUEUE(F_SABME, C_SABME | PF);
                    HEAD(1, 1);
                }
                if (disc_sent) {
                    QUEUE(F_DISC, C_DISC);
                    HEAD(1, 1);
                }
            }
        }
    } else {
        if (timer_t401_run) {
            timer_t403_run = 0;
            if (TIM_10MS - timer_t401_offset > timer_t401_max) {
                if (!timer_recovery_condition) {
                    srej_to_send = 0;
                    timer_recovery_condition = 1;
                    retransmission_count = 0;
                } else {
                    retransmission_count++;
                    StatisticInfo.timeouts++;
                }
                if (n400 && retransmission_count >= n400) {
                    _establishment_procedure__Fv();
                    BMR(23) |= 0x80;
                    _remote_err__Fv();
                } else {
                    timer_t401_offset = TIM_10MS;
                    if (!own_busy) {
                        QUEUE(F_RR, C_RR);
                        HEAD(1, 1);
                    } else {
                        QUEUE(F_RNR, C_RNR);
                        HEAD(1, 1);
                    }
                }
            }
        } else if (xid_rec) {
            /* a quiet link: poll the peer */
            if (!timer_t403_run) {
                timer_t403_run = 1;
                timer_t403_offset = TIM_10MS;
            } else if (TIM_10MS - timer_t403_offset > timer_t401_max) {
                timer_t403_run = 0;
                srej_to_send = 0;
                retransmission_count = 0;
                timer_recovery_condition = 1;
                timer_t401_offset = TIM_10MS;
                timer_t401_run = 1;
                if (!own_busy) {
                    QUEUE(F_RR, C_RR);
                    HEAD(1, 1);
                } else {
                    QUEUE(F_RNR, C_RNR);
                    HEAD(1, 1);
                }
            }
        }
        if (STATUS_BITS & 0x20) {
            QUEUE(F_DISC, C_DISC);
            HEAD(1, 1);
            RESTART_T401();
        }
    }
}

void _establishment_procedure__Fv(void)
{
    if (!break_or_sabme_sent) {
        QUEUE(F_SABME, C_SABME | PF);
        HEAD(1, 1);
        RESTART_T401();
        destructive = 1;
        break_or_sabme_sent = 1;
    }
}

void _setup_for_originate__Fv(void)
{
    unsigned short i;

    enter_disconnect = 0;
    vs = 0;
    lapm_va = 0;
    vr = 0;
    previous_va = 0;
    remote_busy = 0;
    own_busy = 0;
    tm_frame_address[0] = TM_READ - TM_BUFFER;
    for (i = 0; i <= 127; i++)
        tm_frame_length[i] = 0;
    QUEUE(F_XID, C_XID);
    HEAD(1, 1);
    xid_sent = 1;
    RESTART_T401();
}

void _execute_command__Fv(void)
{
    switch (fn) {
    case F_NONE: break;
    case F_INFO: _info__Fv(); break;
    case F_RR: _rr__Fv(); break;
    case F_RNR: _rnr__Fv(); break;
    case F_REJ: _rej__Fv(); break;
    case F_SREJ: _srej__Fv(); break;
    case F_SABME: _sabme__Fv(); break;
    case F_DM: _dm__Fv(); break;
    case F_UI: _ui__Fv(); break;
    case F_DISC: _disc__Fv(); break;
    case F_UA: _ua__Fv(); break;
    case F_FRMR: _frmr__Fv(); break;
    case F_XID: _xid__Fv(); break;
    case F_TEST: _test__Fv(); break;
    default: _unid__Fv(); break;
    }
}

unsigned char _decode_command__Fv(void)
{
    unsigned char ctl;
    unsigned char seqpf;

    pf_tx = 0;
    if (dce_in_cntr) {
        ns_rx = 0;
        rm_read_temp = dce_in_pntr;
        rm_frame_length = dce_in_cntr;
        cr_rx = (*rm_read_temp & 0x02) > 1;
        cr_rx ^= ans_org;
        if (*rm_read_temp & 0x01) {
            rm_read_temp++;
            rm_frame_length--;
        } else {
            rm_read_temp += 2;
            rm_frame_length -= 2;
        }
        ctl = *rm_read_temp++;
        /* only an XID counts until one has come */
        if (!xid_rec) {
            if (ctl != C_XID && ctl != (C_XID | PF))
                return F_BAD;
        }
        goto kind;
    kind:
        if (!(ctl & 0x01)) {
            seqpf = *rm_read_temp++;
            rm_frame_length -= 2;
            ns_rx = ctl >> 1;
            pf_rx = seqpf & 0x01;
            if (nr_rx != (seqpf >> 1)) {
                same_nr_as_previous = 0;
                nr_rx = seqpf >> 1;
            } else {
                same_nr_as_previous = 1;
            }
            return F_INFO;
        } else if ((ctl & 0x03) == 0x03) {
            pf_rx = ctl & PF;
            pf_rx >>= 4;
            ctl &= ~PF;
            switch (ctl) {
            case C_SABME: return F_SABME;
            case C_DM: return F_DM;
            case C_UI: return F_UI;
            case C_DISC: return F_DISC;
            case C_UA: return F_UA;
            case C_FRMR: return F_FRMR;
            case C_XID: return F_XID;
            case C_TEST: return F_TEST;
            }
        } else {
            seqpf = *rm_read_temp++;
            pf_rx = seqpf & 0x01;
            if (nr_rx != (seqpf >> 1)) {
                nr_rx = seqpf >> 1;
                same_nr_as_previous = 0;
            } else {
                same_nr_as_previous = 1;
            }
            if (ctl == C_SREJ)
                return F_SREJ;
            else if (ctl == C_RNR)
                return F_RNR;
            else if (ctl == C_REJ)
                return F_REJ;
            else if (ctl == C_RR)
                return F_RR;
        }
        return F_BAD;
    }
    return F_NONE;
}

void _info__Fv(void)
{
    unsigned char hi;
    unsigned short i;

    if (destructive) {
        recover_with_rej = 0;
        return;
    }
    if (!own_busy) {
        if (ns_rx == vr) {
            StatisticInfo.received++;
            vr = NEXT_SEQ(vr);
            reject_condition = 0;
            pwork1.p = RR_WRITE;
            for (i = 1; i <= rm_frame_length; i++) {
                *pwork1.p++ = *rm_read_temp++;
                RR_CNT++;
                if (pwork1.p > RR_TOPP)
                    pwork1.p = RR_BUFFER;
            }
            /* inferred dead store; it changes the register choice */
            if (0)
                RR_CNT = i + StatisticInfo.received;
            RR_WRITE = pwork1.p;
            if (RR_CNT < 3840) {
                if (!srej_condition) {
                    if (pf_rx) {
                        QUEUE(F_RR, C_RR);
                        HEAD(0, 1);
                    } else if (tm_cnt_temp == TM_CNT || remote_busy) {
                        /* no data of ours will carry the acknowledgement */
                        QUEUE(F_RR, C_RR);
                        HEAD(0, 0);
                    }
                } else {
                    srej_condition = 0;
                    _pass_srej_buffer__Fv();
                }
            } else {
                srej_condition = 0;
                own_busy = 1;
                if (pf_rx) {
                    QUEUE(F_RNR, C_RNR);
                    HEAD(0, 1);
                } else {
                    QUEUE(F_RNR, C_RNR);
                    HEAD(0, 0);
                }
            }
        } else {
            /* out of sequence: a frame outside the window is taken for an old one and ignored;
               one inside it means that frames before it are missing */
            hi = ns_rx;
            if (hi < vr)
                hi += 128;
            if (hi - vr >= win_k_rx)
                return;
            _remote_err__Fv();
            BMR(23) |= 0x80;
            if (!s_rej) {
                rm_frame_length = 0;
                if (pf_rx) {
                    if (!reject_condition) {
                        reject_condition = 1;
                        QUEUE(F_REJ, C_REJ);
                        HEAD(0, 1);
                    } else {
                        QUEUE(F_RR, C_RR);
                        HEAD(0, 1);
                    }
                } else if (!reject_condition) {
                    StatisticInfo.rejectsSent++;
                    reject_condition = 1;
                    QUEUE(F_REJ, C_REJ);
                    HEAD(1, 0);
                }
            } else if (!reject_condition) {
                if (!srej_buff_cntr) {
                    StatisticInfo.rejectsSent++;
                    srej_condition = 1;
                    QUEUE(F_SREJ, C_SREJ);
                    HEAD(1, 0);
                }
                _store_in_srej_buff__Fv();
            } else {
                rm_frame_length = 0;
                if (pf_rx) {
                    QUEUE(F_RR, C_RR);
                    HEAD(0, 1);
                }
            }
        }
    } else {
        if (!s_rej) {
            recover_with_rej = 1;
        } else {
            recover_with_rej = 0;
            _store_in_srej_buff__Fv();
        }
        if (pf_rx) {
            QUEUE(F_RNR, C_RNR);
            HEAD(0, 1);
        }
    }
    if (!remote_busy && !same_nr_as_previous) {
        timer_t401_run = 0;
        timer_recovery_condition = 0;
        if (lapm_va != vs) {
            timer_t401_run = 1;
            timer_t401_offset = TIM_10MS;
        }
    }
}

void _sabme__Fv(void)
{
    QUEUE(F_UA, C_UA);
    pf_tx = pf_rx;
    cr_tx = 0;
    _reset__Fv();
    remote_busy = 0;
    BMR(27) |= 0x10;
}

void _dm__Fv(void)
{
    if (sabme_sent && !cr_rx) {
        if (pf_rx) {
            enter_disconnect = 1;
            no_connect_possible = 1;
            BMR(27) |= 0x02;
            sabme_sent = 0;
        }
    }
    if (disc_sent && !cr_rx) {
        if (pf_rx) {
            enter_disconnect = 1;
            BMR(27) |= 0x02;
            disc_sent = 0;
        }
    } else if (!pf_rx) {
        _establishment_procedure__Fv();
    }
}

/* 0x20 in the first octet acknowledges our break; without it the frame is a break from the peer */
void _ui__Fv(void)
{
    if ((*rm_read_temp & 0x20) == 0x20) {
        break_type = 0;
        brk_sent = 0;
    } else {
        break_type = 1;
    }
    break_sequence_number_rx = (*rm_read_temp++ & 0x80) >> 7;
    if (break_type == 1) {
        break_handling_option_d = *rm_read_temp & 0x80;
        break_handling_option_s = *rm_read_temp++ & 0x40;
        if (rm_frame_length == 3)
            break_length = *rm_read_temp++;
        else
            break_length = OIS(24);
        if (break_sequence_number_rx == vrb) {
            vrb ^= 1;
            if (break_handling_option_d) {
                destructive = 1;
                _reset__Fv();
                destructive = 0;
            }
            _cmd_resp_to_host__FUc(18);
            if (break_handling_option_s)
                _vxd_dte_tx_brk__FUsUc(break_length, 0);
            else
                _buff_rx_EC_brk__FUs(break_length);
        }
        pf_tx = pf_rx;
        QUEUE(F_UI, C_UI);
        cr_tx = 0;
        nrb_tx = vrb;
        tx_brk = 0;
    } else if (break_sequence_number_rx == (vsb ^ 1)) {
        vsb ^= 1;
        rm_read_temp = rm_read_temp + (rm_frame_length - 2);
        break_or_sabme_sent = 0;
        if (destructive) {
            _reset__Fv();
            destructive = 0;
        }
    }
}

void _disc__Fv(void)
{
    pf_tx = pf_rx;
    tx_code_number = C_UA;
    tx_frame_number = F_UA;
    cr_tx = 0;
    enter_disconnect = 1;
    BMR(27) |= 0x02;
    StatisticInfo.linkEnd = 6;
}

void _ua__Fv(void)
{
    BMR(27) |= 0x10;
    if (break_or_sabme_sent) {
        break_or_sabme_sent = 0;
        destructive = 1;
        _reset__Fv();
        destructive = 0;
    }
    if (disc_sent && !cr_rx) {
        if (pf_rx) {
            enter_disconnect = 1;
            BMR(27) |= 0x02;
            disc_sent = 0;
        }
    }
    if (sabme_sent && !cr_rx) {
        if (pf_rx) {
            sabme_sent = 0;
            _reset__Fv();
        }
    }
}

void _frmr__Fv(void)
{
    tx_code_number = C_SABME | PF;
    tx_frame_number = F_SABME;
    HEAD(1, 0);
}

/* read a parameter's identifier and length; done also counts the value, which the caller reads */
#define PARAM() \
    parameter_identifier = *pwork0++; \
    parameter_length = *pwork0++; \
    done += parameter_length + 2
#define SWAP_SIDES(dirs) ((((dirs) << 1) & 3) + ((dirs) >> 1))
#define TAG(id, len, a, b, c) \
    (pwork0[0] == (id) && pwork0[1] == (len) && pwork0[2] == (a) && pwork0[3] == (b) && pwork0[4] == (c))
#define GROUP_V42BIS 0xf0
#define GROUP_MAKER 0xff
#define N401_DEFAULT 128 /* octets */
#define WIN_K_DEFAULT 15 /* frames */

/* An option holds only if both sides allow it; for a limit the lower side applies. n401_tx and win_k_tx can stay
   above our own limits; tx_max_packet_size and win_k_tx_used are the ones that apply. */
void _xid__Fv(void)
{
    unsigned char done;
    unsigned char i;
    unsigned char gotOpts;
    unsigned char gotRxLen;
    unsigned char gotTxLen;
    unsigned char gotRxWin;
    unsigned char gotTxWin;
    unsigned char dirs;
    unsigned short hi;
    unsigned char *d;

    xid_sent = 0;
    xid_rec = 1;
    pwork0 = rm_read_temp + 3;
    group_length = *pwork0++;
    done = 1;
    gotOpts = 0;
    gotRxLen = 0;
    gotTxLen = 0;
    gotRxWin = 0;
    gotTxWin = 0;
    while (done <= group_length) {
        PARAM();
        if (parameter_identifier == 3) {
            gotOpts = 1;
            i = 0;
            d = hdlc;
            while (i < parameter_length) {
                *d = *pwork0++;
                i++;
                d++;
            }
            s_rej = ((unsigned char *)&hdlc)[0] & 0x04;
            if (s_rej)
                s_rej = s_rej_init;
            loopb = ((unsigned char *)&hdlc)[1] & 0x20;
            if (loopb)
                loopb = loopb_init;
            crc = ((unsigned char *)&hdlc)[2] && 1;
            if (crc)
                crc = crc_init;
        } else if (parameter_identifier == 5) {
            /* lengths come in bits, high byte first */
            gotRxLen = 1;
            hi = *pwork0++;
            hi <<= 8;
            n401_rx = *pwork0++;
            n401_rx |= hi;
            n401_rx >>= 3;
            if (!n401_rx)
                n401_rx = N401_DEFAULT;
            if (n401_rx_init < n401_rx)
                n401_rx = n401_rx_init;
        } else if (parameter_identifier == 6) {
            gotTxLen = 1;
            hi = *pwork0++;
            hi <<= 8;
            n401_tx = *pwork0++;
            n401_tx |= hi;
            n401_tx >>= 3;
            if (!n401_tx)
                n401_tx = N401_DEFAULT;
            if (n401_tx_init > n401_tx) {
                tx_max_packet_size = n401_tx + 3;
            } else {
                tx_max_packet_size = n401_tx_init + 3;
                if (n401_tx_init < N401_DEFAULT) {
                    if (n401_tx > N401_DEFAULT)
                        n401_tx = N401_DEFAULT;
                } else {
                    n401_tx = n401_tx_init;
                }
            }
        } else if (parameter_identifier == 7) {
            gotRxWin = 1;
            win_k_rx = *pwork0++;
            if (win_k_rx == 0)
                win_k_rx = WIN_K_DEFAULT;
            if (win_k_rx_init < win_k_rx)
                win_k_rx = win_k_rx_init;
        } else if (parameter_identifier == 8) {
            gotTxWin = 1;
            win_k_tx = *pwork0++;
            if (!win_k_tx)
                win_k_tx = WIN_K_DEFAULT;
            if (win_k_tx_init > win_k_tx) {
                win_k_tx_used = win_k_tx;
            } else {
                win_k_tx_used = win_k_tx_init;
                if (win_k_tx_init < WIN_K_DEFAULT) {
                    if (win_k_tx > WIN_K_DEFAULT)
                        win_k_tx = WIN_K_DEFAULT;
                } else {
                    win_k_tx = win_k_tx_init;
                }
            }
        }
    }
    /* V.42's defaults for what the peer left out */
    if (!gotOpts) {
        s_rej = 0;
        crc = 0;
        loopb = 0;
    }
    if (!gotRxLen)
        n401_rx = N401_DEFAULT;
    if (!gotTxLen) {
        n401_tx = N401_DEFAULT;
        if (n401_tx_init > N401_DEFAULT)
            tx_max_packet_size = n401_tx + 3;
        else
            tx_max_packet_size = n401_tx_init + 3;
    }
    if (!gotRxWin)
        win_k_rx = WIN_K_DEFAULT;
    if (!gotTxWin) {
        win_k_tx = WIN_K_DEFAULT;
        if (win_k_tx_init > WIN_K_DEFAULT)
            win_k_tx_used = win_k_tx;
        else
            win_k_tx_used = win_k_tx_init;
    }
    /* inferred dead store; it swaps two saved registers as on the disc */
    if (0)
        TM_CNT = 128;
    if (n401_tx > n401_rx)
        test_packet_size = n401_rx;
    else
        test_packet_size = n401_tx;
    if (*pwork0 == GROUP_V42BIS && rm_frame_length > 35) {
        group_identifier = *pwork0++;
        group_length = *pwork0++;
        group_length = *pwork0++;
        done = 1;
        while (done < group_length) {
            PARAM();
            if (parameter_identifier == 0) {
                for (i = 1; i <= parameter_length; i++)
                    pwork0++;
            } else if (parameter_identifier == 1) {
                dirs = *pwork0++;
                if (ans_org)
                    p0 = dirs & p0_init;
                else
                    p0 = SWAP_SIDES(dirs) & p0_init;
            } else if (parameter_identifier == 2) {
                p1 = *pwork0++ << 8;
                p1 = p1 | *pwork0++;
                if (p1_init < p1)
                    p1 = p1_init;
            } else if (parameter_identifier == 3) {
                p2 = *pwork0++;
                if (p2_init < p2)
                    p2 = p2_init;
            }
        }
        if ((OIS(2) & 0x80) && p0) {
            bis_accept = 1;
            if (p0 > 0 && p0 < 3) {
                /* 0x02: compression runs one way only; 0x04: from the originator */
                BMR(29) |= 0x02;
                if (ans_org) {
                    if (p0 & 1)
                        BMR(29) |= 0x04;
                    else
                        BMR(29) &= ~0x04;
                } else {
                    if (p0 & 2)
                        BMR(29) |= 0x04;
                    else
                        BMR(29) &= ~0x04;
                }
            } else {
                BMR(29) &= ~0x02;
            }
            BMR(27) |= 0x20;
            BMR(29) |= 0x80;
            _raz__FUsT1T1(p0, p1, p2);
        }
    }
    /* the maker's group: MMA names the maker and MIX offers encryption */
    remote_is_mma = 0;
    encryption = 0;
    if ((*pwork0 == GROUP_MAKER && pwork0[1]) || pwork0[2]) {
        pwork0 += 3;
        if (TAG(1, 3, 'M', 'M', 'A')) {
            remote_is_mma = 1;
            pwork0 += 5;
        }
        if (TAG(2, 5, 'M', 'I', 'X')) {
            if (OIS(11) & 0x10)
                encryption = 1;
            if (!ans_org) {
                key_string[6] = pwork0[5];
                key_string[7] = pwork0[6];
            }
            pwork0 += 7;
        }
    }
    for (i = 2; i <= rm_frame_length; i++)
        rm_read_temp++;
    if (cr_rx) {
        QUEUE(F_XID, C_XID);
        HEAD(0, 1);
    } else {
        if (crc) {
            newFcs = 1;
            _setup_timer__FPUlUl(&newFcsAt, 10);
        }
        QUEUE(F_SABME, C_SABME | PF);
        HEAD(1, 1);
        RESTART_T401();
        break_or_sabme_sent = 1;
    }
}

/* our TEST came back, or the peer wants one returned */
void _test__Fv(void)
{
    unsigned char want;
    unsigned short i;

    if (loopb) {
        if (test_sent) {
            test_sent = 0;
            want = 1;
            pwork0 = rm_read_temp;
            i = 1;
            while (i++ < rm_frame_length && want++ == *pwork0++) {
            }
            i--;
            if ((unsigned short)(i - 1) == test_packet_size && --want == *--pwork0)
                _test_good__Fv();
            else
                _test_bad__FUc(3);
        } else if (cr_rx == 1) {
            QUEUE(F_TEST, C_TEST);
        }
    }
}

void _unid__Fv(void)
{
}

/* answer a poll with our receive state */
#define ANSWER_POLL() \
    do { \
        _scrap_srej_buff__Fv(); \
        if (!own_busy) { \
            QUEUE(F_RR, C_RR); \
            HEAD(0, 1); \
        } else { \
            QUEUE(F_RNR, C_RNR); \
            HEAD(0, 1); \
        } \
    } while (0)

void _rr__Fv(void)
{
    remote_busy = 0;
    if (cr_rx && pf_rx) {
        ANSWER_POLL();
    } else if (!cr_rx && pf_rx && timer_recovery_condition) {
        vs = nr_rx;
        timer_recovery_condition = 0;
    }
    if (!timer_recovery_condition && !same_nr_as_previous) {
        timer_t401_run = 0;
        if (lapm_va != vs) {
            timer_t401_run = 1;
            timer_t401_offset = TIM_10MS;
        }
    }
}

void _rej__Fv(void)
{
    _dce_del_info_frms__Fv();
    StatisticInfo.rejectsReceived++;
    if (!remote_busy) {
        BMR(23) |= 0x80;
        _local_err__Fv();
    }
    remote_busy = 0;
    if (!timer_recovery_condition) {
        vs = nr_rx;
        lapm_va = nr_rx;
        timer_t401_run = 0;
        if (cr_rx && pf_rx)
            ANSWER_POLL();
    } else if (!cr_rx && pf_rx) {
        vs = nr_rx;
        lapm_va = nr_rx;
        timer_recovery_condition = 0;
        timer_t401_run = 0;
    } else {
        lapm_va = nr_rx;
        if (cr_rx && pf_rx)
            ANSWER_POLL();
    }
}

void _rnr__Fv(void)
{
    if (brk_sent != 1)
        remote_busy = 1;
    if (cr_rx && pf_rx) {
        ANSWER_POLL();
    } else if (!cr_rx && pf_rx && timer_recovery_condition) {
        vs = nr_rx;
        timer_recovery_condition = 0;
    }
    if (!timer_recovery_condition) {
        timer_t401_run = 1;
        timer_t401_offset = TIM_10MS;
    }
}

void _srej__Fv(void)
{
    StatisticInfo.rejectsReceived++;
    if (!pf_rx && !timer_recovery_condition) {
        remote_busy = 0;
        vs_srej = nr_rx;
        srej_to_send = 1;
        timer_t401_offset = TIM_10MS;
        timer_t401_run = 1;
    }
}

void _transmit_frame__Fv(void)
{
    tx_address = ADDRESS(cr_tx);
    switch (tx_frame_number) {
    case F_NONE:
        break;
    case F_INFO:
        pf_tx = 0;
        _tx_information__Fv();
        break;
    case F_RR:
    case F_RNR:
    case F_REJ:
    case F_SREJ:
        _tx_supervisory__Fv();
        break;
    case F_SABME:
        sabme_sent = 1;
        _tx_unnumbered__Fv();
        break;
    case F_DM:
        _tx_unnumbered__Fv();
        break;
    case F_UI:
        _tx_ui__Fv();
        break;
    case F_DISC:
        disc_sent = 1;
        _tx_unnumbered__Fv();
        break;
    case F_UA:
    case F_FRMR:
        _tx_unnumbered__Fv();
        break;
    case F_XID:
        _tx_xid__Fv();
        if (xid_rec && crc)
            newFcs = 1;
        break;
    case F_TEST:
        _tx_test__Fv();
    }
    tx_frame_number = F_NONE;
}

#define START_T401() \
    do { \
        if (!timer_t401_run) { \
            timer_t401_offset = TIM_10MS; \
            timer_t401_run = 1; \
            timer_recovery_condition = 0; \
        } \
    } while (0)

#define INFO_HEADER(ns) \
    do { \
        len = 3; \
        *pwork0++ = tx_address; \
        *pwork0++ = (ns) << 1; \
        *pwork0++ = (vr << 1) + pf_tx; \
    } while (0)

void _tx_information__Fv(void)
{
    unsigned short left;
    unsigned short len;
    unsigned short i;

    if (xid_rec && !break_or_sabme_sent && !brk_sent) {
        if (srej_to_send) {
            if (!tr_full) {
                srej_to_send = 0;
                _re_transmit_srej__Fv();
            }
        } else if (valid_tx) {
            cr_tx = 1;
            tx_address = ADDRESS(1);
            if (!tr_full && _dce_set_tx_data__FPPUc(&pwork0) && !timer_recovery_condition && !remote_busy) {
                if (!tm_frame_length[vs]) {
                    /* a new frame: a full one plus 3 bytes (an SDK bug: the limit includes the header), or
                       whatever is left once the DTE has no more data and the DCE has no frames */
                    left = TM_CNT - tm_cnt_temp;
                    if (left >= tx_max_packet_size
                        || (left && !_vxd_dte_get_rx_data__FPPUcPUs(&pwork1.p, &pwork1.len) && !_dce_get_amount_of_frames__Fv())) {
                        START_T401();
                        tm_frame_address[vs] = tm_read_temp - TM_BUFFER;
                        INFO_HEADER(vs);
                        while (left-- && len < tx_max_packet_size) {
                            *pwork0++ = *tm_read_temp++;
                            if (tm_read_temp > TM_TOPP)
                                tm_read_temp = TM_BUFFER;
                            len++;
                        }
                        tm_cnt_temp += len - 3;
                        tm_frame_length[vs] = len - 3;
                        vs = NEXT_SEQ(vs);
                        _dce_tx_data_done__FUsc(len, 1);
                        StatisticInfo.sent++;
                    }
                } else {
                    START_T401();
                    INFO_HEADER(vs);
                    tm_read_temp = TM_BUFFER + tm_frame_address[vs];
                    for (i = 1; i <= tm_frame_length[vs]; i++) {
                        *pwork0++ = *tm_read_temp++;
                        len++;
                        if (tm_read_temp > TM_TOPP)
                            tm_read_temp = TM_BUFFER;
                    }
                    vs = NEXT_SEQ(vs);
                    _dce_tx_data_done__FUsc(len, 1);
                    StatisticInfo.resent++;
                }
            }
        }
    }
    valid_tx = 0;
}

/* supervisory and unnumbered frames that find no line buffer, or others already waiting, wait here behind their
   length; one that doesn't fit is dropped */
#define SAVE(v) \
    do { \
        overflow_buffer[overflow_write++] = (v); \
        if (overflow_write >= 28) \
            overflow_write = 0; \
    } while (0)

void _tx_supervisory__Fv(void)
{
    if (!destructive) {
        if (_dce_set_tx_data__FPPUc(&pwork0) && !overflow_cnt) {
            *pwork0++ = tx_address;
            *pwork0++ = tx_code_number;
            *pwork0++ = (vr << 1) + pf_tx;
            _dce_tx_data_done__FUsc(3, 1);
        } else if (overflow_cnt <= 24) {
            overflow_cnt += 4;
            SAVE(3);
            SAVE(tx_address);
            SAVE(tx_code_number);
            SAVE((vr << 1) + pf_tx);
        }
    }
}

#define OUT(v) *pwork0++ = (v)
#define OUT_PARAM(id, len) \
    OUT(id); \
    OUT(len)

void _tx_xid__Fv(void)
{
    unsigned short n;

    if (_dce_set_tx_data__FPPUc(&pwork0) && !overflow_cnt) {
        OUT(tx_address);
        OUT(C_XID);
        OUT(0x82);
        OUT(0x80);
        OUT(0);
        OUT(19);
        OUT_PARAM(3, 3);
        OUT(s_rej | 0x8a);
        OUT(loopb | 0x89);
        OUT(crc);
        OUT_PARAM(5, 2);
        n = n401_tx;
        n >>= 5;
        OUT(n);
        n = n401_tx * 8;
        OUT(n);
        OUT_PARAM(6, 2);
        n = n401_rx;
        n >>= 5;
        OUT(n);
        n = n401_rx * 8;
        OUT(n);
        OUT_PARAM(7, 1);
        OUT(win_k_tx);
        OUT_PARAM(8, 1);
        OUT(win_k_rx);
        n = 25;
        if ((OIS(2) & 0x80) && (cr_tx || bis_accept)) {
            OUT(GROUP_V42BIS);
            OUT(0);
            OUT(15);
            OUT_PARAM(0, 3);
            OUT('V');
            OUT('4');
            OUT('2');
            OUT_PARAM(1, 1);
            if (ans_org)
                OUT(p0);
            else
                OUT(SWAP_SIDES(p0));
            OUT_PARAM(2, 2);
            OUT(p1 >> 8);
            OUT(p1);
            OUT_PARAM(3, 1);
            OUT(p2);
            n = 43;
        }
        if (cr_tx || remote_is_mma || ((OIS(11) & 0x10) && encryption)) {
            OUT(GROUP_MAKER);
            pwork1.p = pwork0; /* the group length, filled in below */
            OUT(0);
            OUT(0);
            n += 3;
        }
        if (cr_tx || remote_is_mma) {
            pwork1.p[0] = 0;
            pwork1.p[1] = 5;
            OUT_PARAM(1, 3);
            OUT('M');
            OUT('M');
            OUT('A');
            n += 5;
        }
        if ((OIS(11) & 0x10) && (cr_tx || encryption)) {
            pwork1.p[1] += 7;
            OUT_PARAM(2, 5);
            OUT('M');
            OUT('I');
            OUT('X');
            key_string[0] = ENCRYPT_KEY[0];
            key_string[1] = ENCRYPT_KEY[1];
            key_string[2] = ENCRYPT_KEY[2];
            key_string[3] = ENCRYPT_KEY[3];
            key_string[4] = ENCRYPT_KEY[4];
            key_string[5] = ENCRYPT_KEY[5];
            n += 7;
            /* the originator's clock completes the key */
            if (ans_org) {
                key_string[6] = TIM_10MS >> 8;
                key_string[7] = TIM_10MS;
                OUT(key_string[6]);
                OUT(key_string[7]);
            } else {
                OUT(TIM_10MS >> 8);
                OUT(TIM_10MS);
            }
        }
        _dce_tx_data_done__FUsc(n, 1);
    }
}

void _tx_test__Fv(void)
{
    unsigned short len;
    unsigned short i;

    if (!destructive && _dce_set_tx_data__FPPUc(&pwork0) && !overflow_cnt) {
        OUT(tx_address);
        OUT((pf_tx << 4) | tx_code_number);
        len = 2;
        if (test_sent) {
            for (i = 1; i <= test_packet_size; i++) {
                OUT(i);
                len++;
            }
        } else {
            for (i = 1; i < rm_frame_length; i++) {
                OUT(*rm_read_temp++);
                len++;
            }
        }
        tr_full = 1;
        _dce_tx_data_done__FUsc(len, 1);
    }
}

void _tx_unnumbered__Fv(void)
{
    if (_dce_set_tx_data__FPPUc(&pwork0) && !overflow_cnt) {
        OUT(tx_address);
        OUT((pf_tx << 4) | tx_code_number);
        _dce_tx_data_done__FUsc(2, 1);
    } else if (overflow_cnt <= 25) {
        overflow_cnt += 3;
        SAVE(2);
        SAVE(tx_address);
        SAVE((pf_tx << 4) | tx_code_number);
    }
}

void _tx_ui__Fv(void)
{
    unsigned short len;

    if (_dce_set_tx_data__FPPUc(&pwork0) && !overflow_cnt) {
        OUT(tx_address);
        OUT((pf_tx << 4) | tx_code_number);
        if (tx_brk == 1) {
            OUT((nsb_tx << 7) | 0x40);
            OUT(break_option);
            if (tx_break_length) {
                OUT(tx_break_length);
                len = 5;
            } else {
                len = 4;
            }
            if (break_option == BREAK_DESTRUCTIVE)
                brk_sent = 1;
            /* a destructive break: _reset__Fv drops the waiting data when the peer acknowledges it */
            if (break_option == BREAK_DESTRUCTIVE) {
                destructive = 1;
                tr_full = 1;
                timer_t401_run = 0;
                timer_recovery_condition = 0;
            }
        } else {
            OUT((nrb_tx << 7) | 0x40 | 0x20);
            len = 3;
        }
        _dce_tx_data_done__FUsc(len, 1);
    }
}

void _reset__Fv(void)
{
    unsigned short i;

    if (destructive) {
        _vxd_dte_clr_rx_buff__Fv();
        _vxd_dte_clr_tx_buff__Fv();
    }
    TM_READ = TM_WRITE;
    TM_BUFFER = TM_BUFFER_ARRAY;
    tm_read_temp = TM_WRITE;
    tm_shadow_ptr = TM_WRITE;
    TM_CNT = 0;
    tm_cnt_temp = 0;
    tm_cnt_shadow = 0;
    RR_READ = RR_WRITE;
    rr_shadow_ptr = RR_WRITE;
    RR_CNT = 0;
    rr_cnt_shadow = 0;
    own_busy = 0;
    vs = 0;
    lapm_va = 0;
    vr = 0;
    nr_rx = 0;
    previous_va = 0;
    remote_busy = 0;
    test_sent = 0;
    tm_frame_address = retrans_array;
    tm_frame_length = retrans_array + 128;
    tm_frame_address[0] = tm_read_temp - TM_BUFFER;
    for (i = 0; i <= 127; ++i)
        tm_frame_length[i] = 0;
    _scrap_srej_buff__Fv();
    timer_t401_run = 0;
    timer_recovery_condition = 0;
    recover_with_rej = 0;
    comp_in_cntr_bak = 0;
    _raz__FUsT1T1(p0, p1, p2);
    _cmd_CLEAR_STAT__Fv();
    overflow_cnt = 0;
    overflow_write = 0;
    overflow_read = 0;
}

#define WRAP_SREJ() \
    do { \
        if (srej_buff_read > srej_buff_topp) \
            srej_buff_read = srej_buffer; \
    } while (0)

/* move stored frames to the receive ring while they are in sequence and it has
   room, skipping old ones; then queue SREJ for a gap, or RNR or RR if one is due */
void _pass_srej_buffer__Fv(void)
{
    unsigned char ns;
    unsigned char ahead;
    int hi;
    unsigned short i;
    unsigned char *keep;

    if (destructive)
        return;
    /* inferred: the three empty or dead tests here give the disc's register choice */
    if (0) {
        srej_condition = 0;
        srej_to_send = 0;
    }
    while (srej_buff_cntr && RR_CNT < 3840 && !srej_condition) {
        ns = *srej_buff_read++;
        if (ns == vr) {
            WRAP_SREJ();
            srej_buff_cntr--;
            hi = *srej_buff_read++;
            WRAP_SREJ();
            srej_buff_cntr--;
            srej_frame_length = *srej_buff_read++;
            WRAP_SREJ();
            hi <<= 8;
            srej_buff_cntr--;
            srej_frame_length |= hi;
            keep = pwork1.p;
            vr = NEXT_SEQ(vr);
            pwork1.p = RR_WRITE;
            for (i = 1; i <= srej_frame_length; i++) {
                *pwork1.p++ = *srej_buff_read++;
                WRAP_SREJ();
                srej_buff_cntr--;
                RR_CNT++;
                if (pwork1.p > RR_TOPP) {
                    if (0) {
                    }
                    pwork1.p = RR_BUFFER;
                }
            }
            RR_WRITE = pwork1.p;
            keep = pwork1.p;
        } else {
            ahead = ns;
            if (ahead < vr)
                ahead += 128;
            if (0)
                ahead = 1;
            if (ahead - vr < win_k_rx) {
                /* another gap: ask for that one too */
                srej_condition = 1;
                srej_buff_read--;
            } else {
                /* an old frame: skip it */
                WRAP_SREJ();
                hi = *srej_buff_read++;
                WRAP_SREJ();
                srej_frame_length = *srej_buff_read++;
                WRAP_SREJ();
                hi <<= 8;
                srej_frame_length |= hi;
                srej_buff_cntr -= srej_frame_length + 3;
                srej_buff_read += srej_frame_length;
                if (srej_buff_read > srej_buff_topp)
                    srej_buff_read = STEP_BACK(srej_buff_read) - (char *)srej_buff_topp + srej_buffer;
            }
        }
    }
    if (!srej_condition) {
        if (!own_busy) {
            if (RR_CNT < 3840) {
                if (cr_rx && pf_rx)
                    return;
                if (tm_cnt_temp != TM_CNT && !remote_busy && valid_tx)
                    return;
                QUEUE(F_RR, C_RR);
                HEAD(0, 0);
            } else {
                own_busy = 1;
                QUEUE(F_RNR, C_RNR);
                HEAD(0, 0);
            }
        }
    } else {
        own_busy = 0;
        BMR(23) |= 0x80;
        _remote_err__Fv();
        QUEUE(F_SREJ, C_SREJ);
        HEAD(1, 0);
    }
}

void _re_transmit_srej__Fv(void)
{
    unsigned short len;
    unsigned short i;
    unsigned char *s;

    if (_dce_set_tx_data__FPPUc(&pwork0) && !overflow_cnt) {
        INFO_HEADER(vs_srej);
        s = tm_frame_address[vs_srej] + TM_BUFFER;
        for (i = 1; i <= tm_frame_length[vs_srej]; ++i) {
            *pwork0++ = *s++;
            if (s > TM_TOPP)
                s = TM_BUFFER;
            ++len;
        }
        _dce_tx_data_done__FUsc(len, 1);
        ++StatisticInfo.resent;
    }
}

void _scrap_srej_buff__Fv(void)
{
    srej_buff_read = srej_buffer;
    srej_buff_write = srej_buffer;
    srej_buff_cntr = 0;
    srej_condition = 0;
}

#define STORE(v) \
    do { \
        *srej_buff_write++ = (v); \
        if (srej_buff_write > srej_buff_topp) \
            srej_buff_write = srej_buffer; \
        ++srej_buff_cntr; \
    } while (0)

/* store the frame as its N(S), its length (high byte first) and its data; one that doesn't fit is not stored */
void _store_in_srej_buff__Fv(void)
{
    unsigned short i;

    if (rm_frame_length + srej_buff_cntr + 3 <= 1036) {
    header: /* unused, but the block it starts changes the register choice */
        STORE(ns_rx);
        STORE(rm_frame_length >> 8);
        STORE(rm_frame_length);
        for (i = 1; i <= rm_frame_length; ++i)
            STORE(*rm_read_temp++);
    }
}

void _test_manager__Fv(void)
{
    if (loopb) {
        if ((BMR(27) & 0x04) && !test_sent && !destructive) {
            if (_dce_set_tx_data__FPPUc(&pwork0) && !overflow_cnt) {
                QUEUE(F_TEST, C_TEST);
                pf_tx = 0;
                cr_tx = 1;
                test_sent = 1;
                BMR(27) &= ~0x04;
                timer_test_offset = TIM_10MS;
            }
        } else if (test_sent && TIM_10MS - timer_test_offset > timer_t401_max) {
            _test_bad__FUc(2);
            test_sent = 0;
        }
    } else if (BMR(27) & 0x04) {
        BMR(27) &= ~0x04;
        _test_bad__FUc(1);
    }
}

void _pass_RR_to_dte__Fv(void)
{
    unsigned char *d;
    unsigned short room;
    unsigned short n;

    rr_cnt_shadow = RR_CNT;
    do {
        room = _vxd_dte_set_tx_data__FPPUc(&d);
        if (rr_cnt_shadow < room)
            room = rr_cnt_shadow;
        n = 0;
        if (room > 128)
            room = 128;
        while (room--) {
            /* stop at the break's place in the data; the break is sent after this loop */
            if ((BMR(23) & 0x01) && RxBreakPointer[0] == RR_READ)
                break;
            *d++ = *RR_READ++;
            if (RR_READ > RR_TOPP)
                RR_READ = RR_BUFFER;
            ++n;
        }
        if (n) {
            RR_CNT -= n;
            rr_cnt_shadow -= n;
            _vxd_dte_tx_data_done__FUs(n);
        }
        if ((BMR(23) & 0x01) && RxBreakPointer[0] == RR_READ)
            _vxd_dte_tx_brk__FUsUc(_get_EC_brk_length__Fv(), 1);
    } while (_vxd_dte_set_tx_data__FPPUc(&d) && rr_cnt_shadow);
}

void _pass_dte_to_TM__Fv(void)
{
    unsigned char *s;
    unsigned short n;

    for (;;) {
        _vxd_dte_get_rx_data__FPPUcPUs(&s, &n);
        if (!n || tm_cnt_shadow + n >= tm_lnt)
            break;
        tm_cnt_shadow += n;
        while (n--) {
            *TM_WRITE++ = *s++;
            if (TM_WRITE > TM_TOPP)
                TM_WRITE = TM_BUFFER;
        }
        _vxd_dte_rx_data_done__Fv();
    }
    TM_CNT = tm_cnt_shadow;
}

void _buff_rx_EC_brk__FUs(unsigned short len)
{
    unsigned char i = 0;

    while (RxBreakLength[i]) {
        if (i == 3)
            return;
        ++i;
    }
    RxBreakLength[i] = len;
    RxBreakPointer[i] = RR_WRITE;
    BMR(23) |= 0x01;
}

unsigned short _get_EC_brk_length__Fv(void)
{
    unsigned short len = RxBreakLength[0];

    RxBreakLength[0] = RxBreakLength[1];
    RxBreakLength[1] = RxBreakLength[2];
    RxBreakLength[2] = RxBreakLength[3];
    RxBreakLength[3] = 0;
    if (!RxBreakLength[0])
        BMR(23) &= ~0x01;
    return len;
}
