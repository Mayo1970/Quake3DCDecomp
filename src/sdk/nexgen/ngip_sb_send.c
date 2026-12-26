typedef struct {
    void *base;
    int len;
} NGiovec;

extern int ngGlobalErrno;
extern void *ngFdGetPtr(int, int);
extern int ngSockSendv(void *, NGiovec *, int, int, void *);

int sendto(int s, void *buf, int len, int flags, void *to, unsigned int tolen)
{
    void *so;
    NGiovec iov;
    int r;

    so = ngFdGetPtr(s, 1);
    if (so == 0) {
        ngGlobalErrno = -9;
        return -1;
    }
    if (to && tolen < 16) {
        ngGlobalErrno = -26;
        return -1;
    }
    iov.base = buf;
    iov.len = len;
    r = ngSockSendv(so, &iov, 1, flags, to);
    if (r < 0) {
        ngGlobalErrno = r;
        return -1;
    }
    return r;
}
