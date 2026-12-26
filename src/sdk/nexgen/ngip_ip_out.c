/* NexGen IP output: route, header and fragments. */
#ifdef __GNUC__
#define BF_EXT __extension__
#else
#define BF_EXT
#endif

typedef struct NGifnet NGifnet;
typedef struct NGbuf NGbuf;

struct NGbuf {
    NGbuf *prev;
    NGbuf *next;
    NGbuf *chain;
    NGifnet *ifp;
    int flags;
    unsigned char *data;
    int len;
    void *iov;
    int niov;
};

struct NGifnet {
    NGifnet *next;
    int pad4[2];
    int flags;
    unsigned long addr;
    int pad20[4];
    unsigned long hostmask;
    int pad40[3];
    int mtu;
    int pad56[7];
    int (*output)(NGifnet *ifp, NGbuf *m, unsigned long gw);
};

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
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

extern NGbufq ngBuf_freeq;
extern NGifnet *ngIfList;
unsigned short ngIpId = 1;
extern int ngBufDataOffset;
extern int ngOSIntrCtl(int level);
extern NGifnet *ngIpRouteLookup(unsigned long dst, unsigned long *gw);
extern unsigned short ngBSwap16(unsigned short x);
extern unsigned short in_cksum(void *p, int len, int a, int b);
extern void ngIovCpy(void *dst, void *iov, int niov, int off, int len);
extern void *memcpy(void *dst, const void *src, unsigned long n);

#define NG_BUFFREE(m) { \
    int s_; \
    s_ = ngOSIntrCtl(0x1001); \
    if ((m)->flags & 0x100) { \
        (m)->flags &= ~0x200; \
    } else { \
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
    } \
    ngOSIntrCtl(s_); \
}

#define NG_BUFALLOC(m) { \
    int s_; \
    s_ = ngOSIntrCtl(0x1001); \
    (m) = ngBuf_freeq.head; \
    if (m) { \
        ngBuf_freeq.head = (m)->next; \
        if (ngBuf_freeq.head) { \
            ngBuf_freeq.head->prev = 0; \
        } else { \
            ngBuf_freeq.tail = 0; \
        } \
        (m)->prev = 0; \
        (m)->next = 0; \
        ngBuf_freeq.count--; \
    } \
    ngOSIntrCtl(s_); \
    if (m) { \
        (m)->flags = 0; \
        (m)->ifp = 0; \
        (m)->chain = 0; \
    } \
}

int ngIpOutput(NGbuf *m, int opt)
{
    NGip *ip;
    NGip *mhip;
    NGifnet *ifp;
    NGbuf *mh;
    NGbuf *ml;
    NGbuf *m0;
    unsigned long gw;
    unsigned int off;
    int len;
    int firstlen;
    int hlen;
    int cnt;
    int tot;
    int err;

    (void)opt;
    ip = (NGip *)m->data;
    hlen = ip->u.b.hl;
    gw = 0;
    hlen <<= 2;
    if (ip->dst == 0xffffffff || (ip->dst & 0xf0) == 0xe0) {
        if (ip->dst == 0xffffffff) {
            m->flags |= 0x20;
        } else {
            m->flags |= 0x40;
        }
        if (m->flags & 0x4000) {
            ifp = m->ifp;
        } else {
            for (ifp = ngIfList; ifp; ifp = ifp->next) {
                if (((m->flags & 0x20) && (ifp->flags & 2)) ||
                ((m->flags & 0x40) && (ifp->flags & 0x8000))) {
                    break;
                }
            }
            if (!ifp) {
                err = -37;
                goto bad;
            }
        }
        gw = ip->dst;
    } else {
        m->flags &= ~0x60;
        if (ip->dst == 0) {
            err = -22;
            goto bad;
        }
        ifp = ngIpRouteLookup(ip->dst, &gw);
        if (!ifp) {
            err = -22;
            goto bad;
        }
        if (!(ifp->flags & 0x10) && (gw | ifp->hostmask) == 0xffffffff) {
            m->flags |= 0x20;
        }
    }
    if (!(ifp->flags & 1)) {
        err = -35;
        goto bad;
    }
    m->ifp = ifp;
    if (!(m->flags & 0x10)) {
        if (ip->src == 0) {
            ip->src = ifp->addr;
        }
        ip->off &= 0x4000;
        ip->u.b.v = 4;
        ip->id = ngIpId++;
        ip->id = ngBSwap16(ip->id);
        if ((m->flags & 0x20) && !(ifp->flags & 2)) {
            err = -4;
            goto bad;
        }
    }
    if (ip->len > ifp->mtu) {
        if ((m->flags & 0x160) || (ip->off & 0x4000)) {
            err = -33;
            goto bad;
        }
        mh = m;
        len = (ifp->mtu - hlen) & ~7;
        firstlen = len;
        for (off = len, off += hlen; off < ip->len; off += len) {
            ml = mh;
            NG_BUFALLOC(mh)
            if (!mh) {
                err = -39;
                goto sendit;
            }
            ml->chain = mh;
            mh->data = (unsigned char *)mh + ngBufDataOffset;
            memcpy(mh->data, m->data, hlen);
            mhip = (NGip *)mh->data;
            mhip->off = ((off - hlen) >> 3) + (ip->off & ~0x2000);
            if (ip->off & 0x2000) {
                mhip->off |= 0x2000;
            }
            if (off + len >= ip->len) {
                len = ip->len - off;
            } else {
                mhip->off |= 0x2000;
            }
            mhip->len = ngBSwap16(len + hlen);
            cnt = m->len - off;
            if (cnt > 0) {
                memcpy(mh->data + hlen, m->data + off, (unsigned int)len < (unsigned int)cnt ? (unsigned int)len : (unsigned int)cnt);
            }
            if (m->flags & 0x1000) {
                cnt = off + len - mh->len;
                if (cnt > 0) {
                    ngIovCpy(mh->data + hlen, m->iov, m->niov, off - m->len,
                    (unsigned int)len < (unsigned int)cnt ? (unsigned int)len : (unsigned int)cnt);
                }
            }
            mh->len = len + hlen;
            mhip->off = ngBSwap16(mhip->off);
            mhip->sum = 0;
            mhip->sum = in_cksum(mhip, hlen, 0, 0);
        }
        tot = firstlen + hlen;
        if (m->flags & 0x1000) {
            if ((unsigned int)m->len < (unsigned int)tot) {
                ngIovCpy(m->data + m->len, m->iov, m->niov, 0, tot - (unsigned int)m->len);
            }
        }
        m->flags &= ~0x1010;
        m->len = tot;
        ip->len = ngBSwap16(tot);
        ip->off = ngBSwap16(ip->off | 0x2000);
        ip->sum = 0;
        ip->sum = in_cksum(ip, hlen, 0, 0);
        err = 0;
    sendit:
        for (m0 = m; m0; m0 = m) {
            m = m0->chain;
            if (err == 0) {
                err = ifp->output(ifp, m0, gw);
            } else {
                NG_BUFFREE(m0)
            }
        }
        return err;
    } else {
        if (m->flags & 0x1000) {
            ngIovCpy(m->data + m->len, m->iov, m->niov, 0, ip->len - m->len);
            m->len = ip->len;
        }
        ip->len = ngBSwap16(ip->len);
        ip->off = ngBSwap16(ip->off);
        ip->sum = 0;
        ip->sum = in_cksum(ip, hlen, 0, 0);
        m->flags &= ~0x1010;
        err = ifp->output(ifp, m, gw);
        return err;
    }
bad:
    NG_BUFFREE(m)
    return err;
}
