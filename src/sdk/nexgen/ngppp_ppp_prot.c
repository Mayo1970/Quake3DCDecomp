/* NexGen PPP input dispatch and protocol reject. */
typedef struct NGqent {
    struct NGqent *prev;
    struct NGqent *next;
} NGqent;

typedef struct NGqueue {
    NGqent *head;
    NGqent *tail;
    int count;
} NGqueue;

typedef struct NGlcp {
    unsigned short proto;
    unsigned short pad;
    int state;
} NGlcp;

typedef struct NGlcphdr {
    unsigned char code;
    unsigned char id;
    unsigned short len;
} NGlcphdr;

typedef struct NGneg {
    int flags;
    unsigned short mru;
    unsigned short pad;
} NGneg;

typedef struct NGbuf NGbuf;
typedef struct NGpif NGpif;

struct NGbuf {
    NGbuf *prev;
    NGbuf *next;
    int pad;
    NGpif *ifp;
    unsigned long flags;
    unsigned char *data;
    int len;
};

typedef struct NGdrv {
    struct NGdrv *next;
    int pad[3];
    int type;
    int pad1[3];
    void (*input)(NGbuf *);
} NGdrv;

struct NGpif {
    NGpif *next;
    int pad0;
    int type;
    unsigned long flags;
    int pad1[17];
    int (*output)(NGpif *, NGbuf *, int);
    int pad2[7];
    int in_unknown;
    int pad3[11];
    int phase;
    void *pending;
    int pad4;
    unsigned long opts;
    NGlcp lcp;
    int pad6[41];
    NGneg neg;
    int pad9[10];
    unsigned long xflags;
    int pad10;
    int vj[1];
};

extern NGdrv *ngProtoList;
extern void (*nexgenPppIpInput)(NGbuf *);
extern NGpif *ngIfList;
extern NGqueue ngBuf_freeq;
extern unsigned long ngBufDataMax;
int nexgenPppProtRejId = 1;

int ngOSIntrCtl(int);
void ngPppLinkProgress(NGpif *, void *);
void ngOnaTimer(NGpif *);
void ngChapTimer(NGpif *);
void ngPapTimer(NGpif *);
void ngOnaSend(NGpif *, NGbuf *, int, int);
int ngPppVJUncompressTcp(NGbuf *, void *, unsigned short);
void ngLcpRestore(NGpif *);
void ngIpcpRestore(NGpif *);
void ngOnaInput(NGpif *, NGbuf *);
void ngPapInput(NGpif *, NGbuf *);
void ngChapInput(NGbuf *);
unsigned short ngBSwap16(unsigned short);
void *memmove(void *, const void *, unsigned long);

void NG_PppSendProtocolReject(NGbuf *m, unsigned short proto);

#define NG_BUF_FREE(b) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    (b)->next = 0; \
    (b)->prev = (NGbuf *)ngBuf_freeq.tail; \
    if (ngBuf_freeq.tail) { \
        ngBuf_freeq.tail->next = (NGqent *)(b); \
        ngBuf_freeq.tail = (NGqent *)(b); \
    } else { \
        ngBuf_freeq.head = (NGqent *)(b); \
        ngBuf_freeq.tail = (NGqent *)(b); \
    } \
    ngBuf_freeq.count++; \
    ngOSIntrCtl(s); \
}

void NG_PppInit(void)
{
    NGdrv *d;
    d = ngProtoList;
    for (; d != 0; d = d->next) {
        if (d->type != 1) {
            continue;
        }
        nexgenPppIpInput = d->input;
    }
}

void NG_PppTimer(void)
{
    NGpif *ifp;
    ifp = ngIfList;
    for (; ifp; ifp = ifp->next) {
        if (ifp->type == 3 && (ifp->flags & 64)) {
            if (ifp->pending) {
                ngPppLinkProgress(ifp, ifp->pending);
            }
            ngOnaTimer(ifp);
            ngChapTimer(ifp);
            ngPapTimer(ifp);
        }
    }
}

void NG_PppInput(NGbuf *m)
{
    NGpif *ifp;
    unsigned short proto;
    NGlcphdr *p;
    unsigned short save;
    NGlcp *l;
    ifp = m->ifp;
    if (ifp->pending) {
        ngPppLinkProgress(ifp, ifp->pending);
    }
    if (ifp->phase != 1) {
        proto = *(unsigned short *)m->data;
        m->data += 2;
        m->len -= 2;
        p = (NGlcphdr *)m->data;
        l = &ifp->lcp;
        if (p->code == 9) {
            if (l->proto != 0xc021 || l->state == 9) {
                save = ifp->lcp.proto;
                ifp->lcp.proto = proto;
                ngOnaSend(ifp, m, 10, p->id);
                ifp->lcp.proto = save;
            } else {
                NG_BUF_FREE(m);
            }
            return;
        }
        switch (proto) {
        case 0x2d00:
        case 0x2f00:
        case 0x2100:
            if (!(ifp->opts & 2)) {
                goto drop;
            }
            if ((ifp->xflags & 4) && !ngPppVJUncompressTcp(m, ifp->vj, ngBSwap16(proto))) {
                NG_BUF_FREE(m);
                return;
            }
            nexgenPppIpInput(m);
            return;
        case 0x21c0:
            if (ifp->phase != 2 && ifp->phase != 16) {
                ngLcpRestore(ifp);
            }
            ngOnaInput(ifp, m);
            return;
        case 0x2180:
            if (ifp->phase != 4) {
                goto drop;
            }
            if (ifp->opts & 2) {
                ngIpcpRestore(ifp);
            }
            if (l->proto == 0x21c0) {
                NG_BUF_FREE(m);
                return;
            }
            ngOnaInput(ifp, m);
            return;
        case 0x23c0:
            if (ifp->phase != 8) {
                goto drop;
            }
            ngPapInput(ifp, m);
            return;
        case 0x23c2:
            ngChapInput(m);
            return;
        default:
            ifp->in_unknown++;
            if (ifp->lcp.proto == 0x21c0 && ifp->lcp.state != 9) {
                goto drop;
            }
            NG_PppSendProtocolReject(m, proto);
            return;
        }
    }
drop:
    NG_BUF_FREE(m);
}

void NG_PppSendProtocolReject(NGbuf *m, unsigned short proto)
{
    NGpif *ifp;
    NGneg *neg;
    int n;
    unsigned char *p;
    (void)proto;
    ifp = m->ifp;
    neg = &ifp->neg;
    n = (unsigned long)(m->len + 6) < ngBufDataMax - 6 ? (unsigned long)(m->len + 6) : ngBufDataMax - 6;
    n = n < neg->mru ? n : neg->mru;
    memmove(m->data + 4, m->data - 2, n);
    m->len = n;
    p = m->data;
    p[0] = 8;
    p[1] = nexgenPppProtRejId++;
    *(unsigned short *)(p + 2) = ngBSwap16(n);
    m->data -= 2;
    m->len += 2;
    *(unsigned short *)m->data = 0x21c0;
    m->flags |= 16;
    ifp->output(ifp, m, 0);
}

typedef void (*NGfn)(void);

typedef struct {
    void *pr_next;
    char *name;
    int type;
    int protocol;
    int id;
    NGfn init;
    NGfn cntl;
    NGfn timer;
    NGfn input;
    NGfn ctloutput;
    NGfn ctlinput;
    NGfn usrreq;
} NGprotosw;

NGprotosw ngProto_PPP = {
    0, "PPP", 0, 0, 7,
    (NGfn)NG_PppInit, 0, (NGfn)NG_PppTimer, (NGfn)NG_PppInput, 0, 0, 0
};
