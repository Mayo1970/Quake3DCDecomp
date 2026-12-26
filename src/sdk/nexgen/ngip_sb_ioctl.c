typedef struct NGsock NGsock;

extern int ngGlobalErrno;
NGsock *ngFdGetPtr(int, int);
int ngSockSetOption(NGsock *, int, int, void *, int);
int ngSockGetOption(NGsock *, int, int, void *, int *);

int ioctlsocket(int sock, unsigned long request, void *arg)
{
    NGsock *so;
    int err;
    int len;

    so = ngFdGetPtr(sock, 1);
    if (so == 0) {
        ngGlobalErrno = -9;
        return -1;
    }
    len = 4;
    switch (request) {
    case 0x8004667e:
        err = ngSockSetOption(so, 0xffff, 0x1f01, arg, len);
        break;
    case 0x4004667f:
        err = ngSockGetOption(so, 0xffff, 0x1f02, arg, &len);
        break;
    case 0x40047307:
        err = ngSockGetOption(so, 0xffff, 0x1f03, arg, &len);
        break;
    default:
        err = -26;
        break;
    }
    if (err) {
        ngGlobalErrno = err;
        return -1;
    }
    return 0;
}
