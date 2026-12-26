typedef struct NGsock NGsock;

typedef struct {
    int pad[11];
    int (*usrreq)(NGsock *so, int req, void *m, void *addr, void *ctl);
} NGproto;

struct NGsock {
    int pad0[3];
    int options;
    int state;
    int pad20[3];
    NGsock *head;
    NGsock *q0;
    int q0len;
    NGsock *q;
    int qlen;
    char pad52[64];
    NGproto *proto;
};

extern void ngYield(void);
extern void ngSoFree(NGsock *so);

int ngSockClose(NGsock *so)
{
    NGsock *so2;
    ngYield();
    if (so->options & 2) {
        while (so->q0) {
            so2 = so->q0;
            so->q0 = so2->q0;
            so->q0len--;
            so2->head = 0;
            so2->q0 = 0;
            so2->proto->usrreq(so2, 1, 0, 0, 0);
        }
        while (so->q) {
            so2 = so->q;
            so->q = so2->q;
            so->qlen--;
            so2->head = 0;
            so2->q = 0;
            so2->proto->usrreq(so2, 1, 0, 0, 0);
        }
    }
    so->proto->usrreq(so, 5, 0, 0, 0);
    if (!(so->state & 0x200)) {
        ngSoFree(so);
    }
    return 0;
}
