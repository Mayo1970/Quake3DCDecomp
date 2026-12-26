extern int ngSoOption(void *a, void *b, void *c, void *d, void *e);

int ngSockGetOption(void *a, void *b, void *c, void *d, void *e)
{
    int err;
    void *p;
    void *q;

    p = b;
    q = c;
    err = ngSoOption(a, p, q, d, e);
    return err;
}
