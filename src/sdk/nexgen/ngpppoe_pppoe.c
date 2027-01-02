/* NexGen PPPoE: module init, control, timer and frame input.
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
    int pad8;
    void *rcvif;
    int flags;
    unsigned char *data;
    int len;
} NGbuf;

typedef struct NGbufq {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGmod {
    struct NGmod *next;
    int pad4[3];
    int type;
    int pad20;
    int (*ioctl)(int, int, void *);
    int pad28;
    void (*input)(NGbuf *);
} NGmod;

typedef struct NGdev {
    int pad0[21];
    void (*output)(struct NGdev *, NGbuf *, int);
    int pad88[19];
    unsigned char addr[6];
} NGdev;

typedef struct NGpoe {
    int pad0[3];
    int flags;
    int pad16[11];
    NGbufq q;
    int pad72[6];
    int ibytes;
    int ierrors;
    int pad104;
    int ipackets;
    int pad112[2];
    int obytes;
    int oerrors;
    int pad128;
    int opackets;
    int odrops;
    int pad140[75];
    NGdev *dev;
    struct NGpoe *next;
    int opts;
    int state;
    int timer;
    int timeout;
    int maxtries;
    int tries;
    char *poeif_acnamereq;
    int poeif_servnamereq;
    char ac[32];
    char svc[32];
    char hascookie;
    char cookielen;
    char cookie[66];
    unsigned char hostuniq[4];
    unsigned char peer[6];
    unsigned short session;
} NGpoe;

typedef struct NGether {
    unsigned char dst[6];
    unsigned char src[6];
    unsigned short type;
} NGether;

typedef struct NGpppoe {
    BF_EXT unsigned char ver : 4;
    BF_EXT unsigned char type : 4;
    unsigned char code;
    unsigned short session;
    unsigned short len;
} NGpppoe;

typedef struct NGtags {
    int flags;
    unsigned char *service;
    int pad8[7];
    unsigned char *ac;
    unsigned char *cookie;
    int pad44[4];
    unsigned char *hostuniq;
} NGtags;

extern NGpoe *nexgenPppoeIfList;
extern int ngPppoe_RandomSeed;
extern void (*nexgenPppoePppInput)(NGbuf *);
extern NGmod *ngProtoList;
extern NGbufq ngBuf_freeq;

extern int ngOSClockGetTime(void);
extern int ngOSIntrCtl(int);
extern unsigned short ngBSwap16(unsigned short);
extern void ngPppoeLinkProgress(NGpoe *, int);
extern int pppoeParseTag(NGtags *, unsigned char *, int);
extern int memcmp(const void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);

#define BUF_ENQ(q, m) \
    { \
        (m)->next = 0; \
        (m)->prev = (q).tail; \
        if ((q).tail) { \
            (q).tail->next = (m); \
            (q).tail = (m); \
        } else { \
            (q).head = (m); \
            (q).tail = (m); \
        } \
        (q).count++; \
    }

#define BUF_FREE(m) \
    { \
        int s; \
        s = ngOSIntrCtl(0x1001); \
        BUF_ENQ(ngBuf_freeq, m); \
        ngOSIntrCtl(s); \
    }

#define GETSHORT(cp) (((cp)[0] << 8) | (cp)[1])

/* SHC evaluates the last argument first, so TAGLEN sets t before TAGVAL reads it. */
#ifdef __GNUC__
#define TAGVAL(tag) ((tag) + 4)
#define TAGLEN(tag) (t = (tag), GETSHORT(t + 2))
#else
#define TAGVAL(tag) (t + 4)
#define TAGLEN(tag) (t = (tag), (cp = t + 2)[1] | (cp[0] << 8))
#endif

void NG_PppoeInit(void)
{
    NGmod *d;

    nexgenPppoeIfList = 0;
    ngPppoe_RandomSeed = ngOSClockGetTime();
    d = ngProtoList;
    for (; d; d = d->next) {
        if (d->type != 7)
            continue;
        nexgenPppoePppInput = d->input;
        return;
    }
}

int NG_PppoeCntl(int set, int cmd, NGpoe **arg)
{
    NGpoe **list;
    NGpoe *head;
    NGpoe *p;

    list = &nexgenPppoeIfList;
    head = *list;
    if (set == 1) {
        switch (cmd) {
        case 866:
            ngPppoe_RandomSeed = *(int *)arg;
            break;
        case 864:
            if (*arg == 0)
                return -26;
            *list = *arg;
            (*list)->next = head;
            break;
        default:
            return -46;
        }
    } else if (set == 0) {
        switch (cmd) {
        case 865:
            if (!arg)
                return -26;
            for (p = head; p; p = p->next) {
                if (p == *arg)
                    return 1;
            }
            break;
        default:
            return -46;
        }
    } else {
        return -26;
    }
    return 0;
}

void NG_PppoeTimer(void)
{
    NGpoe *p;
    int k;
    int bad;
    p = nexgenPppoeIfList;
    goto next;
again:
    if (!(p->state & (k = 0x11, k)) && p->timer && --p->timer == 0) {
        if (p->tries >= p->maxtries) {
            bad = 0x8000;
            ngPppoeLinkProgress(p, bad);
            if (0) {
                p->state |= bad;
            }
        } else if (p->state & (k = 2, k)) {
            p->tries++;
            ngPppoeLinkProgress(p, 2);
        } else if (p->state & (k = 8, k)) {
            p->tries++;
            ngPppoeLinkProgress(p, 8);
        }
    }
    p = p->next;
next:
    if (p)
        goto again;
}

void NG_PppoeInput(NGbuf *m)
{
    NGether *eh;
    NGpoe *p;
    NGpppoe *h;
    unsigned char *src;
    int sess;
    unsigned short type;
    unsigned char *payload;
    void *ifp;
    NGtags tags;
    unsigned char buf[64];
    unsigned char *cp;
    unsigned char *t;
    eh = (NGether *)(m->data - 14);
    type = ngBSwap16(eh->type);
    src = eh->src;
    if (type == 0x8863)
        sess = 0;
    else
        sess = 1;
    h = (NGpppoe *)m->data;
    ifp = m->rcvif;
    p = nexgenPppoeIfList;
    payload = (unsigned char *)h + 6;
    for (; p; p = p->next) {
        if (p->dev != ifp)
            continue;
        if (p->state == 1) {
            continue;
        } else {
            if (sess) {
                if (!(p->state & 16) || p->session != ngBSwap16(h->session) || memcmp(src, p->peer, 6))
                    continue;
                else {
                    m->rcvif = p;
                    m->data += 6;
                    m->len -= 6;
                    p->ibytes += h->len;
                    p->ipackets++;
                    (*nexgenPppoePppInput)(m);
                    return;
                }
            }
            pppoeParseTag(&tags, payload, ngBSwap16(h->len));
            if (p->opts & 1) {
                if (!(tags.flags & 0x800) || memcmp(tags.hostuniq + 4, p->hostuniq, 4))
                    continue;
            }
            if (0.0f) {
                type = 0;
            }
            p->ibytes += h->len;
            p->ipackets++;
            if ((tags.flags & 0x4000) || (tags.flags & 0x2000) || (tags.flags & 0x8000)) {
                p->ierrors++;
                ngPppoeLinkProgress(p, 0x8000);
                BUF_FREE(m);
                goto done;
            }
            if (h->code == 7 && (p->state & 2)) {
                if (!(tags.flags & 0x100) || !(tags.flags & 15)) {
                    BUF_FREE(m);
                    p->ierrors++;
                    goto done;
                } else {
                    if (p->poeif_acnamereq) {
                        if (memcmp(p->poeif_acnamereq, TAGVAL(tags.ac), TAGLEN(tags.ac))) {
                            BUF_FREE(m);
                            p->ierrors++;
                            goto done;
                        }
                    }
                    memcpy(p->peer, src, 6);
                    memcpy(p->ac, TAGVAL(tags.ac), TAGLEN(tags.ac));
                    memcpy(p->svc, TAGVAL(tags.service), TAGLEN(tags.service));
                    if (tags.flags & 0x200) {
                        p->hascookie = 1;
                        cp = tags.cookie + 2;
                        p->cookielen = GETSHORT(cp);
                        memcpy(p->cookie, tags.cookie + 4, p->cookielen);
                    } else {
                        p->hascookie = 0;
                    }
                    p->tries = 0;
                    ngPppoeLinkProgress(p, 4);
                    BUF_FREE(m);
                    goto done;
                }
            }
            if (h->code == 0x65 && (p->state & 8)) {
                p->session = ngBSwap16(h->session);
                p->tries = 0;
                ngPppoeLinkProgress(p, 16);
                BUF_FREE(m);
                goto done;
            }
            if (h->code == 0xa7 && (p->state & 16)) {
                ngPppoeLinkProgress(p, 64);
                BUF_FREE(m);
                goto done;
            }
        }
    }
    BUF_FREE(m);
done:
    if (0) {
        p->opts = 1;
    }
    if (0) {
        p->tries = 0;
        ngOSIntrCtl(buf[0]);
        ngOSIntrCtl(payload[0]);
    }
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

const NGprotosw ngProto_PPPOE = {
    0, "PPPOE", 0, 0, 10,
    (NGfn)NG_PppoeInit, (NGfn)NG_PppoeCntl, (NGfn)NG_PppoeTimer, (NGfn)NG_PppoeInput, 0, 0, 0
};
