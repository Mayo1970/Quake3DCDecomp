typedef struct NGifnet {
    int pad[23];
    int (*cntl)(struct NGifnet *, int, int, void *);
} NGifnet;

int ngIfSetAddr(NGifnet *netp, unsigned long addr, unsigned long mask)
{
    int err;
    err = netp->cntl(netp, 1, 259, &addr);
    if (!err && mask) {
        err = netp->cntl(netp, 1, 260, &mask);
    }
    return err;
}
