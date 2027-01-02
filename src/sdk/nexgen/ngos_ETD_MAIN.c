/* NexGen ETD LAN adapter driver: setup, transmit, receive and interrupts. */
#define get_imask() _builtin_get_imask()
#define set_imask(m) _builtin_set_imask(m)

#define ETD_READY 0x53504147

typedef struct {
    int errpkt;
    int xmit;
    int rcvmod;
    int filter;
    int trns;
} EtdPrm;

typedef struct {
    EtdPrm prm;
    int mode;
} EtdCfg;

typedef struct {
    unsigned long rxbase;
    unsigned long rxend;
    unsigned long txaddr[6];
    unsigned long rxptr;
    char pad36[2];
    unsigned short imr;
    unsigned short rxlen;
    unsigned char txcnt;
    unsigned char txhead;
    unsigned char txtail;
    char pad45[3];
    int link;
    unsigned long txok;
    unsigned long rxok;
    unsigned long txdma;
    unsigned long txbytes;
    unsigned long rxbytes;
    unsigned long txdmabytes;
    unsigned long txabort;
    unsigned long rxmissed;
    unsigned long coll;
    unsigned long txabcnt;
    unsigned long rxrunt;
    unsigned long rxalign;
    unsigned long rxlong;
    unsigned long rxcrc;
    char pad108[8];
    unsigned long rxdrop;
    unsigned long txund;
    unsigned long txcs;
    unsigned long rxmc;
    unsigned long rxbc;
    unsigned long rxlarge;
    unsigned long ovr;
    unsigned long txerr;
    unsigned long rxerr;
    unsigned long lost;
} EtdWork;

typedef void (*EtdRecvCb)(unsigned long arg, unsigned long len, char *buf);
typedef void (*EtdSendCb)(unsigned long arg, char *buf);
typedef void (*EtdStatCb)(unsigned long arg, int st);

extern volatile unsigned long ETMainMark;
extern int ETMainChainID;
extern EtdRecvCb ETMainRecvFn;
extern EtdSendCb ETMainSendFn;
extern void *ETMainErrFn;
extern EtdStatCb ETMainLinkFn;
extern unsigned long ETMainRecvObj;
extern unsigned long ETMainSendObj;
extern unsigned long ETMainErrObj;
extern unsigned long ETMainLinkObj;
extern EtdCfg ETMainControl;
extern char *ETMainRecvBuf;
extern int ETMainG2DMAHandle;
extern volatile int ETMainTrns;
extern volatile int ETMainXmitEnable;
extern volatile int ETMainSendDone;
extern volatile unsigned long ETMainSendSize;
extern char *ETMainSendBuf;
extern EtdWork ETMainAdapter;

const char etg_drv_build[] = "\nETD Ver.1.01 Build:Oct 12 2000 18:33:01\n";

char etdName_Init[] = "ETD_Init():";
char etdName_Diag[] = "ETD_Diag():";
char etdName_SetEthAddr[] = "ETD_SetEthAddr():";
char etdName_GetEthAddr[] = "ETD_GetEthAddr():";
char etdName_SetCtlPrm[] = "ETD_SetCtlPrm():";
char etdName_GetCtlPrm[] = "ETD_GetCtlPrm():";
char etdName_CtlXmit[] = "ETD_CtlXmit():";
char etdName_GetEthXinf[] = "ETD_GetEthXinf():";
char etdName_SetRecvBuf[] = "ETD_SetRecvBuf():";
char etdName_SetSendBuf[] = "ETD_SetSendBuf():";
char etdName_MainDlcInt[] = "ETMain/ETD_MainDlcInt():";
char etdName_ReceiveComplete[] = "ETMain/ETD_ReceiveComplete():";
char etdName_TransferSendFrame[] = "ETMain/ETD_TransferSendFrame():";
char etdName_TransferRecvFrame[] = "ETMain/ETD_TransferRecvFrame():";
char etdName_G2DmaFuncSend[] = "ETMain/ETD_G2DmaFuncSend():";
char etdName_G2DmaFuncRecv[] = "ETMain/ETD_G2DmaFuncRecv():";
char etdMsg_notReady[] = "driver is not ready";
char etdMsg_badBufferAlign[] = "illegal buffer align";
char etdMsg_badBufferSize[] = "buffer size error";
char etdMsg_nullPointer[] = "pointer is null";
char etdMsg_badParam1[] = "illegal param 1";
char etdMsg_badParam2[] = "illegal param 2";
char etdMsg_badErrpkt[] = "illegal errpkt param";
char etdMsg_badXmit[] = "illegal xmit param";
char etdMsg_badRcvmod[] = "illegal rcvmod param";
char etdMsg_badTrns[] = "illegal trns param";
char etdMsg_dmaBusy[] = "DMA busy";
char etdMsg_sendBusy[] = "send packet busy";
char etdMsg_nullCallback[] = "callback func is null";
char etdMsg_madisonError[] = "MADISON error";
char etdMsg_lancError[] = "LANC error";
char etdMsg_diagError[] = "diagnosis error";
char etdMsg_badIsr[] = "illegal ISR";

extern void ETD_DlcWait(int a);
extern int ETD_MadisonInit(void);
extern void ETD_PciInit(void);
extern void ETD_DriverInit(void);
extern int ETD_CardInit(void);
extern void ETD_ReceiveReset(void);
extern void ETD_SendFrame(unsigned long n);
extern void ETD_RecvBufManage(void);
extern int ETD_RecvBufCheck(int a);
extern void ETD_ErrCallback(int code, char *fn, char *msg);
extern unsigned char ETD_G2Read8(unsigned long a);
extern unsigned short ETD_G2Read16(unsigned long a);
extern unsigned long ETD_G2Read32(unsigned long a);
extern void ETD_G2Write8(unsigned long a, unsigned char v);
extern void ETD_G2Write16(unsigned long a, unsigned short v);
extern void ETD_G2Write32(unsigned long a, unsigned long v);
extern int ETD_DiagMain(void);
extern int syExtIntAddHandler(int a, void (*f)(void), int b, int c);
extern void syExIntDeleteHandler(int h);
extern long syG2DmaClose(int h);
extern long syG2DmaOpen(int *h, int a);
extern long syG2Read(unsigned long src, void *dst, int unit, unsigned long n, int a, int b);
extern long syG2Write(void *src, unsigned long dst, int unit, unsigned long n, int a, int b);
extern void syCacheOCBP(void *p, unsigned long n);
extern void syCacheOCBI(void *p, unsigned long n);
extern void syG2DmaSetPrm(int h, unsigned long port, void *p, unsigned long n, int a, int b, int c,
                        void (*f)(), unsigned long arg);
extern long syG2DmaTrigger(int h, int a);

void ETD_Finish(void);
int ETD_Diag(void);
void ETD_MainDlcInt(void);
int ETD_ReceiveFrame(void);
int ETD_ReceiveComplete(void);
int ETD_TransmitComplete(void);
void ETD_ReleaseDescriptor(void);
void ETD_TransferSendFrame(void);
void ETD_TransferRecvFrame(unsigned long src, char *buf, unsigned long len);
void ETD_G2DmaFuncSend(int size);
void ETD_G2DmaFuncRecv(char *buf);

int ETD_Init(void)
{
    int r;
    int i;

    if (ETMainMark == ETD_READY) {
        ETD_Finish();
        ETD_DlcWait(1);
    }
    r = ETD_MadisonInit();
    if (r < 0) {
        ETD_ErrCallback(-2, etdName_Init, etdMsg_madisonError);
        return -2;
    }
    ETD_PciInit();
    ETMainChainID = syExtIntAddHandler(5, ETD_MainDlcInt, 16, 0);
    for (i = 0; i < 0x8000; i += 4)
        ETD_G2Write32(0xa1840000 + i, 0);
    ETMainRecvFn = 0;
    ETMainSendFn = 0;
    ETMainErrFn = 0;
    ETMainLinkFn = 0;
    ETMainControl.prm.errpkt = 0;
    ETMainControl.prm.xmit = 0;
    ETMainControl.prm.rcvmod = 0;
    ETMainControl.prm.filter = 0;
    ETMainControl.prm.trns = 0;
    ETMainControl.mode = 0;
    ETMainRecvBuf = 0;
    ETD_DriverInit();
    r = ETD_CardInit();
    if (r < 0) {
        ETD_ErrCallback(-3, etdName_Init, etdMsg_lancError);
        return -3;
    }
    ETMainMark = ETD_READY;
    return ETD_Diag();
}

void ETD_Finish(void)
{
    if (ETMainMark == ETD_READY) {
        syExIntDeleteHandler(ETMainChainID);
        ETD_G2Write32(0xa1001418, 0x5a14a500);
        ETMainMark = 0;
    }
}

void ETD_EntryRecvFunc(EtdRecvCb cb, unsigned long arg)
{
    ETMainRecvFn = cb;
    ETMainRecvObj = arg;
}

void ETD_EntrySendFunc(EtdSendCb cb, unsigned long arg)
{
    ETMainSendFn = cb;
    ETMainSendObj = arg;
}

void ETD_EntryErrFunc(void *cb, unsigned long arg)
{
    ETMainErrFn = cb;
    ETMainErrObj = arg;
}

void ETD_EntryLinkFunc(EtdStatCb cb, unsigned long arg)
{
    ETMainLinkFn = cb;
    ETMainLinkObj = arg;
}

int ETD_Diag(void)
{
    int r;

    if (ETMainMark != ETD_READY) {
        ETD_ErrCallback(-4, etdName_Diag, etdMsg_notReady);
        return -4;
    }
    r = ETD_DiagMain();
    if (r < 0) {
        ETD_ErrCallback(r, etdName_Diag, etdMsg_diagError);
        return r;
    }
    return 0;
}

int ETD_GetEthAddr(unsigned char *p)
{
    unsigned long v;

    if (ETMainMark != ETD_READY) {
        ETD_ErrCallback(-4, etdName_GetEthAddr, etdMsg_notReady);
        return -4;
    }
    if (p == 0) {
        ETD_ErrCallback(-12, etdName_GetEthAddr, etdMsg_nullPointer);
        return -12;
    }
    v = ETD_G2Read32(0xa1001700);
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
    v = ETD_G2Read32(0xa1001704);
    p[4] = v;
    p[5] = v >> 8;
    return 0;
}

int ETD_SetCtlPrm(EtdPrm *p)
{
    int r;
    if (ETMainMark != ETD_READY) {
        ETD_ErrCallback(-4, etdName_SetCtlPrm, etdMsg_notReady);
        return -4;
    }
    if (p == 0) {
        ETD_ErrCallback(-14, etdName_SetCtlPrm, etdMsg_nullPointer);
        return -14;
    }
    if (p->errpkt != 1 && p->errpkt != 0) {
        ETD_ErrCallback(-25, etdName_SetCtlPrm, etdMsg_badErrpkt);
        return -25;
    }
    if (p->xmit < 0 || p->xmit >= 5) {
        ETD_ErrCallback(-21, etdName_SetCtlPrm, etdMsg_badXmit);
        return -21;
    }
    if (p->rcvmod < 0 || p->rcvmod >= 6) {
        ETD_ErrCallback(-22, etdName_SetCtlPrm, etdMsg_badRcvmod);
        return -22;
    }
    if (p->trns < 0 || p->trns >= 2) {
        ETD_ErrCallback(-23, etdName_SetCtlPrm, etdMsg_badTrns);
        return -23;
    }
    ETMainControl.prm = *p;
    ETD_DriverInit();
    r = ETD_CardInit();
    if (r < 0) {
        ETD_ErrCallback(-3, etdName_SetCtlPrm, etdMsg_lancError);
        return -3;
    }
    return 0;
}

int ETD_IsLinkUp(int *st)
{
    int r;
    unsigned short w;
    unsigned char s;
    s = ETD_G2Read8(0xa1001758);
    if (!(s & 4)) {
        w = ETD_G2Read16(0xa1001762);
        if (s & 8) {
            if (w & 0x100)
                *st = 2;
            else
                *st = 1;
        } else {
            if (w & 0x100)
                *st = 4;
            else
                *st = 3;
        }
        r = 1;
    } else {
        *st = 0;
        r = 0;
    }
    if (ETMainLinkFn)
        (*ETMainLinkFn)(ETMainLinkObj, *st);
    return r;
}

int ETD_CtlXmit(int mode)
{
    if (ETMainMark != ETD_READY) {
        ETD_ErrCallback(-4, etdName_CtlXmit, etdMsg_notReady);
        return -4;
    }
    if (mode < 0 || mode >= 2) {
        ETD_ErrCallback(-24, etdName_CtlXmit, etdMsg_badParam1);
        return -24;
    }
    if (mode == 0) {
        ETD_DriverInit();
        ETD_CardInit();
        if (ETMainControl.prm.trns == 0) {
            syG2DmaClose(ETMainG2DMAHandle);
            ETMainG2DMAHandle = 0;
        }
    } else {
        if (ETMainControl.prm.trns == 0) {
            syG2DmaOpen(&ETMainG2DMAHandle, 2);
            if (ETMainG2DMAHandle == 0) {
                ETD_ErrCallback(-7, etdName_CtlXmit, etdMsg_dmaBusy);
                return -7;
            }
            ETMainTrns = 0;
        }
        ETD_G2Write8(0xa1001737, 12);
        ETMainXmitEnable = 1;
        ETD_G2Write32(0xa1001740, ETMainAdapter.rxend);
        ETD_G2Write32(0xa1001744, ETMainAdapter.rxbase);
        ETD_G2Write16(0xa100173e, 0xffff);
        ETMainAdapter.imr = 0x807f;
        ETD_G2Write16(0xa100173c, 0x807f);
    }
    return 0;
}

int ETD_SetRecvBuf(char *buf)
{
    if (ETMainMark != ETD_READY) {
        ETD_ErrCallback(-4, etdName_SetRecvBuf, etdMsg_notReady);
        return -4;
    }
    ETMainRecvBuf = buf;
    return 0;
}

int ETD_SetSendBuf(char *buf, unsigned long size)
{
    register int n;
    int im;
    int m;
    if (ETMainMark != ETD_READY) {
        ETD_ErrCallback(-4, etdName_SetSendBuf, etdMsg_notReady);
        return -4;
    }
    if (ETMainSendDone == 0 || ETMainXmitEnable == 0) {
        ETD_ErrCallback(-6, etdName_SetSendBuf, etdMsg_sendBusy);
        return -6;
    }
    if (size > 1792 || size < 1) {
        ETD_ErrCallback(-10, etdName_SetSendBuf, etdMsg_badBufferSize);
        return -10;
    }
    if ((unsigned long)buf & 1) {
        ETD_ErrCallback(-9, etdName_SetSendBuf, etdMsg_badBufferAlign);
        return -9;
    }
    if (buf == 0) {
        ETD_ErrCallback(-11, etdName_SetSendBuf, etdMsg_nullPointer);
        return -11;
    }
    im = get_imask();
    set_imask(15);
    ETMainSendDone = 0;
    ETMainSendSize = size;
    ETMainSendBuf = buf;
    ETMainAdapter.txdma = 0;
    ETMainAdapter.txdmabytes = 0;
    m = 4;
    n = ETMainAdapter.txcnt;
    if (ETMainControl.prm.trns == 0) {
        if (ETMainTrns == 0 && n < m) {
            ETMainAdapter.imr &= 0xffa0;
            ETD_G2Write16(0xa100173c, ETMainAdapter.imr);
            ETD_TransferSendFrame();
        }
    } else {
        if (n < m)
            ETD_TransferSendFrame();
    }
    set_imask(im);
    return 0;
}

int ETD_IsSendReady(void)
{
    if (ETMainSendDone != 0 && ETMainXmitEnable != 0)
        return 1;
    return 0;
}

void ETD_MainDlcInt(void)
{
    unsigned short s;
    int st;
    unsigned long t;
    ETD_G2Write16(0xa100173c, 0);
    s = ETD_G2Read16(0xa100173e);
    if (s == 0xffff) {
        ETD_CardInit();
        ETD_ErrCallback(1, etdName_MainDlcInt, etdMsg_badIsr);
    } else {
        s &= ETMainAdapter.imr;
        ETD_G2Write16(0xa100173e, s);
        if (s & 0x20) {
            ETD_G2Read16(0xa1001774);
            if (ETD_IsLinkUp(&st) == 1)
                ETMainAdapter.link = 1;
            else
                ETMainAdapter.link = 0;
        }
        if (s & 0x8000)
            ETMainAdapter.lost++;
        if (s & 0x53) {
            if (s & 0x10)
                ETMainAdapter.txerr++;
            if (s & 0x40) {
                ETMainAdapter.ovr++;
                t = ETD_G2Read32(0xa100174c) & 0xffffff;
                ETMainAdapter.rxmissed += t;
                ETD_G2Write32(0xa100174c, 0);
            }
            if (s & 2)
                ETMainAdapter.rxerr++;
            if (ETMainControl.prm.trns == 0) {
                if (ETD_ReceiveFrame() > 0)
                    ETMainAdapter.imr &= 0xffac;
            } else {
                while (ETD_ReceiveFrame() != 0)
                    ;
            }
        }
        if (s & 0xc) {
            if (ETD_TransmitComplete() != 0)
                ETMainAdapter.imr &= 0xffa0;
        }
    }
    ETD_G2Write16(0xa100173c, ETMainAdapter.imr);
}

int ETD_ReceiveFrame(void)
{
    struct {
        unsigned short st, len;
    }
    hdr;
    unsigned short st;
    unsigned char c;
    c = ETD_G2Read8(0xa1001737);
    if (c & 1)
        return 0;
    syG2Read(ETMainAdapter.rxptr | 0xa0000000, &hdr, 4, 1, 1, 1);
    ETMainAdapter.rxlen = hdr.len;
    st = hdr.st;
    ETMainAdapter.rxptr += 4;
    if (st & 1) {
        ETMainAdapter.rxok++;
        ETMainAdapter.rxbytes += hdr.len - 4;
        if (st & 0x4000)
            ETMainAdapter.rxbc++;
        else if (st & 0x2000)
            ETMainAdapter.rxlarge++;
        else if (st & 0x8000)
            ETMainAdapter.rxmc++;
        if (!(st & 0x18)) {
            if (ETD_ReceiveComplete())
                return 1;
            return -1;
        }
        if (st & 8) {
            ETMainAdapter.rxlong++;
            ETD_RecvBufManage();
            return -2;
        }
    }
    if (ETMainControl.prm.errpkt != 0) {
        if (st & 0x10)
            ETMainAdapter.rxcrc++;
        if (st & 4)
            ETMainAdapter.rxalign++;
        if (st & 2)
            ETMainAdapter.rxrunt++;
        ETD_RecvBufManage();
        return -2;
    } else {
        ETMainAdapter.rxdrop += 1;
        ETD_ReceiveReset();
        return -3;
    }
}

int ETD_ReceiveComplete(void)
{
    register long v;
    unsigned long len;
    unsigned short type;

    len = ETMainAdapter.rxlen - 4;
    if (len > 1514) {
        ETMainAdapter.rxlong++;
    } else {
        v = (ETMainAdapter.rxptr | 0xa0000000) + 12;
        syG2Read(v, &type, 2, 1, 1, 1);
        if (ETMainControl.prm.filter) {
            if (ETMainControl.prm.filter == -1 || ((ETMainControl.prm.filter & 1) && type == 0x608)
            || ((ETMainControl.prm.filter & 2) && type == 0x3580) || ((ETMainControl.prm.filter & 4) && type == 8)) {
                if ((v = (long)ETMainRecvFn) != 0) {
                    (*(EtdRecvCb)v)(ETMainRecvObj, len, 0);
                    if ((v = (long)ETMainRecvBuf) == 0) {
                        ETD_RecvBufManage();
                    } else if (v & 1) {
                        ETD_ErrCallback(-8, etdName_ReceiveComplete, etdMsg_badBufferAlign);
                        ETD_RecvBufManage();
                    } else {
                        ETD_TransferRecvFrame(ETMainAdapter.rxptr | 0xa0000000, (char *)v, len);
                    }
                    return ETMainTrns;
                } else {
                    ETD_ErrCallback(-17, etdName_ReceiveComplete, etdMsg_nullCallback);
                }
            }
        }
    }
    ETD_RecvBufManage();
    return 0;
}

int ETD_TransmitComplete(void)
{
    ETD_ReleaseDescriptor();
    if (ETMainSendSize > 0 && ETMainAdapter.txcnt < 4 && (ETMainControl.prm.trns != 0 || ETMainTrns == 0))
        ETD_TransferSendFrame();
    return ETMainTrns;
}

void ETD_ReleaseDescriptor(void)
{
    unsigned long v;
    while (ETMainAdapter.txcnt > 0) {
        v = ETD_G2Read32(0xa1001710 + ETMainAdapter.txtail * 4);
        if (v & 0x40000000) {
            ETD_G2Write32(0xa1001740, ETMainAdapter.rxbase | 1);
            ETMainAdapter.coll = 16 + ETMainAdapter.coll;
            ETMainAdapter.txabcnt++;
            ETMainAdapter.txabort++;
        } else if (!(v & 0x8000)) {
            break;
        } else {
            ETMainAdapter.txok++;
            ETMainAdapter.txbytes += v & 0x1fff;
            ETMainAdapter.coll += (v & 0xf000000) >> 24;
            if (v & 0x80000000)
                ETMainAdapter.txund++;
            if (v & 0x20000000)
                ETMainAdapter.txcs++;
            ETMainAdapter.txcnt--;
            ETMainAdapter.txtail = (ETMainAdapter.txtail + 1) & 3;
        }
    }
}

void ETD_TransferSendFrame(void)
{
    char *buf;
    unsigned long size;
    unsigned long dst;
    unsigned long off;
    unsigned long n;

    buf = ETMainSendBuf;
    dst = ETMainAdapter.txaddr[ETMainAdapter.txhead];
    size = ETMainSendSize;
    if (ETMainControl.prm.trns == 0) {
        ETMainTrns = 1;
        off = (unsigned long)buf & 31;
        buf -= off;
        dst -= off;
        n = (off + size + 31) & ~31;
        ETD_G2Write32(0xa100142c, dst);
        syCacheOCBP(buf, size);
        syG2DmaSetPrm(ETMainG2DMAHandle, 0xa1848000, buf, n, 0, 0, 1, (void (*)())ETD_G2DmaFuncSend, size);
        ETMainSendSize = 0;
        syG2DmaTrigger(ETMainG2DMAHandle, 0);
    } else {
        syG2Write(buf, dst | 0xa0000000, 2, size >> 1, 1, 1);
        ETMainSendSize = 0;
        ETMainAdapter.txdma++;
        ETMainAdapter.txdmabytes += size;
        ETD_SendFrame(size);
        ETMainSendDone = 1;
        if (ETMainSendFn)
            (*ETMainSendFn)(ETMainSendObj, ETMainSendBuf);
        else
            ETD_ErrCallback(-17, etdName_TransferSendFrame, etdMsg_nullCallback);
    }
}

void ETD_TransferRecvFrame(unsigned long src, char *buf, unsigned long len)
{
    unsigned long off;
    unsigned long n;
    char *b;

    if (ETMainControl.prm.trns == 0) {
        ETMainTrns = 1;
        off = (unsigned long)buf & 31;
        b = buf - off;
        src -= off;
        n = (len + off + 31) & ~31;
        ETD_G2Write32(0xa100142c, src);
        syCacheOCBI(b, n);
        syG2DmaSetPrm(ETMainG2DMAHandle, 0xa1848000, b, n, 1, 0, 1, (void (*)())ETD_G2DmaFuncRecv, (unsigned long)buf);
        syG2DmaTrigger(ETMainG2DMAHandle, 0);
    } else {
        syG2Read(src, buf, 2, len >> 1, 1, 1);
        ETD_RecvBufManage();
        if (ETMainRecvFn)
            (*ETMainRecvFn)(ETMainRecvObj, 0, buf);
        else
            ETD_ErrCallback(-17, etdName_TransferRecvFrame, etdMsg_nullCallback);
    }
}

void ETD_G2DmaFuncSend(int size)
{
    int r;
    ETMainTrns = 0;
    ETMainAdapter.txdma++;
    ETMainAdapter.txdmabytes += size;
    ETD_SendFrame(size);
    do {
        r = ETD_ReceiveFrame();
    } while (r < 0);
    ETMainSendDone = 1;
    ETMainAdapter.imr |= r == 0 ? 95 : 12;
    if (ETMainSendFn)
        (*ETMainSendFn)(ETMainSendObj, ETMainSendBuf);
    else
        ETD_ErrCallback(-17, etdName_G2DmaFuncSend, etdMsg_nullCallback);
    ETD_G2Write16(0xa100173c, ETMainAdapter.imr);
}

void ETD_G2DmaFuncRecv(char *buf)
{
    int r;
    ETMainTrns = 0;
    ETD_RecvBufManage();
    if (ETMainRecvFn)
        (*ETMainRecvFn)(ETMainRecvObj, 0, buf);
    else
        ETD_ErrCallback(-17, etdName_G2DmaFuncRecv, etdMsg_nullCallback);
    while (ETD_RecvBufCheck(0x2000) != 0) {
        r = ETD_ReceiveFrame();
        if (r > 0)
            return;
        if (r == 0)
            break;
    }
    ETD_G2Write16(0xa100173c, ETMainAdapter.imr & 0xfff3);
    if (ETMainSendSize > 0) {
        if (ETMainAdapter.txcnt == 4)
            ETD_ReleaseDescriptor();
        if (ETMainAdapter.txcnt < 4) {
            ETMainAdapter.imr &= 0xfff3;
            ETD_TransferSendFrame();
        } else {
            ETMainAdapter.imr |= 12;
        }
    } else {
        do {
            r = ETD_ReceiveFrame();
        } while (r < 0);
        if (r == 0)
            ETMainAdapter.imr |= 83;
    }
    ETD_G2Write16(0xa100173c, ETMainAdapter.imr);
}
