typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    struct NGbuf *chain;
    int pad12;
    int flags;
    int off;
    int len;
    int *ti;
    int tflags;
    int seq;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGsock {
    struct NGsock *prev;
    struct NGsock *next;
    int pad8[2];
    int state;
    int pad20[10];
    int error;
    int pad64;
    int rcvcc;
    int pad72[3];
    NGbuf *rcvhead;
    NGbuf *rcvtail;
    int rcvcount;
    int pad96[12];
    void *pcb;
} NGsock;

typedef struct NGtcpcb {
    struct NGtcpcb *prev;
    struct NGtcpcb *next;
    NGsock *so;
    int state;
    int pad16;
    int timer[4];
    int rxtshift;
    int rxtcur;
    int pad44[11];
    int rcv_nxt;
    int pad92[7];
    int rtt;
    int pad124;
    int srtt;
    int rttvar;
    unsigned long rttmin;
    int pad140[3];
    int softerror;
    struct {
        NGbuf *prev;
        NGbuf *next;
    } segq;
    int pad164;
    NGbuf *outq;
} NGtcpcb;

typedef struct {
    NGtcpcb *head;
    NGtcpcb *tail;
    int count;
} NGtcpq;

extern NGbufq ngBuf_freeq;
extern NGtcpq ngTcp_TcpcbFreeq;
extern NGsock *ngTcp_LastSock;
const int ngTcp_Backoff[13] = {1, 2, 4, 8, 16, 32, 64, 64, 64, 64, 64, 64, 64};
extern int ngOSIntrCtl(int level);
extern int ngTcpOutput(NGtcpcb *tp);
extern void ngSoIsDisconnected(NGsock *so);
extern void ngSoFree(NGsock *so);

#define SEGQ(tp) ((NGbuf *)&(tp)->segq)
#define REMQ(e) { \
    (e)->next->prev = (e)->prev; \
    (e)->prev->next = (e)->next; \
    (e)->prev = (e); \
    (e)->next = (e); \
}

NGtcpcb *ngTcpClose(NGtcpcb *tp);

NGtcpcb *ngTcpDrop(NGtcpcb *tp, int err)
{
    if (tp->state >= 3) {
        tp->state = 0;
        ngTcpOutput(tp);
    }
    if (err == -68 && tp->softerror) {
        err = tp->softerror;
    }
    tp->so->error = err;
    return ngTcpClose(tp);
}

NGtcpcb *ngTcpClose(NGtcpcb *tp)
{
    NGbuf *b;
    NGsock *so;
    int s;

    while (tp->segq.next != SEGQ(tp)) {
        b = tp->segq.next;
        REMQ(tp->segq.next)
        s = ngOSIntrCtl(0x1001);
        b->next = 0;
        b->prev = ngBuf_freeq.tail;
        if (ngBuf_freeq.tail) {
            ngBuf_freeq.tail->next = b;
            ngBuf_freeq.tail = b;
        } else {
            ngBuf_freeq.head = b;
            ngBuf_freeq.tail = b;
        }
        ngBuf_freeq.count++;
        ngOSIntrCtl(s);
    }
    while ((b = tp->outq) != 0) {
        tp->outq = b->chain;
        s = ngOSIntrCtl(0x1001);
        if (b->flags & 0x200) {
            b->flags &= ~0x300;
            ngOSIntrCtl(s);
        } else {
            ngOSIntrCtl(s);
            s = ngOSIntrCtl(0x1001);
            b->next = 0;
            b->prev = ngBuf_freeq.tail;
            if (ngBuf_freeq.tail) {
                ngBuf_freeq.tail->next = b;
                ngBuf_freeq.tail = b;
            } else {
                ngBuf_freeq.head = b;
                ngBuf_freeq.tail = b;
            }
            ngBuf_freeq.count++;
            ngOSIntrCtl(s);
        }
    }
    so = tp->so;
    tp->next = 0;
    tp->prev = ngTcp_TcpcbFreeq.tail;
    if (ngTcp_TcpcbFreeq.tail) {
        ngTcp_TcpcbFreeq.tail->next = tp;
        ngTcp_TcpcbFreeq.tail = tp;
    } else {
        ngTcp_TcpcbFreeq.head = tp;
        ngTcp_TcpcbFreeq.tail = tp;
    }
    ngTcp_TcpcbFreeq.count++;
    so->pcb = 0;
    if (so == ngTcp_LastSock) {
        ngTcp_LastSock = 0;
    }
    REMQ(so)
    ngSoIsDisconnected(so);
    if (so->state & 0x200) {
        ngSoFree(so);
    }
    return 0;
}

void ngTcpSetPersist(NGtcpcb *tp)
{
    int t;

    t = ((tp->srtt >> 2) + tp->rttvar) >> 1;
    tp->timer[1] = t * ngTcp_Backoff[tp->rxtshift];
    if ((unsigned long)tp->timer[1] < 25) {
        tp->timer[1] = 25;
    } else if ((unsigned long)tp->timer[1] > 300) {
        tp->timer[1] = 300;
    }
    if (tp->rxtshift < 12) {
        tp->rxtshift++;
    }
}

void ngTcpXmitTimer(NGtcpcb *tp, int rtt)
{
    int delta;

    if (tp->srtt != 0) {
        delta = rtt - (tp->srtt >> 3) - 1;
        if ((tp->srtt += delta) <= 0) {
            tp->srtt = 1;
        }
        if (delta < 0) {
            delta = -delta;
        }
        delta -= tp->rttvar >> 2;
        if ((tp->rttvar += delta) <= 0) {
            tp->rttvar = 1;
        }
    } else {
        tp->srtt = rtt << 3;
        tp->rttvar = rtt << 1;
    }
    tp->rtt = 0;
    tp->rxtshift = 0;
    tp->rxtcur = (tp->srtt >> 3) + tp->rttvar;
    if ((unsigned long)tp->rxtcur < tp->rttmin) {
        tp->rxtcur = tp->rttmin;
    } else if (tp->rxtcur > 320) {
        tp->rxtcur = 320;
    }
    tp->softerror = 0;
}

int ngTcpReass(NGtcpcb *tp, int seq, int tflags, NGbuf *m)
{
    NGbuf *q;
    NGbuf *p;
    NGsock *so;
    int i;
    int flags;
    int s;

    so = tp->so;
    if (m == 0) {
        goto present;
    }
    for (q = tp->segq.next; q != SEGQ(tp); q = q->next) {
        if (*q->ti - seq > 0) {
            break;
        }
    }
    if (q->prev != SEGQ(tp)) {
        i = *q->prev->ti - seq + q->len;
        if (i > 0) {
            if (i >= m->len) {
                s = ngOSIntrCtl(0x1001);
                m->next = 0;
                m->prev = ngBuf_freeq.tail;
                if (ngBuf_freeq.tail) {
                    ngBuf_freeq.tail->next = m;
                    ngBuf_freeq.tail = m;
                } else {
                    ngBuf_freeq.head = m;
                    ngBuf_freeq.tail = m;
                }
                ngBuf_freeq.count++;
                ngOSIntrCtl(s);
                return 0;
            }
            m->off += i;
            m->len -= i;
            seq += i;
        }
    }
    while (q != SEGQ(tp)) {
        i = seq + m->len - *q->ti;
        if (i < 0) {
            break;
        }
        if (i < q->len) {
            q->off += i;
            q->len -= i;
            *q->ti += i;
            break;
        }
        p = q;
        q = q->next;
        REMQ(p)
        s = ngOSIntrCtl(0x1001);
        p->next = 0;
        p->prev = ngBuf_freeq.tail;
        if (ngBuf_freeq.tail) {
            ngBuf_freeq.tail->next = p;
            ngBuf_freeq.tail = p;
        } else {
            ngBuf_freeq.head = p;
            ngBuf_freeq.tail = p;
        }
        ngBuf_freeq.count++;
        ngOSIntrCtl(s);
    }
    m->ti = &m->seq;
    *m->ti = seq;
    m->tflags = tflags;
    m->next = q;
    m->prev = q->prev;
    q->prev->next = m;
    q->prev = m;
present:
    if (tp->state < 3) {
        return 0;
    }
    q = tp->segq.next;
    if (q == SEGQ(tp) || *q->ti != tp->rcv_nxt) {
        return 0;
    }
    if (tp->state == 3 && q->len) {
        return 0;
    }
    do {
        tp->rcv_nxt += q->len;
        flags = q->tflags & 1;
        p = q->next;
        REMQ(q)
        if (so->state & 4) {
            s = ngOSIntrCtl(0x1001);
            q->next = 0;
            q->prev = ngBuf_freeq.tail;
            if (ngBuf_freeq.tail) {
                ngBuf_freeq.tail->next = q;
                ngBuf_freeq.tail = q;
            } else {
                ngBuf_freeq.head = q;
                ngBuf_freeq.tail = q;
            }
            ngBuf_freeq.count++;
            ngOSIntrCtl(s);
        } else {
            q->ti = 0;
            q->tflags = 0;
            q->next = 0;
            q->prev = so->rcvtail;
            if (so->rcvtail) {
                so->rcvtail->next = q;
                so->rcvtail = q;
            } else {
                so->rcvhead = q;
                so->rcvtail = q;
            }
            so->rcvcount++;
            so->rcvcc += q->len;
        }
        q = p;
    } while (q != SEGQ(tp) && *q->ti == tp->rcv_nxt);
    return flags;
}
