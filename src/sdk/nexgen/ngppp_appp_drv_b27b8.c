typedef struct NGdevif NGdevif;

typedef struct NGpppdev {
    unsigned char pad0[440];
    NGdevif *dev;
    void *iocb;
    unsigned long flags;
} NGpppdev;

int ngPppifCntl(NGpppdev *, int, int, int *);

int NG_ApppCntl(NGpppdev *p, int set, int opt, int *val)
{
    if (set == 1) {
        switch (opt) {
        case 0x300:
            p->dev = (NGdevif *)(long)*val;
            break;
        case 0x306:
            if (*val) {
                p->flags |= 16;
            } else {
                p->flags &= ~16;
            }
            break;
        default:
            return ngPppifCntl(p, set, opt, val);
        }
    } else if (set == 0) {
        switch (opt) {
        case 0x300:
            *val = (int)(long)p->dev;
            break;
        case 0x306:
            *val = (p->flags & 16) ? 1 : 0;
            break;
        default:
            return ngPppifCntl(p, set, opt, val);
        }
    } else {
        return -26;
    }
    return 0;
}
