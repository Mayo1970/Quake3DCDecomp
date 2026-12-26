void ngYield(void);
int ngIofDevIoctl(int, int, int, int, int);
int ngDevioIoctl(int a, int b, int c, int d, int e)
{
    int err;
    ngYield();
    err = ngIofDevIoctl(a, b, c, d, e);
    return err;
}
