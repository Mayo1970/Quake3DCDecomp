typedef struct NGproto {
    int f0[11];
    int (*usrreq)(void *, int, void *, void *, void *);
} NGproto;

typedef struct {
    int f0[29];
    NGproto *proto;
} NGsock;

extern int ngGlobalErrno;
extern NGsock *ngFdGetPtr(int, int);

int bind(int s, void *addr, unsigned int addrlen)
{
    NGsock *so;
    int err;

    if ((so = ngFdGetPtr(s, 1)) == 0) {
        ngGlobalErrno = -9;
        return -1;
    }
    if (addrlen < 16)
        err = -26;
    else
        err = so->proto->usrreq(so, 3, 0, 0, addr);
    if (err) {
        ngGlobalErrno = err;
        return -1;
    }
    return 0;
}
