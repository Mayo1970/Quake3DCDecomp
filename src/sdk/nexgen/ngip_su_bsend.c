typedef struct NGsock NGsock;

typedef struct {
    int pad[11];
    int (*usrreq)(NGsock *so, int req, void *m, void *addr, void *ctl);
} NGproto;

struct NGsock {
    char pad[116];
    NGproto *proto;
};

extern void ngYield(void);

int ngSockBufSend(NGsock *so, void *m, int flags, void *ctl)
{
    int err;
    ngYield();
    if (flags & 4) {
        return -26;
    }
    err = so->proto->usrreq(so, 11, m, 0, ctl);
    return err;
}
