typedef struct NGproto {
    struct NGproto *next;
    int f4;
    int type;
    int f12[8];
    int (*usrreq)(void *, int, void *, int, void *);
} NGproto;

typedef struct {
    int f0[29];
    NGproto *proto;
} NGsock;

extern int ngGlobalErrno;
extern NGproto *ngProtoList;
extern NGsock *ngSoAlloc(int);
extern void ngSoFree(NGsock *);
extern int ngFdAlloc(NGsock *);
extern void ngFdFree(int);

int socket(int domain, int type, int protocol)
{
    NGproto *pr;
    NGsock *so;
    int fd;
    int err;

    if (domain != 2) {
        ngGlobalErrno = -60;
        return -1;
    }
    for (pr = ngProtoList; pr; pr = pr->next) {
        if (pr->type == type)
            break;
    }
    if (pr == 0) {
        ngGlobalErrno = -60;
        return -1;
    }
    so = ngSoAlloc(0);
    if (so == 0) {
        ngGlobalErrno = -31;
        return -1;
    }
    if ((fd = ngFdAlloc(so)) == -1) {
        ngGlobalErrno = -31;
        return -1;
    }
    so->proto = pr;
    err = (*so->proto->usrreq)(so, 2, 0, protocol, 0);
    if (err) {
        ngFdFree(fd);
        ngSoFree(so);
        ngGlobalErrno = err;
        return -1;
    }
    return fd;
}
