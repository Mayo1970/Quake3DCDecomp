/* NexGen IP init, options and fragment timer. */
typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGqueue;

typedef struct NGfrag {
    NGbuf *prev;
    NGbuf *next;
    int ttl;
    int pad[5];
} NGfrag;

typedef struct {
    int rt_ifnetp;
    int used;
    unsigned long addr;
    int rt_subnetmask;
} NGroute;

extern int ngIp_ttl;
extern int ngIp_tos;
extern int ngIp_flags;
extern int ngIp_frag_timeo;
extern int ngIp_route_max;
extern NGroute *ngIp_route_table;
extern int nexgenIpRouteDefault;
extern NGfrag nexgenIpFragQueue[4];
extern NGqueue ngBuf_freeq;
extern int ngOSIntrCtl(int);
extern void ngIpRouteUpdate(void);
extern void *memset(void *, int, unsigned long);

void NG_IpInit(void)
{
    int i;

    ngIp_ttl = 64;
    ngIp_tos = 0;
    ngIp_flags = 8;
    ngIp_route_max = 0;
    nexgenIpRouteDefault = 0;
    ngIp_frag_timeo = 300;
    for (i = 0; i < 4; i++)
        nexgenIpFragQueue[i].ttl = 0;
}

int NG_IpCntl(int cmd, int opt, void *arg)
{
    int i;
    NGroute *ent;

    if (cmd == 1) {
        switch (opt) {
        default:
            return -26;
        case 1024:
            ngIp_ttl = *(int *)arg;
            return 0;
        case 1025:
            ngIp_tos = *(int *)arg;
            return 0;
        case 1153:
        case 1154:
        case 1156:
        case 1160:
            if (*(int *)arg) {
                ngIp_flags |= opt & 0x7f;
            } else {
                ngIp_flags &= ~(opt & 0x7f);
            }
            return 0;
        case 1028:
            nexgenIpRouteDefault = *(int *)arg;
            ngIpRouteUpdate();
            return 0;
        case 1029:
            if (ngIp_route_max) {
                return -26;
            }
            ngIp_route_max = *(int *)arg;
            return 0;
        case 1030:
            if (ngIp_route_max == 0) {
                return -26;
            }
            ngIp_route_table = *(NGroute **)arg;
            memset(ngIp_route_table, 0, ngIp_route_max * sizeof(NGroute));
            return 0;
        case 1031:
        case 1032:
            if (ngIp_route_max == 0 || ngIp_route_table == 0) {
                return -26;
            }
            if (opt == 1031) {
                ent = 0;
                for (i = 0; i < ngIp_route_max; i++) {
                    if (ngIp_route_table[i].addr == ((NGroute *)arg)->addr) {
                        ent = &ngIp_route_table[i];
                        break;
                    }
                }
                if (ent == 0) {
                    for (i = 0; i < ngIp_route_max; i++) {
                        if (ngIp_route_table[i].used == 0) {
                            ent = &ngIp_route_table[i];
                            break;
                        }
                    }
                    if (ent == 0) {
                        return -47;
                    }
                }
                ent->used = ((NGroute *)arg)->used;
                ent->addr = ((NGroute *)arg)->addr;
                ent->rt_subnetmask = ((NGroute *)arg)->rt_subnetmask;
                ngIpRouteUpdate();
                break;
            } else {
                for (i = 0; i < ngIp_route_max; i++) {
                    if (ngIp_route_table[i].addr == *(unsigned long *)arg) {
                        ngIp_route_table[i].used = 0;
                        break;
                    }
                }
            }
            break;
        }
        return 0;
    }
    return -26;
}

void NG_IpTimer(void)
{
    int i;
    NGbuf *m;

    for (i = 0; i < 4; i++) {
        if (nexgenIpFragQueue[i].ttl && --nexgenIpFragQueue[i].ttl == 0) {
            for (;;) {
                if (nexgenIpFragQueue[i].next == (NGbuf *)&nexgenIpFragQueue[i]) {
                    m = 0;
                } else {
                    m = nexgenIpFragQueue[i].next;
                    nexgenIpFragQueue[i].next = m->next;
                    m->next->prev = (NGbuf *)&nexgenIpFragQueue[i];
                    m->prev = m;
                    m->next = m;
                }
                if (m == 0) {
                    break;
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
            nexgenIpFragQueue[i].ttl = 0;
        }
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

extern void NG_IpInput();

NGprotosw *ngIpProtoTable[3] = {0, 0, 0};
NGprotosw ngProto_IP = {
    0, "IP", 0, 0, 1,
    (NGfn)NG_IpInit, (NGfn)NG_IpCntl, (NGfn)NG_IpTimer, (NGfn)NG_IpInput, 0, 0, 0
};
