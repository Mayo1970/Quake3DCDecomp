typedef struct NGifnet {
    int pad[19];
    int (*start)(struct NGifnet *);
} NGifnet;

int ngIfOpen(NGifnet *netp)
{
    int err;
    err = netp->start(netp);
    return err;
}
