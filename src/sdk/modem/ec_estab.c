/* modem.lib ec_estab.obj: sets up error control: runs V.42 detection if needed, then LAPM setup or fallback. */
typedef struct {
    unsigned long ratio;
    unsigned short sent, received, resent, rejSent, timeouts, rejReceived;
    unsigned long linkEnd;
} Statistics;

/* the V.42bis dictionaries; before the link is up, text from the remote, kept for the host */
typedef union {
    unsigned char bytes[14336];
    struct {
        unsigned short cnt;
        unsigned char data[14334];
    } text;
} CommonBuffer;

extern unsigned char BMRregisters[33];
extern unsigned char OISregisters[29];
extern unsigned char scm_main_phase;
extern unsigned short REQ_LINK;
extern unsigned char STATUS_BITS;
extern Statistics StatisticInfo;
extern unsigned char bit_oriented_mode;
extern unsigned short async_in_cntr, async_in_cntr_bak;
extern unsigned char *async_in_pntr, *async_in_pntr_bak;
extern unsigned char TM_BUFFER_ARRAY[4096];
extern unsigned char *TM_BUFFER, *TM_TOPP, *TM_READ, *TM_WRITE, *tm_shadow_ptr;
extern unsigned short TM_CNT, tm_lnt, tm_cnt_shadow;
extern unsigned char RR_BUFFER[4096];
extern unsigned char *RR_TOPP, *RR_READ, *RR_WRITE, *rr_shadow_ptr;
extern unsigned short RR_CNT, rr_cnt_shadow;
extern unsigned char srej_buffer[1036];
extern unsigned char *srej_buff_topp;
extern unsigned char *tm_read_temp;
extern unsigned short retrans_array[256];
extern unsigned short *tm_frame_address, *tm_frame_length;
extern unsigned long timer_t401_max;
extern unsigned char n400;
extern unsigned char ans_org;
extern unsigned char xid_rec;
extern unsigned short n401_tx, n401_tx_init, n401_rx, n401_rx_init;
extern unsigned char win_k_tx, win_k_rx, win_k_tx_init, win_k_rx_init;
extern unsigned long connect_timer;
extern unsigned char countx;
extern unsigned char bis_accept;
extern unsigned short p0, p0_init, p1, p1_init, p2, p2_init;
extern unsigned char crc_init, crc, s_rej_init, s_rej, loopb_init, loopb;
extern unsigned char overflow_read, overflow_write, overflow_cnt;
extern CommonBuffer common_buffer;

#define BMR(n) (*(volatile unsigned char *)(BMRregisters + (n)))
#define OIS(n) (*(unsigned char *)(OISregisters + (n)))

void *memset(void *dst, int c, unsigned long n);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);
void _link_made__Fv(void);
void _configure_dce__FUc(unsigned char type);
void _v42__Fv(void);
void _clear_EC_ram__Fv(void);
unsigned short _vxd_dte_set_tx_data__FPPUc(unsigned char **buf);
void _vxd_dte_tx_data_done__FUs(unsigned short len);
void _dce_clr_rx_buff__Fv(void);
void _dce_clr_tx_buff__Fv(void);
unsigned char _dce_get_rx_data__FPPUcPUs(unsigned char **buf, unsigned short *len);
void _dce_rx_data_done__Fv(void);
unsigned short _dce_set_tx_data__FPPUc(unsigned char **buf);
unsigned char _dce_tx_buff_empty__Fv(void);
void _dce_tx_data_done__FUsc(unsigned short len, char flush);

/* ec_estab_phase */
#define START 0
#define WAIT_ORIGINATE 1
#define DETECT 2
#define REPEAT_ADP 3
#define FLAGS 4
#define LAPM 5
#define FALLBACK 6
#define FALLBACK_WAIT 7
#define DRAIN 8
#define FINISH 9

/* char_detected */
#define GOT_ODP 1
#define GOT_ADP 2
#define GOT_NO_EC 3
#define GOT_ALT 4
#define GOT_FLAGS 5

/* StoreText's stop when no stop character is set */
#define NO_STOP 0x80

unsigned char ec_estab_phase;
unsigned char char_detected;
unsigned char detect_cnt;
unsigned char previous_char;
unsigned char mdp_sent;
unsigned char v42_call_no_ODP;
unsigned long invalid_data_timer;
unsigned char previous_ois_28;
static unsigned char lastByte;

static void Init(void);
static void DetectPhase(void);
static void RxPattern(void);
static void SendFlags(void);
static void LapmPhase(void);
static void DropLink(void);
static void Fallback(void);
static void KeepText(void);
static void StoreText(void);
static void SendText(void);
static void TxPattern(unsigned char a, unsigned char b);
static void MatchPattern(unsigned char c);
static void InitParameters(void);
static void SetHdlc(void);
static void SendToHost(unsigned char *p, unsigned short n);

void _ec_estab__Fv(void)
{
    unsigned char *bmr = BMRregisters;

    if (STATUS_BITS & 0x20) {
        STATUS_BITS &= ~0x20;
        DropLink();
        return;
    }
    /* the line speed changed: discard the kept text and restart the phase's timer, except in FINISH */
    if (previous_ois_28 != OIS(28)) {
        common_buffer.bytes[0] = 0;
        common_buffer.bytes[1] = 0;
        switch (ec_estab_phase) {
        case WAIT_ORIGINATE:
            _setup_timer__FPUlUl(&connect_timer, 10);
            break;
        case DETECT:
            if (!(OIS(3) & 0xf8))
                _setup_timer__FPUlUl(&connect_timer, 0xffffff00);
            else if (!ans_org && (REQ_LINK & 0x80))
                _setup_timer__FPUlUl(&connect_timer, 500);
            else
                _setup_timer__FPUlUl(&connect_timer, ((OIS(3) & 0xf8) >> 3) * 5);
            break;
        case REPEAT_ADP:
            _setup_timer__FPUlUl(&connect_timer, 100);
            break;
        case FLAGS:
            _setup_timer__FPUlUl(&connect_timer, 20);
            break;
        case LAPM:
            _setup_timer__FPUlUl(&connect_timer, 1200);
            break;
        case FALLBACK:
            if ((REQ_LINK & 0x40) && char_detected != GOT_ALT)
                _setup_timer__FPUlUl(&connect_timer, (OIS(3) >> 3) * 5);
            else
                _setup_timer__FPUlUl(&connect_timer, 0);
            break;
        case FALLBACK_WAIT:
            _setup_timer__FPUlUl(&connect_timer, 0);
            break;
        default:
            break;
        }
    }
    previous_ois_28 = OIS(28);
    switch (ec_estab_phase) {
    case START:
        if ((REQ_LINK & 0x04) && (REQ_LINK & 0x40)) {
            ec_estab_phase = WAIT_ORIGINATE;
            _setup_timer__FPUlUl(&connect_timer, 10);
        } else {
            Init();
        }
        memset(&StatisticInfo, 0, sizeof(StatisticInfo));
        break;
    case WAIT_ORIGINATE:
        if (_timer_expired__FUl(connect_timer))
            Init();
        break;
    case DETECT:
        DetectPhase();
        break;
    case REPEAT_ADP:
        RxPattern();
        if (*(unsigned char *)(bmr + 29) & 0x08) {
            *(unsigned char *)(bmr + 27) = 0;
            _setup_timer__FPUlUl(&connect_timer, 0);
            ec_estab_phase = FALLBACK;
            break;
        }
        if (char_detected == GOT_FLAGS || _timer_expired__FUl(connect_timer)) {
            unsigned char *p = (unsigned char *)(bmr + 27);

            *p &= 0xfe;
            *p |= 0x80;
            _setup_timer__FPUlUl(&connect_timer, 1200);
            SetHdlc();
            ec_estab_phase = LAPM;
        } else {
            TxPattern('C', 'E');
        }
        break;
    case FLAGS:
        SendFlags();
        break;
    case LAPM:
        LapmPhase();
        break;
    case FALLBACK:
    case FALLBACK_WAIT:
        Fallback();
        break;
    case DRAIN:
        if ((char)_dce_tx_buff_empty__Fv()) {
            _setup_timer__FPUlUl(&connect_timer, 50);
            ec_estab_phase = FINISH;
        }
        break;
    case FINISH:
        RxPattern();
        if (_timer_expired__FUl(connect_timer) || !ans_org || char_detected == GOT_FLAGS) {
            if (bit_oriented_mode)
                SetHdlc();
            _link_made__Fv();
        }
        break;
    }
    if (*(unsigned char *)(bmr + 25) & 0x80)
        Fallback();
}

static void Init(void)
{
    BMR(23) = 0;
    BMR(25) &= 0x37;
    BMR(27) = 0;
    BMR(28) &= 0x18;
    BMR(29) = 0x10;
    _clear_EC_ram__Fv();
    char_detected = 0;
    detect_cnt = 0;
    countx = 0;
    mdp_sent = 0;
    common_buffer.bytes[0] = 0;
    common_buffer.bytes[1] = 0;
    if (!(REQ_LINK & 0x80) || (REQ_LINK & 0x04)) {
        InitParameters();
        v42_call_no_ODP = 0;
        if (!(REQ_LINK & 0x02) && !(REQ_LINK & 0x01) && (REQ_LINK & 0x40) && !(OIS(9) & 0x40)) {
            v42_call_no_ODP = 1;
            BMR(27) |= 0x80;
            BMR(27) &= 0xfe;
            SetHdlc();
            _setup_timer__FPUlUl(&connect_timer, 20);
            ec_estab_phase = FLAGS;
        } else {
            _configure_dce__FUc(100);
            BMR(27) |= 0x01;
            async_in_cntr = 0;
            async_in_cntr_bak = 0;
            if (!(OIS(3) & 0xf8))
                _setup_timer__FPUlUl(&connect_timer, 0xffffff00);
            else if (!ans_org && (REQ_LINK & 0x80))
                _setup_timer__FPUlUl(&connect_timer, 500);
            else
                _setup_timer__FPUlUl(&connect_timer, ((OIS(3) & 0xf8) >> 3) * 5);
            ec_estab_phase = DETECT;
        }
    } else if (REQ_LINK & 0x02) {
        if (REQ_LINK & 0x40)
            _setup_timer__FPUlUl(&connect_timer, (OIS(3) >> 3) * 5);
        else
            _setup_timer__FPUlUl(&connect_timer, 0);
        ec_estab_phase = FALLBACK;
    }
}

/* V.42 7.2.1: the originator sends DC1 in alternating parity. The answerer replies EC, or E NUL for no
   error control. If OIS(10) & 0x10 is set, an answerer that would reply EC sends EM first. */
static void DetectPhase(void)
{
    if (ans_org) {
        TxPattern(0x91, 0x11);
        RxPattern();
        if (char_detected == GOT_ALT) {
            BMR(27) = 0;
            _setup_timer__FPUlUl(&connect_timer, 0);
            ec_estab_phase = FALLBACK;
        } else if (char_detected == GOT_ADP || char_detected == GOT_FLAGS) {
            BMR(27) &= 0xfe;
            BMR(27) |= 0x80;
            _setup_timer__FPUlUl(&connect_timer, 20);
            SetHdlc();
            ec_estab_phase = FLAGS;
        } else if (char_detected == GOT_NO_EC) {
            BMR(27) |= 0x08;
            Fallback();
            return;
        }
    } else {
        RxPattern();
        if (BMR(29) & 0x08) {
            BMR(27) = 0;
            _setup_timer__FPUlUl(&connect_timer, 0);
            ec_estab_phase = FALLBACK;
            return;
        }
        if (char_detected == GOT_ODP || countx) {
            if (REQ_LINK & 0x80) {
                if ((OIS(10) & 0x10) && !mdp_sent) {
                    if (countx < 10) {
                        TxPattern('M', 'E');
                    } else {
                        mdp_sent = 1;
                        countx = 0;
                        TxPattern('C', 'E');
                    }
                } else {
                    TxPattern('C', 'E');
                }
            } else {
                TxPattern(0, 'E');
            }
        }
        if (char_detected == GOT_FLAGS || countx > 21) {
            if (REQ_LINK & 0x80) {
                if (char_detected != GOT_FLAGS) {
                    _setup_timer__FPUlUl(&connect_timer, 100);
                    ec_estab_phase = REPEAT_ADP;
                } else {
                    BMR(27) &= 0xfe;
                    BMR(27) |= 0x80;
                    _setup_timer__FPUlUl(&connect_timer, 1200);
                    SetHdlc();
                    ec_estab_phase = LAPM;
                }
            } else {
                Fallback();
            }
        }
    }
    if (_timer_expired__FUl(connect_timer)) {
        if (REQ_LINK & 0x01) {
            Fallback();
        } else {
            BMR(27) |= 0x80;
            _setup_timer__FPUlUl(&connect_timer, 1200);
            SetHdlc();
            ec_estab_phase = LAPM;
        }
    }
}

static void RxPattern(void)
{
    unsigned char was = char_detected;

    if (!async_in_cntr_bak) {
        _dce_get_rx_data__FPPUcPUs(&async_in_pntr, &async_in_cntr);
        async_in_cntr_bak = async_in_cntr;
        async_in_pntr_bak = async_in_pntr;
    }
    if (!async_in_cntr_bak)
        return;
    while (was == char_detected && async_in_cntr_bak) {
        MatchPattern(*async_in_pntr_bak++);
        async_in_cntr_bak--;
    }
    if (async_in_cntr_bak == 0) {
        if ((!ans_org && (REQ_LINK & 0x02)) || ec_estab_phase == FALLBACK_WAIT) {
            async_in_cntr_bak = async_in_cntr;
            async_in_pntr_bak = async_in_pntr;
        }
        KeepText();
        _dce_rx_data_done__Fv();
    }
}

static void SendFlags(void)
{
    if (_timer_expired__FUl(connect_timer)) {
        _setup_timer__FPUlUl(&connect_timer, 1200);
        ec_estab_phase = LAPM;
    }
}

static void LapmPhase(void)
{
    _v42__Fv();
    if (BMR(27) & 0x02) {
        BMR(27) = 0;
        DropLink();
    }
    if (BMR(27) & 0x10)
        _link_made__Fv();
    if (!(REQ_LINK & 0x08) && _timer_expired__FUl(connect_timer)) {
        BMR(27) = 0;
        StatisticInfo.linkEnd = 1;
        DropLink();
    }
}

static void DropLink(void)
{
    if (STATUS_BITS & 0x02) {
        Fallback();
        return;
    }
    BMR(27) &= 0x08;
    BMR(29) = 0;
    BMR(25) = 0x7f;
    scm_main_phase = 0;
}

static void Fallback(void)
{
    if (STATUS_BITS & 0x02)
        REQ_LINK |= 0x01;
    BMR(27) &= 0x08;
    BMR(29) = 0;
    BMR(25) = 0x7f;
    if (!(REQ_LINK & 0x11)) {
        DropLink();
        StatisticInfo.linkEnd = 1;
    } else {
        if (!(REQ_LINK & 0x10) && (OIS(1) & 0x40))
            SendText();
        _link_made__Fv();
    }
}

/* a remote without V.42 sends plain text; keep it until Fallback, which sends it to the host only if
   OIS(1) & 0x40 is set and REQ_LINK & 0x10 is clear */
static void KeepText(void)
{
    if (!(BMR(29) & 0x08) && (OIS(1) & 0xc0) && !(BMR(25) & 0x80) && (REQ_LINK & 0x01)
        && _timer_expired__FUl(invalid_data_timer) && (ans_org || !countx)) {
        if ((async_in_cntr_bak = async_in_cntr) != 0) {
            async_in_pntr_bak = async_in_pntr;
            StoreText();
            async_in_pntr_bak = async_in_pntr;
            async_in_cntr_bak = 0;
        }
    }
}

static void StoreText(void)
{
    unsigned char stop;
    unsigned short limit;
    unsigned short n;
    unsigned char *p;
    unsigned short *cnt;
    CommonBuffer *buf;

    if (OIS(1) & 0x80)
        stop = OIS(2) & 0x7f;
    else
        stop = NO_STOP; /* matches no 7 bit character */
    if (OIS(1) & 0x40)
        limit = 512;
    else
        limit = 4000;
    buf = &common_buffer;
    p = buf->text.data;
    cnt = &buf->text.cnt;
    n = *cnt;
    while (async_in_cntr_bak--) {
        if ((*async_in_pntr_bak & 0x7f) != 0x11)
            p[n++] = *async_in_pntr_bak;
        if ((*async_in_pntr_bak++ & 0x7f) == stop || n > limit)
            BMR(25) |= 0x80;
    }
    async_in_cntr_bak = 0;
    *cnt = n;
}

static void SendText(void)
{
    unsigned short *cnt = &common_buffer.text.cnt;

    if (*cnt) {
        unsigned short n = *cnt++;

        SendToHost((unsigned char *)cnt, n);
    }
}

static void TxPattern(unsigned char a, unsigned char b)
{
    unsigned char *p;
    unsigned char n;

    if (_dce_set_tx_data__FPPUc(&p)) {
        for (n = 0; n < (unsigned char)128; n++) {
            if (countx++ % 2)
                *p++ = a;
            else
                *p++ = b;
        }
        _dce_tx_data_done__FUsc(n, 1);
    }
}

/* counts bytes that continue an alternating pattern; any other byte resets the count to 0 */
static void MatchPattern(unsigned char c)
{
    unsigned char was = detect_cnt;

    switch (c) {
    case 0x11:
        if (lastByte == 0x91)
            detect_cnt++;
        break;
    case 0x91:
        if (lastByte == 0x11) {
            if (detect_cnt++ >= 4)
                char_detected = GOT_ODP;
        }
        break;
    case 'E':
        if (lastByte == 'C' || lastByte == 0 || lastByte == 'M')
            detect_cnt++;
        break;
    case 'C':
        if (lastByte == 'E') {
            if (detect_cnt++ >= 2)
                char_detected = GOT_ADP;
        }
        break;
    case 0:
        if (lastByte == 'E') {
            if (detect_cnt++ >= 4)
                char_detected = GOT_NO_EC;
        }
        break;
    case 'M':
        if (lastByte == 'E') {
            if ((OIS(10) & 0x30) && detect_cnt++ >= 2)
                char_detected = GOT_ALT;
        }
        break;
    case 0x3f:
        if (lastByte == 0x7e)
            detect_cnt++;
        break;
    case 0x7e:
        if (lastByte == 0x3f) {
            if (detect_cnt++ >= 32)
                char_detected = GOT_FLAGS;
        }
        break;
    }
    lastByte = c;
    if (was == detect_cnt)
        detect_cnt = 0;
}

static void InitParameters(void)
{
    unsigned char dict;

    xid_rec = 0;
    timer_t401_max = (OIS(8) & 0x3f) * 10 + 400;
    p0 = (OIS(11) & 0x0c) >> 2;
    dict = OIS(19) & 0xc0;
    if (dict == 0)
        p1 = 512;
    else if (dict == 0x40)
        p1 = 1024;
    else if (dict == 0x80)
        p1 = 2048;
    else
        p1 = 1024;
    if (p1 > 1024)
        p1 = 1024;
    p2 = (OIS(19) & ~0xc0) + 6;
    bis_accept = 0;
    if (OIS(8) & 0x80)
        s_rej = 0x04;
    else
        s_rej = 0;
    if (OIS(8) & 0x40)
        crc = 1;
    else
        crc = 0;
    if (OIS(9) & 0x80)
        loopb = 0x20;
    else
        loopb = 0;
    n400 = (OIS(0) & 0xf0) >> 4;
    n401_tx = OIS(1) & 0x30;
    n401_tx = (n401_tx << 2) + 64;
    n401_rx = n401_tx;
    win_k_tx = OIS(9) & 0x1f;
    if (win_k_tx < 15)
        win_k_rx = 15;
    else
        win_k_rx = win_k_tx;
    if (REQ_LINK & 0x40)
        ans_org = 1;
    else
        ans_org = 0;
    p0_init = p0;
    p1_init = p1;
    p2_init = p2;
    s_rej_init = s_rej;
    crc_init = crc;
    loopb_init = loopb;
    n401_rx_init = n401_rx;
    n401_tx_init = n401_tx;
    win_k_tx_init = win_k_tx;
    win_k_rx_init = win_k_rx;
    RR_CNT = 0;
    RR_READ = RR_BUFFER;
    RR_WRITE = RR_BUFFER;
    RR_TOPP = RR_BUFFER + 4095;
    rr_shadow_ptr = RR_BUFFER;
    rr_cnt_shadow = 0;
    tm_lnt = 4096;
    TM_CNT = 0;
    TM_BUFFER = TM_BUFFER_ARRAY;
    TM_READ = TM_BUFFER;
    TM_WRITE = TM_BUFFER;
    TM_TOPP = TM_BUFFER + 4095;
    tm_shadow_ptr = TM_BUFFER;
    tm_cnt_shadow = 0;
    tm_read_temp = TM_BUFFER;
    tm_frame_address = retrans_array;
    tm_frame_length = retrans_array + 128;
    *tm_frame_address = 0;
    srej_buff_topp = srej_buffer + 1035;
    overflow_read = overflow_write = overflow_cnt = 0;
}

static void SetHdlc(void)
{
    BMR(29) |= 0x40;
    _dce_clr_rx_buff__Fv();
    _dce_clr_tx_buff__Fv();
    _configure_dce__FUc(8);
}

static void SendToHost(unsigned char *p, unsigned short n)
{
    unsigned char *dst;
    unsigned short room;
    unsigned short done;

    while (n) {
        done = 0;
        room = _vxd_dte_set_tx_data__FPPUc(&dst);
        if (room) {
            for (; n && done < room; done++, n--)
                *dst++ = *p++;
            _vxd_dte_tx_data_done__FUs(done);
        } else {
            return;
        }
    }
}
