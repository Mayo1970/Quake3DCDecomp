typedef struct NGproto {
    int pad[11];
    int (*pr_user_req)(void *, int, void *, void *, void *);
} NGproto;

typedef struct NGsock {
    int pad0[4];
    int so_state;
    int pad1[10];
    int so_error;
    int pad2[13];
    NGproto *so_proto;
} NGsock;

extern int ngGlobalErrno;
void ngYield(void);
NGsock *ngFdGetPtr(int, int);

int connect(int sock, void *addr, unsigned int addrlen)
{
    NGsock *so;
    int err;

    ngYield();
    if ((so = ngFdGetPtr(sock, 1)) == 0) {
        ngGlobalErrno = -9;
        goto fail;
    }
    if (addrlen < 16) {
        ngGlobalErrno = -26;
        goto fail;
    }
    err = so->so_proto->pr_user_req(so, 4, 0, 0, addr);
    if (!err && (so->so_state & 0x22) == 2) {
        err = -24;
    }
    if (err) {
        ngGlobalErrno = err;
        goto fail;
    }
    while (!(so->so_state & 0x20) && !so->so_error) {
        ngYield();
    }
    if (so->so_error) {
        ngGlobalErrno = so->so_error;
        so->so_error = 0;
        goto fail;
    }
    return 0;
fail:
    return -1;
}
