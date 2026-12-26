/* NexGen (0xbf35c): ETD LAN adapter setup, transmit ring, receive pointers and G2 register access. */
typedef struct {
    int errpkt;
    int xmit;
    int rcvmod;
    int filter;
    int trns;
    int mode;
} EtdCfg;

typedef struct {
    unsigned long rcr;
    unsigned long tcr;
    unsigned long txaddr[4];
    unsigned long rxend;
    unsigned short txcfg;
    unsigned short pad30;
    unsigned long rxptr;
    unsigned short rxrd;
    unsigned short imr;
    unsigned short rxlen;
    unsigned char txcnt;
    unsigned char txhead;
    unsigned char txtail;
    unsigned char pad45[3];
    int link;
    struct {
        unsigned long x[26];
    } stats;
} EtdWork;

typedef void (*EtdLogCb)(unsigned long arg, char *msg, int code);

extern EtdCfg ETMainControl;
extern EtdWork ETMainAdapter;
extern volatile int ETMainSendDone;
extern volatile int ETMainXmitEnable;
extern EtdLogCb ETMainErrFn;
extern unsigned long ETMainErrObj;
extern char ETMiscErrMsg[];

extern void ETD_DlcWait(unsigned long usec);
extern int sprintf(char *buf, const char *fmt, ...);
extern int ETD_IsLinkUp(int *st);
extern long syG2Read(void *src, void *dst, int unit, unsigned long n, int a, int b);
extern long syG2Write(void *src, unsigned long dst, int unit, unsigned long n, int a, int b);

int ETD_IsCardEnable(void);
unsigned long ETD_G2Read8(unsigned long a);
unsigned long ETD_G2Read16(unsigned long a);
unsigned long ETD_G2Read32(unsigned long a);
void ETD_G2Write8(unsigned long a, unsigned char v);
void ETD_G2Write16(unsigned long a, unsigned short v);
void ETD_G2Write32(unsigned long a, unsigned long v);

int ETD_MadisonInit(void)
{
    ETD_G2Write32(0xa1001418, 0x5a14a501);
    ETD_DlcWait(2000);
    if (!ETD_IsCardEnable()) {
        return -1;
    }
    ETD_G2Write32(0xa1001420, 0x1000000);
    ETD_G2Write32(0xa1001424, 0x1000000);
    ETD_G2Write32(0xa1001428, 0x1840000);
    ETD_G2Write32(0xa1001414, 1);
    ETD_G2Write32(0xa1001434, 1);
    return 0;
}

void ETD_PciInit(void)
{
    unsigned short w;
    unsigned char v;

    ETD_G2Write16(0xa1001606, 0xf900);
    ETD_G2Write32(0xa1001630, 0);
    ETD_G2Write8(0xa100163c, 0);
    ETD_G2Write8(0xa100160d, 0xf0);
    w = ETD_G2Read16(0xa1001604);
    w |= 6;
    ETD_G2Write16(0xa1001604, w);
    ETD_G2Write32(0xa1001614, 0x1000000);
    v = ETD_G2Read8(0xa1001650);
    if (v & 1) {
        w = ETD_G2Read16(0xa1001654);
        w &= 0xfffc;
        w |= 0x8000;
        ETD_G2Write16(0xa1001654, w);
    }
}

void ETD_DriverInit(void)
{
    int i;

    ETMainAdapter.rxend = 0x1844000;
    ETMainAdapter.txaddr[0] = 0x1846000;
    ETMainAdapter.txaddr[1] = 0x1846800;
    ETMainAdapter.txaddr[2] = 0x1847000;
    ETMainAdapter.txaddr[3] = 0x1847800;
    ETMainSendDone = 1;
    for (i = 0; (unsigned int)i < 26; i++) {
        ((int *)&ETMainAdapter.stats)[i] = 0;
    }
    ETMainAdapter.tcr = 0x3000100;
    switch (ETMainControl.mode) {
        case 1:
        ETMainAdapter.tcr |= 0x20000;
        break;
        case 2:
        ETMainAdapter.tcr |= 0x40000;
        break;
        case 3:
        ETMainAdapter.tcr |= 0x60000;
        break;
        case 0:
        break;
        default:
        break;
    }
    ETMainAdapter.rcr = 0x4980;
    if (ETMainControl.errpkt) {
        ETMainAdapter.rcr = ETMainAdapter.rcr | 0x30;
    }
    switch (ETMainControl.rcvmod) {
        case 5:
        ETMainAdapter.rcr |= 1;
        /* fall through */
        case 4:
        case 3:
        ETMainAdapter.rcr |= 4;
        /* fall through */
        case 2:
        ETMainAdapter.rcr |= 8;
        /* fall through */
        case 1:
        ETMainAdapter.rcr |= 2;
        /* fall through */
        case 0:
        default:
        break;
    }
    switch (ETMainControl.xmit) {
        case 0:
        ETMainAdapter.txcfg = 0x1000;
        break;
        case 4:
        ETMainAdapter.txcfg = 0x2100;
        break;
        case 3:
        ETMainAdapter.txcfg = 0x2000;
        break;
        case 2:
        ETMainAdapter.txcfg = 0x100;
        break;
        case 1:
        default:
        ETMainAdapter.txcfg = 0;
        break;
    }
}

int ETD_CardInit(void)
{
    unsigned char v;
    int st;
    unsigned char c;
    int i;

    ETD_G2Write8(0xa1001737, 16);
    ETMainXmitEnable = 0;
    ETMainAdapter.rxptr = 0x1840000;
    ETMainAdapter.rxrd = 0xfff0;
    ETMainAdapter.txcnt = 0;
    ETMainAdapter.txhead = 0;
    ETMainAdapter.txtail = 0;
    for (i = 0; i < 1000; i++) {
        c = ETD_G2Read8(0xa1001737);
        if (!(c & 16)) {
            break;
        }
    }
    v = ETD_G2Read8(0xa10017d8);
    ETD_G2Write8(0xa10017d8, v | 4);
    ETD_G2Write8(0xa1001750, 0xc0);
    v = ETD_G2Read8(0xa1001752);
    ETD_G2Write8(0xa1001752, (v | 0x80) & 0xbf);
    ETD_G2Write8(0xa1001750, 0);
    if (ETD_IsLinkUp(&st) == 1) {
        ETMainAdapter.link = 1;
    } else {
        ETMainAdapter.link = 0;
    }
    ETD_G2Write32(0xa1001730, ETMainAdapter.rxptr);
    ETD_G2Write16(0xa1001738, ETMainAdapter.rxrd);
    ETD_G2Write32(0xa1001720, ETMainAdapter.txaddr[0]);
    ETD_G2Write32(0xa1001724, ETMainAdapter.txaddr[1]);
    ETD_G2Write32(0xa1001728, ETMainAdapter.txaddr[2]);
    ETD_G2Write32(0xa100172c, ETMainAdapter.txaddr[3]);
    ETD_G2Write32(0xa1001708, -1);
    ETD_G2Write32(0xa100170c, -1);
    ETD_G2Write8(0xa1001750, 0xc0);
    ETD_G2Write16(0xa1001762, ETMainAdapter.txcfg);
    ETD_G2Write8(0xa1001750, 0);
    return 0;
}

void ETD_ReceiveReset(void)
{
    unsigned char v;

    v = ETD_G2Read8(0xa1001737);
    v &= 0xf7;
    ETD_G2Write8(0xa1001737, v);
    v = ETD_G2Read8(0xa1001737);
    v |= 8;
    ETD_G2Write8(0xa1001737, v);
    ETD_G2Write32(0xa1001744, ETMainAdapter.rcr);
    ETMainAdapter.rxptr = 0x1840000;
    ETMainAdapter.rxrd = 0xfff0;
}

void ETD_SendFrame(int n)
{
    if (n < 60) {
        n = 60;
    }
    ETD_G2Write32(0xa1001710 + ETMainAdapter.txhead * 4, n | 0x200000);
    ETMainAdapter.txcnt++;
    ETMainAdapter.txhead = (ETMainAdapter.txhead + 1) & 3;
}

void ETD_RecvBufManage(void)
{
    ETMainAdapter.rxrd = (ETMainAdapter.rxrd + ETMainAdapter.rxlen + 7) & 0xfffc;
    ETMainAdapter.rxptr = (ETMainAdapter.rxptr + ETMainAdapter.rxlen + 3) & ~3;
    if (ETMainAdapter.rxptr >= ETMainAdapter.rxend) {
        ETMainAdapter.rxptr = ETMainAdapter.rxptr - ETMainAdapter.rxend + 0x1840000;
    }
    ETD_G2Write32(0xa1001738, ETMainAdapter.rxrd);
}

int ETD_RecvBufCheck(unsigned short n)
{
    unsigned short wr;
    unsigned short d;

    wr = ETD_G2Read16(0xa100173a);
    if (wr >= ETMainAdapter.rxrd) {
        d = wr - ETMainAdapter.rxrd;
    } else {
        d = 0x4000 - ETMainAdapter.rxrd + wr;
    }
    return d > n;
}

int ETD_IsCardEnable(void)
{
    unsigned long v;

    v = ETD_G2Read32(0xa1001418);
    return v == 1 ? 1 : 0;
}

void ETD_ErrCallback(int code, char *fn, char *msg)
{
    if (ETMainErrFn) {
        sprintf(ETMiscErrMsg, "%s %s", fn, msg);
        ETMainErrFn(ETMainErrObj, ETMiscErrMsg, code);
    }
}

unsigned long ETD_G2Read8(unsigned long a)
{
    char v;

    syG2Read((void *)a, &v, 1, 1, 1, 1);
    return v;
}

unsigned long ETD_G2Read16(unsigned long a)
{
    short v;

    syG2Read((void *)a, &v, 2, 1, 1, 1);
    return v;
}

unsigned long ETD_G2Read32(unsigned long a)
{
    unsigned long v;
    unsigned long r;

    syG2Read((void *)a, &v, 4, 1, 1, 1);
    r = v;
    return r;
}

void ETD_G2Write8(unsigned long a, unsigned char v)
{
    syG2Write(&v, a, 1, 1, 1, 1);
}

void ETD_G2Write16(unsigned long a, unsigned short v)
{
    syG2Write(&v, a, 2, 1, 1, 1);
}

void ETD_G2Write32(unsigned long a, unsigned long v)
{
    syG2Write(&v, a, 4, 1, 1, 1);
}
