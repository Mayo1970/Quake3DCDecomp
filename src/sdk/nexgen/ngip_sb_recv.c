typedef struct {
    void *base;
    int len;
} NGiovec;

extern int ngGlobalErrno;
extern void *ngFdGetPtr(int, int);
extern int ngSockRecvv(void *, NGiovec *, int, int *, void *);

int recvfrom(int s, void *buf, int len, int flags, void *from, unsigned int *fromlen)
{
    void *so;
    NGiovec iov;
    int r;

    so = ngFdGetPtr(s, 1);
    if (so == 0) {
        ngGlobalErrno = -9;
        return -1;
    }
    if (from && *fromlen < 16) {
        ngGlobalErrno = -26;
        return -1;
    }
    iov.base = buf;
    iov.len = len;
    if (from) {
        *fromlen = 16;
    }
    r = ngSockRecvv(so, &iov, 1, &flags, from);
    if (r < 0) {
        ngGlobalErrno = r;
        return -1;
    }
    return r;
}
