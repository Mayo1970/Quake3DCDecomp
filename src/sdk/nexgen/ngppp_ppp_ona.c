typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int chain;
    int buf_ifnetp;
    int flags;
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct PPPCtx PPPCtx;

typedef struct {
    unsigned char code;
    unsigned char id;
    unsigned short len;
} PPPHdr;

typedef struct {
    void (*finished)(PPPCtx *);
    void (*up)(PPPCtx *);
    void (*down)(PPPCtx *);
    void (*resetci)(PPPCtx *);
    int (*reqci)(PPPCtx *, NGbuf *);
    int (*ackci)(PPPCtx *, NGbuf *);
    int (*nakci)(PPPCtx *, NGbuf *);
    int (*rejci)(PPPCtx *, NGbuf *);
    void (*addci)(PPPCtx *, NGbuf *);
} FsmCallbacks;

typedef struct {
    unsigned short proto;
    int state;
    unsigned long flags;
    int timer;
    unsigned char id;
    unsigned char reqid;
    unsigned char seen_ack;
    int maxconf;
    int retransmits;
    int maxterm;
    int pad32;
    const FsmCallbacks *cb;
} Fsm;

typedef struct {
    unsigned long flags;
    unsigned short mru;
    unsigned long accm;
} LcpOpts;

struct PPPCtx {
    char pad0[84];
    void (*output)(PPPCtx *, NGbuf *, void *);
    char pad88[76];
    int phase;
    char pad168[12];
    Fsm fsm;
    int maxterm;
    int maxconf;
    int pad228;
    int timeout;
    char pad236[116];
    LcpOpts his;
};

extern NGbufq ngBuf_freeq;
extern unsigned int ngBufDataMax;
extern int ngBufDataOffset;
extern int ngOSIntrCtl(int level);
extern unsigned short ngBSwap16(unsigned short);
extern void *memmove(void *, const void *, unsigned long);

#define NG_BUFALLOC(m) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    m = ngBuf_freeq.head; \
    if (m) { \
        ngBuf_freeq.head = m->next; \
        if (ngBuf_freeq.head) \
            ngBuf_freeq.head->prev = 0; \
        else \
            ngBuf_freeq.tail = 0; \
        m->prev = 0; \
        m->next = 0; \
        ngBuf_freeq.count--; \
    } \
    ngOSIntrCtl(s); \
    if (m) { \
        m->flags = 0; \
        m->buf_ifnetp = 0; \
        m->chain = 0; \
    } \
}

#define NG_BUFFREE(m) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    m->next = 0; \
    m->prev = ngBuf_freeq.tail; \
    if (ngBuf_freeq.tail) { \
        ngBuf_freeq.tail->next = m; \
        ngBuf_freeq.tail = m; \
    } else { \
        ngBuf_freeq.head = m; \
        ngBuf_freeq.tail = m; \
    } \
    ngBuf_freeq.count++; \
    ngOSIntrCtl(s); \
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

static void NG_OnaRecvConfReq(PPPCtx *pp, NGbuf *m, int id);
static void NG_OnaSendConfReq(PPPCtx *pp, int retransmit);
static void NG_OnaRecvConfAck(PPPCtx *pp, NGbuf *m, int id);
static void NG_OnaRecvConfNakRej(PPPCtx *pp, NGbuf *m, int id, int code);
static void NG_OnaRecvTermReq(PPPCtx *pp, NGbuf *m, int id);
static void NG_OnaRecvTermAck(PPPCtx *pp, NGbuf *m);
static void NG_OnaRecvCodeRej(PPPCtx *pp, NGbuf *m);
static void NG_OnaSendCodeRej(PPPCtx *pp, NGbuf *m);
static void ngOnaSend(PPPCtx *pp, NGbuf *m, int code, int id);

void ngOnaInit(PPPCtx *pp)
{
    Fsm *f = &pp->fsm;

    f->state = 0;
    f->id = 0;
    f->maxconf = pp->maxconf;
    f->maxterm = pp->maxterm;
}

void ngOnaUp(PPPCtx *pp)
{
    Fsm *f = &pp->fsm;

    switch (f->state) {
    case 0:
        f->state = 2;
        break;
    case 1:
        if (f->flags & 4) {
            f->state = 3;
        } else {
            NG_OnaSendConfReq(pp, 0);
            f->state = 6;
        }
        break;
    }
}

void ngOnaDown(PPPCtx *pp)
{
    Fsm *f = &pp->fsm;

    switch (f->state) {
    case 2:
        f->state = 0;
        break;
    case 3:
        f->state = 1;
        break;
    case 4:
        f->state = 0;
        f->flags &= ~8;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        f->state = 1;
        f->flags &= ~8;
        break;
    case 9:
        if (f->cb->down)
            f->cb->down(pp);
        f->state = 1;
        break;
    }
}

void ngOnaOpen(PPPCtx *pp)
{
    Fsm *f = &pp->fsm;

    switch (f->state) {
    case 0:
        f->state = 1;
        break;
    case 2:
        if (f->flags & 4) {
            f->state = 3;
        } else {
            NG_OnaSendConfReq(pp, 0);
            f->state = 6;
        }
        break;
    case 4:
        f->state = 5;
        /* fall through */
    case 3:
    case 9:
        if (f->flags & 2) {
            ngOnaDown(pp);
            ngOnaUp(pp);
        }
        break;
    }
}

void ngOnaClose(PPPCtx *pp)
{
    Fsm *f = &pp->fsm;

    switch (f->state) {
    case 1:
        f->state = 0;
        break;
    case 3:
        f->state = 2;
        break;
    case 5:
        f->state = 4;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        if (f->state != 9)
            f->flags &= ~8;
        else if (f->cb->down)
            f->cb->down(pp);
        f->retransmits = f->maxterm;
        ngOnaSend(pp, 0, 5, f->reqid = ++f->id);
        f->flags |= 8;
        f->timer = pp->timeout;
        f->retransmits--;
        f->state = 4;
        break;
    }
}

void ngOnaTimer(PPPCtx *pp)
{
    Fsm *f = &pp->fsm;

    if (!(pp->fsm.flags & 8) || --pp->fsm.timer != 0)
        return;
    pp->fsm.flags &= ~8;
    switch (f->state) {
    case 4:
    case 5:
        if (f->retransmits <= 0) {
            f->state = f->state == 4 ? 2 : 3;
            if (f->cb->finished)
                f->cb->finished(pp);
        } else {
            ngOnaSend(pp, 0, 5, f->reqid = ++f->id);
            f->flags |= 8;
            f->timer = pp->timeout;
            f->retransmits--;
        }
        break;
    case 6:
    case 7:
    case 8:
        if (f->retransmits <= 0) {
            f->state = 3;
            if (!(f->flags & 1) && f->cb->finished)
                f->cb->finished(pp);
        } else {
            NG_OnaSendConfReq(pp, 1);
            if (f->state == 7)
                f->state = 6;
        }
        break;
    }
}

void ngOnaInput(PPPCtx *pp, NGbuf *m)
{
    Fsm *f = &pp->fsm;
    PPPHdr *h;

    if (m->len < 2) {
        NG_BUFFREE(m)
        return;
    }
    h = (PPPHdr *)m->data;
    if (f->state == 0 || f->state == 1) {
        NG_BUFFREE(m)
        return;
    }
    switch (h->code) {
    case 1:
        NG_OnaRecvConfReq(pp, m, h->id);
        break;
    case 2:
        NG_OnaRecvConfAck(pp, m, h->id);
        break;
    case 3:
    case 4:
        NG_OnaRecvConfNakRej(pp, m, h->id, h->code);
        break;
    case 5:
        NG_OnaRecvTermReq(pp, m, h->id);
        break;
    case 6:
        NG_OnaRecvTermAck(pp, m);
        break;
    case 7:
        NG_OnaRecvCodeRej(pp, m);
        break;
    default:
        NG_OnaSendCodeRej(pp, m);
        break;
    }
}

static void NG_OnaRecvConfReq(PPPCtx *pp, NGbuf *m, int id)
{
    Fsm *f = &pp->fsm;
    int code;

    switch (f->state) {
    case 2:
        ngOnaSend(pp, m, 6, id);
        return;
    case 4:
    case 5:
        NG_BUFFREE(m)
        return;
    case 9:
        if (f->cb->down)
            f->cb->down(pp);
        f->state = 1;
        pp->phase = 2;
        NG_OnaSendConfReq(pp, 0);
        break;
    case 3:
        NG_OnaSendConfReq(pp, 0);
        f->state = 6;
        break;
    }
    if (f->cb->reqci)
        code = f->cb->reqci(pp, m);
    else
        code = 4;
    ngOnaSend(pp, m, code, id);
    if (code == 2) {
        if (f->state == 7) {
            f->flags &= ~8;
            f->state = 9;
            if (f->cb->up)
                f->cb->up(pp);
        } else {
            f->state = 8;
        }
    } else {
        if (f->state != 7)
            f->state = 6;
    }
}

static void NG_OnaSendConfReq(PPPCtx *pp, int retransmit)
{
    Fsm *f = &pp->fsm;
    NGbuf *m;

    if (f->state != 6 && f->state != 7 && f->state != 8) {
        if (f->cb->resetci)
            f->cb->resetci(pp);
    }
    if (!retransmit) {
        f->retransmits = f->maxconf;
        f->reqid = ++f->id;
    }
    f->seen_ack = 0;
    NG_BUFALLOC(m)
    if (!m)
        return;
    m->len = 2;
    m->data = (unsigned char *)m + ngBufDataOffset - 2;
    if (f->cb->addci)
        f->cb->addci(pp, m);
    if (m->len == 2) {
        NG_BUFFREE(m)
        return;
    }
    ngOnaSend(pp, m, 1, f->reqid);
    f->retransmits--;
    f->flags |= 8;
    f->timer = pp->timeout;
}

static void NG_OnaRecvConfAck(PPPCtx *pp, NGbuf *m, int id)
{
    Fsm *f = &pp->fsm;
    int ret;

    if (id != f->reqid || f->seen_ack || m->len <= 2)
        goto discard;
    ret = 0;
    if (f->cb->ackci)
        ret = f->cb->ackci(pp, m);
    if (ret == -1)
        goto discard;
    f->seen_ack = 1;
    switch (f->state) {
    case 2:
    case 3:
        ngOnaSend(pp, m, 6, id);
        return;
    case 6:
        f->state = 7;
        f->retransmits = f->maxconf;
        break;
    case 7:
        f->flags &= ~8;
        NG_OnaSendConfReq(pp, 0);
        f->state = 6;
        break;
    case 8:
        f->flags &= ~8;
        f->state = 9;
        f->retransmits = f->maxconf;
        if (f->cb->up)
            f->cb->up(pp);
        break;
    case 9:
        if (f->cb->down)
            f->cb->down(pp);
        NG_OnaSendConfReq(pp, 0);
        f->state = 6;
        break;
    }
discard:
    NG_BUFFREE(m)
}

static void NG_OnaRecvConfNakRej(PPPCtx *pp, NGbuf *m, int id, int code)
{
    Fsm *f = &pp->fsm;
    int (*proc)(PPPCtx *, NGbuf *);
    int ret;

    if (id != f->reqid || f->seen_ack)
        goto discard;
    proc = code == 3 ? f->cb->nakci : f->cb->rejci;
    if (!proc || (ret = proc(pp, m)) == -1)
        goto discard;
    f->seen_ack = 1;
    switch (f->state) {
    case 2:
    case 3:
        ngOnaSend(pp, 0, 6, id);
        break;
    case 6:
    case 8:
        f->flags &= ~8;
        if (ret < 0)
            f->state = 3;
        else
            NG_OnaSendConfReq(pp, 0);
        break;
    case 7:
        f->flags &= ~8;
        NG_OnaSendConfReq(pp, 0);
        f->state = 6;
        break;
    case 9:
        if (f->cb->down)
            f->cb->down(pp);
        NG_OnaSendConfReq(pp, 0);
        f->state = 6;
        break;
    }
discard:
    NG_BUFFREE(m)
}

static void NG_OnaRecvTermReq(PPPCtx *pp, NGbuf *m, int id)
{
    Fsm *f = &pp->fsm;

    switch (f->state) {
    case 7:
    case 8:
        f->state = 6;
        break;
    case 9:
        if (f->cb->down)
            f->cb->down(pp);
        f->retransmits = 0;
        f->state = 5;
        f->flags |= 8;
        f->timer = pp->timeout;
        break;
    }
    ngOnaSend(pp, m, 6, id);
}

static void NG_OnaRecvTermAck(PPPCtx *pp, NGbuf *m)
{
    Fsm *f = &pp->fsm;

    switch (f->state) {
    case 4:
        f->flags &= ~8;
        f->state = 2;
        if (f->cb->finished)
            f->cb->finished(pp);
        break;
    case 5:
        f->flags &= ~8;
        f->state = 3;
        if (f->cb->finished)
            f->cb->finished(pp);
        break;
    case 7:
        f->state = 6;
        break;
    case 9:
        if (f->cb->down)
            f->cb->down(pp);
        NG_OnaSendConfReq(pp, 0);
        break;
    }
    NG_BUFFREE(m)
}

static void NG_OnaRecvCodeRej(PPPCtx *pp, NGbuf *m)
{
    Fsm *f = &pp->fsm;

    if (f->state == 7)
        f->state = 6;
    NG_BUFFREE(m)
}

static void NG_OnaSendCodeRej(PPPCtx *pp, NGbuf *m)
{
    LcpOpts *ho = &pp->his;
    Fsm *f = &pp->fsm;
    unsigned char *p;
    int len;

    p = m->data;
    len = MIN((unsigned int)(m->len + 4), ngBufDataMax - 2);
    len = MIN(len, ho->mru);
    memmove(m->data + 4, p, len);
    m->len = len;
    ((unsigned short *)p)[1] = ngBSwap16(len);
    ngOnaSend(pp, m, 7, ++f->reqid);
}

static void ngOnaSend(PPPCtx *pp, NGbuf *m, int code, int id)
{
    unsigned char *p;

    if (!m) {
        NG_BUFALLOC(m)
        if (!m)
            return;
        m->data = (unsigned char *)m + ngBufDataOffset;
        m->len = 4;
        p = m->data;
        ((unsigned short *)p)[1] = 0x400;
    }
    p = m->data;
    p[0] = code;
    p[1] = id;
    m->flags |= 16;
    m->data -= 2;
    m->len += 2;
    *(unsigned short *)m->data = pp->fsm.proto;
    pp->output(pp, m, 0);
}
