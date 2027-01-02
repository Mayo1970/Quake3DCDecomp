typedef struct NGdhcpopt {
    unsigned char code;
    unsigned char pad[3];
    void *val;
} NGdhcpopt;

typedef struct NGdhcpent {
    unsigned char pad0[4];
    unsigned char state;
    unsigned char flags;
    unsigned char pad1[6];
    unsigned long xid;
    int pad2;
    int retries;
    unsigned long server;
    unsigned long addr;
    unsigned long t1;
    unsigned long t2;
    unsigned long lease;
    unsigned long reqserver;
    unsigned long reqt1;
    unsigned long reqt2;
    unsigned long reqlease;
    int pad4[3];
    NGdhcpopt *opts;
    int nopts;
} NGdhcpent;

typedef struct NGrand {
    unsigned long seed;
    unsigned long clients;
    unsigned long clientCur;
    unsigned long timerSelecting;
} NGrand;

extern NGrand ngDhcpcVar;
NGdhcpent *ngDhcpcFindClient(int);
unsigned long ngRandom(NGrand *);
int ngDhcpcStateMachine(NGdhcpent *, int);

int ngDhcpcStart(int id)
{
    NGdhcpent *ep;
    int i;
    int err;

    if ((ep = ngDhcpcFindClient(id)) == 0) {
        return -41;
    }
    if (!(ep->flags & 1)) {
        return -26;
    }
    ep->xid = ngRandom(&ngDhcpcVar);
    if (ep->addr) {
        ep->state = 6;
    } else {
        ep->state = 0;
    }
    ep->retries = 10;
    ep->nopts = 0;
    if (ep->opts) {
        for (i = 0; ep->opts[i].code != 255; i++) {
            if (ep->opts[i].val) {
                ep->nopts++;
            }
        }
    }
    if (ep->reqserver) {
        ep->server = ep->reqserver;
    } else {
        ep->server = 0;
    }
    if (ep->reqlease) {
        ep->lease = ep->reqlease;
    } else {
        ep->lease = 0;
    }
    if (ep->reqt1) {
        ep->t1 = ep->reqt1;
    } else {
        ep->t1 = 0;
    }
    if (ep->reqt2) {
        ep->t2 = ep->reqt2;
    } else {
        ep->t2 = 0;
    }
    if (ep->lease && ep->t1 && ep->t2 && ep->t1 < 1000 && ep->t2 < 1000 && ep->t1 < ep->t2) {
        ep->t1 = ep->lease * ep->t1 / 1000;
        ep->t2 = ep->lease * ep->t2 / 1000;
    } else {
        ep->t1 = 0;
        ep->t2 = 0;
    }
    ep->flags &= 6;
    err = ngDhcpcStateMachine(ep, 0);
    return err;
}
