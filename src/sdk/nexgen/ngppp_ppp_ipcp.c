/* NexGen PPP IPCP: option negotiation and state hooks. The dead if (0) blocks are inferred; the match needs them. */
typedef struct NGppp NGppp;

typedef struct {
    char pad[20];
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    unsigned char type;
    unsigned char len;
    unsigned short val;
    unsigned char d[2];
} NGopt;

typedef struct {
    unsigned char code;
    unsigned char id;
    unsigned short len;
} NGcphdr;

typedef void (*NGfn)(void);

typedef struct {
    NGfn f[10];
} NGfsmcb;

struct NGppp {
    int pad0[3];
    int ifflags;
    int pad16[38];
    int flags;
    int pad172;
    int fsmflags;
    unsigned short protocol;
    unsigned short pad182;
    int maxconf;
    int pif_ona_flags;
    int pad192[6];
    NGfsmcb *callbacks;
    int pad220[36];
    unsigned long want_addr;
    unsigned long his_addr;
    unsigned long our_addr;
    unsigned long got_addr;
    unsigned long dflt_dns1;
    unsigned long dflt_dns2;
    unsigned long dns1;
    unsigned long dns2;
    int want_opts;
    int opts;
    int reqflags;
    int pad408[3];
    unsigned char maxslot;
    unsigned char slots;
    unsigned char cflag;
    unsigned char pad423;
    int pad424;
    void (*upcall)(NGppp *u);
};

extern NGfsmcb ipcp_pfuncs;
typedef struct {
    char pad0[24];
    void (*cntl)(int a, int b, void *p);
} NGcntlsw;

extern NGcntlsw ngProto_IP;
extern void ngPppVJReset(NGppp *u);
extern void ngOnaInit(NGppp *u);
extern void ngOnaOpen(NGppp *u);
extern void ngOnaUp(NGppp *u);
extern void ngPppVJInit(NGppp *u);
extern int ngIfGenCntl(NGppp *u, int a, int b, void *p);
extern unsigned short ngBSwap16(unsigned short x);
extern void *memcpy(void *dst, const void *src, unsigned long n);

void ngIpcpRestore(NGppp *u)
{
    u->protocol = 0x2180;
    u->callbacks = &ipcp_pfuncs;
    u->maxconf = 9;
    u->pif_ona_flags = 0;
}

void ngIpcpInit(NGppp *u)
{
    ngIpcpRestore(u);
    ngPppVJReset(u);
    u->our_addr = u->want_addr;
    u->got_addr = 0;
    u->opts = u->want_opts;
    u->dns1 = u->dflt_dns1;
    u->dns2 = u->dflt_dns2;
    u->reqflags = 0;
    ngOnaInit(u);
    ngOnaOpen(u);
    ngOnaUp(u);
}

void NG_IpcpUp(NGppp *u)
{
    unsigned long addr;

    if (!u->our_addr || (u->got_addr != u->his_addr && !(u->opts & 0x1000))) {
        u->flags |= 16;
        return;
    }
    ngPppVJInit(u);
    ngIfGenCntl(u, 1, 259, &u->our_addr);
    ngIfGenCntl(u, 1, 262, &u->got_addr);
    u->fsmflags |= 2;
    u->ifflags |= 1;
    if (u->opts & 0x4000) {
        addr = u->our_addr;
        ngProto_IP.cntl(1, 1028, &addr);
    }
    if (u->upcall) {
        u->upcall(u);
    }
}

void NG_IpcpDown(NGppp *u)
{
    u->fsmflags &= ~2;
}

void NG_IpcpResetCI(NGppp *u)
{
    u->our_addr = u->want_addr;
    u->got_addr = 0;
    u->opts = u->want_opts;
    u->dns1 = u->dflt_dns1;
    u->dns2 = u->dflt_dns2;
}

int NG_IpcpReqCI(NGppp *u, NGbuf *m)
{
    NGcphdr *hdr;
    NGopt *opt;
    NGopt *ackp;
    NGopt *rejp;
    unsigned char *cp;
    unsigned char *slot;
    int rc;
    int len;
    int i;
    int acklen;
    int *fp;
    int z;
    int rejlen;
    unsigned char rejbuf[3000];
    unsigned char ackbuf[3000];

    hdr = (NGcphdr *)m->data;
    rc = 2;
    opt = (NGopt *)hdr;
    opt = (NGopt *)((char *)opt + 4);
    len = ngBSwap16(hdr->len) - 4;
    z = 0;
    fp = &u->reqflags;
    ackp = (NGopt *)ackbuf;
    i = z;
    *fp = z;
    acklen = z;
    rejp = (NGopt *)rejbuf;
    rejlen = z;
    while (i < len) {
        switch (opt->type) {
        case 2:
            if (rc == 4) {
                goto next;
            }
            if (u->opts & 4) {
                cp = (unsigned char *)opt;
                cp += 2;
                slot = cp;
                slot += 2;
                if (*(unsigned short *)cp == 0x2d00 && opt->len == 6) {
                    memcpy(ackp, opt, opt->len);
                    if (*slot != 0) {
                        if (*slot >= u->maxslot / 2) {
                            cp = (unsigned char *)&ackp->val;
                            rc = 3;
                            if (0) {
                                ackp->d[0] = 0;
                            }
                            cp[2] = u->maxslot / 2 - 1;
                        } else {
                            u->slots = *slot;
                        }
                        u->cflag = cp[3];
                        if (0) {
                            len = ngBSwap16(hdr->len) - 4;
                            memcpy(ackp, opt, opt->len);
                        }
                        acklen += ackp->len;
                        ackp = (NGopt *)((unsigned char *)ackp + ackp->len);
                        break;
                    }
                } else {
                    memcpy(ackp, opt, opt->len);
                    rc = 3;
                    cp = (unsigned char *)ackp + 2;
                    *(unsigned short *)cp = 0x2d00;
                    cp[2] = u->slots;
                    cp[3] = u->cflag;
                    ackp->len = 6;
                    if (0) {
                        rejlen += rejp->len;
                    }
                    acklen += ackp->len;
                    ackp = (NGopt *)((unsigned char *)ackp + ackp->len);
                    break;
                }
                memcpy(rejp, opt, opt->len);
            } else {
                memcpy(rejp, opt, opt->len);
            }
            rejlen += rejp->len;
            rejp = (NGopt *)((unsigned char *)rejp + rejp->len);
            rc = 4;
            break;
        case 3:
            if (rc == 4) {
                goto next;
            }
            memcpy(ackp, opt, opt->len);
            memcpy(&u->got_addr, &opt->val, 4);
            if ((u->got_addr == 0 && u->his_addr != 0) ||
            (u->got_addr != u->his_addr && !(u->opts & 0x1000))) {
                rc = 3;
                memcpy(&ackp->val, &u->his_addr, 4);
            }
            acklen += ackp->len;
            ackp = (NGopt *)((unsigned char *)ackp + ackp->len);
            break;
        case 129:
            memcpy(ackp, opt, opt->len);
            memcpy(&u->dns1, &opt->val, 4);
            acklen += ackp->len;
            ackp = (NGopt *)((unsigned char *)ackp + ackp->len);
            break;
        case 131:
            memcpy(ackp, opt, opt->len);
            memcpy(&u->dns2, &opt->val, 4);
            acklen += ackp->len;
            ackp = (NGopt *)((unsigned char *)ackp + ackp->len);
            break;
        case 1:
        default:
            memcpy(rejp, opt, opt->len);
            rejlen += rejp->len;
            rejp = (NGopt *)((unsigned char *)rejp + rejp->len);
            rc = 4;
            break;
        }
    next:
        i += opt->len;
        opt = (NGopt *)((unsigned char *)opt + opt->len);
    }
    if (rc != 4) {
        m->len = acklen + 4;
        memcpy((char *)hdr + 4, ackbuf, acklen);
    } else {
        if (0) {
            hdr = (NGcphdr *)m->data;
        }
        if (0) {
            m = 0;
        }
        m->len = rejlen + 4;
        memcpy((char *)hdr + 4, rejbuf, rejlen);
    }
    hdr->len = ngBSwap16(m->len);
    return rc;
}

void NG_IpcpAddCI(NGppp *u, NGbuf *m)
{
    unsigned char *hdr;
    unsigned char *cp;
    NGopt *opt;
    unsigned short len;
    hdr = m->data;
    opt = (NGopt *)(hdr + 4);
    len = 0;
    opt->type = 3;
    opt->len = 6;
    memcpy(&opt->val, &u->our_addr, 4);
    len += opt->len;
    opt = (NGopt *)((unsigned char *)opt + opt->len);
    if (u->opts & 4) {
        cp = (unsigned char *)opt + 2;
        opt->type = 2;
        opt->len = 6;
        opt->val = ngBSwap16(45);
        cp[2] = u->slots;
        cp[3] = u->cflag;
        len += opt->len;
        opt = (NGopt *)((unsigned char *)opt + opt->len);
    }
    if (u->opts & 32) {
        opt->type = 129;
        opt->len = 6;
        memcpy(&opt->val, &u->dns1, 4);
        len += opt->len;
        opt = (NGopt *)((unsigned char *)opt + opt->len);
    }
    if (u->opts & 64) {
        opt->type = 131;
        opt->len = 6;
        memcpy(&opt->val, &u->dns2, 4);
        len += opt->len;
        opt = (NGopt *)((unsigned char *)opt + opt->len);
    }
    *(unsigned short *)(hdr + 2) = ngBSwap16(len + 4);
    m->len = len + 4;
}

int NG_IpcpNakCI(NGppp *u, NGbuf *m)
{
    unsigned char *hdr;
    NGopt *opt;
    unsigned char *cp;
    unsigned short proto;
    int len;
    int i;

    hdr = m->data;
    opt = (NGopt *)(hdr + 4);
    len = ngBSwap16(*(unsigned short *)(hdr + 2)) - 4;
    for (i = 0; i < len; ) {
        switch (opt->type) {
        case 1:
            u->opts &= ~2;
            break;
        case 2:
            memcpy(&proto, &opt->val, 2);
            if (proto == 0x2d00) {
                cp = (unsigned char *)opt + 2;
                if (cp[2] == 0 || cp[2] > u->maxslot / 2 - 1) {
                    u->opts &= ~4;
                } else {
                    u->slots = cp[2];
                    u->cflag = cp[3];
                }
            }
            break;
        case 3:
            if (u->opts & 0x2000) {
                memcpy(&u->our_addr, &opt->val, 4);
            }
            break;
        case 129:
            memcpy(&u->dns1, &opt->val, 4);
            break;
        case 131:
            memcpy(&u->dns2, &opt->val, 4);
            break;
        }
        i += opt->len;
        opt = (NGopt *)((char *)opt + opt->len);
    }
    return 0;
}

int NG_IpcpRejCI(NGppp *u, NGbuf *m)
{
    unsigned char *hdr;
    NGopt *opt;
    unsigned short proto;
    int len;
    int i;

    hdr = m->data;
    opt = (NGopt *)(hdr + 4);
    len = ngBSwap16(*(unsigned short *)(hdr + 2)) - 4;
    for (i = 0; i < len; ) {
        switch (opt->type) {
        case 1:
            u->opts &= ~2;
            break;
        case 2:
            memcpy(&proto, &opt->val, 2);
            if (proto == 0x2d00) {
                u->opts &= ~4;
            }
            break;
        case 3:
            u->opts &= ~8;
            break;
        case 0x81:
            u->opts &= ~0x20;
            u->dns1 = 0;
            break;
        case 0x83:
            u->opts &= ~0x40;
            u->dns2 = 0;
            break;
        }
        i += opt->len;
        opt = (NGopt *)((char *)opt + opt->len);
    }
    return 0;
}

NGfsmcb ipcp_pfuncs = {{
    0, (NGfn)NG_IpcpUp, (NGfn)NG_IpcpDown, (NGfn)NG_IpcpResetCI, (NGfn)NG_IpcpReqCI, 0,
    (NGfn)NG_IpcpNakCI, (NGfn)NG_IpcpRejCI, (NGfn)NG_IpcpAddCI, 0
}};
