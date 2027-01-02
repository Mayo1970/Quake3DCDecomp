/* One NexGen poll: due driver timers, the ngPoll_list callbacks, device interrupts and the input queue. */
typedef struct NGqent {
    struct NGqent *prev;
    struct NGqent *next;
} NGqent;

typedef struct NGqueue {
    NGqent *head;
    NGqent *tail;
    int count;
} NGqueue;

typedef struct NGifstat {
    int pad[29];
    int dropped;
} NGifstat;

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int chain;
    NGifstat *ifp;
    unsigned long flags;
    unsigned char *data;
    int len;
} NGbuf;

typedef struct NGdrv {
    struct NGdrv *next;
    int pad0[3];
    unsigned long type;
    int pad1[2];
    void (*timer)(void);
    void (*input)(NGbuf *);
} NGdrv;

typedef struct NGtimer {
    struct NGtimer *next;
    void (*fn)(void *);
    void *arg;
} NGtimer;

typedef struct NGdev {
    struct NGdev *next;
    int pad[26];
    int pending;
} NGdev;

typedef struct NGdevtab {
    NGdev *devs;
} NGdevtab;

typedef struct NGiocb {
    int pad[8];
    void *cb;
    void *cbarg;
} NGiocb;

typedef struct NGdevif {
    int pad[4];
    int unit;
} NGdevif;

typedef struct NGpppdev {
    unsigned char pad0[440];
    NGdevif *dev;
    NGiocb *iocb;
    unsigned long flags;
    int unit;
    int apif_iflags;
    NGbuf *buf;
    short apif_icrc;
    short pad1;
    int pad2;
    NGbuf *outbuf;
} NGpppdev;

extern NGqueue ngBuf_freeq;
extern NGdrv *ngProtoList;
extern unsigned long nexgenTimerLast;
extern unsigned long nexgenTimerInterval;
extern NGtimer *ngPoll_list;
extern NGdevtab ngDevioData;
extern NGqueue ngBuf_inputq;
extern unsigned long ngBufDataOffset;

int ngOSIntrCtl(int);
unsigned long ngOSClockGetTime(void);
void ngDevioIntr(NGdev *dev, int flags);
int ngPppifOpen(NGpppdev *p);
int ngPppifClose(NGpppdev *p);
int ngIofDevOpen(NGiocb **, NGdevif *, int, ...);
int ngIofDevClose(NGiocb *);
int ngIofDevIoctl(NGiocb *, int, int, int *, int *);
void ngApppDevioUpcall(NGiocb *, NGpppdev *, int, NGpppdev *, ...);
int ngPppifCntl(NGpppdev *, int, int, int *);

void ngYield(void)
{
    unsigned long now; NGdrv *drv; NGtimer *t; NGdev *dev; int pending; NGbuf *m; int s;
    now = ngOSClockGetTime();
    if (now - nexgenTimerLast >= nexgenTimerInterval) {
        nexgenTimerLast = now;
        for (drv = ngProtoList; drv; drv = drv->next) {
            if (drv->timer) {
                drv->timer();
            }
        }
    }
    for (t = ngPoll_list; t; t = t->next) {
        t->fn(t->arg);
    }
    for (dev = ngDevioData.devs; dev; dev = dev->next) {
        s = ngOSIntrCtl(0x1001);
        pending = dev->pending;
        dev->pending = 0;
        ngOSIntrCtl(s);
        if (pending) {
            ngDevioIntr(dev, pending);
        }
    }
    do {
        s = ngOSIntrCtl(0x1001);
        m = (NGbuf *)ngBuf_inputq.head;
        if (m) {
            ngBuf_inputq.head = (NGqent *)m->next; if (ngBuf_inputq.head) { ngBuf_inputq.head->prev = 0; } else { ngBuf_inputq.tail = 0; } m->prev = 0; m->next = 0; ngBuf_inputq.count--;
        }
        ngOSIntrCtl(s);
        if (m) {
            for (drv = ngProtoList; drv; drv = drv->next) {
                if (drv->type == (m->flags & 15)) {
                    drv->input(m);
                    break;
                }
            }
            if (!drv) {
                s = ngOSIntrCtl(0x1001);
                m->ifp->dropped++;
                m->next = 0; m->prev = (NGbuf *)ngBuf_freeq.tail;
                if (ngBuf_freeq.tail) { ngBuf_freeq.tail->next = (NGqent *)m; ngBuf_freeq.tail = (NGqent *)m; } else { ngBuf_freeq.head = (NGqent *)m; ngBuf_freeq.tail = (NGqent *)m; }
                    ngBuf_freeq.count++;
                ngOSIntrCtl(s);
            }
        }
    } while (m);
}
