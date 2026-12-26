typedef struct {
    int want;
    unsigned short mru;
    unsigned short pad;
    unsigned long accm;
} NGlcpo;

typedef struct {
    int want;
} NGipcpo;

typedef struct {
    int pad0[43];
    int flags;
    int pad176[11];
    int f220;
    int f224;
    int f228;
    int f232;
    int pad236;
    int f240;
    int f244;
    int pad248[3];
    int f260;
    int pad264[13];
    NGlcpo lcp;
    int pad328;
    unsigned short hismru;
    unsigned short pad334;
    unsigned long hisaccm;
    int pad340[10];
    int f380;
    int f384;
    int f388;
    int f392;
    NGipcpo ipcp;
    int pad400[4];
    int f416;
    char f420;
    char pad421[7];
    int f428;
    int f432;
    int f436;
} NGppp;

extern unsigned long ngBufDataMax;
extern int ngIfGenCntl(NGppp *u, int set, int opt, int *val);

int ngPppifCntl(NGppp *u, int set, int opt, int *val)
{
    NGipcpo *io;
    NGlcpo *lo;
    unsigned long x;

    lo = &u->lcp;
    io = &u->ipcp;
    if (set == 1) {
        switch (opt) {
        case 770:
            if (*val) {
                u->flags |= 1;
            } else {
                u->flags &= ~1;
            }
            break;
        case 771:
            if (*val) {
                u->flags |= 2;
            } else {
                u->flags &= ~2;
            }
            break;
        case 772:
            if (*val) {
                u->flags |= 4;
            } else {
                u->flags &= ~4;
            }
            break;
        case 775:
            u->f220 = *val;
            break;
        case 776:
            u->f224 = *val;
            break;
        case 777:
            u->f228 = *val;
            break;
        case 784:
            u->f232 = *val;
            break;
        case 800:
            if (*val) {
                lo->want |= 0x100;
            } else {
                lo->want &= ~0x100;
            }
            break;
        case 801:
            if (*val) {
                lo->want |= 0x80;
            } else {
                lo->want &= ~0x80;
            }
            break;
        case 802:
            if (*val) {
                lo->want |= 0x20;
            } else {
                lo->want &= ~0x20;
            }
            break;
        case 803:
            lo->want |= 2;
            lo->mru = (x = *val) < ngBufDataMax ? x : ngBufDataMax;
            break;
        case 804:
            lo->want |= 4;
            lo->accm = *val;
            break;
        case 806:
            if (*val) {
                lo->want |= 8;
            } else {
                lo->want &= ~8;
            }
            break;
        case 808:
            if (*val) {
                lo->want |= 0x2000;
            } else {
                lo->want &= ~0x2000;
            }
            break;
        case 807:
            if (*val) {
                lo->want |= 0x1000;
            } else {
                lo->want &= ~0x1000;
            }
            break;
        case 769:
            if (*val) {
                io->want |= 0x4000;
            } else {
                io->want &= ~0x4000;
            }
            break;
        case 816:
            if (*val) {
                io->want |= 8;
            } else {
                io->want &= ~8;
            }
            break;
        case 817:
            if (*val) {
                io->want |= 0x2000;
            } else {
                io->want &= ~0x2000;
            }
            break;
        case 818:
            if (*val) {
                io->want |= 0x1000;
            } else {
                io->want &= ~0x1000;
            }
            break;
        case 819:
            if (*val) {
                io->want |= 4;
            } else {
                io->want &= ~4;
            }
            break;
        case 820:
            u->f416 = *val;
            break;
        case 821:
            u->f420 = *(char *)val;
            break;
        case 822:
            if (*val) {
                io->want |= 0x20;
            } else {
                io->want &= ~0x20;
            }
            break;
        case 836:
            u->f380 = *val;
            break;
        case 823:
            if (*val) {
                io->want |= 0x40;
            } else {
                io->want &= ~0x40;
            }
            break;
        case 837:
            u->f384 = *val;
            break;
        case 809:
            u->f260 = *val * 5;
            break;
        case 824:
            u->f240 = *val;
            break;
        case 825:
            u->f244 = *val;
            break;
        case 833:
            u->f436 = *val;
            break;
        case 834:
            u->f428 = *val;
            break;
        case 835:
            u->f432 = *val;
            break;
        default:
            return ngIfGenCntl(u, set, opt, val);
        }
    } else if (set == 0) {
        switch (opt) {
        case 800:
            *val = (lo->want & 0x100) ? 1 : 0;
            break;
        case 801:
            *val = (lo->want & 0x80) ? 1 : 0;
            break;
        case 803:
            *val = u->hismru;
            break;
        case 804:
            *val = u->hisaccm;
            break;
        case 816:
            *val = (io->want & 8) ? 1 : 0;
            break;
        case 818:
            *val = (io->want & 0x1000) ? 1 : 0;
            break;
        case 817:
            *val = (io->want & 0x2000) ? 1 : 0;
            break;
        case 819:
            *val = (io->want & 4) ? 1 : 0;
            break;
        case 820:
            *val = u->f416;
            break;
        case 821:
            *(char *)val = u->f420;
            break;
        case 822:
            *val = (io->want & 0x20) ? 1 : 0;
            break;
        case 836:
            *val = u->f388;
            break;
        case 823:
            *val = (io->want & 0x40) ? 1 : 0;
            break;
        case 837:
            *val = u->f392;
            break;
        default:
            return ngIfGenCntl(u, set, opt, val);
        }
    } else {
        return -26;
    }
    return 0;
}
