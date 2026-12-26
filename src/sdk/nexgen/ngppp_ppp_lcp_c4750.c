typedef struct {
    char pad[20];
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    char pad[328];
    unsigned long flags;
    unsigned short mru;
    unsigned long accm;
    char pad2[96];
    unsigned long auth;
} PPPCtx;

typedef struct {
    unsigned char type;
    unsigned char len;
    unsigned short val;
} PPPOpt;

unsigned short ngBSwap16(unsigned short);
unsigned long ngBSwap32(unsigned long);
void *memcpy(void *, const void *, unsigned long);

#define OPT_NEXT() len += opt->len; opt = (PPPOpt *)((unsigned char *)opt + opt->len)

void fn_8c0d4750(PPPCtx *pp, NGbuf *bufp)
{
    unsigned char *hdr;
    PPPOpt *opt;
    unsigned short len;
    unsigned long l;

    hdr = bufp->data;
    opt = (PPPOpt *)(hdr + 4);
    len = 0;
    if (pp->flags & 2) {
        opt->type = 1;
        opt->len = 4;
        opt->val = ngBSwap16(pp->mru);
        OPT_NEXT();
    }
    if (pp->flags & 4) {
        l = ngBSwap32(pp->accm);
        memcpy(&opt->val, &l, 4);
        opt->type = 2;
        opt->len = 6;
        OPT_NEXT();
    }
    if (pp->flags & 0x80) {
        opt->type = 7;
        opt->len = 2;
        OPT_NEXT();
    }
    if (pp->flags & 0x100) {
        opt->type = 8;
        opt->len = 2;
        OPT_NEXT();
    }
    if ((pp->flags & 8) && pp->auth) {
        if (pp->flags & 0x2000) {
            opt->type = 3;
            opt->len = 5;
            opt->val = 0x23c2;
            ((unsigned char *)&opt->val)[2] = 5;
            OPT_NEXT();
        }
        if ((pp->flags & 0x1000) && !(pp->flags & 0x2000)) {
            opt->type = 3;
            opt->len = 4;
            opt->val = 0x23c0;
            OPT_NEXT();
        }
    }
    bufp->len = len + 4;
    *(unsigned short *)(hdr + 2) = ngBSwap16(bufp->len);
}
