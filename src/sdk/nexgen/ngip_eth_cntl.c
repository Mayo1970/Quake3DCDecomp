typedef unsigned long size_t;
extern void *memcpy(void *d, const void *s, size_t n);

typedef struct NGifnet {
    char pad[164];
    unsigned char hwaddr[8];
    int f172;
    int f176;
    int f180;
    int f184;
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
            netp->f172 = *val;
            break;
        case 516:
            netp->f176 = *val;
            break;
        case 517:
            netp->f184 = *val;
            netp->f180 = netp->f184;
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
            *val = netp->f172;
            break;
        case 516:
            *val = netp->f176;
            break;
        case 517:
            *val = netp->f184;
            break;
        default:
            return ngIfGenCntl(netp, set, opt, val);
        }
    } else {
        return -26;
    }
    return 0;
}
