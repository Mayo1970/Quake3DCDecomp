/* NexGen LCP: check a configure request and build the ack, nak or reject reply. */
typedef struct {
    char pad[20];
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    unsigned long flags;
    unsigned short mru;
    unsigned long accm;
} LcpOpts;

typedef struct {
    char pad0[52];
    int mtu;
    char pad1[112];
    unsigned long state;
    unsigned long cfg;
    char pad2[4];
    unsigned short proto;
    int maxconf;
    unsigned long optmask;
    char pad3[24];
    const void *cb;
    char pad4[20];
    void *user;
    void *passwd;
    char pad5[68];
    LcpOpts want;
    LcpOpts cur;
    LcpOpts hiswant;
    LcpOpts his;
    char pad6[72];
    unsigned long auth;
} PPPCtx;

typedef struct {
    unsigned char type;
    unsigned char len;
    unsigned short val;
} PPPOpt;

typedef struct {
    unsigned char code;
    unsigned char id;
    unsigned short len;
    unsigned char data[4];
} PPPHdr;

unsigned short ngBSwap16(unsigned short);
unsigned long ngBSwap32(unsigned long);
void *memcpy(void *, const void *, unsigned long);

#define NEXT(p) ((PPPOpt *)((unsigned char *)(p) + (p)->len))

int NG_LcpReqCI(PPPCtx *pp, NGbuf *bufp)
{
    PPPHdr *hdr;
    PPPOpt *opt, *ackp, *rejp;
    int len, i, acklen, rejlen, ret;
    unsigned long flag;
    LcpOpts *his, *cur;
    unsigned char rejbuf[3000];
    unsigned char ackbuf[3000];

    ret = 2;
    hdr = (PPPHdr *)bufp->data;
    opt = (PPPOpt *)hdr->data;
    len = ngBSwap16(hdr->len) - 4;
    i = 0;
    his = &pp->hiswant;
    his->flags = 0;
    cur = &pp->cur;
    ackp = (PPPOpt *)ackbuf;
    acklen = 0;
    rejp = (PPPOpt *)rejbuf;
    rejlen = 0;
    while (i < len) {
        switch (opt->type) {
        case 1:
            if (ret == 4)
                break;
            memcpy(ackp, opt, opt->len);
            his->mru = ngBSwap16(opt->val);
            if (his->mru < 128 || his->mru > 65000) {
                ret = 3;
                ackp->val = 0xdc05;
            } else {
                his->flags |= 2;
            }
            acklen += ackp->len;
            ackp = NEXT(ackp);
            break;
        case 2:
            if (ret == 4)
                break;
            memcpy(ackp, opt, opt->len);
            memcpy(&his->accm, &opt->val, 4);
            his->accm = ngBSwap32(his->accm);
            his->flags |= 4;
            acklen += ackp->len;
            ackp = NEXT(ackp);
            break;
        case 3:
            if (ret == 4)
                break;
            memcpy(ackp, opt, opt->len);
            if (!(cur->flags & 0x3000) || !pp->user || !pp->passwd)
                goto reject;
            flag = 0;
            switch (opt->val) {
            case 0x23c2:
                if (cur->flags & 0x2000) {
                    if (((unsigned char *)&opt->val)[2] == 5) {
                        flag = 0x2000;
                        break;
                    }
                    goto nakchap;
                }
                if (cur->flags & 0x1000)
                    goto nakpap;
                goto reject;
            case 0x23c0:
                if (cur->flags & 0x1000) {
                    flag = 0x1000;
                    break;
                }
                if (!(cur->flags & 0x2000))
                    goto reject;
                goto nakchap;
            default:
                if (cur->flags & 0x2000) {
                nakchap:
                    ackp->val = 0x23c2;
                    ((unsigned char *)&ackp->val)[2] = 5;
                    ret = 3;
                    ackp->len = 5;
                } else if (cur->flags & 0x1000) {
                nakpap:
                    ackp->val = 0x23c0;
                    ret = 3;
                    ackp->len = 4;
                } else {
                    goto reject;
                }
                break;
            }
            if (flag) {
                his->flags |= flag | 8;
                ret = 2;
            }
            acklen += ackp->len;
            ackp = NEXT(ackp);
            break;
        case 7:
        case 8:
            if (ret == 4)
                break;
            memcpy(ackp, opt, opt->len);
            if (opt->type == 7)
                his->flags |= 0x80;
            else
                his->flags |= 0x100;
            acklen += ackp->len;
            ackp = NEXT(ackp);
            break;
        default:
        reject:
            memcpy(rejp, opt, opt->len);
            ret = 4;
            rejlen += rejp->len;
            rejp = NEXT(rejp);
            break;
        }
        i += opt->len;
        opt = NEXT(opt);
    }
    if (ret != 4) {
        bufp->len = acklen + 4;
        memcpy(hdr->data, ackbuf, acklen);
    } else {
        bufp->len = rejlen + 4;
        memcpy(hdr->data, rejbuf, rejlen);
        his->flags = 0;
    }
    hdr->len = ngBSwap16(bufp->len);
    return ret;
}
