/* NexGen async PPP framing: serial receive and transmit with byte escapes and FCS. The dead if (0) is inferred; the match needs it. */
typedef struct NGbuf NGbuf;
typedef struct NGdev NGdev;
typedef struct NGppp NGppp;

struct NGbuf {
    NGbuf *prev;
    NGbuf *next;
    NGbuf *chain;
    NGppp *unit;
    int flags;
    unsigned char *data;
    int len;
};

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

struct NGdev {
    int pad0[4];
    int status;
    int pad20[14];
    void (*cb)(NGdev *d, int a, int b, int c);
    int pad80[8];
    unsigned char *rxbuf;
    int rxsize;
    volatile int rxcnt;
    volatile int rxrd;
    int pad128;
    unsigned char *txbuf;
    int txsize;
    volatile int txcnt;
    int pad144;
    volatile int txwr;
};

struct NGppp {
    int pad0[15];
    NGbufq sndq;
    int pad72[7];
    int ierrors;
    int pad104[2];
    int iqdrops;
    int pad116;
    int obytes;
    int pad124[2];
    int opackets;
    int pad136[8];
    int flags;
    int pif_options;
    int pad176[38];
    int rxopts;
    int pad332[5];
    int txopts;
    int pad356;
    unsigned long txaccm;
    int pad364[19];
    NGdev *dev;
    int pad444;
    int devflags;
    int devstat;
    int rxflags;
    NGbuf *rxm;
    unsigned short rxfcs;
    unsigned short txfcs;
    int txflags;
    NGbuf *txm;
};

extern NGbufq ngBuf_freeq;
extern int ngBufDataOffset;
extern unsigned long ngBufDataMax;
/* CRC-16 table of the PPP frame check (RFC 1662). */
unsigned short nexgenPppFcsTable[256] = {
    0x0000, 0x1189, 0x2312, 0x329b, 0x4624, 0x57ad, 0x6536, 0x74bf,
    0x8c48, 0x9dc1, 0xaf5a, 0xbed3, 0xca6c, 0xdbe5, 0xe97e, 0xf8f7,
    0x1081, 0x0108, 0x3393, 0x221a, 0x56a5, 0x472c, 0x75b7, 0x643e,
    0x9cc9, 0x8d40, 0xbfdb, 0xae52, 0xdaed, 0xcb64, 0xf9ff, 0xe876,
    0x2102, 0x308b, 0x0210, 0x1399, 0x6726, 0x76af, 0x4434, 0x55bd,
    0xad4a, 0xbcc3, 0x8e58, 0x9fd1, 0xeb6e, 0xfae7, 0xc87c, 0xd9f5,
    0x3183, 0x200a, 0x1291, 0x0318, 0x77a7, 0x662e, 0x54b5, 0x453c,
    0xbdcb, 0xac42, 0x9ed9, 0x8f50, 0xfbef, 0xea66, 0xd8fd, 0xc974,
    0x4204, 0x538d, 0x6116, 0x709f, 0x0420, 0x15a9, 0x2732, 0x36bb,
    0xce4c, 0xdfc5, 0xed5e, 0xfcd7, 0x8868, 0x99e1, 0xab7a, 0xbaf3,
    0x5285, 0x430c, 0x7197, 0x601e, 0x14a1, 0x0528, 0x37b3, 0x263a,
    0xdecd, 0xcf44, 0xfddf, 0xec56, 0x98e9, 0x8960, 0xbbfb, 0xaa72,
    0x6306, 0x728f, 0x4014, 0x519d, 0x2522, 0x34ab, 0x0630, 0x17b9,
    0xef4e, 0xfec7, 0xcc5c, 0xddd5, 0xa96a, 0xb8e3, 0x8a78, 0x9bf1,
    0x7387, 0x620e, 0x5095, 0x411c, 0x35a3, 0x242a, 0x16b1, 0x0738,
    0xffcf, 0xee46, 0xdcdd, 0xcd54, 0xb9eb, 0xa862, 0x9af9, 0x8b70,
    0x8408, 0x9581, 0xa71a, 0xb693, 0xc22c, 0xd3a5, 0xe13e, 0xf0b7,
    0x0840, 0x19c9, 0x2b52, 0x3adb, 0x4e64, 0x5fed, 0x6d76, 0x7cff,
    0x9489, 0x8500, 0xb79b, 0xa612, 0xd2ad, 0xc324, 0xf1bf, 0xe036,
    0x18c1, 0x0948, 0x3bd3, 0x2a5a, 0x5ee5, 0x4f6c, 0x7df7, 0x6c7e,
    0xa50a, 0xb483, 0x8618, 0x9791, 0xe32e, 0xf2a7, 0xc03c, 0xd1b5,
    0x2942, 0x38cb, 0x0a50, 0x1bd9, 0x6f66, 0x7eef, 0x4c74, 0x5dfd,
    0xb58b, 0xa402, 0x9699, 0x8710, 0xf3af, 0xe226, 0xd0bd, 0xc134,
    0x39c3, 0x284a, 0x1ad1, 0x0b58, 0x7fe7, 0x6e6e, 0x5cf5, 0x4d7c,
    0xc60c, 0xd785, 0xe51e, 0xf497, 0x8028, 0x91a1, 0xa33a, 0xb2b3,
    0x4a44, 0x5bcd, 0x6956, 0x78df, 0x0c60, 0x1de9, 0x2f72, 0x3efb,
    0xd68d, 0xc704, 0xf59f, 0xe416, 0x90a9, 0x8120, 0xb3bb, 0xa232,
    0x5ac5, 0x4b4c, 0x79d7, 0x685e, 0x1ce1, 0x0d68, 0x3ff3, 0x2e7a,
    0xe70e, 0xf687, 0xc41c, 0xd595, 0xa12a, 0xb0a3, 0x8238, 0x93b1,
    0x6b46, 0x7acf, 0x4854, 0x59dd, 0x2d62, 0x3ceb, 0x0e70, 0x1ff9,
    0xf78f, 0xe606, 0xd49d, 0xc514, 0xb1ab, 0xa022, 0x92b9, 0x8330,
    0x7bc7, 0x6a4e, 0x58d5, 0x495c, 0x3de3, 0x2c6a, 0x1ef1, 0x0f78,
};
extern int ngOSIntrCtl(int level);
extern void ngIfGenInput(NGppp *u, NGbuf *m, int a);
extern void ngPppLinkProgress(NGppp *u, int flags);
extern void *memcpy(void *dst, const void *src, unsigned long n);

static void NG_ApppReceive(NGppp *u);
static void NG_ApppTransmit(NGppp *u);
static void NG_ApppLineStatus(NGppp *u);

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
        (m)->unit = 0; \
        (m)->chain = 0; \
    } \
}

#define NG_BUFGET(q, m) { \
    int s_; \
    s_ = ngOSIntrCtl(0x1001); \
    (m) = (q)->head; \
    if (m) { \
        (q)->head = (m)->next; \
        if ((q)->head) { \
            (q)->head->prev = 0; \
        } else { \
            (q)->tail = 0; \
        } \
        (m)->prev = 0; \
        (m)->next = 0; \
        (q)->count--; \
    } \
    ngOSIntrCtl(s_); \
}

#define NG_TXPUT(ch) { \
    *wp++ = (ch); \
    if (wp >= end) { \
        wp = d->txbuf; \
    } \
}

void ngApppDevioUpcall(void *a, NGppp *u, int ev)
{
    (void)a;
    if (ev & 1) {
        NG_ApppReceive(u);
    }
    if (ev & 2) {
        NG_ApppTransmit(u);
    }
    if (ev & 4) {
        NG_ApppLineStatus(u);
    }
}

static void NG_ApppReceive(NGppp *u)
{
    NGdev *d;
    NGbuf *m;
    NGbuf *n2;
    unsigned char *rp;
    unsigned char *rend;
    unsigned char *wp;
    unsigned char *q;
    unsigned char *t;
    unsigned short fcs;
    int c;
    int flags;
    int len;
    int n;
    int i;
    int s;
    d = u->dev;
    s = ngOSIntrCtl(0x1001);
    n = d->rxcnt;
    ngOSIntrCtl(s);
    if (n <= 0) {
        return;
    }
    rp = d->rxbuf + d->rxrd;
    rend = d->rxbuf + d->rxsize;
    m = u->rxm;
    wp = m->data;
    len = m->len;
    fcs = u->rxfcs;
    flags = u->rxflags;
    for (i = 0; i < n; i++) {
        c = *rp++;
        if (rp >= rend) {
            rp = d->rxbuf;
        }
        if (c == 0x7e) {
            q = (unsigned char *)m + ngBufDataOffset - 4;
            if (len > 2 && fcs == 0xf0b8 && q[0] == 0xff && q[1] == 3) {
                NG_BUFALLOC(n2)
                if (n2) {
                    m->flags |= 7;
                    len -= 4;
                    m->data = q + 2;
                    m->len = len;
                    ngIfGenInput(u, m, 0);
                    m = n2;
                } else {
                    u->iqdrops++;
                }
            } else if ((fcs != 0xf0b8) & (len > 2)) {
                u->ierrors++;
            }
            goto reset;
        }
        if ((unsigned long)len >= ngBufDataMax) {
            u->ierrors++;
            goto reset;
        }
        if (c == 0x7d) {
            flags |= 2;
        } else {
            if (flags & 2) {
                c ^= 0x20;
                flags &= ~2;
            }
            fcs = (fcs >> 8) ^ nexgenPppFcsTable[(fcs ^ c) & 0xff];
            len++;
            *wp++ = c;
            q = wp - 2;
            if (len == 2) {
                unsigned char a, b;
                t = q;
                a = *t++;
                b = *t;
                if (a != 0xff || b != 3) {
                    if ((!u->rxopts) & 0x100) {
                        u->ierrors++;
                        goto reset;
                    }
                    *q++ = 0xff;
                    *q++ = 3;
                    len += 2;
                    wp += 2;
                    *q++ = a;
                    *q = b;
                }
            }
            if (len == 4) {
                unsigned char a, b;
                unsigned char *q = wp - 2;
                unsigned char *t = q;
                a = *t++;
                b = *t;
                if (a & 1) {
                    if (0) {
                        m = u->rxm;
                    }
                    if ((!u->rxopts) & 0x80) {
                        u->ierrors++;
                        goto reset;
                    }
                    *q++ = 0;
                    *q++ = a;
                    wp++;
                    *q = b;
                    len++;
                }
            }
        }
        continue;
    reset:
        fcs = 0xffff;
        len = 0;
        flags = 0;
        wp = (unsigned char *)m + ngBufDataOffset - 4;
    }
    m->data = wp;
    m->len = len;
    u->rxm = m;
    u->rxfcs = fcs;
    u->rxflags = flags;
    s = ngOSIntrCtl(0x1001);
    d->rxcnt -= n;
    ngOSIntrCtl(s);
    d->rxrd += n;
    if (d->rxrd >= d->rxsize) {
        d->rxrd -= d->rxsize;
    }
    d->cb(d, 1, 24, 0);
}

static void NG_ApppTransmit(NGppp *u)
{
    NGdev *d;
    NGbuf *m;
    unsigned char *wp;
    unsigned char *end;
    unsigned char *rp;
    unsigned long esc;
    unsigned short fcs;
    unsigned short proto;
    unsigned int out;
    unsigned int c;
    int flags;
    int cnt;
    int n;
    int i;
    int s;

    d = u->dev;
    s = ngOSIntrCtl(0x1001);
    n = d->txcnt;
    ngOSIntrCtl(s);
    n = d->txsize - n;
    wp = d->txbuf + d->txwr;
    end = d->txbuf + d->txsize;
    if (n <= 0) {
        return;
    }
    m = u->txm;
    if (m) {
        if (m->flags & 16) {
            esc = -1;
        } else {
            esc = u->txaccm;
        }
        fcs = u->txfcs;
        flags = u->txflags;
        rp = m->data;
        cnt = m->len;
    }
    for (i = 0; i < n; i++) {
        if (!m) {
            NG_BUFGET(&u->sndq, m)
            if (!m) {
                break;
            }
            if (m->flags & 16) {
                esc = 0xffffffff;
            } else {
                esc = u->txaccm;
            }
            memcpy(&proto, m->data, 2);
            if (proto != 0x21c0 && (u->txopts & 0x80)) {
                if (!*m->data) {
                    ++m->data;
                    --m->len;
                }
            } else {
                *--m->data = 3;
                *--m->data = 0xff;
                m->len += 2;
            }
            fcs = 0xffff;
            rp = m->data;
            cnt = m->len + 3;
            flags = 0;
            *wp++ = 0x7e;
            if (wp >= end) {
                wp = d->txbuf;
            }
            continue;
        }
        switch (cnt) {
        case 1:
            c = 0x7e;
            break;
        case 2:
            c = (~fcs >> 8) & 0xff;
            break;
        case 3:
            c = ~fcs & 0xff;
            break;
        default:
            c = *rp;
            break;
        }
        if (flags & 1) {
            flags &= ~1;
            out = c ^ 0x20;
        } else {
            if (cnt > 1) {
                if (c == 0x7d || c == 0x7e) {
                    flags |= 1;
                    NG_TXPUT(0x7d)
                    continue;
                }
                else if (esc && c <= 31 && (esc & (1 << c))) {
                    flags |= 1;
                    NG_TXPUT(0x7d)
                    continue;
                }
            }
            out = c;
        }
        if (cnt > 3) {
            fcs = (fcs >> 8) ^ nexgenPppFcsTable[(fcs ^ c) & 0xff];
            u->obytes++;
            rp++;
        }
        if (--cnt == 0) {
            NG_BUFFREE(m)
            u->opackets++;
            m = 0;
        }
        *wp++ = out;
        if (wp >= end) {
            wp = d->txbuf;
        }
    }
    if (m) {
        u->txflags = flags;
        u->txfcs = fcs;
        m->data = rp;
        m->len = cnt;
    }
    u->txm = m;
    if (i > 0) {
        s = ngOSIntrCtl(0x1001);
        d->txcnt += i;
        ngOSIntrCtl(s);
        d->txwr += i;
        if (d->txwr >= d->txsize) {
            d->txwr -= d->txsize;
        }
        d->cb(d, 1, 33, 0);
    }
}

static void NG_ApppLineStatus(NGppp *u)
{
    int old;
    int s;

    old = u->devstat;
    s = ngOSIntrCtl(0x1001);
    u->devstat = u->dev->status;
    ngOSIntrCtl(s);
    if (u->devflags & 16) {
        old ^= u->devstat;
        if (old & 0x50) {
            if ((u->devstat & 0x50) == 0x50) {
                if (u->pif_options & 4) {
                    u->flags |= 1;
                }
            } else {
                u->flags |= 0x100;
            }
            ngPppLinkProgress(u, u->flags);
        }
    }
}
