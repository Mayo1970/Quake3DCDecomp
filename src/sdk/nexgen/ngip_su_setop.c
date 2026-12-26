extern int ngSoOption(void *a, void *b, int flags, void *d, void *e);

int ngSockSetOption(void *a, void *b, int flags, void *d, void *e)
{
    int err;

    err = ngSoOption(a, *&b, *&flags | 0x8000, d, &e);
    return err;
}
