#ifdef __GNUC__
/* Host build only: suppresses GCC's pedantic diagnostic for unsigned char
   bit-fields. SHC packs each pair below into one byte. */
#define BF_EXT __extension__
#else
#define BF_EXT
#endif

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    struct NGbuf *chain;
    int pad12;
    int flags;
    unsigned char *data;
    int len;
    int pad28;
    int size;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGsock {
    int pad0[17];
    int rcv_cc;
    int rcv_hiwat;
    int pad76[6];
    int snd_cc;
    int pad104[8];
    unsigned char pad136;
    unsigned char ttl;
    unsigned char tos;
} NGsock;

typedef struct {
    union {
        struct {
            BF_EXT unsigned char v : 4;
            BF_EXT unsigned char hl : 4;
        } b;
        struct {
            unsigned char vhl;
            unsigned char tos;
            unsigned short len;
        } h;
    } ip;
    int pad4;
    unsigned char ttl;
    unsigned char p;
    unsigned short tlen;
    unsigned long src;
    unsigned long dst;
    unsigned short sport;
    unsigned short dport;
    unsigned long seq;
    unsigned long ack;
    union {
        struct {
            BF_EXT unsigned char off : 4;
            BF_EXT unsigned char x2 : 4;
        } b;
        struct {
            unsigned char offx2;
            unsigned char flags;
            unsigned short win;
        } h;
    } u;
    unsigned short sum;
    unsigned short urp;
} NGti;

typedef struct NGtcpcb {
    struct NGtcpcb *prev;
    struct NGtcpcb *next;
    NGsock *so;
    int state;
    int flags;
    int timer[4];
    int rxtshift;
    int rxtcur;
    int pad44;
    int maxseg;
    int force;
    unsigned long snd_una;
    unsigned long snd_nxt;
    unsigned long snd_up;
    int pad68[3];
    unsigned long snd_wnd;
    int pad84;
    unsigned long rcv_nxt;
    int pad92[2];
    unsigned long rcv_adv;
    unsigned long snd_max;
    unsigned long snd_cwnd;
    int pad112;
    int idle;
    int rtt;
    unsigned long rtseq;
    int srtt;
    int rttvar;
    int pad136;
    unsigned long max_sndwnd;
    int pad144[2];
    int softerror;
    int pad156[2];
    int outoff;
    NGbuf *outq;
    NGti tmpl;
} NGtcpcb;

extern NGbufq ngBuf_freeq;
extern int ngTcpBufDataOffset;
const int nexgenTcpOutflags[11] = {0x14, 0, 0x2, 0x12, 0x10, 0x10, 0x11, 0x11, 0x11, 0x10, 0x10};
extern const int ngTcp_Backoff[13];
extern int ngOSIntrCtl(int level);
extern void ngTcpSetPersist(NGtcpcb *tp);
extern int ngIpOutput(NGbuf *m, int opt);
extern unsigned short ngBSwap16(unsigned short x);
extern unsigned long ngBSwap32(unsigned long x);
extern unsigned short in_cksum(void *p, int len, int a, int b);
extern void *memcpy(void *dst, const void *src, unsigned long n);

int ngTcpOutput(NGtcpcb *tp)
{
    NGsock *so;
    long len;
    long win;
    long slen;
    int off;
    int o;
    int flags;
    int error;
    int s;
    NGbuf *m;
    NGbuf *n;
    NGti *ti;
    int hlen;
    unsigned optlen;
    int idle;
    int sendalot;
    int fin;

    idle = (tp->snd_max == tp->snd_una);
    if (idle && tp->idle >= tp->rxtcur) {
        tp->snd_cwnd = tp->maxseg;
    }
again:
    sendalot = 0;
    off = tp->snd_nxt - tp->snd_una;
    win = tp->snd_wnd < tp->snd_cwnd ? tp->snd_wnd : tp->snd_cwnd;
    flags = nexgenTcpOutflags[tp->state];
    if (tp->force) {
        if (win == 0) {
            if (off < tp->so->snd_cc) {
                flags &= ~1;
            }
            win = 1;
        } else {
            tp->timer[1] = 0;
            tp->rxtshift = 0;
        }
    }
    len = ((so = tp->so)->snd_cc < win ? tp->so->snd_cc : win) - off;
    if (len < 0) {
        len = 0;
        if (win == 0) {
            tp->timer[0] = 0;
            tp->snd_nxt = tp->snd_una;
        }
    }
    if (len) {
        m = tp->outq;
        for (o = tp->outoff + off; m; m = m->chain) {
            if (o < m->size) {
                break;
            }
            o -= m->size;
        }
        slen = len;
        if (m) {
            if (len > m->size - o) {
                len = m->size - o;
                sendalot = 1;
            }
        } else {
            len = 0;
        }
    }
    if ((long)(tp->snd_nxt + len - (tp->snd_una + tp->so->snd_cc)) < 0) {
        flags &= ~1;
    }
    win = tp->so->rcv_hiwat - tp->so->rcv_cc;
    if (len) {
        if (slen >= tp->maxseg) {
            goto send;
        }
        if ((idle || (tp->flags & 4)) && (long)(off + (unsigned long)slen) >= tp->so->snd_cc) {
            goto send;
        }
        if (tp->force) {
            goto send;
        }
        if ((unsigned long)slen >= tp->max_sndwnd / 2) {
            goto send;
        }
        if ((long)(tp->snd_nxt - tp->snd_max) < 0) {
            goto send;
        }
    }
    if (win > 0) {
        long adv = win - (long)(tp->rcv_adv - tp->rcv_nxt);

        if (adv >= 2 * tp->maxseg) {
            goto send;
        }
        if (2 * adv >= tp->so->rcv_hiwat) {
            goto send;
        }
    }
    if (tp->flags & 1) {
        goto send;
    }
    if (flags & 6) {
        goto send;
    }
    if ((long)(tp->snd_up - tp->snd_una) > 0) {
        goto send;
    }
    if ((flags & 1) && (!(tp->flags & 8) || tp->snd_nxt == tp->snd_una)) {
        goto send;
    }
    if (tp->so->snd_cc && tp->timer[0] == 0 && tp->timer[1] == 0) {
        tp->rxtshift = 0;
        ngTcpSetPersist(tp);
        tp->timer[1] = (((tp->srtt >> 2) + tp->rttvar) >> 1) * ngTcp_Backoff[0];
        if ((unsigned long)tp->timer[1] < 25) {
            tp->timer[1] = 25;
        }
        if ((unsigned long)tp->timer[1] > 300) {
            tp->timer[1] = 300;
        }
    }
    return 0;

send:
    optlen = 0;
    if (len) {
        s = ngOSIntrCtl(0x1001);
        if (m->flags & 0x200) {
            ngOSIntrCtl(s);
            error = -39;
            tp->flags |= 2;
            goto out;
        }
        ngOSIntrCtl(s);
        m->data = (unsigned char *)m + ngTcpBufDataOffset + o;
        if (len != m->size) {
            s = ngOSIntrCtl(0x1001);
            n = ngBuf_freeq.head;
            if (n) {
                ngBuf_freeq.head = n->next;
                if (ngBuf_freeq.head) {
                    ngBuf_freeq.head->prev = 0;
                } else {
                    ngBuf_freeq.tail = 0;
                }
                n->prev = 0;
                n->next = 0;
                ngBuf_freeq.count--;
            }
            ngOSIntrCtl(s);
            if (n) {
                n->flags = 0;
                n->pad12 = 0;
                n->chain = 0;
            }
            if (!n) {
                error = -39;
                tp->flags |= 2;
                goto out;
            }
            n->data = (unsigned char *)n + ngTcpBufDataOffset;
            memcpy(n->data, m->data, len);
            m = n;
        } else {
            m->flags |= 0x300;
        }
        m->len = len;
        if (off + len == tp->so->snd_cc) {
            flags |= 8;
        }
    } else {
        s = ngOSIntrCtl(0x1001);
        m = ngBuf_freeq.head;
        if (m) {
            ngBuf_freeq.head = m->next;
            if (ngBuf_freeq.head) {
                ngBuf_freeq.head->prev = 0;
            } else {
                ngBuf_freeq.tail = 0;
            }
            m->prev = 0;
            m->next = 0;
            ngBuf_freeq.count--;
        }
        ngOSIntrCtl(s);
        if (m) {
            m->flags = 0;
            m->pad12 = 0;
            m->chain = 0;
        }
        if (!m) {
            error = -39;
            goto out;
        }
        m->data = (unsigned char *)m + ngTcpBufDataOffset;
        if (flags & 2) {
            m->data[0] = 2;
            m->data[1] = 4;
            *(unsigned short *)(m->data + 2) = ngBSwap16(tp->maxseg);
            optlen = 4;
        }
        m->len = optlen;
    }
    m->data -= 40;
    m->len += 40;
    ti = (NGti *)m->data;
    memcpy(ti, &tp->tmpl, 40);
    fin = flags & 1;
    if (fin && (tp->flags & 8) && tp->snd_nxt == tp->snd_max) {
        tp->snd_nxt--;
    }
    if (len || (flags & 3) || tp->timer[1]) {
        ti->seq = ngBSwap32(tp->snd_nxt);
    } else {
        ti->seq = ngBSwap32(tp->snd_max);
    }
    ti->ack = ngBSwap32(tp->rcv_nxt);
    if (optlen) {
        ti->u.b.off = (optlen + 20) >> 2;
    }
    ti->u.h.flags = flags;
    if (win < tp->so->rcv_hiwat >> 2 && win < tp->maxseg) {
        win = 0;
    }
    if (win > 0xffff) {
        win = 0xffff;
    }
    if (win < (long)(tp->rcv_adv - tp->rcv_nxt)) {
        win = tp->rcv_adv - tp->rcv_nxt;
    }
    ti->u.h.win = ngBSwap16(win);
    if ((long)(tp->snd_up - tp->snd_nxt) > 0) {
        ti->urp = ngBSwap16(tp->snd_up - tp->snd_nxt);
        ti->u.h.flags |= 0x20;
    } else {
        tp->snd_up = tp->snd_una;
    }
    hlen = optlen + len;
    if (optlen + (unsigned)len) {
        ti->tlen = ngBSwap16(hlen + 20);
    }
    ti->sum = in_cksum(m->data, hlen + 40, 0, 0);
    if (tp->force == 0 || tp->timer[1] == 0) {
        unsigned long startseq = tp->snd_nxt;

        if (flags & 3) {
            if (flags & 2) {
                tp->snd_nxt++;
            }
            if (fin) {
                tp->snd_nxt++;
                tp->flags |= 8;
            }
        }
        tp->snd_nxt += len;
        if ((long)(tp->snd_nxt - tp->snd_max) > 0) {
            tp->snd_max = tp->snd_nxt;
            if (tp->rtt == 0) {
                tp->rtt = 1;
                tp->rtseq = startseq;
            }
        }
        if (tp->timer[0] == 0 && tp->snd_nxt != tp->snd_una) {
            tp->timer[0] = tp->rxtcur;
            if (tp->timer[1]) {
                tp->timer[1] = 0;
                tp->rxtshift = 0;
            }
        }
    } else if ((long)(tp->snd_nxt + len - tp->snd_max) > 0) {
        tp->snd_max = tp->snd_nxt + len;
    }
    ti->ip.h.len = hlen + 40;
    ti->ip.b.hl = 5;
    ti->ttl = tp->so->ttl;
    ti->ip.h.tos = tp->so->tos;
    error = ngIpOutput(m, 0);
    if (error) {
out:
        if (error == -39) {
            return 0;
        }
        if ((error == -22 || error == -35) && tp->state >= 3) {
            tp->softerror = error;
            return 0;
        }
        return error;
    }
    if (win > 0 && (long)(tp->rcv_nxt + win - tp->rcv_adv) > 0) {
        tp->rcv_adv = tp->rcv_nxt + win;
    }
    tp->flags &= ~3;
    if (sendalot) {
        goto again;
    }
    return 0;
}
