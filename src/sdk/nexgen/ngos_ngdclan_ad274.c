/* NexGen DCLAN glue: start, receive, send complete and link state. */
typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int chain;
    int buf_ifnetp;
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
    int omcasts;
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
    int pad2;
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

#define DEQUEUE(q, b) { \
    (b) = (q).head; \
    if (b) { \
        (q).head = (b)->next; \
        if ((q).head) \
            (q).head->prev = 0; \
        else \
            (q).tail = 0; \
        (b)->prev = 0; \
        (b)->next = 0; \
        (q).count--; \
    } \
}
#define ENQUEUE(q, b) { \
    (b)->next = 0; \
    (b)->prev = (q).tail; \
    if ((q).tail) { \
        (q).tail->next = (b); \
        (q).tail = (b); \
    } else { \
        (q).head = (b); \
        (q).tail = (b); \
    } \
    (q).count++; \
}
#define FREE(b) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    if ((b)->flags & 0x100) \
        (b)->flags = (b)->flags & ~0x200; \
    else \
        ENQUEUE(ngBuf_freeq, b) \
    ngOSIntrCtl(s); \
}

void DcLan_Start(NGifnet *netp)
{
    NGbuf *bufp;
    int mask;

    mask = ngOSIntrCtl(0x1001);
    if (!(netp->flags & 0x400)) {
        for (;;) {
            DEQUEUE(netp->snd, bufp)
            if (bufp == 0)
                break;
            netp->flags |= 0x400;
            ngOSIntrCtl(mask);
            ngIfBufAttach(netp, bufp);
            if (ETD_SetSendBuf(bufp->data, bufp->len) == 0) {
                return;
            } else {
                mask = ngOSIntrCtl(0x1001);
                netp->flags &= ~0x400;
                ngOSIntrCtl(mask);
                netp->odrops = netp->odrops + 1;
                ngIfBufDetach(netp, bufp->data);
                FREE(bufp)
            }
        }
    }
    ngOSIntrCtl(mask);
}

void DcLan_RecvCallback(NGifnet *netp, unsigned int len, char *data)
{
    NGbuf *bufp;

    if (data == 0) {
        if (len <= ngBufDataMax + 14) {
            {
                int s;
                s = ngOSIntrCtl(0x1001);
                DEQUEUE(ngBuf_freeq, bufp)
                ngOSIntrCtl(s);
            }
            if (bufp) {
                bufp->flags = 0;
                bufp->buf_ifnetp = 0;
                bufp->chain = 0;
            }
            if (!bufp)
                goto drop;
            bufp->data = (char *)bufp + ngBufDataOffset - 14;
            bufp->len = len;
            bufp->flags = 0;
            ngIfBufAttach(netp, bufp);
            if (ETD_SetRecvBuf(bufp->data) == 0)
                return;
            ngIfBufDetach(netp, bufp->data);
            {
                int s;
                s = ngOSIntrCtl(0x1001);
                /* SDK bug: this frees the packet data as if it were the buffer header. */
                ENQUEUE(ngBuf_freeq, (NGbuf *)bufp->data)
                ngOSIntrCtl(s);
            }
        }
    } else {
        bufp = ngIfBufDetach(netp, data);
        if (bufp) {
            ngEtherInput(netp, bufp, 1);
        } else {
            netp->ierrors++;
        }
        return;
    }
drop:
    netp->iqdrops++;
    ETD_SetRecvBuf(0);
}

void DcLan_SendCallback(NGifnet *netp, char *data)
{
    NGbuf *bufp;

    bufp = ngIfBufDetach(netp, data);
    if (bufp) {
        netp->opackets++;
        netp->obytes += bufp->len;
        if (bufp->flags & 0x60)
            netp->omcasts++;
        FREE(bufp)
    } else {
        netp->oerrors++;
    }
    for (;;) {
        DEQUEUE(netp->snd, bufp)
        if (bufp == 0) {
            netp->flags &= ~0x400;
            return;
        }
        ngIfBufAttach(netp, bufp);
        if (ETD_SetSendBuf(bufp->data, bufp->len) == 0)
            break;
        netp->flags &= ~0x400;
        netp->odrops++;
        ngIfBufDetach(netp, bufp->data);
        FREE(bufp)
    }
}

void DcLan_LinkCallback(NGifnet *netp, int state)
{
    switch (state) {
    case 1:
    case 3:
    case 2:
    case 4:
        netp->flags |= 1;
        break;
    default:
        netp->flags &= ~1;
    }
    netp->state = state;
}

void DcLan_ErrCallback(void)
{
}
