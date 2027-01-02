/* NexGen PPP device: close and receive restart. */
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
    unsigned short apif_icrc;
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
void ngApppDevioUpcall(NGiocb *, void *, int);
int ngPppifCntl(NGpppdev *, int, int, int *);

int NG_ApppClose(NGpppdev *p)
{
    int err; int val; int len; NGbuf *m; int s;
    err = ngPppifClose(p);
    if (err) {
        return err;
    }
    if (p->flags & 16) {
        len = 4;
        ngIofDevIoctl(p->iocb, 257, 10, &val, &len);
        val &= ~2;
        ngIofDevIoctl(p->iocb, 257, 9, &val, &len);
    }
    ngIofDevClose(p->iocb);
    p->iocb = 0;
    m = p->buf;
    if (m) {
        s = ngOSIntrCtl(0x1001);
        {        m->next = 0;
            m->prev = (NGbuf *)ngBuf_freeq.tail;
            if (ngBuf_freeq.tail) {
                ngBuf_freeq.tail->next = (NGqent *)m;
                ngBuf_freeq.tail = (NGqent *)m;
            } else {
                ngBuf_freeq.head = (NGqent *)m;
                ngBuf_freeq.tail = (NGqent *)m;
            }
            ngBuf_freeq.count++;
        }
        ngOSIntrCtl(s);
        p->buf = 0;
    }
    m = p->outbuf;
    if (m) {
        s = ngOSIntrCtl(0x1001);
        if (m->flags & 0x100) {
            m->flags &= ~0x200;
        } else {
            {        m->next = 0;
                m->prev = (NGbuf *)ngBuf_freeq.tail;
                if (ngBuf_freeq.tail) {
                    ngBuf_freeq.tail->next = (NGqent *)m;
                    ngBuf_freeq.tail = (NGqent *)m;
                } else {
                    ngBuf_freeq.head = (NGqent *)m;
                    ngBuf_freeq.tail = (NGqent *)m;
                }
                ngBuf_freeq.count++;
            }
        }
        ngOSIntrCtl(s);
        p->outbuf = 0;
    }
    return 0;
}

void NG_ApppStart(NGpppdev *p)
{
    ngApppDevioUpcall(p->iocb, p, 2);
}
