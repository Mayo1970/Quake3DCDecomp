extern int ngGlobalErrno;
extern void *ngFdGetPtr(int, int);
extern int ngSockGetOption(void *, int, int, int *, int *);
extern int ngSockSetOption(void *, int, int, int *, int);

int fcntlsocket(int s, int cmd, ...)
{
    void *so;
    int err;
    int val;
    int len;

    so = ngFdGetPtr(s, 1);
    if (so == 0) {
        ngGlobalErrno = -9;
        return -1;
    }
    if (cmd == 3) {
        len = 4;
        err = ngSockGetOption(so, 0xffff, 0x1f01, &val, &len);
        if (err) {
            ngGlobalErrno = err;
            return -1;
        }
        if (val == 0)
            return 0;
        return 4;
    } else if (cmd == 4) {
        val = *(int *)((char *)&cmd + 4) & 4;
        err = ngSockSetOption(so, 0xffff, 0x1f01, &val, 4);
        if (err) {
            ngGlobalErrno = err;
            return -1;
        }
        return 0;
    }
    ngGlobalErrno = -26;
    return -1;
}
