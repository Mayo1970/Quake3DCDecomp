typedef struct NGqent {
    struct NGqent *prev;
    struct NGqent *next;
} NGqent;

typedef struct NGqueue {
    NGqent *head;
    NGqent *tail;
    int count;
} NGqueue;

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int f8;
    void *ifp;
    unsigned long flags;
    unsigned char *data;
    int len;
} NGbuf;

typedef struct NGpppdev NGpppdev;

typedef struct NGiocb {
    int pad[8];
    int (*cb)(struct NGiocb *, NGpppdev *, int, NGpppdev *, ...);
    void *cbarg;
} NGiocb;

typedef struct NGdevif {
    int pad[4];
    int unit;
} NGdevif;

struct NGpppdev {
    unsigned char pad0[440];
    NGdevif *dev;
    NGiocb *iocb;
    unsigned long flags;
    int unit;
    int f456;
    NGbuf *buf;
    unsigned short f464;
    short pad1;
    int pad2;
    NGbuf *outbuf;
};

extern NGqueue ngBuf_freeq;
extern unsigned long ngBufDataOffset;

int ngOSIntrCtl(int);
int ngPppifOpen(NGpppdev *p);
int ngPppifClose(NGpppdev *p);
int ngIofDevOpen(NGiocb **, NGdevif *, int, ...);
int ngIofDevClose(NGiocb *);
int ngApppDevioUpcall(NGiocb *, NGpppdev *, int, NGpppdev *, ...);

int fn_8c0c2560(NGpppdev *p)
{
    NGiocb *iocb;
    int err;
    int s;
    NGqueue *q;

    if (!p->dev) {
        return -40;
    }
    err = ngPppifOpen(p);
    if (err) {
        return err;
    }
    if (ngIofDevOpen(&iocb, p->dev, 4)) {
        ngPppifClose(p);
        return -55;
    }
    iocb->cb = ngApppDevioUpcall;
    iocb->cbarg = p;
    p->unit = p->dev->unit;
    s = ngOSIntrCtl(0x1001);
    q = &ngBuf_freeq;
    p->buf = (NGbuf *)q->head;
    if (p->buf) {
        q->head = (NGqent *)p->buf->next;
        if (q->head) {
            q->head->prev = 0;
        } else {
            q->tail = 0;
        }
        p->buf->prev = 0;
        p->buf->next = 0;
        q->count--;
    }
    ngOSIntrCtl(s);
    if (p->buf) {
        p->buf->flags = 0;
        p->buf->ifp = 0;
        p->buf->f8 = 0;
    }
    if (!p->buf) {
        ngIofDevClose(iocb);
        ngPppifClose(p);
        return -39;
    }
    p->f456 = 0;
    p->f464 = 0xffff;
    p->buf->data = (unsigned char *)p->buf + ngBufDataOffset - 4;
    p->buf->len = 0;
    p->outbuf = 0;
    p->iocb = iocb;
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

extern int ngPppifInit();
extern int fn_8c0c2684();
extern int ngPppifOutput();
extern void fn_8c0c2780();
extern int fn_8c0c27b8();

const NGnetdrv ngNetDrv_AHDLC = {
    "PPP_AHDLC", 3, 0x10, 1500, 0,
    {(NGfn)ngPppifInit, (NGfn)fn_8c0c2560, (NGfn)fn_8c0c2684, (NGfn)ngPppifOutput,
     (NGfn)fn_8c0c2780, (NGfn)fn_8c0c27b8}
};
