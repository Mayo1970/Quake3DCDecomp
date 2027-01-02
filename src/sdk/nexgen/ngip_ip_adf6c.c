/* NexGen IP input: header checks, reassembly and ICMP. */
/* FRQ_END(i) is the same address as FRQ(i), and ((NGbuf **)q)[1] is q->next. Both spellings are inferred. */
#ifdef __GNUC__
#define BF_EXT __extension__
#else
#define BF_EXT
#endif
typedef struct NGifnet {
    struct NGifnet *next;
    int f4[2];
    int flags;
    unsigned long addr;
    int if_dstaddr;
    unsigned long net;
    int if_netmask;
    unsigned long subnet;
    unsigned long mask;
    unsigned long netbcast;
    unsigned long bcast;
} NGifnet;
typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    struct NGbuf *chain;
    NGifnet *ifp;
    int flags;
    unsigned char *data;
    int len;
    void *iov;
    int off;
} NGbuf;
typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGqueue;
typedef struct {
    union {
        struct {
            BF_EXT unsigned char v : 4;
            BF_EXT unsigned char hl : 4;
        } b;
        char vhl;
    } u;
    unsigned char tos;
    unsigned short len;
    unsigned short id;
    unsigned short off;
    unsigned char ttl;
    unsigned char p;
    unsigned short sum;
    unsigned long src;
    unsigned long dst;
} NGip;
typedef struct {
    unsigned char type;
    unsigned char code;
    unsigned short cksum;
    unsigned long f4;
    union {
        struct {
            unsigned long otime;
            unsigned long rtime;
            unsigned long ttime;
        } t;
        unsigned long mask;
        NGip ip;
    } u;
} NGicmp;
typedef struct NGfrag {
    NGbuf *prev;
    NGbuf *next;
    int ttl;
    int p;
    int id;
    unsigned long src;
    unsigned long dst;
    int hlen;
} NGfrag;
typedef struct {
    char pad[32];
    void (*input)(NGbuf *m);
    int pr_useropt_f;
    void (*ctlinput)(int cmd, unsigned long src, void *ip);
} NGprotosw;
extern NGqueue ngBuf_freeq;
extern NGfrag nexgenIpFragQueue[4];
extern int ngIp_frag_timeo;
extern int ngIp_flags;
extern int ngIp_ttl;
extern int ngBufDataMax;
extern unsigned long ngOS_clock_freq;
extern NGprotosw *ngIpProtoTable[];
extern NGifnet *ngIfList;
extern int ngOSIntrCtl(int lvl);
extern unsigned short in_cksum(void *p, int len, int a, int b);
extern unsigned short ngBSwap16(unsigned short v);
extern unsigned long ngBSwap32(unsigned long v);
extern unsigned long ngOSClockGetTime(void);
extern int ngIpOutput(NGbuf *m, int opt);
extern void *memcpy(void *, const void *, unsigned long);
extern void *memmove(void *, const void *, unsigned long);
#define FREE(m) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    (m)->next = 0; \
    (m)->prev = ngBuf_freeq.tail; \
    if (ngBuf_freeq.tail) { \
        ngBuf_freeq.tail->next = (m); \
        ngBuf_freeq.tail = (m); \
    } else { \
        ngBuf_freeq.head = (m); \
        ngBuf_freeq.tail = (m); \
    } \
    ngBuf_freeq.count++; \
    ngOSIntrCtl(s); \
}
#define FRQ(i) ((NGbuf *)&nexgenIpFragQueue[i])
#define FRQ_END(i) (NGbuf *)((char *)nexgenIpFragQueue + i * (int)sizeof(NGfrag))
#define DEQ(i, q) \
    if (nexgenIpFragQueue[i].next == FRQ(i)) { \
        q = 0; \
    } else { \
        q = nexgenIpFragQueue[i].next; \
        nexgenIpFragQueue[i].next = q->next; \
        q->next->prev = FRQ(i); \
        q->prev = q; \
        q->next = q; \
    }
void NG_IpInput(NGbuf *m)
{
    NGip *ip;
    NGifnet *ifp;
    NGifnet *ia;
    NGbuf *q;
    NGbuf *p;
    NGbuf *next;
    NGbuf *last;
    NGicmp *icp;
    NGprotosw **pr;
    int hlen;
    int i;
    int n;
    int code;
    int k;
    unsigned long t;

    ifp = m->ifp;
    if (m->flags & 0x400) {
        int a;
        a = (int)(unsigned long)m->data & 3;
        memmove(m->data - a, m->data, m->len);
        m->data -= a;
        m->flags &= ~0x400;
    }
    ip = (NGip *)m->data;
    if (ip->u.b.v != 4)
        goto bad;
    hlen = ip->u.b.hl << 2;
    if ((unsigned long)hlen < sizeof(NGip))
        goto bad;
    if (in_cksum(m->data, hlen, 0, 0))
        goto bad;
    ip->len = ngBSwap16(ip->len);
    ip->off = ngBSwap16(ip->off);
    if (ip->len < hlen)
        goto bad;
    if (m->len < ip->len)
        goto bad;
    if (m->len > ip->len)
        m->len = ip->len;
    if (!ifp->addr)
        goto ours;
    for (ia = ngIfList; ia; ia = ia->next) {
        if ((ia->flags & 65) == 65 && ia->addr == ip->dst)
            goto ours;
    }
    if (ip->dst == ifp->bcast)
        goto ours;
    if (ip->dst == ifp->netbcast)
        goto ours;
    if (ip->dst == 0xffffffff)
        goto ours;
    if (ip->dst == ifp->subnet)
        goto ours;
    if (ip->dst == ifp->net)
        goto ours;
    if (ip->dst == 0)
        goto ours;
    goto bad;
ours:
    if (ip->off & 0x3fff) {
        for (i = 0; i < 4; i++) {
            if (nexgenIpFragQueue[i].ttl && nexgenIpFragQueue[i].id == ip->id && nexgenIpFragQueue[i].src == ip->src
            && nexgenIpFragQueue[i].dst == ip->dst && nexgenIpFragQueue[i].p == ip->p)
            break;
        }
        if (i >= 4) {
            for (i = 0; i < 4; i++) {
                if (nexgenIpFragQueue[i].ttl == 0) {
                    nexgenIpFragQueue[i].next = nexgenIpFragQueue[i].prev = FRQ(i);
                    nexgenIpFragQueue[i].id = ip->id;
                    nexgenIpFragQueue[i].p = ip->p;
                    nexgenIpFragQueue[i].src = ip->src;
                    nexgenIpFragQueue[i].dst = ip->dst;
                    nexgenIpFragQueue[i].ttl = ngIp_frag_timeo;
                    nexgenIpFragQueue[i].hlen = 0;
                    break;
                }
            }
        }
        if (i >= 4)
            goto bad;
        if (ip->off & 0x2000)
            m->flags |= 0x2000;
        else
            m->flags &= ~0x2000;
        m->off = (ip->off & 0x1fff) << 3;
        if (m->off == 0)
            nexgenIpFragQueue[i].hlen = ip->u.b.hl << 2;
        m->data += ip->u.b.hl << 2;
        m->len -= ip->u.b.hl << 2;
        if (m->len + m->off > 12000)
            goto bad;
        for (q = nexgenIpFragQueue[i].next; q != FRQ_END(i); q = q->next) {
            if (q->off <= m->off)
                continue;
            break;
        }
        if (q->prev != FRQ(i)) {
            p = q->prev;
            n = p->off + p->len - m->off;
            if (n > 0) {
                if (n >= m->len)
                    goto bad;
                m->data += n;
                m->off += n;
                m->len -= n;
            }
        }
        while (q != FRQ(i) && (n = m->off + m->len - q->off) > 0) {
            if (n < q->len) {
                q->data += n;
                q->off += n;
                q->len -= n;
                break;
            }
            next = ((NGbuf **)q)[1];
            q->next->prev = q->prev;
            q->prev->next = q->next;
            q->prev = q;
            q->next = q;
            FREE(q)
            q = next;
        }
        m->prev = q->prev;
        m->next = q;
        q->prev->next = m;
        q->prev = m;
        for (q = nexgenIpFragQueue[i].next, n = 0; q != FRQ_END(i); q = q->next) {
            if (q->off == n) {
                n += q->len;
                continue;
            }
            return;
        }
        if (q->prev->flags & 0x2000)
            return;
        DEQ(i, m)
        m->data -= nexgenIpFragQueue[i].hlen;
        m->len += nexgenIpFragQueue[i].hlen;
        ip = (NGip *)m->data;
        ip->len = n + nexgenIpFragQueue[i].hlen;
        last = m;
        for (;;) {
            DEQ(i, q)
            if (q && last == m) {
                n = ngBufDataMax - m->len;
                if (n > q->len)
                    n = q->len;
                if (n > 0) {
                    memcpy(m->data + m->len, q->data, n);
                    if (n == q->len) {
                        FREE(q)
                        continue;
                    }
                    q->data += n;
                    q->len -= n;
                }
            }
            last->chain = q;
            if (q) {
                last->flags |= 0x2000;
            } else {
                last->flags &= ~0x2000;
                break;
            }
            last = q;
        }
        nexgenIpFragQueue[i].ttl = 0;
        /* SDK bug: a datagram that arrived in fragments is joined and then dropped. */
        goto bad;
    }
    switch (ip->p) {
    case 17:
        if (ngIpProtoTable[1]) {
            (*ngIpProtoTable[1]->input)(m);
            return;
        }
        goto bad;
    case 6:
        if (ngIpProtoTable[2]) {
            (*ngIpProtoTable[2]->input)(m);
            return;
        }
        goto bad;
    case 1:
        if (m->flags & 0x2000)
            goto bad;
        icp = (NGicmp *)(m->data + hlen);
        if (ip->len - hlen < 8)
            goto bad;
        if (in_cksum(icp, ip->len - hlen, 0, 0))
            goto bad;
        code = icp->code;
        switch (icp->type) {
        case 3:
            switch (code) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 5:
                code += 10;
                break;
            case 4:
                code = 3;
                break;
            default:
                goto raw;
            }
            goto deliver;
        case 11:
            code = 9;
            goto deliver;
        case 12:
            code = 4;
            goto deliver;
        case 4:
            code = 5;
        deliver:
            switch (icp->u.ip.p) {
            case 17:
                k = 1;
                break;
            case 6:
                k = 2;
                break;
            default:
                k = 0;
            }
            pr = &ngIpProtoTable[k];
            if (*pr) {
                if ((*pr)->ctlinput) {
                    (*(*pr)->ctlinput)(code, ip->src, &icp->u.ip);
                    FREE(m)
                    goto done;
                }
            }
            break;
        case 8:
            icp->type = 0;
            goto reflect;
        case 13:
            icp->type = 14;
            icp->u.t.rtime = ngOSClockGetTime() * 1000 / ngOS_clock_freq | 0x80000000;
            icp->u.t.rtime = ngBSwap32(icp->u.t.rtime);
            icp->u.t.ttime = icp->u.t.rtime;
            goto reflect;
        case 17:
            if (!(ngIp_flags & 0x484) || !ifp->addr)
                goto bad;
            icp->type = 18;
            icp->u.mask = ifp->mask;
        reflect:
            t = ip->dst;
            ip->dst = ip->src;
            ip->src = t;
            ip->ttl = ngIp_ttl;
            icp->cksum = 0;
            icp->cksum = in_cksum(icp, ip->len - hlen, 0, 0);
            ngIpOutput(m, 0);
            return;
        case 5:
        default:
            break;
        }
    }
raw:
    if (ngIpProtoTable[0]) {
        (*ngIpProtoTable[0]->input)(m);
        return;
    }
bad:
    if (m->flags & 0x2000) {
        while (m) {
            next = m->chain;
            FREE(m)
            m = next;
        }
        return;
    }
    FREE(m)
done:;
}
