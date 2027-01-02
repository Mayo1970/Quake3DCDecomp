typedef struct {
    char pad[20];
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    char pad[328];
    unsigned long flags;
} PPPCtx;

typedef struct {
    unsigned char type;
    unsigned char len;
    unsigned short val;
} PPPOpt;

unsigned short ngBSwap16(unsigned short);

int NG_LcpNakRejCI(PPPCtx *pp, NGbuf *bufp)
{
    unsigned char *hdr;
    PPPOpt *opt;
    int len;
    int i;
    unsigned long mask;

    hdr = bufp->data;
    opt = (PPPOpt *)(hdr + 4);
    len = ngBSwap16(*(unsigned short *)(hdr + 2)) - 4;
    for (i = 0; i < len; opt = (PPPOpt *)((unsigned char *)opt + opt->len)) {
        if (opt->type == 3) {
            switch (opt->val) {
            case 0x23c0:
                if (hdr[0] == 4)
                    pp->flags &= ~0x1000;
                break;
            case 0x23c2:
                switch (hdr[0]) {
                case 4:
                    pp->flags &= ~0x2000;
                    break;
                }
                break;
            }
            if (!(pp->flags & 0x3000))
                pp->flags &= ~8;
        } else {
            mask = opt->type < 32 ? 1 << opt->type : 0;
            if (pp->flags & mask)
                pp->flags &= ~mask;
        }
        i += opt->len;
    }
    return 0;
}
