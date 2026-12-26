extern void ngYield(void);
extern int ngIofDevRead(void *a, void *b, int c, int d);

int ngDevioRead(void *a, void *b, int c, int d)
{
    int err;
    ngYield();
    err = ngIofDevRead(a, b, c, d);
    return err;
}
