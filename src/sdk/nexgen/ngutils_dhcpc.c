/* NexGen DHCP client: options, timers, input and the state machine. */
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

typedef struct NGtagd {
    unsigned char tag;
    unsigned char len;
    void *ptr;
} NGtagd;

typedef struct NGsin {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned long addr;
} NGsin;

typedef struct NGboot {
    unsigned char opc;
    unsigned char pad1[3];
    unsigned long xid;
    int pad8;
    unsigned long f12;
    unsigned long f16;
    unsigned long f20;
    unsigned long f24;
} NGboot;

typedef struct NGifnet {
    int pad0[13];
    long f52;
    int pad56[9];
    int (*cntl)(struct NGifnet *, int, int, void *);
} NGifnet;

typedef struct NGtx {
    NGsin *sin;
    NGbuf *m;
    NGifnet *ifp;
    NGtagd *opts;
    unsigned long xid;
    unsigned char f20;
    unsigned char f21;
} NGtx;

typedef struct NGdhcp {
    struct NGdhcp *next;
    unsigned char state;
    unsigned char flags;
    unsigned char pad6[2];
    NGifnet *ifp;
    unsigned long xid;
    int timer;
    unsigned int timeout;
    unsigned long f24;
    unsigned long f28;
    unsigned long t1;
    unsigned long t2;
    unsigned long t3;
    int f44;
    int f48;
    int f52;
    int f56;
    void *f60;
    int f64;
    unsigned long *reqlist;
    NGtagd *tags;
    int f76;
    int f80;
    void (*notify)(int, int, struct NGdhcp *);
} NGdhcp;

typedef struct NGdhcpg {
    int seed;
    NGdhcp *list;
    NGdhcp *cur;
    int retry;
} NGdhcpg;

extern NGdhcpg ngDhcpcVar;
extern NGbufq ngBuf_freeq;

extern int ngOSIntrCtl(int);
extern unsigned long ngRandom(int *);
extern void *memset(void *, int, unsigned long);

extern unsigned char g_8c527304;
extern unsigned short g_8c527306;
extern unsigned long g_8c527308;
extern unsigned long g_8c52730c;
extern unsigned long g_8c527310;
extern unsigned long g_8c527314;
extern unsigned long g_8c527318;
/* A list of option tags, declared as one byte because an array type changes SHC's register choice */
extern unsigned char g_8c52731c;
extern unsigned long ngBufDataMax;
typedef struct {
    char pad0[44];
    int (*usrreq)(int, int, NGbuf *, int, int);
} NGusrsw;

extern NGusrsw ngProto_UDP;

extern int ngDhcpParsePacket(NGbuf *, NGtagd *, NGtagd *, int *);
extern int ngDhcpSendPacket(NGtx *);
extern unsigned long ngBSwap32(unsigned long);
extern unsigned short ngBSwap16(unsigned short);

#define BUF_FREE(m) \
    { \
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

#define BUF_GET(m) \
    { \
        int s; \
        s = ngOSIntrCtl(0x1001); \
        (m) = ngBuf_freeq.head; \
        if (m) { \
            ngBuf_freeq.head = (m)->next; \
            if (ngBuf_freeq.head) \
                ngBuf_freeq.head->prev = 0; \
            else \
                ngBuf_freeq.tail = 0; \
            (m)->prev = 0; \
            (m)->next = 0; \
            ngBuf_freeq.count--; \
        } \
        ngOSIntrCtl(s); \
        if (m) { \
            (m)->flags = 0; \
            (m)->rcvif = 0; \
            (m)->pad8 = 0; \
        } \
    }

#define MIN_LEN(ifp, e) \
    ngBSwap16(ngBufDataMax < (unsigned long)(ifp = (e)->ifp)->f52 ? ngBufDataMax : (unsigned long)ifp->f52)
#define ANYADDR 0xffffffffUL

int ngDhcpcStateMachine(NGdhcp *e, NGbuf *m);
NGdhcp *ngDhcpcFindClient(void *ifp);

int dhcpcCntl(int set, int cmd, int *arg)
{
    NGdhcp *e;

    if (set == 1) {
        e = ngDhcpcVar.cur;
        switch (cmd) {
        case 1300:
            ngDhcpcVar.seed = *arg;
            return 0;
        case 1281:
            ngDhcpcVar.retry = *arg * 5;
            return 0;
        case 1282:
            e = *(NGdhcp **)arg;
            if (!e)
                return -26;
            memset(e, 0, sizeof(NGdhcp));
            e->next = ngDhcpcVar.list;
            ngDhcpcVar.cur = e;
            ngDhcpcVar.list = e;
            return 0;
        case 1283:
            for (e = ngDhcpcVar.list; e; e = e->next) {
                if (e == *(NGdhcp **)arg) {
                    ngDhcpcVar.cur = e;
                    break;
                }
            }
            if (!e)
                return -41;
            return 0;
        case 1284:
            if (!e)
                return -39;
            if (ngDhcpcFindClient(*(void **)arg))
                return -18;
            ngDhcpcVar.cur->ifp = *(NGifnet **)arg;
            return 0;
        case 1285:
            e->flags = (*(unsigned char *)arg & 6) | 1;
            return 0;
        case 1286:
            e->f44 = *arg;
            return 0;
        case 1287:
            e->f28 = *arg;
            return 0;
        case 1296:
            e->f56 = *arg * 5;
            return 0;
        case 1298:
            e->tags = *(NGtagd **)arg;
            return 0;
        case 1288:
            e->f48 = *arg;
            return 0;
        case 1289:
            e->f52 = *arg;
            return 0;
        case 1297:
            e->reqlist = *(unsigned long **)arg;
            return 0;
        case 1301:
            e->f60 = *(void **)arg;
            return 0;
        case 1302:
            e->f64 = *arg;
            return 0;
        case 1299:
            e->notify = *(void (**)(int, int, NGdhcp *))arg;
            return 0;
        }
        return -26;
    }
    return -26;
}

void dhcpcTimer(void)
{
    NGdhcp *e;
    int fire;

    e = ngDhcpcVar.list;
    for (; e; e = e->next) {
        if (!(e->flags & 1)) {
            fire = 0;
            if (e->state == 3) {
                if (!e->t1)
                    fire = 1;
                else
                    e->t1--;
            }
            if (e->state == 4) {
                if (!e->t2)
                    fire = 1;
                else
                    e->t2--;
            }
            if (e->state == 5) {
                if (!e->t3)
                    fire = 1;
                else
                    e->t3--;
            }
            if (!fire && (e->state == 0 || e->state == 6 || e->state == 1 ||
                          e->state == 2 || e->state == 4)) {
                if (!e->timer) {
                    if (e->timeout < 320) {
                        e->timeout = e->timeout * 2 +
                                     0xffffffffUL / ngRandom(&ngDhcpcVar.seed) * 5 - 5;
                        if (e->timeout > 320)
                            e->timeout = 320;
                    }
                    fire = 1;
                } else {
                    e->timer--;
                }
            }
            if (fire)
                ngDhcpcStateMachine(e, 0);
        }
    }
}

void dhcpcInput(NGbuf *m, NGtagd *opt)
{
    NGdhcp *e;
    NGboot *bp;
    int i;

    if (!m)
        return;
    bp = (NGboot *)m->data;
    if (bp->opc != 2)
        return;
    for (e = ngDhcpcVar.list; e; e = e->next) {
        if (!(e->flags & 1)) {
            if (e->ifp == m->rcvif && e->xid == bp->xid)
                break;
        }
    }
    if (!e)
        return;
    if (e->reqlist && opt) {
        for (i = 0; e->reqlist[i]; i++) {
            if (e->reqlist[i] == (unsigned long)opt->ptr)
                return;
        }
    }
    ngDhcpcStateMachine(e, m);
    BUF_FREE(m);
}

int ngDhcpcStateMachine(NGdhcp *e, NGbuf *m)
{
    NGsin sin;
    int send = 0;
    NGboot *bp = 0;
    NGtagd opts[10] = {
        {53, 1, &g_8c527304},
        {57, 2, &g_8c527306},
        {54, 4, &g_8c527308},
        {50, 4, &g_8c52730c},
        {51, 4, &g_8c527310},
        {58, 4, &g_8c527314},
        {59, 4, &g_8c527318},
        {61, 0, 0},
        {55, 0, &g_8c52731c},
        {255, 0, 0}
    };
    NGtx tx;
    NGboot *p;
    NGbuf *b;
    NGifnet *ifp;
    int chg;
    int code;
    int old;
    int err;
    int n;
    int i;

    if (m)
        bp = (NGboot *)m->data;
    if (bp) {
        code = 0;
        chg = 0;
        old = e->f80;
        g_8c527310 = 0;
        g_8c527318 = 0;
        g_8c527314 = 0;
        err = ngDhcpParsePacket(m, opts, e->tags, &e->f80);
        if (err)
            return err;
        if ((g_8c527304 == 6 || g_8c527304 == 5) && g_8c527308 != e->f24)
            return -26;
        switch (g_8c527304) {
        case 5:
            switch (e->state) {
            case 7:
            case 2:
            case 5:
            case 4:
                e->f28 = bp->f16;
                if (g_8c527314)
                    e->t1 = ngBSwap32(g_8c527314) * 5;
                else
                    e->t1 = ngBSwap32(g_8c527310) * 5 / 2;
                if (g_8c527318)
                    e->t2 = ngBSwap32(g_8c527318) * 5;
                else
                    e->t2 = ngBSwap32(g_8c527310) * 35 / 8;
                if (e->t1)
                    e->t1--;
                e->t2 -= e->t1;
                e->t3 = ngBSwap32(g_8c527310) * 5 - e->t1 - e->t2;
                e->timer = e->timeout = 10;
                err = e->ifp->cntl(e->ifp, 1, 259, &bp->f16);
                if (err)
                    return err;
                if (e->state == 7 || e->state == 2) {
                    code = 0;
                    chg = 1;
                }
                e->state = 3;
                break;
            case 3:
                if (old) {
                    old = e->f80 & (e->f80 ^ old);
                    if (old) {
                        code = 2;
                        chg = 1;
                    }
                }
                break;
            default:
                return 0;
            }
            if (chg && e->notify)
                e->notify(code, old, e);
            if (e->tags) {
                if (e->f80 == (1 << e->f76) - 1)
                    return 0;
            }
            break;
        case 6:
            switch (e->state) {
            case 7:
                e->timer = 50;
                /* fall through */
            case 2:
            case 5:
            case 4:
                e->state = 0;
                e->f24 = 0;
                e->t3 = 0;
                e->t1 = 0;
                e->t2 = 0;
                e->f80 = 0;
                g_8c52730c = 0;
                err = e->ifp->cntl(e->ifp, 1, 259, &g_8c52730c);
                if (e->notify && (e->state == 2 || e->state == 5 || e->state == 4))
                    e->notify(1, 0, e);
                return err;
            }
            break;
        case 2:
            if (e->state == 1 && (e->flags & 2) && e->f24 != g_8c527308 &&
                e->t3 < g_8c527310) {
                e->f28 = bp->f16;
                e->f24 = g_8c527308;
                e->t3 = ngBSwap32(g_8c527310);
            }
            break;
        }
    }
    opts[2].ptr = 0;
    opts[3].ptr = 0;
    if (e->tags) {
        i = n = 0;
        switch (e->state) {
        case 0:
        case 1:
        case 2:
        case 6:
        case 7:
            for (; e->tags[i].tag != 255; i++) {
                if (e->tags[i].ptr)
                    (&g_8c52731c)[n++] = e->tags[i].tag;
            }
            break;
        case 3:
        case 5:
            if (e->f80 != (1 << e->f76) - 1) {
                for (; e->tags[i].tag != 255; i++) {
                    if (e->tags[i].ptr && !(e->f80 & (1 << i)))
                        (&g_8c52731c)[n++] = e->tags[i].tag;
                }
                break;
            }
            /* fall through */
        default:
            opts[8].ptr = 0;
            break;
        }
        opts[8].len = n;
    } else {
        opts[8].ptr = 0;
    }
    if (e->f60 && e->f64) {
        opts[7].ptr = e->f60;
        opts[7].len = e->f64;
    }
    switch (e->state) {
    case 0:
    case 1:
    case 6:
        if (e->t3) {
            g_8c527310 = ngBSwap32(e->t3 / 5);
            if (e->t1 && e->t2) {
                g_8c527314 = ngBSwap32(e->t1 / 5);
                g_8c527318 = ngBSwap32(e->t2 / 5);
            } else {
                opts[5].ptr = 0;
                opts[6].ptr = 0;
            }
            break;
        }
        /* fall through */
    default:
        opts[4].ptr = 0;
        opts[5].ptr = 0;
        opts[6].ptr = 0;
        break;
    }
    BUF_GET(b);
    if (!b)
        return -39;
    if ((err = ngProto_UDP.usrreq(0, 12, b, 0, 0)) != 0) {
        BUF_FREE(b);
        return err;
    }
    b->rcvif = e->ifp;
    p = (NGboot *)b->data;
    memset(b->data, 0, b->len);
    switch (e->state) {
    case 6:
    case 7:
        if (bp)
            break;
        send = 1;
        if (e->f24)
            sin.addr = e->f24;
        else
            sin.addr = ANYADDR;
        g_8c527304 = 3;
        opts[1].ptr = 0;
        opts[3].ptr = &e->f28;
        if (e->state == 6) {
            e->state = 7;
            e->timeout = 10;
        }
        e->timer = e->timeout;
        p->f16 = e->f28;
        break;
    case 0:
        if (!bp) {
            send = 1;
            sin.addr = ANYADDR;
            g_8c527304 = 1;
            g_8c527306 = MIN_LEN(ifp, e);
            e->state = 1;
            if (e->flags & 2) {
                e->timer = ngDhcpcVar.retry;
            } else {
                e->timeout = 10;
                e->timer = e->timeout;
            }
        } else {
            BUF_FREE(b);
            return -26;
        }
        break;
    case 1:
        if (!bp) {
            if (e->timer)
                break;
            if ((e->flags & 2) && e->f28 && e->f24 && e->t3) {
                send = 1;
                sin.addr = ANYADDR;
                g_8c527304 = 3;
                opts[1].ptr = 0;
                opts[2].ptr = &e->f24;
                opts[3].ptr = &e->f28;
                g_8c527310 = ngBSwap32(e->t3);
                e->state = 2;
                e->timeout = 10;
                e->timer = e->timeout;
                p->f16 = e->f28;
            } else {
                send = 1;
                sin.addr = ANYADDR;
                g_8c527304 = 1;
                g_8c527306 = MIN_LEN(ifp, e);
                e->timer = e->timeout;
            }
        } else {
            if (g_8c527304 == 2) {
                if (!(e->flags & 2)) {
                    e->f28 = bp->f16;
                    e->f24 = g_8c527308;
                    send = 1;
                    sin.addr = ANYADDR;
                    g_8c527304 = 3;
                    opts[1].ptr = 0;
                    opts[3].ptr = &bp->f16;
                    e->state = 2;
                    e->timer = e->timeout = 10;
                    p->f16 = bp->f16;
                    p->f24 = bp->f24;
                    p->f20 = bp->f20;
                }
            }
        }
        break;
    case 2:
        if (!bp && !e->timer) {
            send = 1;
            sin.addr = e->f24;
            g_8c527304 = 3;
            opts[1].ptr = 0;
            opts[3].ptr = &e->f24;
            e->timer = e->timeout;
            p->f16 = e->f28;
        }
        break;
    case 3:
        opts[1].ptr = 0;
        if (!bp && !e->t1) {
            send = 1;
            sin.addr = e->f24;
            g_8c527304 = 3;
            e->state = 4;
            e->timeout = 10;
            e->timer = e->timeout;
            p->f16 = e->f28;
            p->f12 = e->f28;
        }
        break;
    case 4:
        if (!bp) {
            if (!e->t2) {
                send = 1;
                sin.addr = ANYADDR;
                e->state = 5;
                e->timeout = 10;
            } else if (!e->timer) {
                send = 1;
                sin.addr = e->f24;
            }
            if (send) {
                g_8c527304 = 3;
                opts[1].ptr = 0;
                opts[3].ptr = &e->f28;
                e->timer = e->timeout;
                p->f16 = e->f28;
                p->f12 = e->f28;
            }
        }
        break;
    case 5:
        if (!bp) {
            if (!e->t3) {
                g_8c52730c = 0;
                e->ifp->cntl(e->ifp, 1, 259, &g_8c52730c);
                send = 1;
                sin.addr = ANYADDR;
                g_8c527304 = 1;
                g_8c527306 = MIN_LEN(ifp, e);
                e->state = 1;
                e->timer = e->timeout = 10;
                if (e->notify)
                    e->notify(1, 0, e);
            } else if (!e->timer) {
                send = 1;
                sin.addr = ANYADDR;
                opts[1].ptr = 0;
                opts[3].ptr = &e->f24;
                e->timer = e->timeout;
            }
        }
        break;
    }
    if (send) {
        sin.port = ngBSwap16(67);
        if (sin.addr == ANYADDR) {
            b->flags |= 0x4000;
            b->rcvif = e->ifp;
        }
        tx.f21 = 1;
        tx.m = b;
        tx.xid = e->xid;
        tx.ifp = e->ifp;
        tx.opts = opts;
        tx.sin = &sin;
        tx.f20 = 0;
        if ((err = ngDhcpSendPacket(&tx)) != 0) {
            BUF_FREE(b);
            return err;
        }
    } else {
        BUF_FREE(b);
    }
    return 0;
}

NGdhcp *ngDhcpcFindClient(void *ifp)
{
    NGdhcp *e;

    if (!ifp)
        return 0;
    e = ngDhcpcVar.cur;
    if (e->ifp != ifp) {
        for (e = ngDhcpcVar.list; e; e = e->next) {
            if (e->ifp == ifp)
                break;
        }
    }
    return e;
}

typedef void (*NGfn)(void);

typedef struct {
    void *f0;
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

extern void dhcpcInit();

NGprotosw ngProto_DHCPC = {
    0, "DHCP", 0, 0, 8,
    (NGfn)dhcpcInit, (NGfn)dhcpcCntl, (NGfn)dhcpcTimer, (NGfn)dhcpcInput, 0, 0, 0
};
