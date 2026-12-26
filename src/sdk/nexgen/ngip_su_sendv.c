extern void ngYield(void);
extern int ngSoSend(void *a, void *b, void *c, void *d, void *e);

int ngSockSendv(void *a, void *b, void *c, void *d, void *e)
{
    int err;
    ngYield();
    err = ngSoSend(a, b, c, d, e);
    return err;
}
