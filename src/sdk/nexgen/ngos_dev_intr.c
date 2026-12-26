typedef struct NGiocb {
    struct NGiocb *next;
    struct NGiocb *prev;
    int pad[3];
    int flags;
    int pad2[2];
    void (*upcall)(struct NGiocb *iocb, void *arg, int ev);
    void *upcall_arg;
} NGiocb;

typedef struct NGdev {
    char pad[176];
    NGiocb iocbq;
} NGdev;

void ngDevioIntr(NGdev *dev, int flags)
{
    NGiocb *iocb;
    int rd;
    int wr;
    int ev;
    rd = flags & 2;
    ev = 0;
    if (rd) {
        ev = 1;
    }
    wr = flags & 4;
    if (wr) {
        ev |= 2;
    }
    if (flags & 8) {
        ev |= 4;
    }
    iocb = dev->iocbq.prev;
    for (; iocb != &dev->iocbq; iocb = iocb->prev) {
        if (iocb->upcall) {
            iocb->upcall(iocb, iocb->upcall_arg, ev);
        } else {
            if (rd) {
                iocb->flags &= ~1;
            }
            if (wr) {
                iocb->flags &= ~2;
            }
        }
    }
}
