/* NexGen TCP: template, timers, input, user requests and options. */
#ifdef __GNUC__
/* Host build only: allows the char bit-fields SHC lays out as one byte */
#define BF_EXT __extension__
#else
#define BF_EXT
#endif

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    struct NGbuf *chain;
    struct NGifnet *ifp;
    unsigned int flags;
    unsigned char *data;
    int len;
    void *iov;
    int iovcnt;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGqueue;

typedef struct NGifnet {
    struct NGifnet *next;
    int f4[3];
    unsigned long addr;
    int f20[8];
    int mtu;
} NGifnet;

typedef struct {
    unsigned char *base;
    int len;
} NGiov;

typedef struct {
    short family;
    unsigned short port;
    unsigned long addr;
} NGsin;

typedef struct NGudpcb {
    struct NGudpcb *next;
    struct NGudpcb *prev;
    int f8;
    unsigned int options;
    unsigned int state;
    int f20[2];
    int linger;
    struct NGudpcb *head;
    struct NGudpcb *link;
    int qlen;
    int so_acceptq;
    int so_aqlen;
    int qlimit;
    int so_timeo;
    int error;
    int oobmark;
    unsigned long so_rcv_cc;
    int hiwat;
    int lowat;
    int so_rcv_timeo;
    NGbuf *so_rcv_head;
    NGbuf *so_rcv_tail;
    int so_rcv_count;
    int qmax;
    int so_snd_cc;
    int sndhiwat;
    int sndqmax;
    int so_snd_timeo;
    struct NGproto *proto;
    int so_ipproto;
    unsigned long faddr;
    unsigned long laddr;
    unsigned short fport;
    unsigned short lport;
    unsigned char f136;
    unsigned char ttl;
    unsigned char tos;
    unsigned char mttl;
    NGifnet *mif;
    struct NGtcpcb *tp;
} NGudpcb;

typedef struct NGproto {
    int f0[11];
    int (*usrreq)(NGudpcb *so, int req, void *a, int b, NGsin *c);
} NGproto;

typedef struct {
    unsigned short sport;
    unsigned short dport;
    unsigned long seq;
    unsigned long ack;
    unsigned char offx2;
    unsigned char flags;
    unsigned short win;
    unsigned short sum;
    unsigned short urp;
} NGtcphdr;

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
        unsigned long ti_zero1;
    } ip;
    unsigned long ti_zero2;
    unsigned char ttl;
    unsigned char pr;
    unsigned short len;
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

typedef struct {
    union {
        struct {
            unsigned int pad : 24;
            unsigned int v : 4;
            unsigned int hl : 4;
        } b;
        struct {
            unsigned char vhl;
            unsigned char tos;
            unsigned short len;
        } h;
        unsigned long ui_zero1;
    } u;
    unsigned long ui_zero2;
    unsigned char ttl;
    unsigned char pr;
    unsigned short len;
    unsigned long src;
    unsigned long dst;
    unsigned short sport;
    unsigned short dport;
    unsigned short ulen;
    unsigned short sum;
} NGudpip;

extern NGqueue ngBuf_freeq;
extern int ngBufDataMax;
extern int ngBufDataOffset;
extern NGudpcb ngUdp_Sockq;
extern unsigned short nexgenUdpLastPort;
extern unsigned short ngUdp_DirectPort;
extern unsigned int ngIp_flags;
extern unsigned char ngIp_ttl;
extern unsigned char ngIp_tos;
extern int ngOSIntrCtl(int lvl);
extern int ngSoBind(NGudpcb *so, NGsin *nam, NGudpcb *head, unsigned short *info);
extern int ngSoConnect(NGudpcb *so, NGsin *nam, NGudpcb *head, unsigned short *info);
extern NGifnet *ngIpRouteLookup(unsigned long dst, int *x);
extern unsigned short ngBSwap16(unsigned short v);
extern unsigned short in_cksum(void *p, int len, void *iov, int cnt);
extern int ngIpOutput(NGbuf *m, int opt);

typedef struct {
    unsigned short sport;
    unsigned short dport;
    unsigned short ulen;
    unsigned short sum;
} NGudphdr;

typedef struct {
    char pad[144];
    NGudpcb *pcb;
} NGsocket;

extern char ngProto_UDP[];
extern void (*ngUdp_DirectInput_f)(NGbuf *m, void *from);
extern NGudpcb *ngSoLookup(NGudpcb *head, unsigned long laddr, unsigned short lport,
                            unsigned long faddr, unsigned long fport);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memmove(void *, const void *, unsigned long);

typedef struct NGtcpcb {
    struct NGtcpcb *prev;
    struct NGtcpcb *next;
    NGudpcb *inp;
    int state;
    unsigned int flags;
    int timer0;
    int timer1;
    int timer2;
    int timer3;
    int rxtshift;
    int rxtcur;
    int dupacks;
    int maxseg;
    int force;
    unsigned long snd_una;
    unsigned long snd_nxt;
    unsigned long snd_up;
    unsigned long snd_wl1;
    unsigned long snd_wl2;
    unsigned long iss;
    unsigned long snd_wnd;
    unsigned long rcv_wnd;
    unsigned long rcv_nxt;
    unsigned long rcv_up;
    unsigned long irs;
    unsigned long rcv_adv;
    unsigned long snd_max;
    unsigned long cwnd;
    unsigned long ssthresh;
    int idle;
    int rtt;
    int tcb_rtseq;
    int srtt;
    int rttvar;
    unsigned long rttmin;
    unsigned long max_sndwnd;
    int oobflags;
    int iobc;
    int softerror;
    void *segq[2];
    int tcb_buf_ackcc;
    NGbuf *sndq;
    NGti tmpl;
} NGtcpcb;

typedef struct {
    NGtcpcb *head;
    NGtcpcb *tail;
    int count;
    int max;
} NGtcpfree;

extern NGtcpfree ngTcp_TcpcbFreeq;
extern NGudpcb ngTcp_Sockq;
extern unsigned short nexgenTcpLastPort;
extern int ngTcpBufDataOffset;
extern unsigned long ngTcp_Iss;
extern const int ngTcp_Backoff[13];
extern int ngTcpOutput(NGtcpcb *tp);
extern NGtcpcb *ngTcpDrop(NGtcpcb *tp, int err);
extern NGtcpcb *ngTcpClose(NGtcpcb *tp);
extern void ngTcpSetPersist(NGtcpcb *tp);
extern void *memset(void *, int, unsigned long);
extern NGtcpcb *NG_TcpUsrClosed(NGtcpcb *tp);
extern void NG_TcpTemplate(NGtcpcb *tp);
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
extern NGprotosw *ngIpProtoTable[3];
extern NGprotosw ngProto_TCP;
extern NGudpcb *ngTcp_LastSock;
extern unsigned long ngBSwap32(unsigned long v);
extern NGudpcb *ngSoAlloc(NGudpcb *so);
extern void ngSoIsConnected(NGudpcb *so);
extern void ngSoIsDisconnected(NGudpcb *so);
extern void ngSoFree(NGudpcb *so);
extern int ngTcpReass(NGtcpcb *tp, unsigned long seq, int tflags, NGbuf *m);
extern void ngTcpXmitTimer(NGtcpcb *tp, int rtt);

#define ENQ(e, qh, qt, qc) { \
    (e)->next = 0; \
    (e)->prev = qt; \
    if (qt) { \
        qt->next = (e); \
        qt = (e); \
    } else { \
        qh = (e); \
        qt = (e); \
    } \
    qc++; \
}
#define FREE(e) { \
    int fs; \
    fs = ngOSIntrCtl(0x1001); \
    ENQ(e, ngBuf_freeq.head, ngBuf_freeq.tail, ngBuf_freeq.count) \
    ngOSIntrCtl(fs); \
}
#define REMQ(e) { \
    (e)->next->prev = (e)->prev; \
    (e)->prev->next = (e)->next; \
    (e)->prev = (e); \
    (e)->next = (e); \
}
#define DROPRESET { reset++; goto drop; }

void NG_TcpTemplate(NGtcpcb *tp)
{
    tp->tmpl.ip.ti_zero1 = 0;
    tp->tmpl.ti_zero2 = 0;
    tp->tmpl.ttl = 0;
    tp->tmpl.pr = 6;
    tp->tmpl.len = ngBSwap16(20);
    tp->tmpl.src = tp->inp->laddr;
    tp->tmpl.dst = tp->inp->faddr;
    tp->tmpl.sport = tp->inp->lport;
    tp->tmpl.dport = tp->inp->fport;
    tp->tmpl.seq = 0;
    tp->tmpl.ack = 0;
    tp->tmpl.u.b.x2 = 0;
    tp->tmpl.u.b.off = 5;
    tp->tmpl.u.h.win = 0;
    tp->tmpl.sum = 0;
    tp->tmpl.urp = 0;
}

NGtcpcb *NG_TcpUsrClosed(NGtcpcb *tp)
{
    switch (tp->state) {
    case 0:
    case 1:
    case 2:
        tp->state = 0;
        tp = ngTcpClose(tp);
        break;
    case 3:
    case 4:
        tp->state = 6;
        break;
    case 5:
        tp->state = 8;
        break;
    }
    if (tp && tp->state >= 9)
        ngSoIsDisconnected(tp->inp);
    return tp;
}

void NG_TcpInit(void)
{
    ngTcp_Sockq.prev = ngTcp_Sockq.next = &ngTcp_Sockq;
    ngTcpBufDataOffset = ngBufDataOffset + 40;
    ngTcp_TcpcbFreeq.head = 0;
    ngTcp_TcpcbFreeq.tail = 0;
    ngTcp_TcpcbFreeq.count = 0;
    ngTcp_TcpcbFreeq.max = 0;
    ngIpProtoTable[2] = &ngProto_TCP;
    nexgenTcpLastPort = 1024;
    ngTcp_Iss = 1;
    ngTcp_LastSock = 0;
}

int NG_TcpCntl(int cmd, int opt, int *arg)
{
    NGtcpfree *fl = &ngTcp_TcpcbFreeq;
    NGtcpcb *tp;
    int i;
    if (cmd == 1) {
        switch (opt) {
        case 1056:
            if (fl->max == 0) {
                fl->max = *arg;
                return 0;
            }
            else
                break;
        case 1057:
            if (fl->max == 0)
                break;
            tp = (NGtcpcb *)(long)*arg;
            for (i = 0; i < fl->max; i++) {
                tp->next = 0;
                tp->prev = fl->tail;
                if (fl->tail) {
                    fl->tail->next = tp;
                    fl->tail = tp;
                } else {
                    fl->head = tp;
                    fl->tail = tp;
                }
                fl->count++;
                tp++;
            }
            return 0;
        }
    }
    return -26;
}

void NG_TcpTimer(void)
{
    NGudpcb *so;
    NGudpcb *next;
    NGtcpcb *tp;
    int rexmt;
    unsigned long win;
    int drop;

    for (so = ngTcp_Sockq.prev; so != &ngTcp_Sockq; so = next) {
        next = so->prev;
        tp = so->tp;
        if (tp->flags & 2) {
            tp->flags &= ~2;
            tp->flags |= 1;
            ngTcpOutput(tp);
        }
        if (tp->timer0 && --tp->timer0 == 0) {
            if (++tp->rxtshift > 12) {
                tp->rxtshift = 12;
                tp = ngTcpDrop(tp, tp->softerror ? tp->softerror : -68);
            } else {
                rexmt = ((tp->srtt >> 3) + tp->rttvar) * ngTcp_Backoff[tp->rxtshift];
                tp->rxtcur = rexmt;
                if ((unsigned long)tp->rxtcur < tp->rttmin)
                    tp->rxtcur = tp->rttmin;
                else if (tp->rxtcur > 320)
                    tp->rxtcur = 320;
                tp->timer0 = tp->rxtcur;
                if (tp->rxtshift > 3) {
                    tp->rttvar += tp->srtt >> 3;
                    tp->srtt = 0;
                }
                tp->snd_nxt = tp->snd_una;
                tp->rtt = 0;
                tp->ssthresh = tp->maxseg << 1;
                win = (tp->snd_wnd < tp->cwnd ? tp->snd_wnd : tp->cwnd) >> 1;
                if (win > tp->ssthresh)
                    tp->ssthresh = win;
                tp->cwnd = tp->maxseg;
                tp->dupacks = 0;
                ngTcpOutput(tp);
            }
        }
        if (tp) {
            if (tp->timer1 && --tp->timer1 == 0) {
                ngTcpSetPersist(tp);
                tp->force = 1;
                ngTcpOutput(tp);
                tp->force = 0;
            }
            if (tp) {
                if (tp->timer2 && --tp->timer2 == 0) {
                    drop = 0;
                    if (tp->state < 4) {
                        drop++;
                    } else if ((so->options & 8) && tp->state <= 5) {
                        if ((unsigned long)tp->idle >= 0x9858)
                            drop++;
                        else
                            tp->timer2 = 375;
                    } else {
                        tp->timer2 = 0x8ca0;
                    }
                    if (drop)
                        tp = ngTcpDrop(tp, -68);
                }
                if (tp) {
                    if (tp->timer3 && --tp->timer3 == 0) {
                        if (tp->state != 10 && tp->idle <= 3000)
                            tp->timer3 = 375;
                        else
                            tp = ngTcpClose(tp);
                    }
                    if (tp) {
                        tp->idle++;
                        if (tp->rtt)
                            tp->rtt++;
                    }
                }
            }
        }
    }
    ngTcp_Iss += 12800;
}

void NG_TcpInput(NGbuf *m)
{
    NGti *ip;
    NGtcphdr *th;
    NGti *ti;
    NGudpcb *so;
    NGudpcb *so2;
    NGtcpcb *tp;
    NGsin sin;
    unsigned long laddr;
    int tlen;
    int off;
    int tiflags;
    int todrop;
    int win;
    int mss;
    int s;
    int reset;
    int dropsocket;
    int acked;
    int needoutput;
    int ourfinisacked;
    unsigned long tiwin;
    unsigned long iss;
    unsigned long x;
    unsigned short port;
    NGbuf *n;

    reset = 0;
    dropsocket = 0;
    mss = 0;
    iss = 0;
    if (m->flags & 0x2000) {
        while (m) {
            n = m->chain;
            FREE(m)
            m = n;
        }
        return;
    }
    ip = (NGti *)m->data;
    ip->ip.h.len -= ip->ip.b.hl << 2;
    th = (NGtcphdr *)((char *)ip + (ip->ip.b.hl << 2));
    if (ip->ip.b.hl > sizeof(NGsin) + 12) {
        memmove((char *)ip + ip->ip.b.hl - 20, ip, 20);
        ip = (NGti *)((char *)ip + ip->ip.b.hl - 20);
        m->data = (unsigned char *)ip;
    }
    tlen = ip->ip.h.len;
    ti = ip;
    ip->ip.ti_zero1 = 0;
    ip->ti_zero2 = 0;
    ip->ttl = 0;
    ip->len = ngBSwap16(tlen);
    th->sum = in_cksum(ip, tlen + 20, 0, 0);
    if (th->sum != 0)
        goto bad;
    off = ti->u.b.off << 2;
    if ((unsigned long)off < sizeof(NGtcphdr) || off > tlen)
        goto bad;
    tlen -= off;
    ti->len = tlen;
    tiflags = ti->u.h.flags;
    if ((unsigned long)off > sizeof(NGtcphdr)) {
        if (tiflags & 2) {
            unsigned char *cp;
            unsigned char *ep;

            cp = (unsigned char *)ip + 40;
            ep = cp + off - 20;
            while (cp < ep) {
                if (*cp == 1) {
                    cp++;
                    continue;
                }
                if (*cp == 0)
                    break;
                if (*cp == 2) {
                    cp++;
                    if (*cp != 4)
                        break;
                    cp++;
                    memcpy(&port, cp, 2);
                    mss = ngBSwap16(port);
                    break;
                } else {
                    cp++;
                    cp += *cp - 2;
                }
            }
        }
    }
    ti->seq = ngBSwap32(ti->seq);
    ti->ack = ngBSwap32(ti->ack);
    ti->u.h.win = ngBSwap16(ti->u.h.win);
    ti->urp = ngBSwap16(ti->urp);
findpcb:
    if (ngTcp_LastSock && ngTcp_LastSock->lport == ti->dport && ngTcp_LastSock->fport == ti->sport
    && ngTcp_LastSock->faddr == ti->src && ngTcp_LastSock->laddr == ti->dst)
    so = ngTcp_LastSock;
    else
        so = ngSoLookup(&ngTcp_Sockq, ti->dst, ti->dport, ti->src, ti->sport);
    if (so == 0)
        DROPRESET
    ngTcp_LastSock = so;
    tp = so->tp;
    if (tp == 0 || tp->state == 0)
        goto drop;
    tiwin = ti->u.h.win;
    if (so->options & 2) {
        NGudpcb *sp;

        if (so->qlen + so->so_aqlen >= so->qlimit)
            goto drop;
        sp = so;
        if ((so = ngSoAlloc(sp)) == 0)
            goto drop;
        dropsocket++;
        so->options &= ~2;
        so->state |= 0x200;
        so->laddr = ti->dst;
        so->lport = ti->dport;
        if ((*so->proto->usrreq)(so, 2, 0, 0, 0)) {
            so->head = 0;
            so->prev = so->next = so;
            goto drop;
        }
        while (sp->link)
            sp = sp->link;
        sp->link = so;
        so->head->qlen++;
        tp = so->tp;
        tp->state = 1;
    }
    tp->idle = 0;
    tp->timer2 = 0x8ca0;
    m->data += off + 20;
    m->len -= off + 20;
    win = so->hiwat - so->so_rcv_cc;
    if (win < 0)
        win = 0;
    tp->rcv_wnd = win > (int)(tp->rcv_adv - tp->rcv_nxt) ? win : (int)(tp->rcv_adv - tp->rcv_nxt);
    switch (tp->state) {
    case 1: {
            NGifnet *ifp;
            unsigned long x;

            if (tiflags & 4)
                goto drop;
            if (tiflags & 0x10)
                DROPRESET
            if (!(tiflags & 2))
                goto drop;
            laddr = so->laddr;
            if (so->laddr == 0)
                so->laddr = ti->dst;
            sin.addr = ti->src;
            sin.port = ti->sport;
            if (ngSoConnect(so, &sin, &ngTcp_Sockq, &nexgenTcpLastPort)) {
                so->laddr = laddr;
                goto drop;
            }
            NG_TcpTemplate(tp);
            ifp = ngIpRouteLookup(tp->inp->faddr, (int *)&x);
            if (ifp && tp->inp->faddr == x)
                tp->maxseg = ifp->mtu - 40;
            if (mss)
                tp->maxseg = tp->maxseg < mss ? tp->maxseg : mss;
            else
                tp->maxseg = 536;
            tp->cwnd = tp->maxseg;
            if (iss)
                tp->iss = iss;
            else
                tp->iss = ngTcp_Iss;
            ngTcp_Iss += 0xfa00;
            tp->irs = ti->seq;
            tp->rcv_adv = tp->rcv_nxt = tp->irs + 1;
            tp->snd_una = tp->snd_nxt = tp->snd_max = tp->snd_up = tp->iss;
            tp->flags |= 1;
            tp->state = 3;
            tp->timer2 = 375;
            dropsocket = 0;
            goto trimthenstep6;
        }
    case 2:
        if ((tiflags & 0x10) && ((long)(ti->ack - tp->iss) <= 0 || (long)(ti->ack - tp->snd_max) > 0))
            DROPRESET
        if (tiflags & 4) {
            if (tiflags & 0x10)
                tp = ngTcpDrop(tp, -13);
            goto drop;
        }
        if (!(tiflags & 2))
            goto drop;
        if (tiflags & 0x10) {
            tp->snd_una = ti->ack;
            if ((long)(tp->snd_nxt - tp->snd_una) < 0)
                tp->snd_nxt = tp->snd_una;
            tp->timer0 = 0;
        }
        tp->irs = ti->seq;
        tp->rcv_adv = tp->rcv_nxt = tp->irs + 1;
        tp->flags |= 1;
        if (tiflags & 0x10) {
            ngSoIsConnected(so);
            tp->state = 4;
            ngTcpReass(tp, 0, 0, 0);
            if (tp->rtt)
                ngTcpXmitTimer(tp, tp->rtt);
        } else {
            tp->state = 3;
        }
    trimthenstep6:
        ti->seq++;
        if (ti->len > tp->rcv_wnd) {
            m->len -= ti->len - tp->rcv_wnd;
            ti->len = tp->rcv_wnd;
            tiflags &= ~1;
        }
        tp->snd_wl1 = ti->seq - 1;
        tp->rcv_up = ti->seq;
        goto step6;
    }
    todrop = tp->rcv_nxt - ti->seq;
    if (todrop > 0) {
        if (tiflags & 2) {
            tiflags &= ~2;
            ti->seq++;
            if (ti->urp > 1)
                ti->urp--;
            else
                tiflags &= ~0x20;
            todrop--;
        }
        if (todrop > ti->len || (todrop == ti->len && !(tiflags & 1))) {
            tiflags &= ~1;
            tp->flags |= 1;
            todrop = ti->len;
        }
        m->data += todrop;
        m->len -= todrop;
        ti->seq += todrop;
        ti->len -= todrop;
        if (ti->urp > todrop) {
            ti->urp -= todrop;
        } else {
            tiflags &= ~0x20;
            ti->urp = 0;
        }
    }
    if ((so->state & 0x200) && tp->state > 5 && ti->len) {
        tp = ngTcpClose(tp);
        DROPRESET
    }
    todrop = ti->seq + ti->len - tp->rcv_nxt - tp->rcv_wnd;
    if (todrop > 0) {
        if (todrop >= ti->len) {
            if ((tiflags & 2) && (long)(ti->seq - tp->rcv_nxt) > 0) {
                iss = tp->rcv_nxt = 0xfa00;
                tp = ngTcpClose(tp);
                goto findpcb;
            }
            if (tp->rcv_wnd == 0 && ti->seq == tp->rcv_nxt)
                tp->flags |= 1;
            else
                goto dropafterack;
        }
        m->len -= todrop;
        ti->len -= todrop;
        tiflags &= ~9;
    }
    if (tiflags & 4) {
        switch (tp->state) {
        case 3:
            so->error = -13;
            tp->state = 0;
            tp = ngTcpClose(tp);
            goto drop;
        case 4:
        case 6:
        case 9:
        case 5:
            so->error = -14;
            tp->state = 0;
            tp = ngTcpClose(tp);
            goto drop;
        case 7:
        case 8:
        case 10:
            tp = ngTcpClose(tp);
            goto drop;
        }
    }
    if (tiflags & 2) {
        tp = ngTcpDrop(tp, -14);
        DROPRESET
    }
    if (!(tiflags & 0x10))
        goto drop;
    switch (tp->state) {
    case 3:
        if ((long)(tp->snd_una - ti->ack) > 0 || (long)(ti->ack - tp->snd_max) > 0)
            DROPRESET
        ngSoIsConnected(so);
        tp->state = 4;
        ngTcpReass(tp, 0, 0, 0);
        tp->snd_wl1 = ti->seq - 1;
        /* fall through */
    case 4:
    case 6:
    case 9:
    case 5:
    case 7:
    case 8:
    case 10:
        if ((long)(ti->ack - tp->snd_una) <= 0) {
            if (ti->len == 0 && tiwin == tp->snd_wnd) {
                if (tp->timer0 == 0 || ti->ack != tp->snd_una) {
                    tp->dupacks = 0;
                } else if (++tp->dupacks == 3) {
                    unsigned long onxt = tp->snd_nxt;
                    unsigned long w;

                    tp->ssthresh = tp->maxseg << 1;
                    w = (tp->snd_wnd < tp->cwnd ? tp->snd_wnd : tp->cwnd) >> 1;
                    if (w > tp->ssthresh)
                        tp->ssthresh = w;
                    tp->timer0 = 0;
                    tp->rtt = 0;
                    tp->snd_nxt = ti->ack;
                    tp->cwnd = tp->maxseg;
                    ngTcpOutput(tp);
                    tp->cwnd = tp->ssthresh + tp->maxseg * tp->dupacks;
                    if ((long)(onxt - tp->snd_nxt) > 0)
                        tp->snd_nxt = onxt;
                    goto drop;
                } else if (tp->dupacks > 3) {
                    tp->cwnd += tp->maxseg;
                    ngTcpOutput(tp);
                    goto drop;
                }
            } else {
                tp->dupacks = 0;
            }
            break;
        }
        if (tp->dupacks > 3 && tp->cwnd > tp->ssthresh)
            tp->cwnd = tp->ssthresh;
        tp->dupacks = 0;
        if ((long)(ti->ack - tp->snd_max) > 0)
            goto dropafterack;
        acked = ti->ack - tp->snd_una;
        ngTcpXmitTimer(tp, tp->rtt);
        if (ti->ack == tp->snd_max) {
            tp->timer0 = 0;
            needoutput = 1;
        } else if (tp->timer1 == 0) {
            tp->timer0 = tp->rxtcur;
        }
        {
            unsigned long cw = tp->cwnd;
            unsigned long incr = tp->maxseg;

            if (cw > tp->ssthresh)
                incr = incr * incr / cw + incr / 8;
            tp->cwnd = cw + incr < 0xffff ? cw + incr : 0xffff;
        }
        if (acked > so->so_snd_cc) {
            NGbuf *n;
            int s;

            tp->snd_wnd -= so->so_snd_cc;
            for (n = tp->sndq; n; n = tp->sndq) {
                tp->sndq = n->chain;
                s = ngOSIntrCtl(0x1001);
                if (n->flags & 0x200) {
                    n->flags &= ~0x300;
                    ngOSIntrCtl(s);
                } else {
                    ngOSIntrCtl(s);
                    FREE(n)
                }
            }
            so->so_snd_cc = 0;
            tp->tcb_buf_ackcc = 0;
            ourfinisacked = 1;
        } else {
            tp->snd_wnd -= acked;
            tp->tcb_buf_ackcc += acked;
            while (tp->tcb_buf_ackcc) {
                n = tp->sndq;
                if (n == 0)
                    break;
                if (n->iovcnt > tp->tcb_buf_ackcc) {
                    break;
                } else {
                    tp->sndq = n->chain;
                    so->so_snd_cc -= n->iovcnt;
                    tp->tcb_buf_ackcc -= n->iovcnt;
                    s = ngOSIntrCtl(0x1001);
                    if (n->flags & 0x200) {
                        n->flags &= ~0x300;
                        ngOSIntrCtl(s);
                    } else {
                        ngOSIntrCtl(s);
                        FREE(n)
                    }
                }
            }
            ourfinisacked = 0;
        }
        tp->snd_una = ti->ack;
        if ((long)(tp->snd_nxt - tp->snd_una) < 0)
            tp->snd_nxt = tp->snd_una;
        switch (tp->state) {
        case 6:
            if (ourfinisacked) {
                if (so->state & 4) {
                    ngSoIsDisconnected(so);
                    tp->timer3 = 3000;
                }
                tp->state = 9;
            }
            break;
        case 7:
            if (ourfinisacked) {
                tp->state = 10;
                tp->timer0 = 0;
                tp->timer1 = 0;
                tp->timer2 = 0;
                tp->timer3 = 50;
                ngSoIsDisconnected(so);
            }
            break;
        case 8:
            if (ourfinisacked) {
                tp = ngTcpClose(tp);
                goto drop;
            }
            break;
        case 10:
            tp->timer3 = 50;
            goto dropafterack;
        }
    }
step6:
    if ((tiflags & 0x10)
    && ((long)(tp->snd_wl1 - ti->seq) < 0
    || (tp->snd_wl1 == ti->seq
    && ((long)(tp->snd_wl2 - ti->ack) < 0
    || (tp->snd_wl2 == ti->ack && tiwin > tp->snd_wnd))))) {
        tp->snd_wnd = tiwin;
        tp->snd_wl1 = ti->seq;
        tp->snd_wl2 = ti->ack;
        if (tp->snd_wnd > tp->max_sndwnd)
            tp->max_sndwnd = tp->snd_wnd;
        needoutput = 1;
    }
    if ((tiflags & 0x20) && ti->urp && tp->state < 10) {
        if ((int)(ti->urp + so->so_rcv_cc) > so->hiwat) {
            ti->urp = 0;
            tiflags &= ~0x20;
        } else if ((long)(ti->seq + ti->urp - tp->rcv_up) > 0) {
            tp->rcv_up = ti->seq + ti->urp;
            so->oobmark = so->so_rcv_cc + (tp->rcv_up - tp->rcv_nxt) - 1;
            if (so->oobmark == 0)
                so->state |= 0x100;
            tp->oobflags &= ~3;
        }
        if ((tiflags & 0x20) && ti->urp <= ti->len && !(so->options & 0x100)) {
            tp->iobc = *(m->data + ti->urp - 1);
            tp->oobflags |= 1;
            memmove(m->data + ti->urp - 1, m->data + ti->urp, m->len - ti->urp);
            m->len--;
        }
    } else if ((long)(tp->rcv_nxt - tp->rcv_up) > 0) {
        tp->rcv_up = tp->rcv_nxt;
    }
    if ((ti->len || (tiflags & 1)) && tp->state < 10) {
        if (ti->seq == tp->rcv_nxt && tp->segq[1] == &tp->segq[0] && tp->state == 4) {
            tp->flags |= 2;
            tp->rcv_nxt += ti->len;
            tiflags = ti->u.h.flags & 1;
            if (m->len) {
                NGbuf *n = so->so_rcv_tail;

                if (n && n->data + n->len + m->len < (unsigned char *)n + ngTcpBufDataOffset + tp->maxseg) {
                    memcpy(n->data + n->len, m->data, m->len);
                    n->len += m->len;
                    FREE(m)
                } else {
                    ENQ(m, so->so_rcv_head, so->so_rcv_tail, so->so_rcv_count)
                }
                so->so_rcv_cc += m->len;
            } else {
                FREE(m)
            }
        } else {
            m->len = ti->len;
            tiflags = ngTcpReass(tp, ti->seq, ti->u.h.flags, m);
            tp->flags |= 1;
        }
    } else {
        FREE(m)
        tiflags &= ~1;
    }
    if (tiflags & 1) {
        if (tp->state < 10) {
            so->state |= 4;
            tp->flags |= 1;
            tp->rcv_nxt++;
        }
        switch (tp->state) {
        case 3:
        case 4:
            tp->state = 5;
            break;
        case 6:
            tp->state = 7;
            break;
        case 9:
            tp->state = 10;
            tp->timer0 = 0;
            tp->timer1 = 0;
            tp->timer2 = 0;
            tp->timer3 = 50;
            ngSoIsDisconnected(so);
            break;
        case 10:
            tp->timer3 = 50;
            break;
        }
    }
    if (needoutput || (tp->flags & 1))
        ngTcpOutput(tp);
    return;
dropafterack:
    if (!(tiflags & 4)) {
        FREE(m)
        tp->flags |= 1;
        ngTcpOutput(tp);
        return;
    }
drop:
    if (dropsocket) {
        if (so->head) {
            for (so2 = so->head; so2->link != so && so2->link; so2 = so2->link)
                ;
            if (so2->link) {
                so2->link = so->link;
                so->head->qlen--;
            }
        }
        so->head = 0;
        tp = so->tp;
        if (tp != 0)
            ENQ(tp, ngTcp_TcpcbFreeq.head, ngTcp_TcpcbFreeq.tail, ngTcp_TcpcbFreeq.count)
            so->tp = 0;
        so->prev->next = so->next;
        so->next->prev = so->prev;
        so->next = so;
        so->prev = so;
        ngSoFree(so);
    }
bad:
    if (reset && !(tiflags & 4) && !(m->flags & 0x20)) {
        m->data = (unsigned char *)ti;
        m->len = 40;
        x = ti->src;
        ti->src = ti->dst;
        ti->dst = x;
        port = ti->sport;
        ti->sport = ti->dport;
        ti->dport = port;
        if (tiflags & 0x10) {
            ti->u.h.flags = 4;
            ti->seq = ngBSwap32(ti->ack);
            ti->ack = 0;
        } else {
            if (tiflags & 2)
                ti->len++;
            ti->u.h.flags = 0x14;
            ti->ack = ngBSwap32(ti->seq + ti->len);
            ti->seq = 0;
        }
        ti->len = ngBSwap16(20);
        ti->u.b.off = 5;
        ti->u.h.win = 0;
        ti->urp = 0;
        ti->sum = 0;
        ti->sum = in_cksum(ti, 40, 0, 0);
        ti->ip.h.len = 40;
        ti->ttl = 0xff;
        ti->ip.b.hl = 5;
        ngIpOutput(m, 0);
        return;
    }
    FREE(m)
}

int NG_TcpUsrreq(NGudpcb *so, int req, NGiov *iov, int cnt, NGsin *nam)
{
    NGtcpfree *fl;
    NGtcpcb *tp;
    NGbuf *m;
    NGbuf *n;
    NGbuf *last;
    NGifnet *ifp;
    NGiov *vec;
    char *dst;
    char *src;
    int error;
    int tot;
    int total;
    int room;
    int left;
    int len;
    int i;
    int s;
    unsigned long x;

    tp = so->tp;
    error = (int)(long)0;
    if (tp == 0 && req != 2)
        return -26;
    switch (req) {
    case 2:
        fl = &ngTcp_TcpcbFreeq;
        if ((tp = fl->head) != 0) {
            fl->head = tp->next;
            if (fl->head)
                fl->head->prev = 0;
            else
                fl->tail = 0;
            tp->prev = 0;
            tp->next = 0;
            fl->count--;
        }
        if (!tp) {
            error = -39;
            break;
        }
        so->next = so;
        so->prev = so;
        so->next = ngTcp_Sockq.next;
        so->prev = &ngTcp_Sockq;
        ngTcp_Sockq.next->prev = so;
        ngTcp_Sockq.next = so;
        if (so->hiwat == 0 || so->sndhiwat == 0) {
            so->hiwat = 5840;
            so->lowat = 1;
            so->so_rcv_head = 0;
            so->so_rcv_tail = 0;
            so->so_rcv_count = 0;
            so->qmax = 10;
            so->sndhiwat = 5840;
            so->sndqmax = 1024;
        }
        so->tp = tp;
        memset(tp, 0, 212);
        tp->inp = so;
        tp->flags = tp->state = 0;
        tp->maxseg = 536;
        tp->segq[1] = &tp->segq;
        tp->segq[0] = &tp->segq;
        tp->srtt = 0;
        tp->rttvar = 60;
        tp->rttmin = 5;
        tp->rxtcur = 30;
        if (tp->rxtcur < 5)
            tp->rxtcur = 5;
        else if (tp->rxtcur > 320)
            tp->rxtcur = 320;
        tp->cwnd = 0xffff;
        tp->ssthresh = 0xffff;
        break;
    case 5:
    case 6:
        if (tp->state < 4) {
            tp = ngTcpClose(tp);
        } else if ((tp->inp->options & 0x80) && tp->inp->linger == 0) {
            tp = ngTcpDrop(tp, 0);
        } else {
            tp->inp->state &= ~0x40;
            tp->inp->state |= 0x8c;
            for (;;) {
                if ((m = tp->inp->so_rcv_head) != 0) {
                    tp->inp->so_rcv_head = m->next;
                    if (tp->inp->so_rcv_head)
                        tp->inp->so_rcv_head->prev = 0;
                    else
                        tp->inp->so_rcv_tail = 0;
                    m->prev = 0;
                    m->next = 0;
                    tp->inp->so_rcv_count--;
                }
                if (!m)
                    break;
                while (m) {
                    n = m->chain;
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
                    m = n;
                }
            }
            tp->inp->so_rcv_cc = 0;
            tp = NG_TcpUsrClosed(tp);
            if (tp)
                ngTcpOutput(tp);
        }
        if (tp)
            so->state |= 0x200;
        break;
    case 1:
        ngTcpDrop(tp, -12);
        break;
    case 14:
        so->state |= 8;
        tp = NG_TcpUsrClosed(tp);
        if (tp)
            error = ngTcpOutput(tp);
        break;
    case 3:
        error = ngSoBind(so, nam, &ngTcp_Sockq, &nexgenTcpLastPort);
        break;
    case 4:
        if (so->state & 0x20) {
            error = -28;
            break;
        }
        if (so->state & 0x40) {
            error = -7;
            break;
        }
        if (so->lport == 0) {
            error = ngSoBind(so, 0, &ngTcp_Sockq, &nexgenTcpLastPort);
            if (error)
                break;
        }
        error = ngSoConnect(so, nam, &ngTcp_Sockq, &nexgenTcpLastPort);
        if (error)
            break;
        NG_TcpTemplate(tp);
        so->state |= 0x40;
        tp->state = 2;
        tp->timer2 = 375;
        tp->iss = ngTcp_Iss;
        ngTcp_Iss += 0xfa00;
        tp->snd_una = tp->snd_nxt = tp->snd_max = tp->snd_up = tp->iss;
        ifp = ngIpRouteLookup(tp->inp->faddr, (int *)&x);
        if (ifp && tp->inp->faddr == x)
            tp->maxseg = ifp->mtu - 40;
        error = ngTcpOutput(tp);
        break;
    case 7:
        if (so->lport == 0) {
            error = ngSoBind(so, 0, &ngTcp_Sockq, &nexgenTcpLastPort);
            if (error)
                break;
        }
        tp->state = 1;
        break;
    case 8:
        ngTcpOutput(tp);
        break;
    case 10:
        tot = 0;
        for (i = 0; i < cnt; i++)
            tot += iov[i].len;
        if ((m = tp->sndq) != 0) {
            while (m->chain)
                m = m->chain;
            if (m->flags & 0x100) {
                s = ngOSIntrCtl(0x1001);
                m->chain = ngBuf_freeq.head;
                if (m->chain) {
                    ngBuf_freeq.head = m->chain->next;
                    if (ngBuf_freeq.head)
                        ngBuf_freeq.head->prev = 0;
                    else
                        ngBuf_freeq.tail = 0;
                    m->chain->prev = 0;
                    m->chain->next = 0;
                    ngBuf_freeq.count--;
                }
                ngOSIntrCtl(s);
                if (m->chain) {
                    m->chain->flags = 0;
                    m->chain->ifp = 0;
                    m->chain->chain = 0;
                }
                if (!m->chain) {
                    error = -39;
                    break;
                }
                m = m->chain;
                m->iovcnt = 0;
            }
            dst = (char *)m + ngTcpBufDataOffset + m->iovcnt;
            room = tp->maxseg - m->iovcnt;
        } else {
            tp->tcb_buf_ackcc = 0;
            room = 0;
        }
        src = (char *)iov->base;
        left = iov->len;
        total = tot;
        vec = iov;
        while (tot > 0) {
            if (room == 0) {
                last = m;
                s = ngOSIntrCtl(0x1001);
                if ((m = ngBuf_freeq.head) != 0) {
                    ngBuf_freeq.head = m->next;
                    if (ngBuf_freeq.head)
                        ngBuf_freeq.head->prev = 0;
                    else
                        ngBuf_freeq.tail = 0;
                    m->prev = 0;
                    m->next = 0;
                    ngBuf_freeq.count--;
                }
                ngOSIntrCtl(s);
                if (m) {
                    m->flags = 0;
                    m->ifp = 0;
                    m->chain = 0;
                }
                if (!m) {
                    error = -39;
                    break;
                }
                if (last)
                    last->chain = m;
                else
                    tp->sndq = m;
                dst = (char *)m + ngTcpBufDataOffset;
                room = tp->maxseg;
                m->iovcnt = 0;
                m->chain = 0;
            }
            len = room > left ? left : room;
            memcpy(dst, src, len);
            left -= len;
            if (left == 0) {
                vec++;
                src = (char *)vec->base;
                left = vec->len;
            } else {
                src += len;
            }
            room -= len;
            dst += len;
            m->iovcnt = m->iovcnt + len;
            so->so_snd_cc += len;
            tot = tot - len;
        }
        if (error == 0) {
            ngTcpOutput(tp);
            error = total;
        }
        break;
    case 9:
    case 11:
    case 12:
    case 13:
    default:
        error = -56;
        break;
    }
    return error;
}

/* pcb is the TCP control block here, seen through the socket struct: state is tcb_flags, so_aqlen is tcb_maxseg. */
int NG_TcpCtloutput(NGsocket *so, int op, int name, int *val, unsigned int *len)
{
    if (op != 6 || so->pcb == 0)
        return -56;
    switch (name) {
    case 0x8001:
        if (*len != 4)
            return -26;
        if (*val)
            so->pcb->state |= 4;
        else
            so->pcb->state &= ~4;
        return 0;
    case 0x8002:
        if (*len != 4 || *val > so->pcb->so_aqlen)
            return -26;
        so->pcb->so_aqlen = *val;
        break;
    case 1:
    case 2:
        if (*len < 4)
            return -26;
        switch (name) {
        case 1:
            *val = so->pcb->state & 4;
            break;
        case 2:
            *val = so->pcb->so_aqlen;
            break;
        }
        *len = 4;
        break;
    default:
        return -46;
    }
    return 0;
}

NGprotosw ngProto_TCP = {
    0, "TCP", 1, 12, 4,
    (NGfn)NG_TcpInit, (NGfn)NG_TcpCntl, (NGfn)NG_TcpTimer, (NGfn)NG_TcpInput,
    (NGfn)NG_TcpCtloutput, 0, (NGfn)NG_TcpUsrreq
};
