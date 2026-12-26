extern int ngGlobalErrno;
extern void *ngFdGetPtr(int, int);
extern void ngFdFree(int);
extern int ngSockClose(void *);

int closesocket(int s)
{
    void *so;

    if ((so = ngFdGetPtr(s, 1)) == 0) {
        ngGlobalErrno = -9;
        return -1;
    }
    ngFdFree(s);
    ngSockClose(so);
    return 0;
}
