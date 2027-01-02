/* NexGen (0xc6248): builds and sends the PPPoE discovery packets.
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
#ifdef __GNUC__
/* Host build only: allows the char bit-fields SHC lays out as one byte */
#define BF_EXT __extension__
#else
#define BF_EXT
#endif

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

typedef struct NGifnet {
    char pad[84];
    int (*output)(struct NGifnet *ifp, NGbuf *m, void *dst);
} NGifnet;

typedef struct {
    BF_EXT unsigned char ver : 4;
    BF_EXT unsigned char type : 4;
    unsigned char code;
    unsigned short sid;
    unsigned short len;
} PPPoEHdr;

typedef struct {
    unsigned char dst[6];
    unsigned char src[6];
    unsigned short type;
} NGether;

typedef struct {
    char pad0[120];
    int obytes;
    char pad124[8];
    int opackets;
    char pad136[304];
    NGifnet *ifp;
    char pad444[4];
    int flags;
    int state;
    int timer;
    int timeout;
    int pad464;
    int retry;
    int pad472;
    char *service;
    char pad480[64];
    char cookie_set;
    char cookie_len;
    char cookie[66];
    int host_uniq;
    unsigned char peer[6];
    unsigned short sid;
} PPPoESc;

extern NGbufq ngBuf_freeq;
extern int ngBufDataOffset;
extern unsigned char ngEtherAddrBcast[6];
extern char ngPppoe_RandomSeed[];
extern int ngOSIntrCtl(int level);
extern int ngRandom(void *seed);
extern int pppoeAddTag(unsigned char **pp, int *rem, int tag, void *data, int len);
extern unsigned short ngBSwap16(unsigned short);
extern void *memcpy(void *, const void *, unsigned long);
extern unsigned long strlen(const char *);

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
    if (m->flags & 0x100) { \
        m->flags &= ~0x200; \
    } else { \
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
    } \
    ngOSIntrCtl(s); \
}

void ngPppoeLinkProgress(PPPoESc *sc, int ev)
{
    unsigned char *p;
    int rem;
    NGifnet *ifp;
    PPPoEHdr *ph;
    NGbuf *m;
    NGether *eh;
    int err;
    switch (ev) {
    case 0x8000:
        sc->retry = 0;
        sc->state |= 0x8001;
        return;
    case 2:
        sc->state = 2;
        NG_BUFALLOC(m)
        if (!m) {
            sc->state |= 0x8001;
            break;
        }
        m->data = (unsigned char *)m + ngBufDataOffset;
        m->len = 0;
        p = m->data;
        rem = 1484;
        if (!sc->service)
            err = pppoeAddTag(&p, &rem, 0x101, 0, 0);
        else
            err = pppoeAddTag(&p, &rem, 0x101, sc->service, strlen(sc->service));
        if (err) {
            NG_BUFFREE(m)
            goto fail;
        }
        if (sc->flags & 1) {
            sc->host_uniq = ngRandom(ngPppoe_RandomSeed);
            pppoeAddTag(&p, &rem, 0x103, &sc->host_uniq, 4);
        }
        m->len = p - m->data;
        ph = (PPPoEHdr *)(m->data - 6);
        ph->type = 1;
        ph->ver = 1;
        ph->code = 9;
        ph->sid = 0;
        ph->len = ngBSwap16(m->len);
        ifp = sc->ifp;
        eh = (NGether *)((unsigned char *)ph - 14);
        memcpy(eh, ngEtherAddrBcast, 6);
        eh->type = ngBSwap16(0x8863);
        m->flags |= 16;
        m->data -= 20;
        m->len += 20;
        sc->obytes += ph->len;
        sc->opackets++;
        ifp->output(ifp, m, 0);
        sc->timer = (sc->retry + 1) * sc->timeout;
        break;
    case 4:
        sc->retry = 0;
        /* fall through */
    case 8:
        sc->state = 8;
        NG_BUFALLOC(m)
        if (!m) {
            sc->state |= 0x8001;
            break;
        }
        if (0) {
            p += 1;
        }
        if (0.0f) {
            m->flags |= 16;
        }
        m->data = (unsigned char *)m + ngBufDataOffset;
        m->len = 0;
        p = m->data;
        rem = 1492;
        if (!sc->service)
            err = pppoeAddTag(&p, &rem, 0x101, 0, 0);
        else
            err = pppoeAddTag(&p, &rem, 0x101, sc->service, strlen(sc->service));
        if (err) {
            NG_BUFFREE(m)
            goto fail;
        }
        if (sc->cookie_set)
            pppoeAddTag(&p, &rem, 0x104, sc->cookie, sc->cookie_len);
        if (sc->flags & 1) {
            sc->host_uniq = ngRandom(ngPppoe_RandomSeed);
            pppoeAddTag(&p, &rem, 0x103, &sc->host_uniq, 4);
        }
        m->len = p - m->data;
        ph = (PPPoEHdr *)(m->data - 6);
        ph->type = 1;
        ph->ver = 1;
        ph->code = 0x19;
        ph->sid = 0;
        ph->len = ngBSwap16(m->len);
        ifp = sc->ifp;
        eh = (NGether *)((unsigned char *)ph - 14);
        memcpy(eh, sc->peer, 6);
        eh->type = ngBSwap16(0x8863);
        m->flags |= 16;
        m->data -= 20;
        m->len += 20;
        sc->obytes += ph->len;
        sc->opackets++;
        ifp->output(ifp, m, 0);
        sc->timer = (sc->retry + 1) * sc->timeout;
        break;
    case 16:
        sc->state = 16;
        sc->retry = 0;
        sc->timer = 0;
        break;
    case 32:
        NG_BUFALLOC(m)
        if (!m) {
        fail:
            sc->state |= 0x8001;
            break;
        } else {
            m->data = (unsigned char *)m + ngBufDataOffset;
            m->len = 0;
            ph = (PPPoEHdr *)(m->data - 6);
            ph->type = 1;
            ph->ver = 1;
            ph->code = 0xa7;
            ph->sid = ngBSwap16(sc->sid);
            ph->len = ngBSwap16(m->len);
            ifp = sc->ifp;
            eh = (NGether *)((unsigned char *)ph - 14);
            memcpy(eh, sc->peer, 6);
            eh->type = ngBSwap16(0x8863);
            m->flags |= 16;
            m->data -= 20;
            m->len += 20;
            sc->obytes += ph->len;
            sc->opackets++;
            ifp->output(ifp, m, 0);
        }
        /* fall through */
    case 64:
        sc->state = 1;
        sc->retry = 0;
        sc->timer = 0;
        break;
    }
}
