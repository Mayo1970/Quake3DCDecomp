typedef unsigned long size_t;
extern void *memcpy(void *d, const void *s, size_t n);

typedef struct NGifnet {
    char pad[164];
    unsigned char hwaddr[8];
    int eif_irq;
    int eif_iobase;
    int eif_base;
    int eif_physbase;
} NGifnet;

extern int ngIfGenCntl(NGifnet *netp, int set, int opt, int *val);

int ngEtherCntl(NGifnet *netp, int set, int opt, int *val)
{
    if (set == 1) {
        switch (opt) {
        case 512:
            memcpy(netp->hwaddr, (void *)(long)*val, 6);
            break;
        case 515:
            netp->eif_irq = *val;
            break;
        case 516:
            netp->eif_iobase = *val;
            break;
        case 517:
            netp->eif_physbase = *val;
            netp->eif_base = netp->eif_physbase;
            break;
        default:
            return ngIfGenCntl(netp, set, opt, val);
        }
    } else if (set == 0) {
        switch (opt) {
        case 512:
            memcpy((void *)(long)*val, netp->hwaddr, 6);
            break;
        case 515:
            *val = netp->eif_irq;
            break;
        case 516:
            *val = netp->eif_iobase;
            break;
        case 517:
            *val = netp->eif_physbase;
            break;
        default:
            return ngIfGenCntl(netp, set, opt, val);
        }
    } else {
        return -26;
    }
    return 0;
}
