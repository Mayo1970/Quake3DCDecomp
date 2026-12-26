typedef struct NGifnet {
    int pad[23];
    int (*cntl)(struct NGifnet *, int, int, void *);
} NGifnet;

int ngIfGetOption(NGifnet *netp, int opt, void *arg)
{
    int err;
    err = netp->cntl(netp, 0, opt, arg);
    return err;
}
