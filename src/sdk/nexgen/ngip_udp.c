/* NexGen UDP: init, input and user requests. */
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
    void *proto;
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
    void *tp;
} NGudpcb;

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
extern NGprotosw ngProto_UDP;
extern void (*ngUdp_DirectInput_f)(NGbuf *m, void *from);
extern NGudpcb *ngSoLookup(NGudpcb *head, unsigned long laddr, unsigned short lport,
                            unsigned long faddr, unsigned long fport);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memmove(void *, const void *, unsigned long);

void NG_UdpInit(void)
{
    ngUdp_Sockq.prev = ngUdp_Sockq.next = &ngUdp_Sockq;
    ngIpProtoTable[1] = &ngProto_UDP;
    nexgenUdpLastPort = 1024;
    ngUdp_DirectPort = 0;
    ngUdp_DirectInput_f = 0;
}

void NG_UdpInput(NGbuf *m)
{
    NGsin sin;
    NGiov iov[8];
    unsigned int hlen;
    NGudpip *ip;
    int i;
    NGudphdr *uh;
    unsigned short port;
    NGudpcb *inp;
    int ulen;
    int flag;
    NGbuf *n;
    ip = (NGudpip *)m->data;
    ip->u.h.len -= hlen = ip->u.b.hl << 2;
    uh = (NGudphdr *)((char *)ip + hlen);
    m->data += hlen + 8;
    m->len -= hlen + 8;
    ulen = ngBSwap16(uh->ulen);
    if (ulen > ip->u.h.len)
        goto bad;
    if (ulen < ip->u.h.len) {

        if (!(m->flags & 0x2000))
            m->len -= ip->u.h.len - ulen; }
    if (uh->sum) {
        if (hlen > 20) {
            memmove((char *)ip + ip->u.b.hl - 20, ip, 20);
            ip = (NGudpip *)((char *)ip + ip->u.b.hl - 20);
        }
        ip->u.ui_zero1 = 0;
        ip->ui_zero2 = 0;
        ip->ttl = 0;
        ip->len = uh->ulen;
        if (m->flags & 0x2000) {
            i = 0;
            for (n = m->chain; n; n = n->chain) {
                if (i >= 8)
                    goto bad;
                iov[i].base = n->data;
                iov[i].len = n->len;
                i++;
            }
            uh->sum = in_cksum(ip, m->len + 28, iov, i);
        } else {
            uh->sum = in_cksum(ip, ulen + 20, 0, 0);
        }
        if (uh->sum)
            goto bad;
    }
    if (uh->dport == (port = ngUdp_DirectPort) && port && ngUdp_DirectInput_f) {
        flag = 1;
    } else {
        flag = 0;
        inp = ngSoLookup(&ngUdp_Sockq, ip->dst, uh->dport, ip->src, uh->sport);
    }
    if ((inp == 0 && flag == 0) || (flag == 0 && inp->so_rcv_count >= inp->qmax))
        goto bad;
    ulen -= 8;
    sin.addr = ip->src;
    sin.port = uh->sport;
    memcpy(m->data - 8, &sin, 8);
    if (flag) {
        (*ngUdp_DirectInput_f)(m, m->data - 8);
        return;
    }
    inp->so_rcv_cc += ulen;
    m->next = 0;
    m->prev = inp->so_rcv_tail;
    if (inp->so_rcv_tail) {
        inp->so_rcv_tail->next = m;
        inp->so_rcv_tail = m;
    } else {
        inp->so_rcv_head = m;
        inp->so_rcv_tail = m;
    }
    inp->so_rcv_count++;
    return;
bad:
    if (m->flags & 0x2000) {
        while (m) {
            n = m->chain;
            {
                int s;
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
            }
            m = n;
        }
        return;
    }
    {
        int s;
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
    }
}

int NG_UdpUsrreq(NGudpcb *so, int req, NGbuf *m, int cnt, NGsin *nam)
{
#define zero 0
    int error = zero;
    NGbuf *n;
    NGudpip *ui;
    int tot;
    int i;
    int s;
    unsigned long dst;
    int x;
    unsigned short dport;
    unsigned long laddr;

    switch (req) {
    case 2:
        so->next = ngUdp_Sockq.next;
        so->prev = &ngUdp_Sockq;
        ngUdp_Sockq.next->prev = so;
        ngUdp_Sockq.next = so;
        so->so_rcv_head = zero;
        so->so_rcv_tail = zero;
        so->so_rcv_count = zero;
        so->qmax = 4;
        so->hiwat = so->qmax * (ngBufDataMax - 28);
        so->lowat = 1;
        so->sndhiwat = (ngBufDataMax - 28) << 2;
        so->sndqmax = 1024;
        break;
    case 5:
        so->prev->next = so->next;
        so->next->prev = so->prev;
        so->next = so;
        so->prev = so;
        break;
    case 14:
        so->state |= 8;
        break;
    case 3:
        error = ngSoBind(so, nam, &ngUdp_Sockq, &nexgenUdpLastPort);
        break;
    case 4:
        if (so->state & 0x20) {
            error = -28;
            break;
        }
        error = ngSoConnect(so, nam, &ngUdp_Sockq, &nexgenUdpLastPort);
        if (error == 0)
            so->state |= 0x20;
        break;
    case 6:
        if (!(so->state & 0x20)) {
            error = -50;
            break;
        }
        so->faddr = zero;
        so->fport = zero;
        so->laddr = zero;
        so->state = ~0x20;
        break;
    case 10:
    case 11:
        if (so) {
            if (nam) {
                if (so->faddr) {
                    error = -28;
                    break;
                }
                laddr = so->laddr;
                error = ngSoConnect(so, nam, &ngUdp_Sockq, &nexgenUdpLastPort);
                if (error)
                    break;
            } else if (!so->faddr) {
                error = -50;
                break;
            }
        } else if (nam) {
            dst = nam->addr;
            dport = nam->port;
        } else {
            error = -50;
            if (req == 11) {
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
            }
            break;
        }
        if (req == 10) {
            s = ngOSIntrCtl(0x1001);
            if ((n = ngBuf_freeq.head) != 0) {
                ngBuf_freeq.head = n->next;
                if (ngBuf_freeq.head)
                    ngBuf_freeq.head->prev = 0;
                else
                    ngBuf_freeq.tail = 0;
                n->prev = 0;
                n->next = 0;
                ngBuf_freeq.count--;
            }
            ngOSIntrCtl(s);
            if (n) {
                n->flags = 0;
                n->ifp = 0;
                n->chain = 0;
            }
            if (!n) {
                error = -39;
                goto out;
            }
            n->data = (unsigned char *)n + ngBufDataOffset;
            n->len = 28;
            n->iov = m;
            n->iovcnt = cnt;
            n->flags |= 0x1000;
            tot = 0;
            for (i = 0; i < cnt; i++)
                tot += ((NGiov *)m)[i].len;
        } else {
            n = m;
            tot = n->len;
            n->data -= 28;
            n->len += 28;
            n->iov = 0;
            n->iovcnt = 0;
        }
        ui = (NGudpip *)n->data;
        ui->u.ui_zero1 = 0;
        ui->ui_zero2 = 0;
        ui->ttl = 0;
        ui->pr = 17;
        ui->len = ngBSwap16(tot + 8);
        if (so) {
            ui->src = so->laddr;
            ui->sport = so->lport;
            ui->dst = so->faddr;
            ui->dport = so->fport;
        } else {
            if (!(n->flags & 0x4000)) {
                if ((n->ifp = ngIpRouteLookup(dst, &x)) == 0) {
                    s = ngOSIntrCtl(0x1001);
                    n->next = 0;
                    n->prev = ngBuf_freeq.tail;
                    if (ngBuf_freeq.tail) {
                        ngBuf_freeq.tail->next = n;
                        ngBuf_freeq.tail = n;
                    } else {
                        ngBuf_freeq.head = n;
                        ngBuf_freeq.tail = n;
                    }
                    ngBuf_freeq.count++;
                    ngOSIntrCtl(s);
                    error = -22;
                    goto out;
                }
            }
            ui->src = n->ifp->addr;
            ui->sport = ngUdp_DirectPort;
            ui->dst = dst;
            ui->dport = dport;
        }
        ui->ulen = ui->len;
        ui->sum = 0;
        if (ngIp_flags & 0x488) {
            ui->sum = in_cksum(n->data, n->len, n->iov, n->iovcnt);
            if (ui->sum == 0)
                ui->sum = 0xffff;
        }
        ui->u.h.len = tot + 28;
        ui->u.b.hl = 5;
        if (so) {
            if ((ui->dst & 0xf0) == 0xe0)
                ui->ttl = so->mttl;
            else
                ui->ttl = so->ttl;
            ui->u.h.tos = so->tos;
        } else {
            ui->ttl = ngIp_ttl;
            ui->u.h.tos = ngIp_tos;
        }
        if (so && so->mif && (ui->dst == 0 || (ui->dst & 0xf0) == 0xe0)) {
            n->flags |= 0x4000;
            n->ifp = so->mif;
        }
        error = ngIpOutput(n, 0);
        if (error == 0)
            error = tot;
    out:
        if (so && nam) {
            so->faddr = zero;
            so->fport = zero;
            so->laddr = laddr;
            so->state &= ~0x20;
        }
        break;
    case 12:
        m->data = (unsigned char *)m + ngBufDataOffset + 28;
        m->len = ngBufDataMax - 28;
        break;
    case 1:
    case 7:
    case 8:
    case 9:
    case 13:
    default:
        error = -56;
        break;
    }
    return error;
}

NGprotosw ngProto_UDP = {
    0, "UDP", 2, 3, 3,
    (NGfn)NG_UdpInit, 0, 0, (NGfn)NG_UdpInput, 0, 0, (NGfn)NG_UdpUsrreq
};
