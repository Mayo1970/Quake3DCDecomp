extern void ngYield(void);
extern int ngSoRecv(void *a, void *b, void *c, void *d, void *e);

int ngSockRecvv(void *a, void *b, void *c, void *d, void *e)
{
    int err;
    ngYield();
    err = ngSoRecv(a, b, c, d, e);
    return err;
}
