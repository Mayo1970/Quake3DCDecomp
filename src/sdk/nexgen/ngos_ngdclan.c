/* NexGen DCLAN network driver glue over the ETD LAN adapter driver: open and close. */
typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int f8;
    int f12;
    unsigned int flags;
    char *data;
    unsigned int len;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGqueue;

typedef struct NGifnet {
    int f0[3];
    unsigned int flags;
    int f16[11];
    NGqueue snd;
    int f72[7];
    int ierrors;
    int f104[2];
    int iqdrops;
    int f116;
    unsigned int obytes;
    int oerrors;
    int ocoll;
    int opackets;
    int odrops;
    int f140[2];
    int media;
    int state;
    int f156[2];
    unsigned char addr[6];
} NGifnet;

typedef struct {
    int a;
    int media;
    int c;
    int d;
    int e;
} ETDprm;

typedef struct {
    const char *name;
    int type;
    int flags;
    int mtu;
    int speed;
    int pad;
    int (*open)(NGifnet *);
    int (*close)(NGifnet *);
    int (*output)();
    void (*start)(NGifnet *);
    int (*cntl)();
} NGnetdrv;

extern int ngOSIntrCtl(int);
extern int ngOSClockGetTime(void);
extern int syExtChkConnect(int);
extern int ETD_Init(void);
extern void ETD_Finish(void);
extern int ETD_SetCtlPrm(ETDprm *);
extern void ETD_EntryRecvFunc(void (*)(), NGifnet *);
extern void ETD_EntrySendFunc(void (*)(), NGifnet *);
extern void ETD_EntryErrFunc(void (*)(), NGifnet *);
extern void ETD_EntryLinkFunc(void (*)(), NGifnet *);
extern int ETD_GetEthAddr(unsigned char *);
extern int ETD_IsLinkUp(int *);
extern int ETD_CtlXmit(int);
extern int ETD_SetRecvBuf(char *);
extern int ETD_SetSendBuf(char *, unsigned int);
extern void ngIfBufAttach(NGifnet *, NGbuf *);
extern NGbuf *ngIfBufDetach(NGifnet *, char *);
extern void ngEtherInput(NGifnet *, NGbuf *, int);
extern int ngEtherOutput();
extern int ngEtherCntl();
extern int ngOS_clock_freq;
extern NGqueue ngBuf_freeq;
extern unsigned int ngBufDataMax;
extern int ngBufDataOffset;

#define DEQUEUE(q, b) { (b) = (q).head; if (b) { (q).head = (b)->next; \
    if ((q).head) (q).head->prev = 0; else (q).tail = 0; \
    (b)->prev = 0; (b)->next = 0; (q).count--; } }
#define ENQUEUE(q, b) { (b)->next = 0; (b)->prev = (q).tail; \
    if ((q).tail) (q).tail->next = (b); else (q).head = (b); \
    (q).tail = (b); (q).count++; }

int fn_8c0bd0c0(NGifnet *netp);
int fn_8c0bd1e6(NGifnet *netp);
void fn_8c0bd274(NGifnet *netp);
void fn_8c0bd37c(NGifnet *netp, unsigned int len, char *data);
void fn_8c0bd4c0(NGifnet *netp, char *data);
void fn_8c0bd612(NGifnet *netp, int state);
void fn_8c0bd63e(void);

int fn_8c0bd0c0(NGifnet *netp)
{
    int mask;
    int err;
    int i;
    int deadline;
    int st;
    ETDprm prm;

    mask = ngOSIntrCtl(0x1001);
    if (netp->flags & 0x40) {
        ngOSIntrCtl(mask);
        return -7;
    }
    netp->flags |= 0x40;
    ngOSIntrCtl(mask);
    err = -55;
    if (syExtChkConnect(4)) {
        err = -40;
        goto unflag;
    }
    if (ETD_Init())
        goto unflag;
    prm.a = 0;
    prm.media = netp->media;
    prm.d = -1;
    prm.c = 5;
    prm.e = 0;
    switch (prm.media) {
    case 2:
        prm.media = 1;
        break;
    case 3:
        prm.media = 4;
        break;
    }
    if (ETD_SetCtlPrm(&prm))
        goto close;
    ETD_EntryRecvFunc((void (*)())fn_8c0bd37c, netp);
    ETD_EntrySendFunc((void (*)())fn_8c0bd4c0, netp);
    ETD_EntryLinkFunc((void (*)())fn_8c0bd612, netp);
    ETD_EntryErrFunc((void (*)())fn_8c0bd63e, netp);
    if (ETD_GetEthAddr(netp->addr))
        goto close;
    for (i = 5; i >= 0; i--)
        if (netp->addr[i])
            break;
    if (i < 0)
        goto close;
    deadline = ngOSClockGetTime() + ngOS_clock_freq * 2;
    do {
        if (ETD_IsLinkUp(&st))
            break;
    } while (ngOSClockGetTime() - deadline < 0);
    ETD_CtlXmit(1);
    return 0;
close:
    ETD_Finish();
unflag:
    mask = ngOSIntrCtl(0x1001);
    netp->flags &= ~0x40;
    ngOSIntrCtl(mask);
    return err;
}

int fn_8c0bd1e6(NGifnet *netp)
{
    int mask;

    mask = ngOSIntrCtl(0x1001);
    if (!(netp->flags & 0x40)) {
        ngOSIntrCtl(mask);
        return -7;
    }
    ETD_CtlXmit(0);
    netp->flags &= ~0x41;
    ngOSIntrCtl(mask);
    ETD_Finish();
    return 0;
}

const char g_8c0fc5bc[] = "\nNexGenDcLan Ver.1.2 Build:Oct 12 2000 18:33:03\n";

NGnetdrv ngNetDrv_DCLAN = {
    "DCLAN", 1, 0x8802, 1500, 10000000, 0,
    fn_8c0bd0c0, fn_8c0bd1e6, ngEtherOutput, fn_8c0bd274, ngEtherCntl
};
