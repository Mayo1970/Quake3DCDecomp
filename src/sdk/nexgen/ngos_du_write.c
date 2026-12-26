extern void ngYield(void);
extern int ngIofDevWrite(void *a, void *b, int c, int d);

int ngDevioWrite(void *a, void *b, int c, int d)
{
    int err;
    ngYield();
    err = ngIofDevWrite(a, b, c, d);
    return err;
}
