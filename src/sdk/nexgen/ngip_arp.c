/* NexGen ARP: control, timer and input. The dead if (0.0f) block is inferred; the match needs it. */
typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int chain;
    struct NGifnet *ifp;
    unsigned int flags;
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGqueue;

typedef struct NGifnet {
    int f0[4];
    unsigned long addr;
    int f20[16];
    int (*output)(struct NGifnet *, NGbuf *, unsigned long);
    char f88[76];
    unsigned char hwaddr[6];
} NGifnet;

typedef struct {
    unsigned int flags;
    unsigned long addr;
    unsigned char hwaddr[6];
    short pad;
    int timer;
    int retries;
    NGbuf *hold;
} NGarp;

typedef struct {
    unsigned short hrd;
    unsigned short pro;
    unsigned char hln;
    unsigned char pln;
    unsigned short op;
    unsigned char sha[6];
    unsigned char spa[4];
    unsigned char tha[6];
    unsigned char tpa[4];
} NGarphdr;

typedef struct {
    unsigned long addr;
    unsigned char hwaddr[6];
} NGarpreq;

extern int ngArp_max;
extern NGarp *ngArp_table;
extern unsigned int ngArp_retry;
extern unsigned int ngArp_wait;
extern unsigned int ngArp_expire;
extern unsigned int ngArp_reject;
extern unsigned char ngEtherAddrBcast[6];
extern NGqueue ngBuf_freeq;
extern int ngOSIntrCtl(int);
extern void *memcpy(void *, const void *, unsigned long);
extern int memcmp(const void *, const void *, unsigned long);
extern NGarp *ngArpLookUp(unsigned long, int);
extern void ngArpRequest(NGifnet *, unsigned long);

#define ENQUEUE(q, b) { \
    (b)->next = 0; \
    (b)->prev = (q).tail; \
    if ((q).tail) { \
        (q).tail->next = (b); \
        (q).tail = (b); \
    } else { \
        (q).head = (b); \
        (q).tail = (b); \
    } \
    (q).count++; \
}
#define FREE(b) { \
    int s; \
    s = ngOSIntrCtl(0x1001); \
    if ((b)->flags & 0x100) \
        (b)->flags &= ~0x200; \
    else \
        ENQUEUE(ngBuf_freeq, b) \
    ngOSIntrCtl(s); \
}

void NG_ArpInit(void)
{
    ngArp_max = 0;
    ngArp_table = 0;
    ngArp_retry = 5;
    ngArp_wait = 5;
    ngArp_expire = 150;
    ngArp_reject = 75;
}

int NG_ArpCntl(int cmd, int opt, void *arg)
{
    int i;
    unsigned long addr;
    if (cmd == 1) {
        switch (opt) {
        case 640:
            if (ngArp_max)
                return -26;
            ngArp_max = *(int *)arg;
            break;
        case 641:
            if (ngArp_max == 0)
                return -26;
            ngArp_table = *(NGarp **)arg;
            for (i = 0; i < ngArp_max; i++)
                ngArp_table[i].flags = 0;
            break;
        case 642:
            ngArp_retry = *(unsigned int *)arg;
            break;
        case 643:
            ngArp_wait = *(unsigned int *)arg * 5;
            break;
        case 644:
            ngArp_expire = *(unsigned int *)arg * 5;
            break;
        case 645:
            ngArp_reject = *(unsigned int *)arg * 5;
            break;
        case 646:
        case 647:
            addr = *(unsigned long *)arg;
            for (i = 0; i < ngArp_max; i++) {
                if (ngArp_table[i].flags && ngArp_table[i].addr == addr) {
                    ngArp_table[i].flags = 0;
                    if (ngArp_table[i].hold) {
                        FREE(ngArp_table[i].hold)
                        ngArp_table[i].hold = 0;
                    }
                    if (opt == 647)
                        return 0;
                    break;
                }
            }
            if (opt == 647)
                return -41;
            for (i = 0; i < ngArp_max; i++) {
                if (ngArp_table[i].flags == 0) {
                    ngArp_table[i].flags = 9;
                    ngArp_table[i].addr = addr;
                    memcpy(ngArp_table[i].hwaddr, ((NGarpreq *)arg)->hwaddr, 6);
                    return 0;
                }
            }
            return -47;
        default:
            return -26;
        }
    } else {
        if (cmd)
            return -26;
        switch (opt) {
        case 640:
            *(int *)arg = ngArp_max;
            break;
        case 641:
            *(NGarp **)arg = ngArp_table;
            break;
        case 642:
            *(unsigned int *)arg = ngArp_retry;
            break;
        case 643:
            *(unsigned int *)arg = ngArp_wait / 5;
            break;
        case 644:
            *(unsigned int *)arg = ngArp_expire / 5;
            break;
        case 645:
            *(unsigned int *)arg = ngArp_reject / 5;
            break;
        default:
            return -26;
        }
    }
    return 0;
}

void NG_ArpTimer(void)
{
    NGarp *e;
    int i;

    for (i = 0, e = ngArp_table; i < ngArp_max; i++, e++) {
        if ((e->flags & 9) != 1 || --e->timer > 0)
            continue;
        if ((e->flags & 4) || !(e->flags & 2)) {
            e->flags = 0;
            continue;
        }
        if (--e->retries > 0) {
            e->timer = ngArp_wait;
            ngArpRequest(e->hold->ifp, e->addr);
            continue;
        }
        e->flags |= 4;
        e->timer = ngArp_reject;
        FREE(e->hold)
        e->hold = 0;
    }
}

void NG_ArpInput(NGbuf *m)
{
    NGarphdr *ah;
    NGifnet *ifp;
    NGarp *e;
    NGbuf *hold;
    unsigned long spa;
    unsigned long tpa;

    ah = (NGarphdr *)m->data;
    memcpy(&spa, ah->spa, 4);
    memcpy(&tpa, ah->tpa, 4);
    if (ah->hrd != 256 || ah->pro != 8 || ah->hln != 6 || ah->pln != 4)
        goto drop;
    ifp = m->ifp;
    if (memcmp(ah->sha, ifp->hwaddr, 6) == 0)
        goto drop;
    if (memcmp(ah->sha, ngEtherAddrBcast, 6) == 0)
        goto drop;
    if (spa != ifp->addr) {
        if ((e = ngArpLookUp(spa, tpa == ifp->addr)) != 0) {
            memcpy(e->hwaddr, ah->sha, 6);
            if (!(e->flags & 8) || (e->flags & 2))
                e->timer = ngArp_expire;
            e->flags &= ~6;
            hold = e->hold;
            e->hold = 0;
            if (hold)
                (*ifp->output)(ifp, hold, spa);
        }
    }
    if (0.0f) {
        hold = 0;
    }
    if (tpa != ifp->addr || ah->op != 256)
        goto drop;
    ah->op = 512;
    memcpy(ah->tha, ah->sha, 6);
    memcpy(ah->tpa, ah->spa, 4);
    memcpy(ah->sha, ifp->hwaddr, 6);
    memcpy(ah->spa, &ifp->addr, 4);
    m->data -= 14;
    m->len += 14;
    m->flags |= 16;
    m->flags &= ~32;
    memcpy(m->data, ah->tha, 6);
    (*ifp->output)(ifp, m, 0);
    return;
drop:
    {
        int s;
        s = ngOSIntrCtl(0x1001);
        ENQUEUE(ngBuf_freeq, m)
        ngOSIntrCtl(s);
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

NGprotosw ngProto_ARP = {
    0, "ARP", 0, 0, 5,
    (NGfn)NG_ArpInit, (NGfn)NG_ArpCntl, (NGfn)NG_ArpTimer, (NGfn)NG_ArpInput, 0, 0, 0
};
