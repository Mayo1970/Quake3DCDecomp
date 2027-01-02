/* NexGen PPPoE interface: init, open, close, output and ioctl. */
#ifdef __GNUC__
/* Host build only: allows the char bit-fields SHC lays out as one byte */
#define BF_EXT __extension__
#else
#define BF_EXT
#endif

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int pad8;
    void *rcvif;
    int flags;
    unsigned char *data;
    int len;
} NGbuf;

typedef struct NGbufq {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGmod {
    struct NGmod *next;
    int pad4[3];
    int type;
    int pad20;
    int (*ioctl)(int, int, void *);
    int pad28;
    void (*input)(NGbuf *);
} NGmod;

typedef struct NGdev {
    int pad0[21];
    void (*output)(struct NGdev *, NGbuf *, int);
    int pad88[19];
    unsigned char addr[6];
} NGdev;

typedef struct NGpoe {
    int pad0[3];
    int flags;
    int pad16[11];
    NGbufq q;
    int pad72[6];
    int ibytes;
    int ierrors;
    int pad104;
    int ipackets;
    int pad112[2];
    int obytes;
    int oerrors;
    int pad128;
    int opackets;
    int odrops;
    int pad140[75];
    NGdev *dev;
    struct NGpoe *next;
    int opts;
    int state;
    int timer;
    int timeout;
    int maxtries;
    int tries;
    char *poeif_acnamereq;
    int poeif_servnamereq;
    char ac[32];
    char svc[32];
    char hascookie;
    char cookielen;
    char cookie[66];
    unsigned char hostuniq[4];
    unsigned char peer[6];
    unsigned short session;
} NGpoe;

typedef struct NGether {
    unsigned char dst[6];
    unsigned char src[6];
    unsigned short type;
} NGether;

typedef struct NGpppoe {
    BF_EXT unsigned char ver : 4;
    BF_EXT unsigned char type : 4;
    unsigned char code;
    unsigned short session;
    unsigned short len;
} NGpppoe;

extern NGmod *ngProtoList;
extern NGbufq ngBuf_freeq;

extern int ngOSIntrCtl(int);
extern unsigned short ngBSwap16(unsigned short);
extern int ngPppifInit(NGpoe *);
extern int ngPppifOpen(NGpoe *);
extern int ngPppifCntl(NGpoe *, int, int, int *);
extern void *memcpy(void *, const void *, unsigned long);

#define BUF_ENQ(q, m) \
    { \
        (m)->next = 0; \
        (m)->prev = (q).tail; \
        if ((q).tail) { \
            (q).tail->next = (m); \
            (q).tail = (m); \
        } else { \
            (q).head = (m); \
            (q).tail = (m); \
        } \
        (q).count++; \
    }

#define BUF_DEQ(q, m) \
    { \
        (m) = (q).head; \
        if (m) { \
            (q).head = (m)->next; \
            if ((q).head) \
                (q).head->prev = 0; \
            else \
                (q).tail = 0; \
            (m)->prev = 0; \
            (m)->next = 0; \
            (q).count--; \
        } \
    }

#define BUF_FREE2(m) \
    { \
        int s; \
        s = ngOSIntrCtl(0x1001); \
        if ((m)->flags & 0x100) { \
            (m)->flags &= ~0x200; \
        } else { \
            BUF_ENQ(ngBuf_freeq, m); \
        } \
        ngOSIntrCtl(s); \
    }

int NG_PppoeIfInit(NGpoe *ifp)
{
    int err;
    NGmod *d;
    err = ngPppifInit(ifp);
    if (err)
        return err;
    d = ngProtoList;
    while (d->type != 10) {
        d = d->next;
        if (!d)
            return -58;
    }
    d->ioctl(1, 864, &ifp);
    ifp->tries = 0;
    ifp->maxtries = 3;
    ifp->timeout = 25;
    ifp->state |= 1;
    return 0;
}

int NG_PppoeIfOpen(NGpoe *ifp)
{
    if (ifp->flags & 64)
        return -10;
    if (!ifp->dev)
        return -40;
    ngPppifOpen(ifp);
    ifp->flags |= 64;
    return 0;
}

int NG_PppoeIfClose(NGpoe *ifp)
{
    NGbuf *m;
    if (!(ifp->flags & 64))
        return -26;
    ifp->flags &= ~0x41;
    for (;;) {
        BUF_DEQ(ifp->q, m);
        if (!m)
            break;
        BUF_FREE2(m);
    }
    return 0;
}

void NG_PppoeIfStart(NGpoe *ifp)
{
    NGbuf *m;
    NGpppoe *h;
    NGether *eh;
    NGdev *dev;
    BUF_DEQ(ifp->q, m);
    if (!m)
        return;
    if (!(ifp->state & 16)) {
        ifp->oerrors++;
        ifp->odrops++;
        BUF_FREE2(m);
        return;
    }
    h = (NGpppoe *)(m->data - 6);
    h->type = 1;
    h->ver = 1;
    h->code = 0;
    h->session = ngBSwap16(ifp->session);
    h->len = ngBSwap16(m->len);
    dev = ifp->dev;
    eh = (NGether *)((unsigned char *)h - 14);
    memcpy(eh->dst, ifp->peer, 6);
    memcpy(eh->src, dev->addr, 6);
    eh->type = ngBSwap16(0x8864);
    m->flags |= 16;
    m->data -= 20;
    m->len += 20;
    ifp->obytes += h->len;
    ifp->opackets++;
    dev->output(dev, m, 0);
}

int NG_PppoeIfCntl(NGpoe *ifp, int set, int cmd, int *arg)
{
    if (set == 1) {
        switch (cmd) {
        case 848:
            ifp->dev = *(NGdev **)arg;
            break;
        case 850:
            ifp->maxtries = *arg;
            break;
        case 851:
            ifp->timeout = *arg;
            break;
        case 852:
            ifp->poeif_acnamereq = *(char **)arg;
            break;
        case 853:
            ifp->poeif_servnamereq = *arg;
            break;
        case 854:
            if (*arg)
                ifp->opts |= 1;
            else
                ifp->opts &= ~1;
            break;
        default:
            return ngPppifCntl(ifp, set, cmd, arg);
        }
    } else if (set == 0) {
        return ngPppifCntl(ifp, set, cmd, arg);
    } else {
        return -26;
    }
    return 0;
}

typedef void (*NGfn)(void);

typedef struct {
    char *name;
    int type;
    int flags;
    int mtu;
    int speed;
    NGfn fn[6];
} NGnetdrv;

extern int ngPppifOutput();

const NGnetdrv ngNetDrv_PPPOE = {
    "PPPOE", 3, 0x10, 1492, 0,
    {(NGfn)NG_PppoeIfInit, (NGfn)NG_PppoeIfOpen, (NGfn)NG_PppoeIfClose, (NGfn)ngPppifOutput,
     (NGfn)NG_PppoeIfStart, (NGfn)NG_PppoeIfCntl}
};
