int ngIofDevOpen(int, int, int, ...);
int ngDevioOpen(int a, int b, int c)
{
    int err;
    err = ngIofDevOpen(c, a, b);
    return err;
}
