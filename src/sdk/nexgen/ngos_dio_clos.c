typedef struct NGdev NGdev;

typedef struct NGiocb {
    struct NGiocb *next;
    struct NGiocb *prev;
    int pad;
    NGdev *dev;
} NGiocb;

struct NGdev {
    int pad[4];
    int flags;
    char pad20[56];
    int (*ioctl)(NGdev *dev, int set, int opt, void *val);
    char pad80[96];
    NGiocb iocbq;
};

extern void ngDevcbFree(NGiocb *iocb);

int ngIofDevClose(NGiocb *iocb)
{
    NGdev *dev;
    int val;
    dev = iocb->dev;
    iocb->prev->next = iocb->next;
    iocb->next->prev = iocb->prev;
    iocb->next = iocb;
    iocb->prev = iocb;
    ngDevcbFree(iocb);
    if (dev->iocbq.prev == &dev->iocbq && !(dev->flags & 0x2000)) {
        dev->ioctl(dev, 0, 2, &val);
        val &= ~1;
        dev->ioctl(dev, 1, 2, &val);
    }
    return 0;
}
