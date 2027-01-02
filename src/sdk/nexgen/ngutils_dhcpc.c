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
    unsigned long ciaddr;
    unsigned long yiaddr;
    unsigned long siaddr;
    unsigned long giaddr;
} NGboot;

typedef struct NGifnet {
    int pad0[13];
    long if_mtu;
    int pad56[9];
    int (*cntl)(struct NGifnet *, int, int, void *);
} NGifnet;

typedef struct NGtx {
    NGsin *sin;
    NGbuf *m;
    NGifnet *ifp;
    NGtagd *opts;
    unsigned long xid;
    unsigned char noopts;
    unsigned char op;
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
    unsigned long dc_saddr;
    unsigned long dc_caddr;
    unsigned long t1;
    unsigned long t2;
    unsigned long t3;
    int dc_app_saddr;
    int dc_app_T1;
    int dc_app_T2;
    int dc_app_lease;
    void *dc_app_cid;
    int dc_app_cidlen;
    unsigned long *reqlist;
    NGtagd *tags;
    int dc_optcount;
    int dc_optflags;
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

extern unsigned char dhcpcOptMsgType;
extern unsigned short dhcpcOptMaxMsgSize;
extern unsigned long dhcpcOptServerId;
extern unsigned long dhcpcOptRequestedAddr;
extern unsigned long dhcpcOptLeaseTime;
extern unsigned long dhcpcOptRenewalTime;
extern unsigned long dhcpcOptRebindTime;
/* A list of option tags, declared as one byte because an array type changes SHC's register choice */
extern unsigned char dhcpcOptParamList;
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
    ngBSwap16(ngBufDataMax < (unsigned long)(ifp = (e)->ifp)->if_mtu ? ngBufDataMax : (unsigned long)ifp->if_mtu)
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
            e->dc_app_saddr = *arg;
            return 0;
        case 1287:
            e->dc_caddr = *arg;
            return 0;
        case 1296:
            e->dc_app_lease = *arg * 5;
            return 0;
        case 1298:
            e->tags = *(NGtagd **)arg;
            return 0;
        case 1288:
            e->dc_app_T1 = *arg;
            return 0;
        case 1289:
            e->dc_app_T2 = *arg;
            return 0;
        case 1297:
            e->reqlist = *(unsigned long **)arg;
            return 0;
        case 1301:
            e->dc_app_cid = *(void **)arg;
            return 0;
        case 1302:
            e->dc_app_cidlen = *arg;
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
        {53, 1, &dhcpcOptMsgType},
        {57, 2, &dhcpcOptMaxMsgSize},
        {54, 4, &dhcpcOptServerId},
        {50, 4, &dhcpcOptRequestedAddr},
        {51, 4, &dhcpcOptLeaseTime},
        {58, 4, &dhcpcOptRenewalTime},
        {59, 4, &dhcpcOptRebindTime},
        {61, 0, 0},
        {55, 0, &dhcpcOptParamList},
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
        old = e->dc_optflags;
        dhcpcOptLeaseTime = 0;
        dhcpcOptRebindTime = 0;
        dhcpcOptRenewalTime = 0;
        err = ngDhcpParsePacket(m, opts, e->tags, &e->dc_optflags);
        if (err)
            return err;
        if ((dhcpcOptMsgType == 6 || dhcpcOptMsgType == 5) && dhcpcOptServerId != e->dc_saddr)
            return -26;
        switch (dhcpcOptMsgType) {
        case 5:
            switch (e->state) {
            case 7:
            case 2:
            case 5:
            case 4:
                e->dc_caddr = bp->yiaddr;
                if (dhcpcOptRenewalTime)
                    e->t1 = ngBSwap32(dhcpcOptRenewalTime) * 5;
                else
                    e->t1 = ngBSwap32(dhcpcOptLeaseTime) * 5 / 2;
                if (dhcpcOptRebindTime)
                    e->t2 = ngBSwap32(dhcpcOptRebindTime) * 5;
                else
                    e->t2 = ngBSwap32(dhcpcOptLeaseTime) * 35 / 8;
                if (e->t1)
                    e->t1--;
                e->t2 -= e->t1;
                e->t3 = ngBSwap32(dhcpcOptLeaseTime) * 5 - e->t1 - e->t2;
                e->timer = e->timeout = 10;
                err = e->ifp->cntl(e->ifp, 1, 259, &bp->yiaddr);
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
                    old = e->dc_optflags & (e->dc_optflags ^ old);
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
                if (e->dc_optflags == (1 << e->dc_optcount) - 1)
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
                e->dc_saddr = 0;
                e->t3 = 0;
                e->t1 = 0;
                e->t2 = 0;
                e->dc_optflags = 0;
                dhcpcOptRequestedAddr = 0;
                err = e->ifp->cntl(e->ifp, 1, 259, &dhcpcOptRequestedAddr);
                if (e->notify && (e->state == 2 || e->state == 5 || e->state == 4))
                    e->notify(1, 0, e);
                return err;
            }
            break;
        case 2:
            if (e->state == 1 && (e->flags & 2) && e->dc_saddr != dhcpcOptServerId &&
                e->t3 < dhcpcOptLeaseTime) {
                e->dc_caddr = bp->yiaddr;
                e->dc_saddr = dhcpcOptServerId;
                e->t3 = ngBSwap32(dhcpcOptLeaseTime);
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
                    (&dhcpcOptParamList)[n++] = e->tags[i].tag;
            }
            break;
        case 3:
        case 5:
            if (e->dc_optflags != (1 << e->dc_optcount) - 1) {
                for (; e->tags[i].tag != 255; i++) {
                    if (e->tags[i].ptr && !(e->dc_optflags & (1 << i)))
                        (&dhcpcOptParamList)[n++] = e->tags[i].tag;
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
    if (e->dc_app_cid && e->dc_app_cidlen) {
        opts[7].ptr = e->dc_app_cid;
        opts[7].len = e->dc_app_cidlen;
    }
    switch (e->state) {
    case 0:
    case 1:
    case 6:
        if (e->t3) {
            dhcpcOptLeaseTime = ngBSwap32(e->t3 / 5);
            if (e->t1 && e->t2) {
                dhcpcOptRenewalTime = ngBSwap32(e->t1 / 5);
                dhcpcOptRebindTime = ngBSwap32(e->t2 / 5);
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
        if (e->dc_saddr)
            sin.addr = e->dc_saddr;
        else
            sin.addr = ANYADDR;
        dhcpcOptMsgType = 3;
        opts[1].ptr = 0;
        opts[3].ptr = &e->dc_caddr;
        if (e->state == 6) {
            e->state = 7;
            e->timeout = 10;
        }
        e->timer = e->timeout;
        p->yiaddr = e->dc_caddr;
        break;
    case 0:
        if (!bp) {
            send = 1;
            sin.addr = ANYADDR;
            dhcpcOptMsgType = 1;
            dhcpcOptMaxMsgSize = MIN_LEN(ifp, e);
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
            if ((e->flags & 2) && e->dc_caddr && e->dc_saddr && e->t3) {
                send = 1;
                sin.addr = ANYADDR;
                dhcpcOptMsgType = 3;
                opts[1].ptr = 0;
                opts[2].ptr = &e->dc_saddr;
                opts[3].ptr = &e->dc_caddr;
                dhcpcOptLeaseTime = ngBSwap32(e->t3);
                e->state = 2;
                e->timeout = 10;
                e->timer = e->timeout;
                p->yiaddr = e->dc_caddr;
            } else {
                send = 1;
                sin.addr = ANYADDR;
                dhcpcOptMsgType = 1;
                dhcpcOptMaxMsgSize = MIN_LEN(ifp, e);
                e->timer = e->timeout;
            }
        } else {
            if (dhcpcOptMsgType == 2) {
                if (!(e->flags & 2)) {
                    e->dc_caddr = bp->yiaddr;
                    e->dc_saddr = dhcpcOptServerId;
                    send = 1;
                    sin.addr = ANYADDR;
                    dhcpcOptMsgType = 3;
                    opts[1].ptr = 0;
                    opts[3].ptr = &bp->yiaddr;
                    e->state = 2;
                    e->timer = e->timeout = 10;
                    p->yiaddr = bp->yiaddr;
                    p->giaddr = bp->giaddr;
                    p->siaddr = bp->siaddr;
                }
            }
        }
        break;
    case 2:
        if (!bp && !e->timer) {
            send = 1;
            sin.addr = e->dc_saddr;
            dhcpcOptMsgType = 3;
            opts[1].ptr = 0;
            opts[3].ptr = &e->dc_saddr;
            e->timer = e->timeout;
            p->yiaddr = e->dc_caddr;
        }
        break;
    case 3:
        opts[1].ptr = 0;
        if (!bp && !e->t1) {
            send = 1;
            sin.addr = e->dc_saddr;
            dhcpcOptMsgType = 3;
            e->state = 4;
            e->timeout = 10;
            e->timer = e->timeout;
            p->yiaddr = e->dc_caddr;
            p->ciaddr = e->dc_caddr;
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
                sin.addr = e->dc_saddr;
            }
            if (send) {
                dhcpcOptMsgType = 3;
                opts[1].ptr = 0;
                opts[3].ptr = &e->dc_caddr;
                e->timer = e->timeout;
                p->yiaddr = e->dc_caddr;
                p->ciaddr = e->dc_caddr;
            }
        }
        break;
    case 5:
        if (!bp) {
            if (!e->t3) {
                dhcpcOptRequestedAddr = 0;
                e->ifp->cntl(e->ifp, 1, 259, &dhcpcOptRequestedAddr);
                send = 1;
                sin.addr = ANYADDR;
                dhcpcOptMsgType = 1;
                dhcpcOptMaxMsgSize = MIN_LEN(ifp, e);
                e->state = 1;
                e->timer = e->timeout = 10;
                if (e->notify)
                    e->notify(1, 0, e);
            } else if (!e->timer) {
                send = 1;
                sin.addr = ANYADDR;
                opts[1].ptr = 0;
                opts[3].ptr = &e->dc_saddr;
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
        tx.op = 1;
        tx.m = b;
        tx.xid = e->xid;
        tx.ifp = e->ifp;
        tx.opts = opts;
        tx.sin = &sin;
        tx.noopts = 0;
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

extern void dhcpcInit();

NGprotosw ngProto_DHCPC = {
    0, "DHCP", 0, 0, 8,
    (NGfn)dhcpcInit, (NGfn)dhcpcCntl, (NGfn)dhcpcTimer, (NGfn)dhcpcInput, 0, 0, 0
};
